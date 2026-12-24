#include <types.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>

#include <egg/core/eggController.h>

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Declarations of functions defined in other units
extern "C" void fn_8029E684(void* pObj);
extern "C" void fn_802A245C(RPGolPlayerManager* pObj);
extern "C" void fn_802A0320(void* pObj, int arg);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_8029EA94(void* pObj);
extern "C" int fn_8028ED30(void* pObj);
extern "C" int fn_8028EAFC();
extern "C" int fn_80294590(void* pObj);

// Declarations of data defined in other units
extern "C" {
RPGolPlayerManager* lbl_804BF8D0;
void* lbl_804BF850;
void* lbl_804BF860;
void* lbl_804BF870;
RPGolWindMode* lbl_804BF8C4;
}

/**
 * @brief Sound object handled by the audio manager
 */
class UnkSound {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int arg);
};

/**
 * @brief Clears the flag and stops the system sound of the audio manager
 *
 * @param pObj Object
 */
// TODO(fork): R4 kept, the wave sound handle is a private member of
// RPSndAudioMgr and the call stops the sound two inline levels below the
// public API, so the handle's offset is the only way to reach it.
extern "C" void fn_802A221C(RPGolPlayerManager* pObj) {
    void* pSound;

    pObj->mUnk4F0 = 0;

    pSound = *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x92C);

    if (pSound != NULL) {
        if (pSound != NULL) {
            ((UnkSound*)pSound)->v4(0x3C);
        }
    }
}

/**
 * @brief Starts the update of the current player
 *
 * @param pObj Object
 * @param arg Update argument
 */
extern "C" void fn_802A30F8(RPGolPlayerManager* pObj, int arg) {
    int mode = lbl_804BF8C4->m94;

    if ((u32)(mode - 9) <= 3 && arg == 0) {
        fn_802A245C(pObj);
    }

    fn_802A0320(pObj->mpCurrentPlayer, arg);

    pObj->mUnk33C = 1;
    pObj->mUnk340 = 0;
    pObj->mUnk4F4 = 0;

    if (arg == 0) {
        pObj->mUnk344 = 0;
    }
}

/**
 * @brief Sets the player manager timer
 *
 * @param pObj Object
 */
extern "C" void fn_802A2210(RPGolPlayerManager* pObj) {
    pObj->mUnk4F4 = 30;
}

/**
 * @brief Forwards the current player to another function
 */
extern "C" void fn_802A230C() {
    fn_8029E684(lbl_804BF8D0->mpCurrentPlayer);
}

extern "C" s32 fn_8029CC54(s32 arg0, s32 arg1);

extern "C" void fn_802A2318(RPGolPlayerManager* pObj, s32 count) {
    if (count == 0) {
        for (s32 i = 0; i < pObj->mPlayerCount; i++) {
            pObj->mRank[i] = i;
        }
        return;
    }

    s32 rank = count - 1;
    fn_802A2318(pObj, rank);

    s32 order[4];
    for (s32 i = 0; i < pObj->mPlayerCount; i++) {
        order[i] = fn_8029CC54(rank, i);
    }

    s32 result[4];
    for (s32 n = 0; n < pObj->mPlayerCount; n++) {
        s32 min = 0x3E7;
        s32 minIdx = pObj->mPlayerCount;

        for (s32 i = 0; i < pObj->mPlayerCount; i++) {
            s32 idx = pObj->mRank[i];
            if (order[idx] < min) {
                min = order[idx];
                minIdx = idx;
            }
        }

        result[n] = minIdx;
        order[minIdx] = 0x3E7;
    }

    for (s32 i = 0; i < pObj->mPlayerCount; i++) {
        pObj->mRank[i] = result[i];
    }
}

extern "C" u32 fn_80292294(void* pObj);
extern "C" void* lbl_804BF868;

/**
 * @brief Picks the player entry closest to the camera
 *
 * @param pArg Object
 */
