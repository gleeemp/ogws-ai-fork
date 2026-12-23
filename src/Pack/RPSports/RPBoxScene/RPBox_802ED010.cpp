#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802E0DD4SndActor.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>
#include <nw4r/snd/snd_Sound3DActor.h>

// Extern Data
const u32 lbl_803908E0[102] = {77, 225, 80, 103, 40, 76, 50, 52, 54, 56, 58, 41, 0, 51, 53, 55, 57, 59, 149, 151, 153, 155, 157, 159, 161, 163, 165, 167, 150, 152, 154, 156, 158, 160, 162, 164, 166, 168, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 185, 187, 189, 191, 171, 169, 186, 188, 190, 192, 172, 170, 0, 2, 4, 6, 117, 87, 89, 91, 93, 117, 1, 3, 5, 7, 118, 88, 90, 92, 94, 118, 8, 10, 12, 14, 16, 18, 44, 46, 48, 60, 62, 9, 11, 13, 15, 17, 19, 45, 47, 49, 61, 63};
extern const f32 lbl_804C3FE0;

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

extern const u32 lbl_80390878[];
extern "C" s8 fn_802F5AB0(void* pPlayer);

struct Unk802ED24CPlayer {
    u8 pad_00[0xB4]; // at 0x0
    void* mpUnkB4;   // at 0xB4
};

struct Unk802ED24CLocal {
    u8 pad_00[0x414];                // at 0x0
    Unk802ED24CPlayer* mpPlayers[2]; // at 0x414
};

struct Unk802ED24CState {
    s32 field_0x0; // at 0x0
};

struct Unk802ED24CFlags {
    u8 pad_00[0x44];  // at 0x0
    u32 field_0x44;   // at 0x44
};

struct Unk802ED24CScene {
    u8 pad_00[0x9C];             // at 0x0
    Unk802ED24CLocal* mpLocal;   // at 0x9C
    Unk802ED24CState* mpA0;      // at 0xA0
    u8 pad_A4[0xAC - 0xA4];      // at 0xA4
    Unk802ED24CState* mpAC;      // at 0xAC
    u8 pad_B0[0xB4 - 0xB0];      // at 0xB0
    Unk802ED24CFlags* mpB4;      // at 0xB4
};

extern Unk802ED24CScene* lbl_804BF958;

struct Unk802ED6C0Entry {
    u8 pad_00[0x4];                 // at 0x0
    Unk802E0DD4Obj* mp04;           // at 0x4
    u8 pad_08[0x8];                 // at 0x8
    Unk802E0DD4Obj16* mp10;         // at 0x10
    u8 pad_14[0x20];                // at 0x14
};

struct Unk802ED6C0Obj {
    Unk802ED6C0Entry mEntries[2]; // at 0x0
    u8 pad_68[0x8];              // at 0x68
    s32 field_0x70;              // at 0x70
};

extern "C" void fn_802E1A3C(void* pObj, int arg);
extern "C" void fn_802E25C8(void* pObj, int arg, s32 mode);

extern "C" void fn_802E0DEC(void* pObj, f32 value, int arg);
extern "C" void fn_802E1B30(void* pObj, f32 value, int arg, s32 mode);
extern "C" void fn_802E1118(void* pObj, u32 arg, f32 value);

struct Unk802ED8C8Entry {
    u8 pad_00[0x4];                 // at 0x0
    Unk802E0DD4ObjVt* mp04;         // at 0x4
    Unk802E0DD4ObjVt* mp08[2];      // at 0x8
    u8 pad_10[0x4];                 // at 0x10
    nw4r::math::VEC3 mVec14;        // at 0x14
    nw4r::math::VEC3 mVec20[2];     // at 0x20
};

extern "C" void fn_802E0DD4();
extern "C" void fn_802E0DE0();
extern "C" void fn_802E1B18();
extern "C" void fn_802E1B24();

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
 * @brief Updates the sound objects and the listener of the scene
 *
 * @param pObj Object
 */
