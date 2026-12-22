#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024B084.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024AB30.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <egg/core.h>

// Extern Functions
extern "C" void* fn_80232A34(void* pObj);
extern "C" void fn_8024B3BC(Unk8024B084Child* pChild);
extern "C" void fn_8024C194(void* pObj);
extern "C" void fn_8024C1A4(void* pObj);

// Extern Data
extern void* lbl_803C4EC8[];
extern Unk80244BF768* lbl_804BF768;
f32 lbl_804A63A8[4];
extern const f32 lbl_804C3120;
extern const f32 lbl_804C318C;

/**
 * @brief Constructs the swing object of this unit
 *
 * @param pObj Object to construct
 */
extern "C" Unk8024B084* fn_8024B334(Unk8024B084* pObj) {
    fn_80232A34(pObj);

    // TODO(fork): the vtable store of the constructor; the object's vptr
    // belongs to the Unk803C4668 base, so it has no member name.
    *(void**)pObj = lbl_803C4EC8;
    pObj->mFlags = 0;

    for (s32 i = 3; i >= 0; i--) {
        Unk8024B084Child* pChild =
            static_cast<Unk8024B084Child*>(::operator new(sizeof(Unk8024B084Child)));

        if (pChild != NULL) {
            pChild->mIndex = i;
            pChild->mpOwner = pObj;
        }

        pObj->mChildren[i] = pChild;
    }

    return pObj;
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
 * @brief Releases the children of the swing object
 *
 * @param pObj Object to release
 */
extern "C" void fn_8024B2B8(Unk8024B084* pObj) {
    if ((pObj->mFlags & 1) != 0 && (pObj->mFlags & 2) != 0) {
        for (s32 i = 3; i >= 0; i--) {
            fn_8024B3BC(pObj->mChildren[i]);
        }
    }
}

/**
 * @brief Switches the mode bit of the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the bit is set
 */
extern "C" void fn_8024B27C(Unk8024B084* pObj, s32 enable) {
    void* pArg = lbl_804BF768->mpUnk30->mpUnk2C;

    if (enable != 0) {
        pObj->mFlags |= 1;
    } else {
        pObj->mFlags &= ~1;
        fn_8024C194(pArg);
    }
}

/**
 * @brief Switches the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the object is switched on
 */
extern "C" void fn_8024B234(Unk8024B084* pObj, s32 enable) {
    void* pArg = lbl_804BF768->mpUnk30->mpUnk2C;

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
 * @brief Tilts the swing object along the input of the scene
 *
 * @param pObj Object to update
 * @param pPad Input of the scene
 */
extern "C" void fn_8024B0A4(Unk8024B084* pObj, const EGG::CoreController* pPad) {
    if (pPad->downTrigger(3)) {
        pObj->mInput1C = 0.0f;
    }

    if (pPad->down(2)) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C += pObj->mInput1C;

        if (pObj->mAngle1C > 180.0f) {
            pObj->mAngle1C -= 360.0f;
        }
    } else if (pPad->down(1)) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C -= pObj->mInput1C;

        if (pObj->mAngle1C < -180.0f) {
            pObj->mAngle1C += 360.0f;
        }
    }

    if (pPad->downTrigger(0xC)) {
        pObj->mInput20 = 0.0f;
    }

    if (pPad->down(8)) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 += pObj->mInput20;

        if (pObj->mAngle20 > 45.0f) {
            pObj->mAngle20 = 45.0f;
        }
    } else if (pPad->down(4)) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 -= pObj->mInput20;

        if (pObj->mAngle20 < 0.0f) {
            pObj->mAngle20 = 0.0f;
        }
    }

    Unk803C4658* pView = lbl_804BF768->mpUnk14;
    Unk803C42D0* pState = pView->mpUnk18;

    pState->mpUnk68->field_0x60 = pObj->mAngle1C;
    pState->mpUnk68->field_0x64 = pObj->mAngle20;
}

/**
 * @brief Initializes the aim limits of the swing object
 */
extern "C" void fn_8024B084(void) {
    lbl_804A63A8[0] = lbl_804C3120;
    lbl_804A63A8[1] = lbl_804C3120;
    lbl_804A63A8[2] = lbl_804C318C;
}
