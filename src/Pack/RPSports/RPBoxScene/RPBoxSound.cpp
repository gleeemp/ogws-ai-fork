#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/types_pack.h>
#include <egg/core.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndFxSetup.h>
#include <nw4r/math.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <nw4r/snd/snd_Sound3DActor.h>

#include <Pack/RPAudio.h>

// Sound id tables, in the retail object's order
const u32 lbl_803908E0[102] = {77, 225, 80, 103, 40, 76, 50, 52, 54, 56, 58, 41, 0, 51, 53, 55, 57, 59, 149, 151, 153, 155, 157, 159, 161, 163, 165, 167, 150, 152, 154, 156, 158, 160, 162, 164, 166, 168, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 185, 187, 189, 191, 171, 169, 186, 188, 190, 192, 172, 170, 0, 2, 4, 6, 117, 87, 89, 91, 93, 117, 1, 3, 5, 7, 118, 88, 90, 92, 94, 118, 8, 10, 12, 14, 16, 18, 44, 46, 48, 60, 62, 9, 11, 13, 15, 17, 19, 45, 47, 49, 61, 63};
// TODO(fork): 80390878 (26 ids) stays in the split object: defining it here
// costs fn_802ED3F8 three points.
extern const u32 lbl_80390878[];
const u32 lbl_80390A78[3] = {125, 126, 127};
const u32 lbl_80390A84[3] = {128, 129, 130};
const u32 lbl_80390A90[9] = {132, 133, 135, 134, 140, 138, 139, 136, 137};
const u32 lbl_80390AB4[9] = {104, 105, 106, 107, 108, 109, 110, 111, 112};
const u32 lbl_80390AD8[14] = {141, 141, 145, 143, 144, 142, 0, 146, 147, 148, 1, 2, 4, 8};

/**
 * @brief Reverb configuration arguments
 */
struct Unk802EE324Args {
    s32 m00;                                      // at 0x0
    f32 m04;                                      // at 0x4
    f32 m08;                                      // at 0x8
    f32 m0C;                                      // at 0xC
    nw4r::snd::FxReverbHi::ReverbHiParam mParam;   // at 0x10
};

/**
 * @brief Sets the 3D sound range and the effects
 *
 * @param type Effect set
 */
void RPBoxSndFxSetup::setFx(s32 type) {
    switch (type) {
    case 0: {
        RPSndAudioMgr* pAudio = mpAudioMgr;

        pAudio->getSound3DManager(0).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(0).SetInteriorSize(3500.0f);
        pAudio->getSound3DListener(0).SetMaxVolumeDistance(500.0f);
        pAudio->getSound3DListener(0).SetUnitDistance(2000.0f);
        pAudio->getSound3DManager(1).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(1).SetInteriorSize(3500.0f);
        pAudio->getSound3DListener(1).SetMaxVolumeDistance(500.0f);
        pAudio->getSound3DListener(1).SetUnitDistance(2000.0f);
        pAudio->getSound3DManager(2).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(2).SetInteriorSize(3500.0f);
        pAudio->getSound3DListener(2).SetMaxVolumeDistance(500.0f);
        pAudio->getSound3DListener(2).SetUnitDistance(2000.0f);
        pAudio->getSound3DManager(3).SetMaxPriorityReduction(0x20);
        pAudio->getSound3DListener(3).SetInteriorSize(3500.0f);
        pAudio->getSound3DListener(3).SetMaxVolumeDistance(500.0f);
        pAudio->getSound3DListener(3).SetUnitDistance(2000.0f);

        Unk802EE324Args args;

        args.m00 = 0x20;
        args.m04 = 3500.0f;
        args.m08 = 500.0f;
        args.m0C = 2000.0f;
        args.mParam.preDelayTime = 0.02f;
        args.mParam.fusedTime = 2.2f;
        args.mParam.coloration = 0.6f;
        args.mParam.damping = 0.4f;
        args.mParam.crossTalk = 0.1f;
        args.mParam.outGain = 0.5f;

        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pMgr->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)&args.mParam);
        } else {
            pMgr->setFxReverbHi(nw4r::snd::AUX_A, &args.mParam);
        }
        break;
    }
    default:
        return;
    }
}

