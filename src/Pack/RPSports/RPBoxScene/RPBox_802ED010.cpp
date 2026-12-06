#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>
#include <nw4r/snd/snd_Sound3DActor.h>

// Extern Functions
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive,
                                                                        u32 label);

// Extern Data
extern u32 lbl_803908E0[];
extern const f32 lbl_804C3FE0;
extern u8* spInstance__13RPSndAudioMgr;

/**
 * @brief Object handled by this unit
 */
struct Unk802ED010 {
    nw4r::snd::Sound3DActor* mActors[4]; // at 0x0
    u8 pad_10[0x4];                     // at 0x10
    nw4r::math::VEC3 mVec14;            // at 0x14
    nw4r::math::VEC3 mVec20;            // at 0x20
    nw4r::math::VEC3 mVec2C;            // at 0x2C
    u8 pad_38[0x10];                    // at 0x38
    nw4r::math::VEC3 mVec48;            // at 0x48
    nw4r::math::VEC3 mVec54;            // at 0x54
    nw4r::math::VEC3 mVec60;            // at 0x60
    u8 pad_6C[0x4];                     // at 0x6C
    u32 field_0x70;                     // at 0x70
};

/**
 * @brief Moves every sound actor of the object to the given position
 *
 * @param pObj Object to move
 * @param pPos Position to use
 */
extern "C" void fn_802EDA50(Unk802ED010* pObj, const nw4r::math::VEC3* pPos) {
    for (s32 i = 0; i < 4; i++) {
        pObj->mActors[i]->SetPosition(*pPos);
    }
}

/**
 * @brief Resets the vectors of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802EDAAC(Unk802ED010* pObj) {
    pObj->mVec14.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec14.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec14.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec20.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec20.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec20.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec2C.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec2C.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec2C.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec48.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec48.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec48.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec54.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec54.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec54.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec60.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec60.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec60.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->field_0x70 = 0;
}

/**
 * @brief Plays the sound effect the given index selects
 *
 * @param index Index of the sound effect
 */
extern "C" void fn_802ED628(void* /* unused */, s32 index) {
    RPSndAudioMgr::instance()->startSystemSe(lbl_803908E0[index]);
}

struct Unk80390878 {
    u32 mSounds00[14];    // at 0x0
    u32 mSounds38[16];    // at 0x38
    u32 mTable78[7];      // at 0x78
    u32 mTable94[7];      // at 0x94
    u32 mSoundsB0[10];    // at 0xB0
    u32 mSoundsD8[10];    // at 0xD8
    u32 mSounds100[2];    // at 0x100
    u8 pad_108[0x20];     // at 0x108
    u32 mSounds128[6];    // at 0x128
    u32 mSounds140[6];    // at 0x140
    u8 pad_158[0x130];    // at 0x158
    u32 mPlayerIds[10];   // at 0x288
};

extern Unk80390878 lbl_80390878;
extern u8* lbl_804BF958;
extern "C" s8 fn_802F5AB0(void* pPlayer);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 id);

struct Unk802ED24CPlayer {
    u8 pad_00[0xB4]; // at 0x0
    void* mpUnkB4;   // at 0xB4
};

struct Unk802ED24CLocal {
    u8 pad_00[0x414];                // at 0x0
    Unk802ED24CPlayer* mpPlayers[2]; // at 0x414
};

struct Unk802ED24CScene {
    u8 pad_00[0x9C];           // at 0x0
    Unk802ED24CLocal* mpLocal; // at 0x9C
};

extern "C" void fn_802ED24C(u32 arg0, u8 idx, u32 mask) {
    typedef int (*UnkVFunc)(void*, void*, u32);
    (void)arg0;
    Unk802ED24CScene* pScene = (Unk802ED24CScene*)lbl_804BF958;
    u32 player = 0;
    Unk80390878* pSounds = &lbl_80390878;

    if (mask & 1) {
        s8 id = fn_802F5AB0(pScene->mpLocal->mpPlayers[0]->mpUnkB4);
        if (id >= 0) {
            player = pSounds->mPlayerIds[id];
        } else {
            player = 0;
        }
    }

    if (mask & 2) {
        s8 id = fn_802F5AB0(pScene->mpLocal->mpPlayers[1]->mpUnkB4);
        player |= id >= 0 ? pSounds->mPlayerIds[id] : 0;
    }

    if (player != 0) {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSoundsB0[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }

        pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSoundsD8[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }
    } else {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        u32 label = pSounds->mSounds100[idx];

        if (*(u8*)(pMgr + 0x970) != 0) {
            const u8* pName = (const u8*)
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                    *(void**)(pMgr + 0x100), label);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                return;
            }
        }

        (*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(pMgr, pMgr + 0x928, label);
    }
}

