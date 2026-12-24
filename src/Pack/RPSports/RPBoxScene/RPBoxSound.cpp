#include <Pack/types_pack.h>

#include <Pack/RPAudio.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndFxSetup.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <egg/core.h>

#include <nw4r/math.h>
#include <nw4r/snd/snd_Sound3DActor.h>

// Sound id tables, in the retail object's order
static const u32 sSeTable0[14] = {83,  85,  113, 114, 42, 64, 119,
                                  120, 121, 122, 78,  79, 82, 81};
static const u32 sSeTable1[12] = {84, 86, 115, 116, 43, 65, 0, 0, 0, 0, 0, 0};
static const u32 sSystemSeTable[4] = {77, 225, 80, 103};
static const u32 sSeTable2[7] = {40, 76, 50, 52, 54, 56, 58};
static const u32 sSeTable3[7] = {41, 0, 51, 53, 55, 57, 59};
static const u32 sSeTable4[10] = {149, 151, 153, 155, 157,
                                  159, 161, 163, 165, 167};
static const u32 sSeTable5[10] = {150, 152, 154, 156, 158,
                                  160, 162, 164, 166, 168};
static const u32 sSeTable6[10] = {173, 174, 175, 176, 177,
                                  178, 179, 180, 181, 182};
static const u32 sSeTable7[6] = {185, 187, 189, 191, 171, 169};
static const u32 sSeTable8[6] = {186, 188, 190, 192, 172, 170};
static const u32 sSeTable9[2][5] = {{0, 2, 4, 6, 117}, {87, 89, 91, 93, 117}};
static const u32 sSeTable10[2][5] = {{1, 3, 5, 7, 118}, {88, 90, 92, 94, 118}};
static const u32 sSeTable11[11] = {8, 10, 12, 14, 16, 18, 44, 46, 48, 60, 62};
static const u32 sSeTable12[11] = {9, 11, 13, 15, 17, 19, 45, 47, 49, 61, 63};
const u32 lbl_80390A78[3] = {125, 126, 127};
const u32 lbl_80390A84[3] = {128, 129, 130};
const u32 lbl_80390A90[9] = {132, 133, 135, 134, 140, 138, 139, 136, 137};
const u32 lbl_80390AB4[9] = {104, 105, 106, 107, 108, 109, 110, 111, 112};
const u32 lbl_80390AD8[10] = {141, 141, 145, 143, 144, 142, 0, 146, 147, 148};
// Remote speaker flag of each controller channel
static const u32 sRemoteFlags[4] = {1, 2, 4, 8};

/**
 * @brief Reverb configuration arguments
 */
struct Unk802EE324Args {
    s32 m00;                                     // at 0x0
    f32 m04;                                     // at 0x4
    f32 m08;                                     // at 0x8
    f32 m0C;                                     // at 0xC
    nw4r::snd::FxReverbHi::ReverbHiParam mParam; // at 0x10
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
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)&args
                    .mParam);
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

// TODO(fork): 99.98% other: 309 instructions and only 2 words differ, both the
// halves of the hoisted handle-set vtable address at +0x54 and +0x7C: the
// reference object holds them as absolutes (its high half travels through a
// stack slot, which the reference's relocation pass cannot follow through),
// while ours keeps the relocation to the vtable symbol. Linked they are equal,
// so no source spelling closes it.
/**
 * @brief Sets up the boxing scene's sound actors
 *
 * @param pObj Sound object
 */
extern "C" void fn_802EDB50(Unk802EE1DCObj* pObj) {
    RPSndAudioMgr::instance()->attachArchive("rp_Box_sound.brsar", false, NULL);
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
    u8 pad_00[0x44]; // at 0x0
    u32 field_0x44;  // at 0x44
};

