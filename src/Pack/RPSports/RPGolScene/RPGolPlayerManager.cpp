#include <types.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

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
extern "C" void __destroy_arr(void* pArray, void (*pDtor)(void*), int size,
                              int count);
extern "C" void fn_8029047C(void* pObj);
extern "C" void fn_802A20EC(void* pObj);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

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
        s32 minIdx;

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

    s32 i;
    f32 best = 1.1754944e-38f;
    s32 flag = 1;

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
 * @brief Destroys the player manager and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802A3374(RPGolPlayerManager* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr(pObj->mTrail, fn_8029047C, 0xC, 0x21);
        __destroy_arr(pObj->mPlayers, fn_802A20EC, 0xCC, 4);

        // TODO(fork): R13 kept, an explicit destructor call passes the free
        // flag -1 (fn_802A3374 100% -> 99.97%) where retail passes 0, and the
        // class's own destructor cannot be written here: its symbol is this
        // function.
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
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
        EGG::DrawGX::DrawLineStrip(pObj->mTrail, 0x21, color, 0x12);
    }
}

extern "C" u8* fn_802A0CA8(void* pObj);
extern "C" void* lbl_804BF890;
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
extern "C" void fn_80297868(void* pMgr, u32 id);
extern "C" void fn_802A8FE4(void* pObj, u16 mode, f32 value, int a, int b);
extern "C" void fn_802A0318(void* pObj);
extern "C" void fn_8029EACC(void* pObj);

// TODO(fork): 97.56% registers: the (v >> 1) & 1 extract encodes as one form
// where retail uses extrwi's mask, and the 0x340 tail block still loads its
// bool one instruction later than retail.
/**
 * @brief Updates the current player entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A28DC(u8* pObj) {
    u8* pCtx = fn_802A0CA8((*(u8**)(pObj + 0x334)));
    u8* pSnd = *(u8**)((u8*)lbl_804BF890 + 0x6B4);

    if (*(u8*)(pObj + 0x33C) != 0) {
        u32 v = *(u32*)(pCtx + 0x14);
        u32 flagA = v & 1;
        u32 flagB = (v >> 1) & 1;

        if (*(u8*)(pObj + 0x33D) != 0) {
            if (fn_8029EA9C((*(u8**)(pObj + 0x334))) != 0) {
                bool ne = 0.0f != *(f32*)((*(u8**)(pObj + 0x334)) + 0x74);

                if (!ne) {
                    fn_8029ED2C((*(u8**)(pObj + 0x334)), flagA, flagB);

                    if (*(u32*)(pCtx + 0x18) & 0x200) {
                        s32 gameMode = *(s32*)((u8*)lbl_804BF8C4 + 0x94);
                        s32 inMode = 0;
                        if (gameMode == 5 || gameMode == 8) {
                            inMode = 1;
                        }
                        if (!inMode) {
                            fn_802912AC(lbl_804BF868);
                        }
                    }

                    u32 mode = *(u16*)((*(u8**)(pObj + 0x334)) + 0x6C) + 0xFFFA;
                    bool inList = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;

                    if (inList) {
                        if (*(u32*)(pCtx + 0x18) & 0x100) {
                            s32 gameMode = *(s32*)((u8*)lbl_804BF8C4 + 0x94);
                            s32 inMode = 0;
                            if (gameMode == 5 || gameMode == 8) {
                                inMode = 1;
                            }
                            if (!inMode) {
                                fn_8028EE0C();
                            }
                        }
                    }

                    if ((*(u32*)(pCtx + 0x14) & 3) == 0) {
                        if (*(u32*)(pCtx + 0x18) & 8) {
                            fn_802A9BC8(lbl_804BF900, 0);
                        }
                        if (*(u32*)(pCtx + 0x18) & 4) {
                            fn_802A9BC8(lbl_804BF900, 1);
                        }
                    }
                }

                fn_802A8850(lbl_804BF900);
            }

            if (*(s32*)(pObj + 0x4F4) > 0) {
                *(s32*)(pObj + 0x4F4) -= 1;
            }

            if (*(s32*)(pObj + 0x4F4) == 0 &&
                (*(u32*)(pCtx + 0x14) & 0x800) && fn_8029EB80((*(u8**)(pObj + 0x334)), 1)) {
                fn_8028E098(lbl_804BF850);
                fn_80291294(lbl_804BF868);
                fn_8028EDF8();
                *(s32*)(pObj + 0x340) += 1;
            } else {
                fn_8028E0A4(lbl_804BF850);
                fn_8029EB80((*(u8**)(pObj + 0x334)), 0);
                *(s32*)(pObj + 0x340) = 0;
            }
        } else if (*(u8*)(pObj + 0x4F0) != 0 && fn_8029EA9C((*(u8**)(pObj + 0x334))) != 0) {
            fn_8029ED2C((*(u8**)(pObj + 0x334)), flagA, flagB);

            if ((*(u32*)(pCtx + 0x14) & 3) == 0) {
                if (*(u32*)(pCtx + 0x18) & 8) {
                    fn_802A9BC8(lbl_804BF900, 0);
                }
                if (*(u32*)(pCtx + 0x18) & 4) {
                    fn_802A9BC8(lbl_804BF900, 1);
                }
            }
        }
    }

    if (*(u8*)(pObj + 0x33C) != 0 && *(u8*)(pObj + 0x33D) == 0) {
        fn_8029EB80((*(u8**)(pObj + 0x334)), 0);
        *(s32*)(pObj + 0x340) = 0;
    }

    if (*(s32*)(pObj + 0x340) > 0 && *(s32*)(pObj + 0x340) < 8) {
        fn_8029E63C((*(u8**)(pObj + 0x334)));
    }

    if (fn_8029EC30((*(u8**)(pObj + 0x334))) != 0 && *(u8*)(pObj + 0x33D) != 0) {
        if (*(s32*)(pObj + 0x340) > 0x14) {
            u8* pEntry = *(u8**)(pObj + 0x334);
            fn_8029EAC0(pEntry);
            fn_80297868(pSnd, *(u32*)(pEntry + 0x8C));

            *(u8*)(pObj + 0x33C) = 0;
            *(u8*)(pObj + 0x33D) = 0;

            pEntry = *(u8**)(pObj + 0x334);
            f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
            fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 0, 0);
            fn_802A0318((*(u8**)(pObj + 0x334)));
        } else {
            u8* pEntry = *(u8**)(pObj + 0x334);
            u16 mode = *(u16*)(pEntry + 0x6C);
            u32 mode2 = mode + 0xFFFA;
            bool active = (u16)mode2 <= 5 && ((1 << mode2) & 0x31) != 0;

            bool playing = active || mode == 9;

            if (playing && *(s32*)((u8*)lbl_804BF900 + 0x1C) == 3) {
                f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
                fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 1, 0);
            }

            *(s32*)(pObj + 0x348) += 1;
        }
    }

    fn_8029EACC((*(u8**)(pObj + 0x334)));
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
extern "C" void* lbl_804BF908;
extern "C" f32 lbl_8038E658[];

/**
 * @brief Non-virtual base of the object whose virtual is called at the end of fn_802A2CB4
 */