extern "C" void fn_802A245C(RPGolPlayerManager* pObj) {
    s32 count = pObj->mPlayerCount;

    pObj->mpCurrentPlayer = &pObj->mPlayers[count];

    s32 flag = 1;
    s32 i;
    f32 best = 1.1754944e-38f;

    for (i = 0; i < pObj->mPlayerCount; i++) {
        RPGolPlayer* p = &pObj->mPlayers[pObj->mRank[i]];

        if (p->mUnk37 != 0) {
            continue;
        }

        if (p->mUnk78 == 0) {
            pObj->mpCurrentPlayer = p;
            break;
        }

        f32 len = nw4r::math::FSqrt(
            PSVECSquareDistance((const Vec*)&p->mUnk60,
                                (const Vec*)fn_80292294(lbl_804BF868)));

        u32 mode = p->mUnk6E + 0xFFFA;
        s32 active = 0;
        if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
            active = 1;
        }

        bool stolen = flag == 0 && active != 0;
        bool lost = flag != 0 && active == 0;

        if ((len > best && !stolen) || lost) {
            best = len;
            pObj->mpCurrentPlayer = p;

            if (active == 0) {
                flag = 0;
            }
        }
    }
}

/**
 * @brief Tests whether every player is visible
 *
 * @param pObj Object
 */
extern "C" int fn_802A25EC(RPGolPlayerManager* pObj) {
    int ret = 1;

    for (int i = 0; i < pObj->mPlayerCount; i++) {
        if (pObj->mPlayers[i].mUnk37 == 0) {
            ret = 0;
        }
    }

    return ret;
}

/**
 * @brief Hides or finalizes the current player
 *
 * @param pObj Object
 */
extern "C" void fn_802A2798(RPGolPlayerManager* pObj) {
    if (pObj->mUnk33D != 0) {
        fn_8029E62C(pObj->mpCurrentPlayer, 0);
    }

    fn_8029EA94(pObj->mpCurrentPlayer);
}

/**
 * @brief Tests whether the match is in a state that needs an update
 */
extern "C" int fn_802A2710() {
    if (fn_8028ED30(lbl_804BF860)) {
        return 1;
    }

    if (fn_8028EAFC()) {
        return 1;
    }

    if (*(u8*)((u8*)lbl_804BF850 + 0x11) != 0) {
        return 1;
    }

    if (fn_80294590(lbl_804BF870)) {
        return 1;
    }

    return lbl_804BF8D0->mUnk344 == 0;
}

/**
 * @brief Destroys the player manager singleton
 */
extern "C" void fn_802A3408() {
    delete lbl_804BF8D0;
    lbl_804BF8D0 = NULL;
}

extern "C" int fn_8029CB74(void* pObj);
extern "C" int fn_8029CB14();

/**
 * @brief Updates the visible flag of the player manager
 *
 * @param pObj Object
 */
extern "C" void fn_802A2250(RPGolPlayerManager* pObj) {
    if (fn_8029CB74(pObj) == 0) {
        pObj->mUnk4F0 = 0;
    } else if (pObj->mpCurrentPlayer != &pObj->mPlayers[0] ||
               pObj->mpCurrentPlayer->mUnk78 != 1) {
        pObj->mUnk4F0 = 0;
    } else {
        // TODO(fork): R4 kept, retail walks the entries from the manager's own
        // address (base r3 = this, flag at 0x3C); a typed pointer to
        // &mPlayers[0] moves the flag to 0x38 and reuses the register the
        // comparison above already holds (fn_802A2250 100% -> 97.32%).
        u8* p = (u8*)pObj;

        for (s32 i = pObj->mPlayerCount; i > 0; i--) {
            if (*(u8*)(p + 0x3C) == 0) {
                pObj->mUnk4F0 = 0;
                return;
            }

            p += 0xCC;
        }

        if (fn_8029CB14() != 0) {
            pObj->mUnk4F0 = 0;
        } else {
            pObj->mUnk4F0 = 1;
        }
    }
}

extern "C" int fn_8029D3AC();
extern "C" int fn_801F93FC(void* pMgr);
extern "C" int fn_8029CB1C();
extern "C" void fn_802A08A0(void* pEntry, s32 index);
extern "C" void fn_802A2318(RPGolPlayerManager* pObj, s32 arg);
extern "C" void* lbl_804BF740;

/**
 * @brief Initializes the current player and the player entries
 *
 * @param pObj Object
 */