struct Unk802ED24CScene {
    u8 pad_00[0x9C];           // at 0x0
    Unk802ED24CLocal* mpLocal; // at 0x9C
    Unk802ED24CState* mpA0;    // at 0xA0
    u8 pad_A4[0xAC - 0xA4];    // at 0xA4
    Unk802ED24CState* mpAC;    // at 0xAC
    u8 pad_B0[0xB4 - 0xB0];    // at 0xB0
    Unk802ED24CFlags* mpB4;    // at 0xB4
};

extern Unk802ED24CScene* lbl_804BF958;

/**
 * @brief Gets the remote speaker flag of a player's controller
 */
static inline u32 GetRemoteFlag(u8 player) {
    s8 channel = fn_802F5AB0(lbl_804BF958->mpLocal->mpPlayers[player]->mpUnkB4);
    return channel >= 0 ? sRemoteFlags[channel] : 0;
}

/**
 * @brief Gets the output mode of a player's sound
 */
static inline int GetRemoteMode(int player) {
    int mode = 2;
    if (player == 0) {
        mode = 1;
    }
    return mode;
}

extern "C" void fn_802E1A3C(void* pObj, int arg);
extern "C" void fn_802E25C8(void* pObj, int arg, s32 mode);

extern "C" void fn_802E0DEC(void* pObj, f32 value, int arg);
extern "C" void fn_802E1B30(void* pObj, f32 value, int arg, s32 mode);
extern "C" void fn_802E1118(void* pObj, u32 arg, f32 value);

extern "C" void fn_802E0DD4();
extern "C" void fn_802E0DE0();
extern "C" void fn_802E1B18();
extern "C" void fn_802E1B24();

/**
 * @brief Resets the vectors of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802EDAAC(Unk802EE1DCObj* pObj) {
    pObj->mEntries[0].mVec10.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[0].mVec10.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[0].mVec10.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mEntries[0].mVecs[0].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[0].mVecs[0].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[0].mVecs[0].z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mEntries[0].mVecs[1].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[0].mVecs[1].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[0].mVecs[1].z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mEntries[1].mVec10.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[1].mVec10.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[1].mVec10.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mEntries[1].mVecs[0].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[1].mVecs[0].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[1].mVecs[0].z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mEntries[1].mVecs[1].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mEntries[1].mVecs[1].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mEntries[1].mVecs[1].z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mUnk70 = 0;
}

/**
 * @brief Updates the sound objects and the listener of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802ED8C8(Unk802EE1DCObj* pObj) {
    fn_802E0DD4();
    fn_802E1B18();
    for (int i = 0; i < 2; i++) {
        fn_802E1B18();
    }

    if ((lbl_804BF958->mpB4->field_0x44 & 0x100) != 0) {
        fn_802E0DE0();
        fn_802E1B24();
        for (int i = 0; i < 2; i++) {
            fn_802E1B24();
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->mEntries[i].mpUnk0->set3DPosition(pObj->mEntries[i].mVec10);
        for (int j = 0; j < 2; j++) {
            pObj->mEntries[i].mpActors[j]->set3DPosition(
                pObj->mEntries[i].mVecs[j]);
        }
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
// TODO(fork): only the last call differs: retail loads the actor and the sound
// id before it picks the output mode
extern "C" void fn_802ED6C0(Unk802EE1DCObj* pObj, s32 idx, s32 player) {
    if (idx > 5) {
        u32 flag = GetRemoteFlag(0);

        pObj->mEntries[0].mpUnk0->mRemoteFlag = flag;
        pObj->mEntries[0].mpUnkC->mRemoteFlag = flag;
        fn_802E1A3C(pObj->mEntries[0].mpUnk0, sSeTable0[idx]);
        return;
    }

    if (pObj->mUnk70 == 2) {
        if (pObj->mUnk70 != 2) {
            return;
        }
        if (idx <= 0xA) {
            return;
        }
        if (idx >= 0xD) {
            return;
        }
    }

    u32 flag = GetRemoteFlag(player);
    pObj->mEntries[(u8)player].mpUnk0->mRemoteFlag = flag;
    pObj->mEntries[(u8)player].mpUnkC->mRemoteFlag = flag;

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E1A3C(pObj->mEntries[player].mpUnk0, sSeTable0[idx]);
    } else {
        fn_802E25C8(pObj->mEntries[player].mpUnkC, sSeTable0[idx],
                    GetRemoteMode(player));
    }

    if (idx < 6) {
        u32 flag2 = GetRemoteFlag(player);
        pObj->mEntries[(u8)player].mpUnk0->mRemoteFlag = flag2;
        pObj->mEntries[(u8)player].mpUnkC->mRemoteFlag = flag2;

        if (lbl_804BF958->mpA0->field_0x0 != 4) {
            fn_802E1A3C(pObj->mEntries[player].mpUnk0, sSeTable1[idx]);
        } else {
            fn_802E25C8(pObj->mEntries[player].mpUnkC, sSeTable1[idx],
                        GetRemoteMode(player));
        }
    }
}

/**
 * @brief Plays the sound effect the given index selects
 *
 * @param index Index of the sound effect
 */