// Sound object of the boxing scene, built by its constructor: 0x34-byte
// per-player entries at 0x4 and 0x38, a sound actor at 0x6C, a word at 0x70
// and a vtable pointer at 0x74 (the class has no primary base, so MWCC appends
// its vtable).

// TODO(fork): 99.63% registers: the vptr address is colored r5 where retail
// holds it in r6 (the NULL takes the other); every instruction and the store
// order already match. The base subobject ends after mpUnk0: retail stores the
// vptr right after mpUnk0 = NULL and before mEntries/mpActor are initialized.
Unk802EE1DCObj::Unk802EE1DCObj() : mpActor(NULL) {
    RPSndAudioMgr::instance()->configureMiniGame(1);
    mpUnk0 = new RPBoxSndFxSetup;
    static_cast<RPBoxSndFxSetup*>(mpUnk0)->setFx(0);
}

// TODO(fork): 99.98% other: the loop-hoisted address of the sixteen-handle
// actor's handle-set vtable is an absolute immediate in the reference object
// while our object keeps a relocation to the vtable symbol.
/**
 * @brief Sets up the boxing scene's sound actors
 *
 * @param pObj Sound object
 */
extern "C" void fn_802EDB50(Unk802EE1DCObj* pObj) {
    RPSndAudioMgr::instance()->attachArchive("rp_Box_sound.brsar",
                                             false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u, NULL, 0);

    for (s32 i = 0; i < 2; i++) {
        pObj->mEntries[i].mpUnk0 = new RPBoxSoundActor();
        pObj->mEntries[i].mVec10 = RPUtlDohMath::VEC3_ZERO;
        for (s32 j = 0; j < 2; j++) {
            pObj->mEntries[i].mpActors[j] = new RPBoxSoundActor();
            pObj->mEntries[i].mVecs[j] = RPUtlDohMath::VEC3_ZERO;
        }
        pObj->mEntries[i].mpUnkC = new RPBoxSoundActor16();
    }

    pObj->mpActor = new RPBoxSoundActor16();
}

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
    u32 field_158[2][5];  // at 0x158
    u32 field_180[2][5];  // at 0x180
    u32 field_1A8[11];    // at 0x1A8
    u32 field_1D4[11];    // at 0x1D4
    u8 pad_200[0x88];     // at 0x200
    u32 mPlayerIds[10];   // at 0x288
};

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
    union {
        s32 field_0x4; // at 0x4
        u8 field_0x4b; // at 0x4
    };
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
    RPBoxSoundActor* mp04;           // at 0x4
    u8 pad_08[0x8];                 // at 0x8
    RPBoxSoundActor16* mp10;         // at 0x10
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
    RPBoxSoundActor* mp04;         // at 0x4
    RPBoxSoundActor* mp08[2];      // at 0x8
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
        pEntry->mp04->set3DPosition(*pVec14);
        for (s32 j = 0; j < 2; j++) {
            pEntry->mp08[j]->set3DPosition(pVec20[j]);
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
// TODO(fork): 86.32% registers: the remaining table loads fold to add+lwz
// (the known MWCC 3.0a5.2 wall), the mode select schedules late and the
// entry actor lands in r3 where retail keeps r4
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

    u32* pTbl = pSounds->mTable78;
    pTbl += arg1;
    fn_802E1118(pObj->mEntries[0].mp04, *pTbl, f1);
    if (arg1 != 1) {
        s8 id2 = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[0]->mpUnkB4);
        u32 value2 = id2 >= 0 ? pSounds->mPlayerIds[id2] : 0;

        pObj->mEntries[0].mp04->mRemoteFlag = value2;
        pObj->mEntries[0].mp10->mRemoteFlag = value2;
        u32* pTbl2 = pSounds->mTable94;
        pTbl2 += arg1;
        fn_802E1118(pObj->mEntries[0].mp04, *pTbl2, f1);
    }
}

