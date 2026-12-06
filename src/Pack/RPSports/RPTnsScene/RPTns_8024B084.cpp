#include <Pack/RPSports/RPTnsScene.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_80232A34(void* pObj);
extern "C" void fn_8024B3BC(void* pObj);
extern "C" void fn_8024C194(void* pObj);
extern "C" void fn_8024C1A4(void* pObj);

// Extern Data
extern void* lbl_803C4EC8[];
extern u8* lbl_804BF768;
extern f32 lbl_804A63A8[];
extern const f32 lbl_804C3120;
extern const f32 lbl_804C318C;

/**
 * @brief Child object created by the object of this unit
 */
struct Unk8024B084_Child {
    u32 field_0x0;   // at 0x0
    void* field_0x4; // at 0x4
};

/**
 * @brief Object handled by this unit
 * @details The object keeps three child objects and the two tilt angles that
 * the input of the scene drives towards their limits.
 */
struct Unk8024B084 {
    void* mVtable;          // at 0x0
    u8 pad_04[0x8];         // at 0x4
    Unk8024B084_Child* mChildren[3]; // at 0xC
    u32 mFlags;             // at 0x18
    f32 mAngle1C;           // at 0x1C
    f32 mAngle20;           // at 0x20
    f32 mInput1C;           // at 0x24
    f32 mInput20;           // at 0x28
};

/**
 * @brief Input of the scene that drives the tilt angles
 */
struct Unk8024B084_Pad {
    u8 pad_00[0x14];  // at 0x0
    u32 mButtons;     // at 0x14
    u32 mTriggers;    // at 0x18
};

/**
 * @brief Initializes the aim limits of the swing object
 */
extern "C" void fn_8024B084(void) {
    lbl_804A63A8[0] = lbl_804C3120;
    lbl_804A63A8[1] = lbl_804C3120;
    lbl_804A63A8[2] = lbl_804C318C;
}

/**
 * @brief Tilts the swing object along the input of the scene
 *
 * @param pObj Object to update
 * @param pPad Input of the scene
 */
extern "C" void fn_8024B0A4(Unk8024B084* pObj, const Unk8024B084_Pad* pPad) {
    if ((pPad->mTriggers & 3) != 0) {
        pObj->mInput1C = 0.0f;
    }

    if ((pPad->mButtons & 2) != 0) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C += pObj->mInput1C;

        if (pObj->mAngle1C > 180.0f) {
            pObj->mAngle1C -= 360.0f;
        }
    } else if ((pPad->mButtons & 1) != 0) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C -= pObj->mInput1C;

        if (pObj->mAngle1C < -180.0f) {
            pObj->mAngle1C += 360.0f;
        }
    }

    if ((pPad->mTriggers & 0xC) != 0) {
        pObj->mInput20 = 0.0f;
    }

    if ((pPad->mButtons & 8) != 0) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 += pObj->mInput20;

        if (pObj->mAngle20 > 45.0f) {
            pObj->mAngle20 = 45.0f;
        }
    } else if ((pPad->mButtons & 4) != 0) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 -= pObj->mInput20;

        if (pObj->mAngle20 < 0.0f) {
            pObj->mAngle20 = 0.0f;
        }
    }

    u8* pView = *(u8**)(lbl_804BF768 + 0x14);
    u8* pState = *(u8**)(pView + 0x18);

    *(f32*)(*(u8**)(pState + 0x68) + 0x60) = pObj->mAngle1C;
    *(f32*)(*(u8**)(pState + 0x68) + 0x64) = pObj->mAngle20;
}

/**
 * @brief Switches the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the object is switched on
 */
extern "C" void fn_8024B234(Unk8024B084* pObj, s32 enable) {
    void* pArg = *(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x2C);

    if (enable != 0) {
        pObj->mFlags |= 2;

        if ((pObj->mFlags & 1) != 0) {
            fn_8024C1A4(pArg);
        }
    } else {
        pObj->mFlags &= ~2;
        fn_8024C194(pArg);
    }
}

/**
 * @brief Switches the mode bit of the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the bit is set
 */
extern "C" void fn_8024B27C(Unk8024B084* pObj, s32 enable) {
    void* pArg = *(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x2C);

    if (enable != 0) {
        pObj->mFlags |= 1;
    } else {
        pObj->mFlags &= ~1;
        fn_8024C194(pArg);
    }
}

/**
 * @brief Releases the children of the swing object
 *
 * @param pObj Object to release
 */
extern "C" void fn_8024B2B8(Unk8024B084* pObj) {
    if ((pObj->mFlags & 1) != 0 && (pObj->mFlags & 2) != 0) {
        for (s32 i = 3; i >= 0; i--) {
            fn_8024B3BC(pObj->mChildren[i - 1]);
        }
    }
}

/**
 * @brief Resets the tilt angles of the swing object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8024B314(Unk8024B084* pObj) {
    pObj->mFlags = 0;
    pObj->mAngle1C = 0.0f;
    pObj->mAngle20 = 0.0f;
    pObj->mInput1C = 0.0f;
    pObj->mInput20 = 0.0f;
}

/**
 * @brief Constructs the swing object of this unit
 *
 * @param pObj Object to construct
 */
extern "C" Unk8024B084* fn_8024B334(Unk8024B084* pObj) {
    fn_80232A34(pObj);

    pObj->mVtable = lbl_803C4EC8;
    pObj->mFlags = 0;

    for (s32 i = 3; i >= 0; i--) {
        Unk8024B084_Child* pChild =
            static_cast<Unk8024B084_Child*>(__nw__FUl(sizeof(Unk8024B084_Child)));

        if (pChild != NULL) {
            pChild->field_0x0 = i;
            pChild->field_0x4 = pObj;
        }

        pObj->mChildren[i] = pChild;
    }

    return pObj;
}
