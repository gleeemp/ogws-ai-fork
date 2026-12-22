/* Behaviour-equivalent tier (plan 96, milestone 2): walks a path token by token
 * through the directory entries to find the next match. */
#include <revolution/VF.h>

extern struct PF_VOLUME_SET VFipf_vol_set;

static s32 VFiPFENT_ITER_DoGetEntry(struct PF_ENT_ITER* p_iter, struct PF_DIR_ENT* p_ent, struct PF_VOLUME* p_vol, struct PF_STR* p_path, u32 wildcard, u32 no_look_last_token) {
    s8* p;
    struct PF_STR token;
    u32 is_found;
    struct PF_FAT_HINT hint;
    u32 start_cluster;
    u32 name_len;
    struct PF_DIR_ENT current_ent;
    s32 err;
    u32 code_mode;

    err = VFiPFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1);
    if (err == 0) {
        VFiPFSTR_MoveStrPos(p_path, 2);
    }

    err = VFiPFSTR_StrNCmp(p_path, (const s8*)"\\", 1, 0, 1);
    if (err == 0 || VFiPFSTR_StrNCmp(p_path, (const s8*)"/", 1, 0, 1) == 0) {
        err = VFiPFENT_GetRootDir(p_vol, p_ent);
        if (err != 0) {
            return err;
        }
        if (VFiPFSTR_StrNumChar(p_path, 1) == 1 && VFiPFSTR_StrNCmp(p_path, (const s8*)"\0\0", 2, 0, 1) == 0) {
            return 0;
        }
    } else {
        err = VFiPFVOL_GetCurrentDir(p_vol, p_ent);
        if (err != 0) {
            return err;
        }
    }

    p = VFiPFSTR_GetStrPos(p_path, 1);
    VFiPFFAT_InitFFD(&p_iter->ffd, &hint, p_vol, &p_iter->ffd.start_cluster);
    p_iter->ffd.start_cluster = p_ent->start_cluster;
    code_mode = VFiPFSTR_GetCodeMode(p_path);
    VFiPFPATH_InitTokenOfPath(&token, p, code_mode);
    err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);

    while (*(void**)&token != NULL) {
        if (err != 0) {
            return err;
        }
        if (no_look_last_token != 0 && VFiPFSTR_StrNCmp(&token, (const s8*)"\0\0", 2, 0, 1) == 0) {
            break;
        }
        if ((p_ent->attr & 0x10) == 0) {
            return 2;
        }
        if (VFiPFSTR_StrLen(&token) == 0) {
            return 2;
        }

        p_iter->ffd.start_cluster = p_ent->start_cluster;
        err = VFiPFFAT_ResetFFD(&p_iter->ffd, &p_iter->ffd.start_cluster);
        err = VFiPFENT_ITER_IteratorInitialize(p_iter, 0);
        if (err != 0) {
            return err;
        }

        start_cluster = *p_iter->ffd.p_start_cluster;
        name_len = 0;
        if ((VFiPFSTR_StrNCmp(&token, (const s8*)"..\\", 1, 0, 3) == 0 || VFiPFSTR_StrNCmp(&token, (const s8*)"../", 1, 0, 3) == 0 || VFiPFSTR_StrCmp(&token, (const s8*)"..") == 0) && VFipf_strcmp(p_ent->short_name, (const s8*)"..") != 0) {
            if (p_ent->num_entry_LFNs != 0) {
                name_len = VFiPFPATH_GetLengthFromUnicode(p_ent->long_name) + 1;
            } else {
                name_len = VFiPFPATH_GetLengthFromShortname(p_ent->short_name) + 1;
            }
        }

        err = VFiPFENT_ITER_DoFindEntry(p_iter, p_ent, &token, 0x7F, 0, &is_found, 1);
        if (err != 0) {
            return err;
        }

        if (is_found == 0) {
            err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);
            if (err != 0) {
                return err;
            }
            return (*(void**)&token == NULL) ? 3 : 2;
        }

        if (wildcard == 0) {
            if ((p_ent->attr & 0x10) != 0 && p_ent->start_cluster == 1) {
                p_ent->path_len = 3;
            } else if ((p_ent->attr & 0x10) != 0 && VFipf_strcmp(p_ent->short_name, (const s8*)"..") == 0) {
                if (name_len != 0) {
                    p_ent->path_len -= name_len;
                } else {
                    current_ent.start_cluster = p_ent->start_cluster;
                    err = VFiPFFAT_ResetFFD(&p_iter->ffd, &current_ent.start_cluster);
                    err = VFiPFENT_ITER_IteratorInitialize(p_iter, 0);
                    if (err != 0) {
                        return err;
                    }
                    err = VFiPFENT_ITER_FindCluster(p_iter, &current_ent, start_cluster, &is_found);
                    if (err != 0) {
                        return err;
                    }
                    if (is_found == 0) {
                        return 2;
                    }
                    if (current_ent.num_entry_LFNs != 0) {
                        p_ent->path_len -= VFiPFPATH_GetLengthFromUnicode(current_ent.long_name) + 1;
                    } else {
                        p_ent->path_len -= VFiPFPATH_GetLengthFromShortname(current_ent.short_name) + 1;
                    }
                }
            } else if ((p_ent->attr & 0x10) == 0 || p_ent->short_name[0] != '.') {
                p_ent->path_len += VFiPFSTR_StrNumChar(&token, 1) + 1;
                if (VFiPFSTR_StrNCmp(&token, (const s8*)"\0\0", 2, 0, 1) != 0) {
                    p_ent->path_len -= VFiPFSTR_StrNumChar(&token, 2);
                }
            }
        }

        err = VFiPFPATH_GetNextTokenOfPath(&token, wildcard);
    }

    return 0;
}

/* the unit's header declares the function static; this reference keeps it in the
 * object so the harness can run it. */
void* const VFiPFENT_ITER_DoGetEntry_entry = (void*)VFiPFENT_ITER_DoGetEntry;