static inline void PlaySeForMask(Unk80390878* pSounds, u32 idx, u32 mask) {
    typedef int (*UnkVFunc)(void*, void*, u32);
    u32 player = 0;

    if (mask & 1) {
        s8 id = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[0]->mpUnkB4);
        if (id >= 0) {
            player = pSounds->mPlayerIds[id];
        } else {
            player = 0;
        }
    }

    if (mask & 2) {
        s8 id = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[1]->mpUnkB4);
        player |= id >= 0 ? pSounds->mPlayerIds[id] : 0;
    }

    if (player != 0) {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSounds128[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }

        pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSounds140[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }
    } else {
        u8* pMgr = spInstance__13RPSndAudioMgr;

        if (*(u8*)(pMgr + 0x970) != 0) {
            const u8* pName = (const u8*)
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                    *(void**)(pMgr + 0x100), idx == 4 ? 0xB8 : 0xB7);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                return;
            }
        }

        (*(UnkVFunc*)(*(u8**)pMgr + 0xB8))(pMgr, pMgr + 0x928,
                                          idx == 4 ? 0xB8 : 0xB7);
    }
}

/**
 * @brief Plays one of two sound tables and sets the remote, or plays the
 * system sound of the current index
 *
 * @param idx Sound table index
 * @param mask Player mask
 */
extern "C" void fn_802ED010(u32 /* unused */, u32 idx, u32 mask) {
    typedef int (*UnkVFunc)(void*, void*, u32);
    Unk80390878* pSounds = &lbl_80390878;

    if ((u32)(idx - 4) <= 1) {
        PlaySeForMask(pSounds, idx, mask);
    } else {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSounds128[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, 0xF);
        }

        pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSounds140[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, 0xF);
        }
    }
}

struct Unk802ED6C0Sub {
    u8 pad_00[0x88];    // at 0x0
    u32 field_0x88;     // at 0x88
    u8 pad_8C[0x4];     // at 0x8C
    u32 field_0x90;     // at 0x90
};

struct Unk802ED6C0Entry {
    u8 pad_00[0x4];          // at 0x0
    Unk802ED6C0Sub* mp04;    // at 0x4
    u8 pad_08[0x8];          // at 0x8
    Unk802ED6C0Sub* mp10;    // at 0x10
    u8 pad_14[0x20];         // at 0x14
};

struct Unk802ED6C0Obj {
    Unk802ED6C0Entry mEntries[2]; // at 0x0
    u8 pad_68[0x8];              // at 0x68
    s32 field_0x70;              // at 0x70
};

extern "C" void fn_802E1A3C(void* pObj, int arg);
extern "C" void fn_802E25C8(void* pObj, int arg, s32 mode);

/**
 * @brief Plays a sound effect on the entry of one player
 *
 * @param pObj Object
 * @param idx Sound table index
 * @param player Player index
 */
extern "C" void fn_802ED6C0(Unk802ED6C0Obj* pObj, s32 idx, s32 player) {
    if (idx > 5) {
        s8 id = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[0]->mpUnkB4);
        u32 value = id >= 0 ? lbl_80390878.mPlayerIds[id] : 0;

        pObj->mEntries[0].mp04->field_0x90 = value;
        pObj->mEntries[0].mp10->field_0x88 = value;
        fn_802E1A3C(pObj->mEntries[0].mp04, lbl_80390878.mSounds00[idx]);
        return;
    }

    if (pObj->field_0x70 == 2) {
        if (idx <= 0xA) {
            return;
        }
        if (idx >= 0xD) {
            return;
        }
    }

    Unk802ED6C0Entry* pEntry = &pObj->mEntries[player];

    s8 id = fn_802F5AB0(
        ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[(u8)player]->mpUnkB4);
    u32 value = id >= 0 ? lbl_80390878.mPlayerIds[id] : 0;

    pEntry->mp04->field_0x90 = value;
    pEntry->mp10->field_0x88 = value;

    if (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xA0)) != 4) {
        fn_802E1A3C(pEntry->mp04, lbl_80390878.mSounds00[idx]);
    } else {
        s32 sel = 2;
        if (player == 0) {
            sel = 1;
        }
        fn_802E25C8(pEntry->mp10, lbl_80390878.mSounds00[idx], sel);
    }

    if (idx < 6) {
        s8 id2 = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[(u8)player]->mpUnkB4);
        u32 value2 = id2 >= 0 ? lbl_80390878.mPlayerIds[id2] : 0;

        pEntry->mp04->field_0x90 = value2;
        pEntry->mp10->field_0x88 = value2;

        if (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xA0)) != 4) {
            fn_802E1A3C(pEntry->mp04, lbl_80390878.mSounds38[idx]);
        } else {
            s32 sel2 = 2;
            if (player == 0) {
                sel2 = 1;
            }
            fn_802E25C8(pEntry->mp10, lbl_80390878.mSounds38[idx], sel2);
        }
    }
}

extern "C" void fn_802E0DEC(void* pObj, f32 value, int arg);
extern "C" void fn_802E1B30(void* pObj, f32 value, int arg, s32 mode);
extern "C" void fn_802E1118(void* pObj, u32 arg, f32 value);