extern "C" void fn_802ED628(void* /* unused */, s32 index) {
    RPSndAudioMgr::instance()->startSystemSe(sSystemSeTable[index]);
}

/**
 * @brief Plays a sound effect on the object entry
 *
 * @param pObj Object
 * @param arg1 Sound table index
 * @param arg2 Entry index
 * @param f1 Sound parameter
 */
// TODO(fork): only the last call differs, as in fn_802ED6C0: the mode is picked
// after the arguments are loaded
extern "C" void fn_802ED3F8(Unk802EE1DCObj* pObj, s32 arg1, s32 arg2, f32 f1) {
    if (arg1 == 0) {
        if (pObj->mUnk70 != 0) {
            return;
        }

        if ((u32)(lbl_804BF958->mpAC->field_0x0 - 2) <= 2) {
            return;
        }

        u32 flag = GetRemoteFlag(arg2);
        pObj->mEntries[(u8)arg2].mpUnk0->mRemoteFlag = flag;
        pObj->mEntries[(u8)arg2].mpUnkC->mRemoteFlag = flag;

        if (lbl_804BF958->mpA0->field_0x0 != 4) {
            fn_802E0DEC(pObj->mEntries[arg2].mpUnk0, f1, sSeTable2[arg1]);
            fn_802E0DEC(pObj->mEntries[arg2].mpUnk0, f1, sSeTable3[arg1]);
        } else {
            fn_802E1B30(pObj->mEntries[arg2].mpUnkC, f1, sSeTable2[arg1],
                        GetRemoteMode(arg2));
            fn_802E1B30(pObj->mEntries[arg2].mpUnkC, f1, sSeTable3[arg1],
                        GetRemoteMode(arg2));
        }
        return;
    }

    u32 flag = GetRemoteFlag(0);
    pObj->mEntries[0].mpUnk0->mRemoteFlag = flag;
    pObj->mEntries[0].mpUnkC->mRemoteFlag = flag;

    fn_802E1118(pObj->mEntries[0].mpUnk0, sSeTable2[arg1], f1);
    if (arg1 != 1) {
        u32 flag2 = GetRemoteFlag(0);
        pObj->mEntries[0].mpUnk0->mRemoteFlag = flag2;
        pObj->mEntries[0].mpUnkC->mRemoteFlag = flag2;
        fn_802E1118(pObj->mEntries[0].mpUnk0, sSeTable3[arg1], f1);
    }
}