// TODO(fork): 93.32% registers: the player-id array still loads as add+lwz
// where retail materializes the table base and uses lwzx, and the sound-table
// base is materialized before the index scale where retail scales first
extern "C" void fn_802ED24C(u32 /* unused */, u32 idxArg, u32 mask) {
    u8 idx = (u8)idxArg;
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
        u32* pSe0 = pSounds->mSoundsB0;
        pSe0 += idx;
        if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe0)) {
            pMgr->setRemote(player);
        }

        pMgr = RPSndAudioMgr::instance();
        u32* pSe1 = pSounds->mSoundsD8;
        pSe1 += idx;
        if (pMgr->startSound(pMgr->getSystemSeHandle(), *pSe1)) {
            pMgr->setRemote(player);
        }
    } else {
        u32* pSe2 = pSounds->mSounds100;
        pSe2 += idx;
        RPSndAudioMgr::instance()->startSystemSe(*pSe2);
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

extern "C" s8 fn_802F5AB0(void* pPlayer);
extern "C" void fn_802E17C4(void* pHolder, int arg, f32 value);
extern "C" void fn_802E2250(void* pObj, f32 value, int arg, s32 mode);

// Extern Data
extern const u32 lbl_804C51D8[2];

struct Unk802ECCDCEntry {
    u8 pad_00[0x8];     // at 0x0
    RPBoxSoundActor* mpSlots[2]; // at 0x8
    RPBoxSoundActor16* mp10;  // at 0x10
    u8 pad_14[0x34 - 0x14]; // at 0x14
};

struct Unk802ECCDCObj {
    Unk802ECCDCEntry mEntries[2]; // at 0x0
    u8 pad_68[0x8];               // at 0x68
    s32 field_70;                 // at 0x70
};

extern "C" void fn_802E18F0(void* pObj, f32 value, int arg);
extern "C" void fn_802E240C(void* pObj, f32 value, u32 id, s32 mode);

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_802ECF7C(s32, s32 index) {
    RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(lbl_804C51D8[index]);
}

/**
 * @brief Updates one sound parameter of the boxing scene
 */
// TODO(fork): 85.11% registers: the row bases are hoisted into r6/r31 where retail
// re-materializes addi per use, the unk row stride is added to the base before the id
// scale where retail adds id*4 + unk*0x14 first, and the sound-id base is hoisted
// above the player test
extern "C" void fn_802ECE1C(Unk802ECCDCObj* pObj, s32 index, s32 slot, s32 id,
                            s32 unk, f32 value) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (pObj->field_70 != 0) {
        return;
    }

    s8 player = fn_802F5AB0(
        lbl_804BF958->mpLocal->mpPlayers[(u8)index]->mpUnkB4);
    u32* pIds = pSounds->mPlayerIds;
    u32 sound = (player >= 0) ? pIds[player] : 0;

    Unk802ECCDCEntry* pEntry = &pObj->mEntries[index];
    pEntry->mpSlots[(u8)slot]->mRemoteFlag = sound;
    pEntry->mp10->mRemoteFlag = sound;

    u32(*pFlatA)[5] = pSounds->field_158;
    u32(*pFlatB)[5] = pSounds->field_180;
    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E18F0(pEntry->mpSlots[(u8)slot], value, pFlatA[unk][id]);
        fn_802E18F0(pEntry->mpSlots[(u8)slot], value, pFlatB[unk][id]);
    } else {
        s32 mode = 2;
        if (index == 0) {
            mode = 1;
        }
        fn_802E240C(pEntry->mp10, value, pFlatA[unk][id], mode);
        s32 mode2 = 2;
        if (index == 0) {
            mode2 = 1;
        }
        fn_802E240C(pEntry->mp10, value, pFlatB[unk][id], mode2);
    }
}

/**
 * @brief Updates one sound parameter of the boxing scene
 */
// TODO(fork): 83.00% registers: the sound value lands in r4 where retail has r0 (which
// shifts the entry-offset temp to r0), the table base is added before the id scale, and
// the second pan branch loads its table before the mode test where ours tests first
extern "C" void fn_802ECCDC(Unk802ECCDCObj* pObj, s32 index, s32 slot, s32 id,
                            f32 value) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (pObj->field_70 != 0) {
        return;
    }

    s8 player = fn_802F5AB0(
        lbl_804BF958->mpLocal->mpPlayers[(u8)index]->mpUnkB4);

    u32 sound = (player >= 0) ? pSounds->mPlayerIds[player] : 0;

    Unk802ECCDCEntry* pEntry = &pObj->mEntries[index];
    pEntry->mpSlots[(u8)slot]->mRemoteFlag = sound;
    pEntry->mp10->mRemoteFlag = sound;

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        u32* pTable = pSounds->field_1A8;
        pTable += id;
        fn_802E17C4(pEntry->mpSlots[(u8)slot], *pTable, value);
        pTable = pSounds->field_1D4;
        pTable += id;
        fn_802E17C4(pEntry->mpSlots[(u8)slot], *pTable, value);
    } else {
        s32 mode = 2;
        if (1 - index == 0) {
            mode = 1;
        }
        u32* pTable = pSounds->field_1A8;
        pTable += id;
        fn_802E2250(pEntry->mp10, value, *pTable, mode);
        mode = 2;
        if (1 - index == 0) {
            mode = 1;
        }
        pTable = pSounds->field_1D4;
        pTable += id;
        fn_802E2250(pEntry->mp10, value, *pTable, mode);
    }
}