extern "C" void fn_802A3178(RPGolPlayerManager* pObj) {
    pObj->mpCurrentPlayer = &pObj->mPlayers[0];

    if (fn_8029D3AC() != 0) {
        pObj->mpCurrentPlayer += fn_801F93FC(lbl_804BF740);
    } else if ((u32)(lbl_804BF8C4->m94 - 9) <= 3) {
        fn_802A2318(pObj, fn_8029CB1C());
        pObj->mpCurrentPlayer = &pObj->mPlayers[pObj->mRank[0]];
    }

    pObj->mUnk33C = 0;
    pObj->mUnk33D = 0;
    pObj->mUnk348 = 0;

    RPGolPlayer* p = pObj->mPlayers;
    for (s32 i = 0; i < 4; i++) {
        fn_802A08A0(p, i);
        p++;
    }

    pObj->mUnk4F0 = 0;
}

extern "C" RPGolWind948* lbl_804BF948;
extern "C" void* lbl_804BF868;
extern "C" RPGolClub* lbl_804BF900;
extern "C" s32 fn_80290FA0(void* pObj);
extern "C" s32 fn_8029256C(void* pObj);
extern "C" void fn_802BB458(void* pObj);
extern "C" void fn_8029E6D8(void* pObj);
extern "C" int fn_8029CB14();

extern "C" void fn_802A2620(RPGolPlayerManager* pObj) {
    RPGolPlayer* p = pObj->mpCurrentPlayer;
    RPGolWindSound* q = lbl_804BF948->mpSound;

    q->m38 = 0.0f != p->mUnk74;

    u16 mode = pObj->mpCurrentPlayer->mUnk6C;
    q->m68 = mode == 6 || mode == 10 || mode == 11;

    fn_8029E6D8(pObj->mpCurrentPlayer);
    fn_802BB458(q);
    q->m4C = (f32)(s32)fn_80290FA0(lbl_804BF868);
    q->m3C = lbl_804BF900->mIndex;
    u32 isClear = fn_8029256C(lbl_804BF868) == 0;
    q->mCC = isClear;

    if (fn_8029CB14() != 0) {
        q->m38 = 1;
    }
}