/**
 * @brief Plays a sound effect on the object entry
 *
 * @param pObj Object
 * @param arg1 Sound table index
 * @param arg2 Entry index
 * @param f1 Sound parameter
 */
extern "C" void fn_802ED3F8(Unk802ED6C0Obj* pObj, s32 arg1, s32 arg2, f32 f1) {
    if (arg1 == 0) {
        if (pObj->field_0x70 != 0) {
            return;
        }

        if ((u32)(*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xAC)) - 2) <= 2) {
            return;
        }

        s8 id = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[(u8)arg2]->mpUnkB4);
        u32 value = id >= 0 ? lbl_80390878.mPlayerIds[id] : 0;

        Unk802ED6C0Entry* pEntry = &pObj->mEntries[(u8)arg2];
        pEntry->mp04->field_0x90 = value;
        pEntry->mp10->field_0x88 = value;

        if (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xA0)) != 4) {
            fn_802E0DEC(pEntry->mp04, f1, lbl_80390878.mTable78[arg1]);
            fn_802E0DEC(pEntry->mp04, f1, lbl_80390878.mTable94[arg1]);
        } else {
            s32 sel = 2;
            if (arg2 == 0) {
                sel = 1;
            }
            fn_802E1B30(pEntry->mp10, f1, lbl_80390878.mTable78[arg1], sel);
            s32 sel2 = 2;
            if (arg2 == 0) {
                sel2 = 1;
            }
            fn_802E1B30(pEntry->mp10, f1, lbl_80390878.mTable94[arg1], sel2);
        }
        return;
    }

    s8 id = fn_802F5AB0(
        ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[0]->mpUnkB4);
    u32 value = id >= 0 ? lbl_80390878.mPlayerIds[id] : 0;

    pObj->mEntries[0].mp04->field_0x90 = value;
    pObj->mEntries[0].mp10->field_0x88 = value;

    fn_802E1118(pObj->mEntries[0].mp04, lbl_80390878.mTable78[arg1], f1);
    if (arg1 != 1) {
        s8 id2 = fn_802F5AB0(
            ((Unk802ED24CScene*)lbl_804BF958)->mpLocal->mpPlayers[0]->mpUnkB4);
        u32 value2 = id2 >= 0 ? lbl_80390878.mPlayerIds[id2] : 0;

        pObj->mEntries[0].mp04->field_0x90 = value2;
        pObj->mEntries[0].mp10->field_0x88 = value2;
        fn_802E1118(pObj->mEntries[0].mp04, lbl_80390878.mTable94[arg1], f1);
    }
}

struct Unk802ED8C8Vtbl {
    void* pad_00[0x12];              // at 0x0
    void (*mFn48)(void*, void*);     // at 0x48
};

struct Unk802ED8C8Sub {
    u8 pad_00[0x88];         // at 0x0
    Unk802ED8C8Vtbl* mpVtbl; // at 0x88
};

struct Unk802ED8C8Entry {
    u8 pad_00[0x4];         // at 0x0
    Unk802ED8C8Sub* mp04;   // at 0x4
    Unk802ED8C8Sub* mp08[2]; // at 0x8
    u8 pad_10[0x4];         // at 0x10
    nw4r::math::VEC3 mVec14; // at 0x14
    nw4r::math::VEC3 mVec20[2]; // at 0x20
};

extern "C" void fn_802E0DD4();
extern "C" void fn_802E0DE0();
extern "C" void fn_802E1B18();
extern "C" void fn_802E1B24();

/**
 * @brief Updates the sound objects and the listener of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802ED8C8(Unk802ED8C8Entry* pObj) {
    fn_802E0DD4();
    fn_802E1B18();
    for (s32 i = 0; i < 2; i++) {
        fn_802E1B18();
    }

    if ((*(u32*)((u8*)(*(void**)((u8*)lbl_804BF958 + 0xB4)) + 0x44) & 0x100) != 0) {
        fn_802E0DE0();
        fn_802E1B24();
        for (s32 i = 0; i < 2; i++) {
            fn_802E1B24();
        }
    }

    for (s32 i = 0; i < 2; i++) {
        Unk802ED8C8Entry* pEntry = (Unk802ED8C8Entry*)((u8*)pObj + i * 0x34);

        pEntry->mp04->mpVtbl->mFn48(pEntry->mp04, &pEntry->mVec14);
        for (s32 j = 0; j < 2; j++) {
            pEntry->mp08[j]->mpVtbl->mFn48(pEntry->mp08[j],
                                          &pEntry->mVec20[j]);
        }
    }

    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(2);
    RPGrpCamera* pCam = pView->GetEnableCamera();
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    s32 count = *(s32*)((u8*)pMgr + 0x850);

    if (count > 0) {
        RP_ASSERT(count > 0);
        for (s32 i = 0; i < 12; i++) {
            ((u32*)((u8*)pMgr + 0x758))[i] = ((u32*)pCam)[i];
        }
    }
}