// TODO(fork): 97.96% registers: loop counter lands in r30, retail keeps it in r28
extern "C" void fn_802ED8C8(Unk802ED8C8Entry* pObj) {
    fn_802E0DD4();
    fn_802E1B18();
    for (s32 i = 0; i < 2; i++) {
        fn_802E1B18();
    }

    if ((lbl_804BF958->mpB4->field_0x44 & 0x100) != 0) {
        fn_802E0DE0();
        fn_802E1B24();
        for (s32 i = 0; i < 2; i++) {
            fn_802E1B24();
        }
    }

    nw4r::math::VEC3* pVec14 = &pObj->mVec14;
    nw4r::math::VEC3* pVec20 = pObj->mVec20;
    Unk802ED8C8Entry* pEntry = pObj;
    for (s32 i = 0; i < 2; i++) {
        pEntry->mp04->setPosition(*pVec14);
        for (s32 j = 0; j < 2; j++) {
            pEntry->mp08[j]->setPosition(pVec20[j]);
        }

        pEntry = (Unk802ED8C8Entry*)((u8*)pEntry + 0x34);
        pVec14 = (nw4r::math::VEC3*)((u8*)pVec14 + 0x34);
        pVec20 = (nw4r::math::VEC3*)((u8*)pVec20 + 0x34);
    }

    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(2);
    RPGrpCamera* pCam = pView->GetEnableCamera();
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (pMgr->mCameraCount > 0) {
        pMgr->setListenerMatrix(0, pCam->mViewMtx);
    }
}

/**
 * @brief Plays a sound effect on the entry of one player
 *
 * @param pObj Object
 * @param idx Sound table index
 * @param player Player index
 */
// TODO(fork): 84.68% registers: pSounds sits in r27 not r30 and member arrays load as add+lwz
extern "C" void fn_802ED6C0(Unk802ED6C0Obj* pObj, s32 idx, s32 player) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (idx > 5) {
        s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
        u32 value = id >= 0 ? pSounds->mPlayerIds[id] : 0;

        pObj->mEntries[0].mp04->mRemoteFlag = value;
        pObj->mEntries[0].mp10->mRemoteFlag = value;
        fn_802E1A3C(pObj->mEntries[0].mp04, pSounds->mSounds00[idx]);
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

    s8 id = fn_802F5AB0(
        lbl_804BF958->mpLocal->mpPlayers[(u8)player]->mpUnkB4);
    u32 value = id >= 0 ? pSounds->mPlayerIds[id] : 0;

    pObj->mEntries[(u8)player].mp04->mRemoteFlag = value;
    pObj->mEntries[(u8)player].mp10->mRemoteFlag = value;

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E1A3C(pObj->mEntries[player].mp04, pSounds->mSounds00[idx]);
    } else {
        s32 sel = 2;
        if (player == 0) {
            sel = 1;
        }
        fn_802E25C8(pObj->mEntries[player].mp10, pSounds->mSounds00[idx], sel);
    }

    if (idx < 6) {
        s8 id2 = fn_802F5AB0(
            lbl_804BF958->mpLocal->mpPlayers[(u8)player]->mpUnkB4);
        u32 value2 = id2 >= 0 ? pSounds->mPlayerIds[id2] : 0;

        pObj->mEntries[(u8)player].mp04->mRemoteFlag = value2;
        pObj->mEntries[(u8)player].mp10->mRemoteFlag = value2;

        if (lbl_804BF958->mpA0->field_0x0 != 4) {
            fn_802E1A3C(pObj->mEntries[player].mp04, pSounds->mSounds38[idx]);
        } else {
            s32 sel2 = 2;
            if (player == 0) {
                sel2 = 1;
            }
            fn_802E25C8(pObj->mEntries[player].mp10, pSounds->mSounds38[idx],
                        sel2);
        }
    }
}

/**
 * @brief Plays the sound effect the given index selects
 *
 * @param index Index of the sound effect
 */
extern "C" void fn_802ED628(void* /* unused */, s32 index) {
    RPSndAudioMgr::instance()->startSystemSe(lbl_803908E0[index]);
}

/**
 * @brief Plays a sound effect on the object entry
 *
 * @param pObj Object
 * @param arg1 Sound table index
 * @param arg2 Entry index
 * @param f1 Sound parameter
 */