extern "C" void fn_802ED24C(u32 /* unused */, u8 idx, u32 mask) {
    u32 flags = 0;

    if (mask & 1) {
        flags = GetRemoteFlag(0);
    }

    if (mask & 2) {
        flags |= GetRemoteFlag(1);
    }

    if (flags != 0) {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable4[idx])) {
            pMgr->setRemote(flags);
        }

        pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable5[idx])) {
            pMgr->setRemote(flags);
        }
    } else {
        RPSndAudioMgr::instance()->startSystemSe(sSeTable6[idx]);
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
    if ((u32)(idx - 4) <= 1) {
        u32 flags = 0;

        if (mask & 1) {
            flags = GetRemoteFlag(0);
        }

        if (mask & 2) {
            flags |= GetRemoteFlag(1);
        }

        if (flags != 0) {
            RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
            if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable7[idx])) {
                pMgr->setRemote(flags);
            }

            pMgr = RPSndAudioMgr::instance();
            if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable8[idx])) {
                pMgr->setRemote(flags);
            }
        } else {
            RPSndAudioMgr::instance()->startSystemSe(
                (unsigned int)(idx == 4 ? 0xB8 : 0xB7));
        }
    } else {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable7[idx])) {
            pMgr->setRemote(0xF);
        }

        pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(), sSeTable8[idx])) {
            pMgr->setRemote(0xF);
        }
    }
}

extern "C" s8 fn_802F5AB0(void* pPlayer);
extern "C" void fn_802E17C4(void* pHolder, int arg, f32 value);
extern "C" void fn_802E2250(void* pObj, f32 value, int arg, s32 mode);

// Extern Data
extern const u32 lbl_804C51D8[2];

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
// TODO(fork): retail recomputes unk * 0x14 for each table lookup, and keeps the
// remote flag in r4
extern "C" void fn_802ECE1C(Unk802EE1DCObj* pObj, s32 index, s32 slot, s32 id,
                            s32 unk, f32 value) {
    if (pObj->mUnk70 != 0) {
        return;
    }

    u32 flag = GetRemoteFlag(index);
    pObj->mEntries[index].mpActors[(u8)slot]->mRemoteFlag = flag;
    pObj->mEntries[index].mpUnkC->mRemoteFlag = flag;

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E18F0(pObj->mEntries[index].mpActors[(u8)slot], value,
                    sSeTable9[unk][id]);
        fn_802E18F0(pObj->mEntries[index].mpActors[(u8)slot], value,
                    sSeTable10[unk][id]);
    } else {
        fn_802E240C(pObj->mEntries[index].mpUnkC, value, sSeTable9[unk][id],
                    GetRemoteMode(index));
        fn_802E240C(pObj->mEntries[index].mpUnkC, value, sSeTable10[unk][id],
                    GetRemoteMode(index));
    }
}

/**
 * @brief Updates one sound parameter of the boxing scene
 */
// TODO(fork): only the last call differs, as in fn_802ED6C0
extern "C" void fn_802ECCDC(Unk802EE1DCObj* pObj, s32 index, s32 slot, s32 id,
                            f32 value) {
    if (pObj->mUnk70 != 0) {
        return;
    }

    u32 flag = GetRemoteFlag(index);
    pObj->mEntries[index].mpActors[(u8)slot]->mRemoteFlag = flag;
    pObj->mEntries[index].mpUnkC->mRemoteFlag = flag;

    if (lbl_804BF958->mpA0->field_0x0 != 4) {
        fn_802E17C4(pObj->mEntries[index].mpActors[(u8)slot], sSeTable11[id],
                    value);
        fn_802E17C4(pObj->mEntries[index].mpActors[(u8)slot], sSeTable12[id],
                    value);
    } else {
        fn_802E2250(pObj->mEntries[index].mpUnkC, value, sSeTable11[id],
                    GetRemoteMode(1 - index));
        fn_802E2250(pObj->mEntries[index].mpUnkC, value, sSeTable12[id],
                    GetRemoteMode(1 - index));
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
        RPBoxSoundActor16* pEntry = pObj->mEntries[index].mpUnkC;
        fn_802E1FAC(pEntry, GetRemoteMode(index));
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
        fn_802E2810(pObj->mpActor, lbl_80390A78[id]);
    } else {
        fn_802E2810(pObj->mpActor, lbl_80390A84[id]);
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
        fn_802E29AC(pObj->mpActor, lbl_80390A90[id]);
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

    fn_802E2738(pObj->mpActor, 0x83);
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