struct Unk802A2CB4Base {
    // total size: 0x68
    u8 pad_0x00[0x68]; // offset 0x0, size 0x68
};

/**
 * @brief Object whose virtual is called at the end of fn_802A2CB4
 */
class Unk802A2CB4Obj : public Unk802A2CB4Base {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40
    virtual void VF_0x44(); // at 0x44
    virtual void VF_0x48(); // at 0x48
    virtual void VF_0x4C(); // at 0x4C
    virtual void VF_0x50(); // at 0x50
    virtual void VF_0x54(); // at 0x54
    virtual f32 VF_0x58(int arg0, int arg1); // at 0x58
};

/**
 * @brief Draws the player's trail when the current player is active
 *
 * @param pObj Object
 */
extern "C" void fn_802A2CB4(u8* pObj) {
    fn_8029F41C(*(void**)(pObj + 0x334));
    fn_80290580(*(void**)(pObj + 0x4EC));

    bool draw = false;
    bool near = false;
    bool active = false;
    u8* p = *(u8**)(pObj + 0x334);
    u32 mode = *(u16*)(p + 0x6C) + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != *(f32*)(p + 0x74);
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (*(u8*)(pObj + 0x33D) != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        Vec vScale = {lbl_8038E658[i], lbl_8038E658[i], lbl_8038E658[i]};

        *(Vec*)(*(u8**)(pObj + 0x4E8) + i * 0x50 + 0x3C) = vScale;

        s32 idx = (i + 1) * 8;
        Vec pos = *(Vec*)(pObj + 0x35C + idx * 0xC);
        pos.y = (lbl_8038E658[i] - 1.0f) * fn_8029792C() + pos.y;
        *(Vec*)(*(u8**)(*(u8**)(pObj + 0x4E8) + i * 0x50 + 0x4C)) = pos;

        fn_802904BC(*(u8**)(pObj + 0x4E8) + i * 0x50);
        fn_802902CC(*(u8**)(pObj + 0x4E8) + i * 0x50);
    }

    Vec vScale2;
    vScale2.x = vScale2.y = vScale2.z = 3.5f;
    *(Vec*)(*(u8**)(pObj + 0x4EC) + 0x3C) = vScale2;

    Vec pos2 = *(Vec*)(pObj + 0x4DC);
    pos2.y = 6.0f * fn_8029792C() + pos2.y;
    *(Vec*)(*(u8**)(*(u8**)(pObj + 0x4EC) + 0x4C)) = pos2;

    fn_802904BC(*(u8**)(pObj + 0x4EC));
    fn_802902CC(*(u8**)(pObj + 0x4EC));

    Unk802A2CB4Obj* pSub = *(Unk802A2CB4Obj**)(*(u8**)(*(u8**)(pObj + 0x4EC) + 4) + 0x2C);
    if (pSub->VF_0x58(1, 0) == 0.0f) {
        fn_802B23BC();
        fn_80290DA4(lbl_804BF868);
    }
}