// Extern Functions
extern "C" void fn_802E2738(RPBoxSoundActor16* pObj, u32 id);
// TODO(fork): the callee also takes a third f32 parameter, which this site
// leaves in f1 untouched
extern "C" void fn_802E2810(RPBoxSoundActor16* pObj, u32 id);

// Extern Functions
extern "C" void fn_802E15AC(void* pObj, void* arg);
extern "C" void fn_802E1FAC(void* pObj, int arg);

// Extern Functions
extern "C" void fn_802E29AC(RPBoxSoundActor16* pObj, u32 id);

/**
 * @brief Plays a sound of one of the two player entries
 *
 * @param pObj Sound object
 * @param index Entry index
 * @param arg Argument for the first sound function
 */
extern "C" void fn_802ECC84(Unk802EE1DCObj* pObj, int index, void* arg) {
    if (pObj->mUnk70 == 2) {
        return;
    }

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E15AC(pObj->mEntries[index].mpUnk0, arg);
    } else {
        void* pEntry = pObj->mEntries[index].mpUnkC;
        int sel = 2;
        if (index == 0) {
            sel = 1;
        }
        fn_802E1FAC(pEntry, sel);
    }
}

/**
 * @brief Plays one of two sound tables depending on the scene mode
 *
 * @param pObj Sound object
 * @param id Sound table index
 */
extern "C" void fn_802ECC40(Unk802EE1DCObj* pObj, u8 id) {
    if (lbl_804BF958->mpA0->field_0x4 != 0xA) {
        fn_802E2810(static_cast<RPBoxSoundActor16*>(pObj->mpActor), lbl_80390A78[id]);
    } else {
        fn_802E2810(static_cast<RPBoxSoundActor16*>(pObj->mpActor), lbl_80390A84[id]);
    }
}

/**
 * @brief Plays a sound through the sound actor or the system sound handle
 *
 * @param pObj Sound object
 * @param id Sound table index
 */
extern "C" void fn_802ECB84(Unk802EE1DCObj* pObj, u32 id) {
    if ((s32)id < 5) {
        fn_802E29AC(static_cast<RPBoxSoundActor16*>(pObj->mpActor), lbl_80390A90[id]);
    } else {
        RPSndAudioMgr::instance()->startSystemSe(lbl_80390A90[id]);
    }
}

/**
 * @brief Plays the system sound effect the given index selects
 *
 * @param id Sound table index
 */
extern "C" void fn_802ECAEC(void*, s32 id) {
    RPSndAudioMgr::instance()->startSystemSe(lbl_80390AB4[id]);
}

/**
 * @brief Plays the specified sound if the scene is ready
 *
 * @param pObj Sound object
 */
extern "C" void fn_802ECAC8(Unk802EE1DCObj* pObj) {
    if (lbl_804BF958->mpAC->field_0x4b == 2) {
        return;
    }

    fn_802E2738(static_cast<RPBoxSoundActor16*>(pObj->mpActor), 0x83);
}

/**
 * @brief Plays the specified system sound effect
 *
 * @param id Sound table index
 */
extern "C" void fn_802EC938(void*, int id) {
    if (id == 6) {
        RPSndAudioMgr::instance()->startWaveSound("Bgm_Tutorial");
    } else if (id <= 5) {
        RPSndAudioMgr::instance()->startStream(lbl_80390AD8[id]);
    } else {
        RPSndAudioMgr::instance()->startWaveSound(lbl_80390AD8[id]);
    }
}
