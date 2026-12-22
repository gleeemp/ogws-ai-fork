#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>
#include <types.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Declarations of data defined in other units
extern const u8 lbl_804BF615;
extern s32 lbl_804BDC0C;

// Declarations of functions defined in other units
// TODO(fork): R13 kept: retail calls the destructor with freeFlag 0, which only a
// class's own deleting destructor emits; an explicit p->~T() passes -1 (measured
// 99.95%) and a local derived class adds a second null guard (measured 95.45%).
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                          int freeFlag);
extern "C" void fn_801BFD20(Unk803C17F8* pNode);
extern "C" void fn_8028D9E8(Unk803C76F0* pThis, s32 arg);
extern "C" void fn_8028DAC4(Unk803C76F0* pThis, s32 arg1, s32 arg2);

/**
 * @brief Steps the state machine of this object during a pause
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_80270668(Unk803C64F8* pObj) {
    if (lbl_804A4830.mUnk14 == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->mpUnk14 != NULL) {
        pObj->mpUnk14->unk1C();
    }

    return 0;
}

/**
 * @brief Passes the call at 0x24 to the object at 0x14 of this one
 */
extern "C" void fn_80270654(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk24();
}

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802705FC(RP_DEBUG_STUB_1* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C64F8::~Unk803C64F8() {}

/**
 * @brief Passes the call at 0x0C to the object at 0x14 of this one
 */
extern "C" void fn_80270590(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk0C();
}

/**
 * @brief Passes the call at 0x10 to the object at 0x14 of this one
 */
extern "C" void fn_8027057C(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk10();
}

/**
 * @brief Resets the state of this object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80270538(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk18();
    pObj->mMode = 0;
}

/**
 * @brief Steps the state machine of this object
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_80270474(Unk803C64F8* pObj) {
    pObj->mpUnk14->unk20();

    switch (pObj->mMode) {
    case 0:
    case 2: {
        break;
    }
    case 1: {
        fn_8028DAC4(pObj->mpUnk14, 0, -1);
        pObj->mMode = 2;
        break;
    }
    case 3: {
        fn_8028D9E8(pObj->mpUnk14, 0);
        pObj->mMode = 4;
        break;
    }
    case 4: {
        if (pObj->mpUnk14->mUnk24 == 0) {
            pObj->mMode = 0;
            fn_801BFD20(pObj);
        }
        break;
    }
    }

    return 0;
}
