#ifndef RP_SPORTS_TNS_8022A17C_H
#define RP_SPORTS_TNS_8022A17C_H
#include <Pack/types_pack.h>

/**
 * @brief Manager reached through lbl_804BF768+0x14, as this unit sees it
 *
 * TODO(fork): placeholder; only the mode word at 0x20 is read.
 */
struct Unk8022A17CMgr {
    char unk00[0x20]; // at 0x0
    s32 mMode;        // at 0x20
};

/**
 * @brief Sports context at lbl_804BF768, as this unit sees it
 *
 * TODO(fork): placeholder; only the manager pointer at 0x14 is read.
 */
struct Unk8022A17CCtx {
    char unk00[0x14];       // at 0x0
    Unk8022A17CMgr* mpMgr;  // at 0x14
    char unk18[0x1C - 0x18]; // at 0x18
    void* mpUnk1C;          // at 0x1C
};

#endif