/**
 * @brief Draws the line of the current player entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A27E0(RPGolPlayerManager* pObj) {
    if (pObj->mUnk33C == 0) {
        return;
    }

    bool draw = false;
    bool near = false;
    bool active = false;
    RPGolPlayer* p = pObj->mpCurrentPlayer;
    u32 mode = p->mUnk6C + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != p->mUnk74;
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (pObj->mUnk33D != 0) {
            draw = true;
        }
    }

    if (draw) {
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                  EGG::DrawGX::ZMODE_XLU);

        GXColor color = {0x20, 0x40, 0xFF, 0x6E};
        EGG::DrawGX::DrawLineStrip(&pObj->mTrail[0].mPos, 0x21, color, 0x12);
    }
}

extern "C" EGG::CoreController* fn_802A0CA8(RPGolPlayer* pObj);
extern "C" int fn_8029EA9C(void* pObj);
extern "C" void fn_8029ED2C(void* pObj, u32 a, u32 b);
extern "C" void fn_802912AC(void* pObj);
extern "C" void fn_8028EE0C();
extern "C" void fn_802A9BC8(void* pObj, int flag);
extern "C" void fn_802A8850(void* pObj);
extern "C" void fn_8028E098(void* pObj);
extern "C" void fn_80291294(void* pObj);
extern "C" void fn_8028EDF8();
extern "C" void fn_8028E0A4(void* pObj);
extern "C" int fn_8029EB80(void* pObj, int flag);
extern "C" void fn_8029E63C(void* pObj);
extern "C" int fn_8029EC30(void* pObj);
extern "C" void fn_8029EAC0(void* pObj);
extern "C" void fn_80297868(void* pObj, void* pArg);
extern "C" void fn_802A8FE4(void* pObj, u16 mode, f32 value, int a, int b);
extern "C" void fn_802A0318(void* pObj);
extern "C" void fn_8029EACC(void* pObj);

// TODO(fork): 99.11% registers: every remaining instruction is the same one with
// another register. The two "mode 5 or 8" blocks hold the loaded mode in r3 and
// the flag in r4 where retail has them r4/r3, and the "playing" block numbers
// mode r4, active r6, sum r7 against retail's r5, r4, r6; declaring the flags
// before the mode, as s32 or BOOL, and the expression form were all measured.
// Twelve declaration orders of the "playing" block, a named pointer
// local for lbl_804BF8C4, a single-init flag, dropping the gameMode local and
// an inlined helper (s32, BOOL, and its return value) all stay at 22 or get
// worse; mwcc_locals shows the flag coloured after the @sda21 load of
// lbl_804BF8C4, which is the whole residue.
// Five declaration orders of the "playing" block, the same block without
// the pEntry local (the member read at each site), the flags as s32, and the
// flag declared once for both checks (in the enclosing block and in the if
// above it) all stop at 22; a named lbl_804BF8C4 pointer local declared after
// the flag is 22 as well, the load temporary still takes r3. The flag cannot be
// made the value numbered below that load in this function.
/**
 * @brief Updates the current player entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A28DC(RPGolPlayerManager* pObj) {
    EGG::CoreController* pCtx = fn_802A0CA8(pObj->mpCurrentPlayer);
    RPGolSimulateManagerObj* pSim = lbl_804BF890->pCurrent;

    if (pObj->mUnk33C != 0) {
        u32 v = pCtx->getCoreStatus()->getHold();
        u32 flagA = v & 1;
        u32 flagB = (v >> 1) & 1;

        if (pObj->mUnk33D != 0) {
            if (fn_8029EA9C(pObj->mpCurrentPlayer) != 0) {
                bool ne = 0.0f != pObj->mpCurrentPlayer->mUnk74;

                if (!ne) {
                    fn_8029ED2C(pObj->mpCurrentPlayer, flagA, flagB);

                    if (pCtx->getCoreStatus()->getTrigger() & 0x200) {
                        s32 gameMode = lbl_804BF8C4->m94;
                        s32 inMode = 0;
                        if (gameMode == 5 || gameMode == 8) {
                            inMode = 1;
                        }
                        if (!inMode) {
                            fn_802912AC(lbl_804BF868);
                        }
                    }

                    bool inList = false;
                    u32 mode = pObj->mpCurrentPlayer->mUnk6C + 0xFFFA;

                    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
                        inList = true;
                    }

                    if (inList) {
                        if (pCtx->getCoreStatus()->getTrigger() & 0x100) {
                            s32 gameMode = lbl_804BF8C4->m94;
                            s32 inMode = 0;
                            if (gameMode == 5 || gameMode == 8) {
                                inMode = 1;
                            }
                            if (!inMode) {
                                fn_8028EE0C();
                            }
                        }
                    }

                    if ((pCtx->getCoreStatus()->getHold() & 3) == 0) {
                        if (pCtx->getCoreStatus()->getTrigger() & 8) {
                            fn_802A9BC8(lbl_804BF900, 0);
                        }
                        if (pCtx->getCoreStatus()->getTrigger() & 4) {
                            fn_802A9BC8(lbl_804BF900, 1);
                        }
                    }
                }

                fn_802A8850(lbl_804BF900);
            }

            if (pObj->mUnk4F4 > 0) {
                pObj->mUnk4F4 -= 1;
            }

            if (pObj->mUnk4F4 == 0 &&
                (pCtx->getCoreStatus()->getHold() & 0x800) &&
                fn_8029EB80(pObj->mpCurrentPlayer, 1)) {
                fn_8028E098(lbl_804BF850);
                fn_80291294(lbl_804BF868);
                fn_8028EDF8();
                pObj->mUnk340 += 1;
            } else {
                fn_8028E0A4(lbl_804BF850);
                fn_8029EB80(pObj->mpCurrentPlayer, 0);
                pObj->mUnk340 = 0;
            }
        } else if (pObj->mUnk4F0 != 0 &&
                   fn_8029EA9C(pObj->mpCurrentPlayer) != 0) {
            fn_8029ED2C(pObj->mpCurrentPlayer, flagA, flagB);

            if ((pCtx->getCoreStatus()->getHold() & 3) == 0) {
                if (pCtx->getCoreStatus()->getTrigger() & 8) {
                    fn_802A9BC8(lbl_804BF900, 0);
                }
                if (pCtx->getCoreStatus()->getTrigger() & 4) {
                    fn_802A9BC8(lbl_804BF900, 1);
                }
            }
        }
    }

    if (pObj->mUnk33C != 0 && pObj->mUnk33D == 0) {
        fn_8029EB80(pObj->mpCurrentPlayer, 0);
        pObj->mUnk340 = 0;
    }

    if (pObj->mUnk340 > 0 && pObj->mUnk340 < 8) {
        fn_8029E63C(pObj->mpCurrentPlayer);
    }

    if (fn_8029EC30(pObj->mpCurrentPlayer) != 0 && pObj->mUnk33D != 0) {
        if (pObj->mUnk340 > 0x14) {
            RPGolPlayer* pEntry = pObj->mpCurrentPlayer;
            fn_8029EAC0(pEntry);
            fn_80297868(pSim, pEntry->mpUnk8C);

            pObj->mUnk33C = 0;
            pObj->mUnk33D = 0;

            pEntry = pObj->mpCurrentPlayer;
            f32 value = pEntry->mpUnk8C->field_0x0C;
            fn_802A8FE4(lbl_804BF900, pEntry->mUnk6C, value, 0, 0);
            fn_802A0318(pObj->mpCurrentPlayer);
        } else {
            RPGolPlayer* pEntry = pObj->mpCurrentPlayer;
            bool playing = true;
            bool active = false;
            u16 mode = pEntry->mUnk6C;
            u32 mode2 = mode + 0xFFFA;

            if ((u16)mode2 <= 5 && ((1 << mode2) & 0x31) != 0) {
                active = true;
            }

            if (!active && mode != 9) {
                playing = false;
            }

            if (playing && lbl_804BF900->mIndex == 3) {
                f32 value = pEntry->mpUnk8C->field_0x0C;
                fn_802A8FE4(lbl_804BF900, pEntry->mUnk6C, value, 1, 0);
            }

            pObj->mUnk348 += 1;
        }
    }

    fn_8029EACC(pObj->mpCurrentPlayer);
}

extern "C" void fn_802A0B94(void* pObj);
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a4,
                            int a5, int a6, int a7, int a8, int a9);
extern "C" void fn_80290588(void* pObj, u16 model, int a3, const char* pName,
                            int a5);
extern "C" void fn_802B240C();
extern "C" char lbl_8038E668[];

/**
 * @brief Creates the models of the player manager
 */