// TODO(fork): 86.06% other: table loads still fold or schedule in the wrong
// order, and arg1's scale is hoisted
extern "C" void fn_802ED3F8(Unk802ED6C0Obj* pObj, s32 arg1, s32 arg2, f32 f1) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (arg1 == 0) {
        if (pObj->field_0x70 != 0) {
            return;
        }

        if ((u32)(lbl_804BF958->mpAC->field_0x0 - 2) <= 2) {
            return;
        }

        s8 id = fn_802F5AB0(
            lbl_804BF958->mpLocal->mpPlayers[(u8)arg2]->mpUnkB4);
        u32 value = id >= 0 ? pSounds->mPlayerIds[id] : 0;

        pObj->mEntries[(u8)arg2].mp04->mRemoteFlag = value;
        pObj->mEntries[(u8)arg2].mp10->mRemoteFlag = value;

        if (lbl_804BF958->mpA0->field_0x0 != 4) {
            u32* pTbl = pSounds->mTable78;
            pTbl += arg1;
            fn_802E0DEC(pObj->mEntries[arg2].mp04, f1, *pTbl);
            u32* pTbl2 = pSounds->mTable94;
            pTbl2 += arg1;
            fn_802E0DEC(pObj->mEntries[arg2].mp04, f1, *pTbl2);
        } else {
            s32 sel = 2;
            if (arg2 == 0) {
                sel = 1;
            }
            u32* pTbl = pSounds->mTable78;
            pTbl += arg1;
            fn_802E1B30(pObj->mEntries[arg2].mp10, f1, *pTbl, sel);
            s32 sel2 = 2;
            if (arg2 == 0) {
                sel2 = 1;
            }
            u32* pTbl2 = pSounds->mTable94;
            pTbl2 += arg1;
            fn_802E1B30(pObj->mEntries[arg2].mp10, f1, *pTbl2, sel2);
        }
        return;
    }

    s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
    u32 value = id >= 0 ? pSounds->mPlayerIds[id] : 0;

    pObj->mEntries[0].mp04->mRemoteFlag = value;
    pObj->mEntries[0].mp10->mRemoteFlag = value;

    fn_802E1118(pObj->mEntries[0].mp04, pSounds->mTable78[arg1], f1);
    if (arg1 != 1) {
        s8 id2 = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
        u32 value2 = id2 >= 0 ? pSounds->mPlayerIds[id2] : 0;

        pObj->mEntries[0].mp04->mRemoteFlag = value2;
        pObj->mEntries[0].mp10->mRemoteFlag = value2;
        fn_802E1118(pObj->mEntries[0].mp04, pSounds->mTable94[arg1], f1);
    }
}

// TODO(fork): 88.71% registers: idx and pSounds swapped between r30/r31; arrays load as add+lwz
extern "C" void fn_802ED24C(u32 /* unused */, u8 idx, u32 mask) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;
    u32 player = 0;

    if (mask & 1) {
        s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
        if (id >= 0) {
            player = pSounds->mPlayerIds[id];
        } else {
            player = 0;
        }
    }

    if (mask & 2) {
        s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[1]->mpUnkB4);
        player |= id >= 0 ? pSounds->mPlayerIds[id] : 0;
    }

    if (player != 0) {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(),
                             pSounds->mSoundsB0[idx])) {
            pMgr->setRemote(player);
        }

        pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(),
                             pSounds->mSoundsD8[idx])) {
            pMgr->setRemote(player);
        }
    } else {
        RPSndAudioMgr::instance()->startSystemSe(pSounds->mSounds100[idx]);
    }
}

/**
 * @brief Plays one of two sound tables and sets the remote, or plays the
 * system sound of the current index
 *
 * @param idx Sound table index
 * @param mask Player mask
 */
// TODO(fork): 96.36% scheduling: idx*4 lands after the table-base add at two
// sites, and the second player-id load still folds to add+lwz
extern "C" void fn_802ED010(u32 /* unused */, u32 idx, u32 mask) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if ((u32)(idx - 4) <= 1) {
        u32 player = 0;

        if (mask & 1) {
            s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
            if (id >= 0) {
                u32* pIds = pSounds->mPlayerIds;
                pIds += id;
                player = *pIds;
            } else {
                player = 0;
            }
        }

        if (mask & 2) {
            s8 id = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[1]->mpUnkB4);
            player |= id >= 0 ? pSounds->mPlayerIds[id] : 0;
        }

        if (player != 0) {
            RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
            u32* pSe = pSounds->mSounds128;
            pSe += idx;
            if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe)) {
                pMgr->setRemote(player);
            }

            pMgr = RPSndAudioMgr::instance();
            u32* pSe2 = pSounds->mSounds140;
            pSe2 += idx;
            if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe2)) {
                pMgr->setRemote(player);
            }
        } else {
            RPSndAudioMgr::instance()->startSystemSe(
                (unsigned int)(idx == 4 ? 0xB8 : 0xB7));
        }
    } else {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        u32* pSe = pSounds->mSounds128;
        pSe += idx;
        if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe)) {
            pMgr->setRemote(0xF);
        }

        pMgr = RPSndAudioMgr::instance();
        u32* pSe2 = pSounds->mSounds140;
        pSe2 += idx;
        if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe2)) {
            pMgr->setRemote(0xF);
        }
    }
}
