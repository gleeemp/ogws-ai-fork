#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" void fn_801C48F4(RPBsbAreaHit* pObj, void* pAction);
extern "C" void fn_801C4900(RPBsbAreaHit* pObj, void* pAction);
extern "C" void fn_801BFD48(RPBsbAreaHitChecker* pChecker, u32 arg1, u32 arg2);
extern "C" s32 fn_801F8470();
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_801F9390(void* pMgr, int arg);
extern "C" void fn_801F9150(void* pMgr, void* pArg, int arg2);
extern "C" void fn_80206A10(void* pArg0, int arg1, u32 arg2);
extern "C" void fn_80206A30(void* pArg0, int arg1);
extern "C" void fn_80206AE8(void* pArg0);
extern "C" void fn_8025307C(RPBsbField* pField);
extern "C" void fn_80253DBC(RPBsbField* pField, int arg);
extern "C" void fn_80253470(RPBsbField* pField);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, RPBsbFieldData* pData);
extern "C" s32 fn_802571A0(void* pBound, void* pArg);
extern "C" void fn_802574C0(RPBsbAreaHitBound* pBound, void* pTarget);
extern "C" void fn_80257568(RPBsbAreaHitBound* pBound, void* pTarget);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8025F390(void* pObj, int arg);
extern "C" void fn_80268750(void* pObj);
extern "C" void fn_8026884C(void* pObj);
extern "C" void fn_8026C4DC(RPBsbAreaHitOwner* pOwner);
extern "C" void fn_80270FE0(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80270F58(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271010(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271170(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271564(RPBsbAreaHit* pObj, f32 arg);
extern "C" void fn_8027169C(RPBsbAreaHit* pObj, void* pTarget);
extern "C" void fn_802717CC(RPBsbAreaHit* pObj, void* pTarget);
extern "C" void fn_802718C8(RPBsbAreaHit* pObj, f32 arg);
extern "C" void fn_802718EC(RPBsbAreaHit* pObj, void* pField);
extern "C" void fn_80271ADC(RPBsbAreaHit* pObj);
extern "C" void fn_80272884(RPBsbAreaHit* pObj);
extern "C" void fn_80278AF4(void* pObj, int arg);
extern "C" void fn_802728FC(RPBsbAreaHit* pObj);
extern "C" void fn_80272D30(void* pObj, int arg);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" void fn_802817A4(RPBsbAreaHit* pObj);
extern "C" void fn_80281A88(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pUnk);
extern "C" void fn_80281DA0(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            u32 arg2);
extern "C" void fn_80281F7C(RPBsbAreaHit* pObj);
extern "C" void fn_80283E98(RPBsbAreaHitChecker* pChecker);
extern "C" void fn_80283EA4(RPBsbAreaHitChecker* pChecker, s32 arg1,
                            s32 arg2);
extern "C" void fn_80283EAC(RPBsbAreaHitChecker* pChecker, s32 arg);
extern "C" void fn_80283EB4(RPBsbAreaHitChecker* pChecker);

// Extern Data
extern s32 lbl_804BE598;
extern s32 lbl_804BE5F0;
extern f32 lbl_804BE5F4;
extern f32 lbl_804BE5F8;
extern f32 lbl_804BE5FC;
extern f32 lbl_804BE600;
extern f32 lbl_804BE604;
extern f32 lbl_804BE608;
extern f32 lbl_804BF830;
extern f32 lbl_804BF838;
extern RPBsbAreaHitManager* lbl_804BF730;
extern void* lbl_804BF740;
extern f64 lbl_804C3D08;

extern "C" void fn_802817A0() {}

extern "C" void fn_8028298C() {}

extern "C" void fn_80282A80() {}

//! @brief Returns the hit count of the object scaled by ten
extern "C" u16 fn_80282A00(RPBsbAreaHit* pObj) {
    return (u16)(pObj->mUnk270 * 10);
}

//! @brief Stops the field this hit belongs to
extern "C" void fn_80282A78(RPBsbAreaHit* pObj) {
    fn_8025307C(pObj->mpField);
}

//! @brief Stops the object at 0x11C
extern "C" void fn_80282A84(RPBsbAreaHit* pObj) {
    fn_8025889C(pObj->mpUnk11C);
}

//! @brief Points the action setter at the second table of the object
extern "C" void fn_80282990(RPBsbAreaHit* pObj) {
    fn_801C48F4(pObj, &pObj->mSubActions[0]);
}

//! @brief Converts the global integer to a float
extern "C" void fn_80281770() {
    lbl_804BF830 = (f32)lbl_804BE598;
}

struct RPSportsInner {
    virtual void v0();
};

struct RPSportsOuter {
    u8 pad_0[0x4];
    RPSportsInner* mpObj;          // at 0x4
    void (RPSportsInner::*mpPmf)(); // at 0x8
    void (RPSportsInner::*mpPmf2)(); // at 0x14
};

//! @brief Calls the member function pointer at offset 0x8
extern "C" void fn_80281710(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

//! @brief Calls the member function pointer at offset 0x14
extern "C" void fn_80281740(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

//! @brief Resets the object's hit state
extern "C" void fn_80282894(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    pObj->mUnk261 = 0;
    pObj->mpUnk27C[0]->mUnk38 = 0;
    pObj->mpUnk27C[1]->mUnk38 = 0;
}

//! @brief Resets the object and flags it when it was idle
extern "C" void fn_802824D0(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    if (pObj->mUnk260 != 0) {
        return;
    }
    pObj->mUnk261 = 1;
    pObj->mpUnk27C[0]->mUnk38 = 1;
    pObj->mpUnk27C[1]->mUnk38 = 1;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_802816D0(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Updates the area hit object
extern "C" void fn_80282910(RPBsbAreaHit* pObj) {
    fn_80283EB4(pObj->mpUnk204);
    pObj->mpField->VF_14();
}

//! @brief Initializes the area hit object
extern "C" void fn_80282954(RPBsbAreaHit* pObj) {
    fn_80281F7C(pObj);
    fn_801C48F4(pObj, &pObj->mActions[0]);
}

//! @brief Advances the timer and tells the hit checker about the remaining time
extern "C" void fn_802825F8(RPBsbAreaHit* pObj) {
    s32 count = ++pObj->mUnk254;
    fn_80283EAC(pObj->mpUnk204, lbl_804BE5F0 - count);
    pObj->mUnk260 = 0;
}

//! @brief Updates the hit effects with the current speed
extern "C" void fn_802828BC(RPBsbAreaHit* pObj) {
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(pObj->mUnkF0);
    fn_801C48F4(pObj, &pObj->mSubActions[1]);
}

//! @brief Updates the hit effect and resets its region when it finished
extern "C" void fn_80282644(RPBsbAreaHit* pObj) {
    pObj->unk8C(pObj->mUnkF0);
    if (pObj->mpUnk11C->mUnk485 != 0) {
        fn_801C48F4(pObj, &pObj->mSubActions[3]);
    }
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_802813CC(void* pObj, int size) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Resets the hit state and releases the checker
extern "C" void fn_80282124(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    fn_80283E98(pObj->mpUnk204);
    pObj->mUnk261 = 0;
    pObj->mpUnk27C[0]->mUnk38 = 0;
    pObj->mpUnk27C[1]->mUnk38 = 0;
}

//! @brief Releases the three hit checkers
extern "C" void fn_80282A10(RPBsbAreaHit* pObj) {
    fn_80272884(pObj);
    pObj->mpUnk204->unk24();
    pObj->mpUnk208->unk24();
    pObj->mpUnk20C->unk24();
}

//! @brief Registers the hit region with the sports manager
extern "C" void fn_80282998(RPBsbAreaHit* pObj) {
    u8 local[0x30];
    void* pMgr = lbl_804BF740;

    fn_80206AE8(local);
    fn_80206A10(local, 0, pObj->mUnk270);
    fn_801F9150(pMgr, local, -1);
    fn_80206A30(local, -1);
}

//! @brief Connects the hit object to its target and updates it
extern "C" void fn_8028269C(RPBsbAreaHit* pObj) {
    RPBsbField* pField = pObj->mpField;
    pField->VF_14();
    RPBsbAreaHitOwner* pOwner = pObj->mpUnk130;
    pOwner->mpField = pField;
    fn_8026C4DC(pOwner);
    fn_8026884C(pObj->mpUnk118);
    fn_802718EC(pObj, pField);
}

//! @brief Sets the speed, updates the effects and frees the hit regions
extern "C" void fn_80282B2C(RPBsbAreaHit* pObj, f32 arg) {
    pObj->mUnkF0 = arg;
    pObj->unk0C();
    for (int i = 0; i < 5; i++) {
        pObj->mpUnk27C[i]->unk1C();
    }
    fn_802718C8(pObj, arg);
    fn_801C4900(pObj, &pObj->mActions[5]);
}

//! @brief Releases the hit effects and the five hit regions
extern "C" void fn_80282A8C(RPBsbAreaHit* pObj) {
    fn_802728FC(pObj);
    pObj->mpUnk11C->unk34();
    pObj->mpUnk120->unk34();
    fn_80268750(pObj->mpUnk118);
    pObj->mpField->VF_1C();
    for (int i = 0; i < 5; i++) {
        pObj->mpUnk27C[i]->unk20();
    }
}

//! @brief Initializes the hit checkers and clears the hit state
extern "C" void fn_80281F7C(RPBsbAreaHit* pObj) {
    fn_80271ADC(pObj);
    pObj->mpUnk20C->unk14();
    fn_801BFD48(pObj->mpUnk20C, 0x3FFE, 0);
    fn_802717CC(pObj, pObj->mpUnk11C);
    fn_8027169C(pObj, pObj->mpUnk120);
    fn_80253DBC(pObj->mpField, 0);
    fn_8025F390(pObj->mpUnk120->mpUnk2A8, 1);
    RPBsbAreaHitBound* pBound = pObj->mpUnk100->mpBound;
    fn_80257568(pBound, pObj->mpUnk120);
    fn_802574C0(pBound, pObj->mpUnk11C);
    pObj->mUnk254 = 0;
    pObj->mUnk270 = 0;
    pObj->mUnk274 = 0;
    pObj->mUnk278 = 0.0f;
    pObj->mUnk264.z = 0.0f;
    pObj->mUnk264.y = 0.0f;
    pObj->mUnk264.x = 0.0f;
}

//! @brief Advances the hit timer and runs the hit sequence
extern "C" void fn_8028204C(RPBsbAreaHit* pObj) {
    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0:
        if (timer > lbl_804BE604) {
            fn_801F8750(lbl_804BF730->mpUnk70);
            fn_80270FE0(pObj, 5);
            pObj->mpUnk100->mpBound->mUnk5C = 0;
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (timer > lbl_804BE608) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, &pObj->mActions[5]);
        }
        break;
    }
}

//! @brief Updates the hit target and runs the collision response
extern "C" void fn_80282508(RPBsbAreaHit* pObj) {
    nw4r::math::VEC3 pos;
    RPBsbFieldData* pData;
    RPBsbField* pField = pObj->mpField;
    pData = pField->mpData;

    fn_80254AD0(&pos, pData);
    RPBsbAreaHitBound* pBound = pObj->mpUnk100->mpBound;
    pObj->unk8C(pObj->mUnkF0);
    if (pData->mUnkAC != 0) {
        if (pObj->mpUnk120->mUnk280 != 0) {
            pObj->mUnk260 = 0;
        } else {
            pObj->mUnk260 = 1;
        }
        fn_801C48F4(pObj, &pObj->mSubActions[4]);
    } else if (fn_802571A0(pBound, &pos) != 0) {
        fn_80253DBC(pField, 0);
        fn_80253470(pField);
        pObj->mUnkF8 = lbl_804BF838;
        fn_801C48F4(pObj, &pObj->mSubActions[5]);
    }
}

//! @brief Advances the hit timer and runs the second hit sequence
extern "C" void fn_80282180(RPBsbAreaHit* pObj) {
    RPBsbFieldData* pData = pObj->mpField->mpData;
    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0:
        if (fn_80273E2C(pObj->mpUnk104) == 0) {
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (timer > lbl_804BE600) {
            if (lbl_804BE5F0 - pObj->mUnk254 == 0) {
                fn_801C48F4(pObj, &pObj->mActions[4]);
            } else {
                fn_801C48F4(pObj, &pObj->mSubActions[1]);
            }
        }
        break;
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);
    fn_80281A88(pObj, &pos, &pObj->mUnk264);
}

//! @brief Updates the hit region and plays the hit animations for its state
extern "C" void fn_80282274(RPBsbAreaHit* pObj) {
    if (pObj->mUnk260 != 0) {
        pObj->mUnk25C = 0;
    } else {
        fn_80281DA0(pObj, &pObj->mUnk264, pObj->mUnk258);
    }
    fn_80283EA4(pObj->mpUnk204, lbl_804BE5F0 - pObj->mUnk254, pObj->mUnk25C);
    switch (pObj->mUnk25C) {
    case 3:
        fn_80270F58(pObj, 0x2C);
        fn_80270F58(pObj, 0x3D);
        fn_80271170(pObj, 0x62);
        break;
    case 2:
        fn_80270F58(pObj, 0x2D);
        fn_80270F58(pObj, 0x3C);
        fn_80271170(pObj, 0x61);
        break;
    case 1:
        fn_80270F58(pObj, 0x2E);
        fn_80270F58(pObj, 0x3B);
        fn_80271170(pObj, 0x60);
        break;
    case 0:
        fn_80270F58(pObj, 0x2B);
        fn_80270F58(pObj, 0x3E);
        break;
    }
    pObj->mUnkFC = 0;
}

//! @brief Updates the hit target position and advances the hit state
// TODO(fork): 95.79% layout/types: the mode switch needs cases 0, 4, 5 and
// 8 and above in one body; the set beyond 8 is a guess.
extern "C" void fn_80282398(RPBsbAreaHit* pObj) {
    RPBsbField* pField = pObj->mpField;
    RPBsbFieldData* pData = pField->mpData;
    RPBsbFieldData2* pData2 = pField->mpData2;

    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0: {
        nw4r::math::VEC3 pos;
        fn_80254AD0(&pos, pData);
        pObj->mUnk264.x = pos.x;
        pObj->mUnk264.y = pos.y;
        pObj->mUnk264.z = pos.z;
        if (pData->mUnkAA != 0) {
            switch (pData2->mUnk0C) {
            case 4:
                pObj->mUnkFC++;
                break;
            case 0:
            case 5:
            case 8:
            case 9:
            case 10:
            case 11:
                pObj->mUnkFC++;
                break;
            }
        }
        break;
    }
    case 1:
        break;
    }
    if (pObj->mUnkF8 > lbl_804BE5FC) {
        fn_801C48F4(pObj, &pObj->mSubActions[5]);
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);
    fn_80281A88(pObj, &pos, &pObj->mUnk264);
}

//! @brief Updates the hit reaction sequence
extern "C" void fn_80282704(RPBsbAreaHit* pObj) {
    s32 state;
    fn_801F9390(lbl_804BF740, -1);
    s32 flag = fn_801F8470();
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(speed);
    f32 timer = pObj->mUnkF8 + speed;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0: {
        if (pObj->mUnk254 < 4) {
            state = 1;
        } else if (pObj->mUnk254 < 7) {
            state = (flag == 0) ? 0 : 2;
        } else {
            state = (flag == 0) ? 2 : 0;
        }
        if (pObj->mUnk258 == state) {
            fn_801C48F4(pObj, &pObj->mSubActions[2]);
        } else {
            pObj->mUnk258 = state;
            fn_802817A4(pObj);
            fn_80278AF4(pObj->mpUnk108, 7);
            fn_80270F58(pObj, 0x27);
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    }
    case 1:
        if (timer > lbl_804BE5F4) {
            fn_80278AF4(pObj->mpUnk108, 8);
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 2:
        if (timer > lbl_804BE5F8) {
            fn_801C48F4(pObj, &pObj->mSubActions[2]);
        }
        break;
    }
}