extern "C" void fn_802A3254(RPGolPlayerManager* pObj) {
    RPGolPlayer* p = pObj->mPlayers;
    for (s32 i = 0; i < 4; i++) {
        fn_802A0B94(p);
        p++;
    }

    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_8038E668, RPGolResourceManager::EArchive_GameCommon);

    for (s32 i = 0; i < 3; i++) {
        fn_802908E8(&pObj->mTrailObjs[i], (u16)model, lbl_8038E668 + 0x13, 0, 0,
                    1, 0, 0, 1);

        RPGrpModelMaterial* pMat =
            pObj->mTrailObjs[i].mpModel->GetMaterial((u16)0);
        pMat->SetTevColorAlpha(RPGrpModelMaterial::ETevColor_Reg0, 0xC4);
        pMat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
    }

    fn_802908E8(pObj->mpBallObj, (u16)model, lbl_8038E668 + 0x20, 0, 0, 1, 0,
                0, 1);
    fn_80290588(pObj->mpBallObj, (u16)model, 1, lbl_8038E668 + 0x20, 1);

    fn_802B240C();
}

extern "C" f32 fn_8029792C();
extern "C" void fn_8029F41C(void* pObj);
extern "C" void fn_80290580(void* pObj);
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_802B23BC();
extern "C" void fn_80290DA4(void* pObj);
extern "C" RPGolClub7E88* lbl_804BF908;
const f32 lbl_8038E658[4] = {1.6f, 1.9f, 2.2f, 2.2f};

/**
 * @brief Draws the player's trail when the current player is active
 *
 * @param pObj Object
 */
