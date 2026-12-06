#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_8029BD90(void* pThis, void* pParam);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pThis, int freeFlag);

// Declarations of data defined in other units
extern f32 lbl_804C4110;

// Declarations of data defined in this unit
extern f32 lbl_804BF8F8;

/**
 * @brief Camera tilt controller
 * @details Applies the tilt of the golf camera to the current frame's view.
 */
struct RPGolCameraTilt {
    u32 vtable;      // at 0x0
    u32 unk4;        // at 0x4
    u8 pad8[0x30];   // at 0x8
    f32 mTilt;       // at 0x38
    void* mpView;    // at 0x3C
    f32* mpTarget;   // at 0x40
    f32 unk44;       // at 0x44
    f32 unk48;       // at 0x48
    f32 unk4C;       // at 0x4C
    f32 unk50;       // at 0x50
    f32 unk54;       // at 0x54
    f32 unk58;       // at 0x58
    f32 unk5C;       // at 0x5C
    f32 unk60;       // at 0x60
    void* mpCamera;  // at 0x64
};

/**
 * @brief Context of the camera manager, up to its mode
 */
struct Unk802A7868Ctx {
    u8 pad0[0x6C]; // at 0x0
    u16 unk6C;     // at 0x6C
};

/**
 * @brief Root of the camera manager
 */
struct Unk802A7868Root {
    u8 pad0[0x334];             // at 0x0
    Unk802A7868Ctx* pContext;   // at 0x334
};

/**
 * @brief Object allocated by the constructor of this controller
 */
struct Unk802A7930Alloc {
    u8 pad0[0x4C]; // at 0x0
};

extern "C" Unk802A7868Root* lbl_804BF8D0;
extern "C" u8* lbl_804BF890;
extern u32 lbl_803C7DF0[];
extern f32 lbl_804C434C;
extern f32 lbl_804C4380;
extern f32 lbl_804C4384;

extern "C" void fn_8029BF54(void* pDst, const void* pSrc);
extern "C" void fn_8029C0A0(RPGolCameraTilt* pThis);
extern "C" void* fn_802B6658(void* pMem);

/**
 * @brief Camera parameters the tilt is applied to
 */
struct RPGolCameraTiltParam {
    u8 pad0[0xCC];    // at 0x0
    u8 dataCC[0x0C];  // at 0xCC
    u8 dataD8[0x34];  // at 0xD8
    s32 mFlags;       // at 0x10C
};

/**
 * @brief Applies the tilt to the camera view
 *
 * @param pThis Camera tilt controller
 * @param pParam Camera parameters
 */
extern "C" void fn_802A7444(RPGolCameraTilt* pThis,
                            RPGolCameraTiltParam* pParam) {
    void* pView = pParam->mFlags >= 0 ? (void*)pParam->dataD8
                                      : (void*)pParam->dataCC;

    fn_8029BD90(pThis, pView);
}

/**
 * @brief Updates the target and tilt values of this controller
 *
 * @param pThis Camera tilt controller
 * @param pSrc Camera state to copy from
 */
extern "C" void fn_802A7868(RPGolCameraTilt* pThis, void* pSrc) {
    fn_8029BF54(pThis, pSrc);

    pThis->unk48 = lbl_804C434C;
    pThis->unk4C = pThis->mpTarget[1];

    bool flag = false;
    u32 idx = lbl_804BF8D0->pContext->unk6C + 0xFFFA;
    if ((u16)idx <= 5 && ((1 << idx) & 0x31) != 0) {
        flag = true;
    }
    f32 f2 = flag ? lbl_804C4380 : lbl_804C4384;

    f32 sum = pThis->mpTarget[1] + f2;
    pThis->unk54 = lbl_804C434C;
    pThis->unk50 = sum;

    f32* pVec = *(f32**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
    pThis->unk58 = pVec[0];
    pThis->unk5C = pVec[1];
    pThis->unk60 = pVec[2];
}

/**
 * @brief Constructs this camera tilt controller
 *
 * @param pThis Camera tilt controller
 */
extern "C" RPGolCameraTilt* fn_802A7930(RPGolCameraTilt* pThis) {
    fn_8029C0A0(pThis);

    pThis->unk4 = 2;
    pThis->vtable = (u32)lbl_803C7DF0;

    Unk802A7930Alloc* pMem = new Unk802A7930Alloc;
    if (pMem != NULL) {
        pMem = (Unk802A7930Alloc*)fn_802B6658(pMem);
    }
    pThis->mpCamera = pMem;

    return pThis;
}

/**
 * @brief Destroys this camera tilt controller and optionally frees it
 *
 * @param pThis Camera tilt controller
 * @param freeFlag Whether the controller should be freed
 * @return Destroyed controller
 */
extern "C" void* fn_802A798C(RPGolCameraTilt* pThis, int freeFlag) {
    if (pThis != NULL) {
        // The intermediate base destructors are null-checked by the compiler
        if (pThis != NULL) {
            if (pThis != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Initializes the tilt angle of this controller
 */
extern "C" void fn_802A79EC() {
    lbl_804BF8F8 = lbl_804C4110;
}