extern "C" void fn_8029F484(void* pObj);
extern "C" f32 fn_802A98D8();
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" int fn_802A3DE4(void* pObj, nw4r::math::VEC2* pA,
                           nw4r::math::VEC2* pB, int arg3, int arg4, int arg5);

/**
 * @brief Updates the player's trail points
 *
 * @param pObj Object
 */
extern "C" void fn_802A2F14(u8* pObj) {
    fn_8029F484(*(void**)(pObj + 0x334));

    if (*(u8*)(pObj + 0x33C) == 0) {
        return;
    }

    bool draw = false;
    bool near = false;
    bool active = false;
    u8* p = *(u8**)(pObj + 0x334);
    u32 mode = *(u16*)(p + 0x6C) + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != *(f32*)(p + 0x74);
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (*(u8*)(pObj + 0x33D) != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    f32 a = *(f32*)(p + 0x40);
    f32 b = *(f32*)(p + 0x44);
    f32 scale = fn_802A98D8() * 0.25f;
    scale *= 0.125f;
    f32 ofsX = a * scale;
    f32 ofsZ = b * scale;

    *(f32*)(pObj + 0x35C) = *(f32*)(p + 0x54);
    *(f32*)(pObj + 0x360) = *(f32*)(p + 0x58);
    *(f32*)(pObj + 0x364) = *(f32*)(p + 0x5C);

    for (s32 i = 1; i < 0x21; i++) {
        u8* q = pObj + 0x35C + (i - 1) * 0xC;

        *(f32*)(q + 0x0) += ofsX;
        *(f32*)(q + 0x8) += ofsZ;

        nw4r::math::VEC2 v3;
        nw4r::math::VEC2 v2;
        fn_802A39E0(&v2, (Vec*)(q + 0xC));

        if (fn_802A3DE4(lbl_804BF908, &v2, &v3, 0, 0, 0) != 0) {
            *(f32*)(q + 0x10) = v3.y + fn_8029792C();
        } else {
            *(f32*)(q + 0x10) = *(f32*)(q + 0x4);
        }

    }
}

extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                      u32 elemSize, u32 count);
extern "C" void fn_802A0CB8();
extern "C" void fn_8029AF9C();
extern "C" void fn_802A0B9C(void* pEntry, s32 index);
extern "C" void fn_802B25D0();
extern "C" void* fn_80290A48(void* pObj);
extern "C" void fn_80290AE4();
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" u8 lbl_803C7DD0[];
// TODO(fork): R13 kept, the base constructor can only be called from a
// constructor of RPGolPlayerManager, and this function's own symbol is the
// placeholder fn_802A344C, so the class's constructor cannot be written here.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);

/**
 * @brief Creates the player manager singleton
 */
extern "C" void fn_802A344C() {
    // TODO(fork): R4 and R13 kept, the whole body is the class's constructor:
    // its vtable store and its base-constructor call belong to a constructor
    // whose symbol is fn_802A344C itself, so the members it builds cannot be
    // reached through the class without changing the bytes (100% -> 95.65%).
    u8* p = (u8*)::operator new(0x4F8);

    if (p != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(p);
        *(u32**)p = (u32*)lbl_803C7DD0;

        __construct_array(p + 4, (void*)fn_802A0CB8, (void*)fn_802A20EC, 0xCC,
                          4);
        __construct_array(p + 0x35C, (void*)fn_8029AF9C, (void*)fn_8029047C,
                          0xC, 0x21);

        s32 i = 0;
        u32 ofs = 0;
        for (; i < 4; i++) {
            fn_802A0B9C(p + ofs + 4, i);
            ofs += 0xCC;
        }

        fn_802B25D0();

        *(void**)(p + 0x4E8) =
            __construct_new_array(::operator new[](0x100), (void*)fn_80290A48,
                                  (void*)fn_80290AE4, 0x50, 3);

        void* q = ::operator new(0x50);
        if (q != NULL) {
            q = fn_80290A48(q);
        }
        *(void**)(p + 0x4EC) = q;

        *(s32*)(p + 0x338) = fn_801F9410(lbl_804BF740);
    }

    lbl_804BF8D0 = (RPGolPlayerManager*)p;
}