extern "C" void fn_802A2CB4(RPGolPlayerManager* pObj) {
    fn_8029F41C(pObj->mpCurrentPlayer);
    fn_80290580(pObj->mpBallObj);

    bool draw = false;
    bool near = false;
    bool active = false;
    RPGolPlayer* p = pObj->mpCurrentPlayer;
    u32 mode = p->mUnk6C + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != p->mUnk74;
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (pObj->mUnk33D != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        pObj->mTrailObjs[i].mScale =
            nw4r::math::VEC3(lbl_8038E658[i], lbl_8038E658[i],
                             lbl_8038E658[i]);

        s32 idx = (i + 1) * 8;
        nw4r::math::VEC3 pos = pObj->mTrail[idx].mPos;
        pos.y = (lbl_8038E658[i] - 1.0f) * fn_8029792C() + pos.y;
        *pObj->mTrailObjs[i].mpUnk4C = pos;

        fn_802904BC(&pObj->mTrailObjs[i]);
        fn_802902CC(&pObj->mTrailObjs[i]);
    }

    pObj->mpBallObj->mScale = nw4r::math::VEC3(3.5f, 3.5f, 3.5f);

    nw4r::math::VEC3 pos2 = pObj->mTrail[0x20].mPos;
    pos2.y = 6.0f * fn_8029792C() + pos2.y;
    *pObj->mpBallObj->mpUnk4C = pos2;

    fn_802904BC(pObj->mpBallObj);
    fn_802902CC(pObj->mpBallObj);

    if (pObj->mpBallObj->mpModel->GetModelAnm()->GetFrame(
            RPGrpModelAnm::Anm_Clr, 0) == 0.0f) {
        fn_802B23BC();
        fn_80290DA4(lbl_804BF868);
    }
}

extern "C" void fn_8029F484(void* pObj);
extern "C" f32 fn_802A98D8();
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut,
                           const nw4r::math::VEC3* pIn);
extern "C" int fn_802A3DE4(void* pObj, nw4r::math::VEC2* pA,
                           nw4r::math::VEC3* pB, int arg3, int arg4, int arg5);

/**
 * @brief Updates the player's trail points
 *
 * @param pObj Object
 */
extern "C" void fn_802A2F14(RPGolPlayerManager* pObj) {
    fn_8029F484(pObj->mpCurrentPlayer);

    if (pObj->mUnk33C == 0) {
        return;
    }

    bool draw = false;
    bool near = false;
    bool active = false;
    RPGolPlayer* p = pObj->mpCurrentPlayer;
    u32 mode = p->mUnk6C + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != p->mUnk74;
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (pObj->mUnk33D != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    nw4r::math::VEC2 ofs;
    ofs.x = p->mUnk40[0];
    ofs.y = p->mUnk40[1];
    f32 scale = fn_802A98D8() * 0.25f;
    scale *= 0.125f;
    ofs.x = ofs.x * scale;
    ofs.y = ofs.y * scale;

    pObj->mTrail[0].mPos.x = pObj->mpCurrentPlayer->mUnk54.x;
    pObj->mTrail[0].mPos.y = pObj->mpCurrentPlayer->mUnk54.y;
    pObj->mTrail[0].mPos.z = pObj->mpCurrentPlayer->mUnk54.z;

    RPGolClub7E88* pCol = lbl_804BF908;

    for (s32 i = 1; i < 0x21; i++) {
        pObj->mTrail[i].mPos.x = pObj->mTrail[i - 1].mPos.x + ofs.x;
        pObj->mTrail[i].mPos.z = pObj->mTrail[i - 1].mPos.z + ofs.y;

        nw4r::math::VEC3 v3;
        nw4r::math::VEC2 v2;
        fn_802A39E0(&v2, &pObj->mTrail[i].mPos);

        if (fn_802A3DE4(pCol, &v2, &v3, 0, 0, 0) != 0) {
            pObj->mTrail[i].mPos.y = v3.y + fn_8029792C();
        } else {
            pObj->mTrail[i].mPos.y = pObj->mTrail[i - 1].mPos.y;
        }
    }
}

extern "C" void fn_802A0B9C(RPGolPlayer* pThis, s32 playerNo);
extern "C" void fn_802B25D0();
extern "C" s32 fn_801F9410(void* pMgr);

/**
 * @brief Constructor
 */
inline RPGolPlayerManager::RPGolPlayerManager() {
    for (s32 i = 0; i < 4; i++) {
        fn_802A0B9C(&mPlayers[i], i);
    }

    fn_802B25D0();

    mTrailObjs = new RPGolMapObjBase[3];
    mpBallObj = new RPGolMapObjBase();

    mPlayerCount = fn_801F9410(lbl_804BF740);
}

/**
 * @brief Creates the player manager singleton
 */
extern "C" void fn_802A344C() {
    lbl_804BF8D0 = new RPGolPlayerManager();
}
