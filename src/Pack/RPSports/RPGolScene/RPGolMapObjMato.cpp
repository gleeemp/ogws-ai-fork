#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <nw4r/snd.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Extern Data
extern "C" f32 lbl_804C4928;
extern "C" f32 lbl_804BF940;
extern "C" f32 lbl_804A92C0[4];
extern "C" f32 lbl_804C4910;
extern "C" f32 lbl_804C4914;
extern "C" f32 lbl_804C4918;
extern "C" f32 lbl_804C491C;
extern "C" f32 lbl_804C4920;

// Extern Functions
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_802902CC(void* pObj);

/**
 * @brief Returns a float constant
 */
extern "C" f32 fn_802B7448() {
    return lbl_804C4928;
}

/**
 * @brief Returns a float constant
 */
extern "C" f32 fn_802B7450() {
    return lbl_804C4928;
}

/**
 * @brief Gets a value from a sub-object
 *
 * @param pObj Object
 */
extern "C" u32 fn_802B6F24(u8* pObj) {
    return *(u32*)(*(u8**)(pObj + 0x4) + 0x4C);
}

/**
 * @brief Object whose virtual function this unit calls
 */
struct Unk802B7E8C {
    virtual void VF_0x08();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20
    virtual void VF_0x24();  // at 0x24
    virtual void VF_0x28();  // at 0x28
    virtual void VF_0x2C();  // at 0x2C
    virtual void VF_0x30();  // at 0x30
    virtual void VF_0x34();  // at 0x34
    virtual void VF_0x38();  // at 0x38
    virtual void VF_0x3C();  // at 0x3C
};

/**
 * @brief Calls a function through this object's vtable
 *
 * @param pObj Object
 */
extern "C" void fn_802B7E8C(Unk802B7E8C* pObj) {
    pObj->VF_0x3C();
}

/**
 * @brief Initializes this unit's data
 */
extern "C" void fn_802B7414() {
    lbl_804BF940 = lbl_804C4910;
    lbl_804A92C0[0] = lbl_804C4914;
    lbl_804A92C0[1] = lbl_804C4918;
    lbl_804A92C0[2] = lbl_804C491C;
    lbl_804A92C0[3] = lbl_804C4920;
}

/**
 * @brief Copies a vector into a sub-object
 */
/**
 * @brief Destroys two sub-objects
 */
extern "C" void fn_802B7690(u8* pObj) {
    fn_802904BC(pObj);
    fn_802902CC(pObj);
    fn_802904BC(pObj + 0x50);
    fn_802902CC(pObj + 0x50);
}

struct Unk802B6BD0 {
    // total size: 0x50
    u8 pad_00[0x4];     // offset 0x0, size 0x4
    u8* pUnk_0x4;      // offset 0x4, size 0x4
    u8 pad_08[0x18 - 0x8]; // offset 0x8, size 0x10
    u32 field_0x18;    // offset 0x18, size 0x4
    u8 pad_1C[0x20 - 0x1C]; // offset 0x1C, size 0x4
    nw4r::math::MTX34 mtx; // offset 0x20, size 0x30
};

/**
 * @brief Transforms a vector and adds a sub-object's offset
 */
extern "C" void fn_802B6BD0(Unk802B6BD0* pObj, const nw4r::math::VEC3* pIn,
                           nw4r::math::VEC3* pOut) {
    if (pObj->field_0x18 != 0) {
        nw4r::math::VEC3Transform(pOut, &pObj->mtx, pIn);
        nw4r::math::VEC3* pOffset =
            *(nw4r::math::VEC3**)(pObj->pUnk_0x4 + 0x4C);
        nw4r::math::VEC3Add(pOut, pOut, pOffset);
    }
}

/**
 * @brief Releases this object's resources
 */
extern "C" void fn_802B701C(u8* pObj, int flag) {
    fn_802902CC(*(void**)(pObj + 0x4));
    if (flag == 0) {
        fn_802902CC(*(void**)(pObj + 0x10));
    }
    if (*(u32*)(pObj + 0x18) != 0) {
        fn_802902CC(*(void**)(pObj + 0xC));
        if (flag == 0) {
            fn_802902CC(*(void**)(pObj + 0x14));
        }
        fn_802902CC(*(void**)(pObj + 0x8));
    }
}

// Extern Functions
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_80290A48(void* pBlock);
extern "C" void __ct__11RPSysEffectFPCcUlUl(void* pObj, const char* pName,
                                           u32 arg, u32 arg2);

// Extern Data
extern "C" u32 lbl_803C81E8[];
extern "C" u32 lbl_803C82C8[];

/**
 * @brief Constructor
 */
extern "C" u8* fn_802B7398(u8* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj);
    *(u32*)pObj = (u32)lbl_803C81E8;
    void* pBlock = __nw__FUl(0x50);
    if (pBlock != NULL) {
        pBlock = fn_80290A48(pBlock);
    }
    *(void**)(pObj + 0x4) = pBlock;
    pBlock = __nw__FUl(0x50);
    if (pBlock != NULL) {
        pBlock = fn_80290A48(pBlock);
    }
    *(void**)(pObj + 0x10) = pBlock;
    *(u32*)(pObj + 0x8) = 0;
    *(u32*)(pObj + 0xC) = 0;
    *(u32*)(pObj + 0x14) = 0;
    return pObj;
}

/**
 * @brief Constructor
 */
// Extern Functions
extern "C" void __ct__11RPSysEffectFPCcUlUl(void* pObj, const char* pName, u32 arg, u32 arg2);

/**
 * @brief Object whose virtual functions this unit calls
 */
struct Unk802B82A0 {
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void* VF_0x4C(int);
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void VF_0x60();
    virtual void VF_0x64();
    virtual void VF_0x68();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void VF_0x74();
    virtual void VF_0x78();
    virtual void VF_0x7C(u32);
    virtual void VF_0x80(void*);
    virtual void VF_0x84();
    virtual void VF_0x88(u32);
};

/**
 * @brief Constructor
 */
extern "C" u8* fn_802B82A0(u8* pObj, const char* pName, u32 arg5, u32) {
    __ct__11RPSysEffectFPCcUlUl(pObj, pName, 0, 0);
    *(u32*)pObj = (u32)lbl_803C82C8;
    ((Unk802B82A0*)pObj)->VF_0x0C();
    ((Unk802B82A0*)pObj)->VF_0x7C(arg5);
    return pObj;
}

// Extern Functions
extern "C" void __dt__11RPSysEffectFv(void* pObj, int flag);
extern "C" void __dl__FPv(void* pBlock);

/**
 * @brief Destructor
 */
extern "C" u8* fn_802B7E9C(u8* pObj, int flag) {
    if (pObj != NULL) {
        *(u32*)pObj = (u32)lbl_803C82C8;
        ((Unk802B82A0*)pObj)->VF_0x88(flag);
        __dt__11RPSysEffectFv(pObj, 0);
        if (flag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Writes variables into a sequence sound
 */
extern "C" void fn_802B7DF8(u8* pObj, s8 arg2, s8 arg3) {
    nw4r::snd::SoundHandle* pHandle =
        (nw4r::snd::SoundHandle*)((Unk802B82A0*)pObj)->VF_0x4C(0x67);
    if (pHandle != NULL) {
        nw4r::snd::SeqSoundHandle handle(pHandle);
        handle.WriteVariable(0, arg2);
        handle.WriteVariable(1, arg3);
    }
}

/**
 * @brief Constructor
 */
extern "C" u8* fn_802B7F10(u8* pObj, const char* pName, const f32* pMtx) {
    __ct__11RPSysEffectFPCcUlUl(pObj, pName, 0, 0);
    *(u32*)pObj = (u32)lbl_803C82C8;
    ((Unk802B82A0*)pObj)->VF_0x0C();
    nw4r::math::MTX34 mtx(pMtx[0], pMtx[3], pMtx[6], pMtx[9],
                         pMtx[1], pMtx[4], pMtx[7], pMtx[10],
                         pMtx[2], pMtx[5], pMtx[8], pMtx[11]);
    ((Unk802B82A0*)pObj)->VF_0x80(&mtx);
    return pObj;
}

// Extern Functions
extern "C" void fn_802958B8(f32* pMtx, const nw4r::math::VEC3* pVec);

/**
 * @brief Constructor
 */
extern "C" u8* fn_802B81A0(u8* pObj, const char* pName,
                          const nw4r::math::VEC3* pVec,
                          const nw4r::math::VEC3* pDir) {
    __ct__11RPSysEffectFPCcUlUl(pObj, pName, 0, 0);
    *(u32*)pObj = (u32)lbl_803C82C8;
    ((Unk802B82A0*)pObj)->VF_0x0C();
    nw4r::math::VEC3 tmp[4];
    fn_802958B8(&tmp[0].x, pDir);
    tmp[3] = *pVec;
    nw4r::math::MTX34 mtx(tmp[0].x, tmp[1].x, tmp[2].x, tmp[3].x,
                         tmp[0].y, tmp[1].y, tmp[2].y, tmp[3].y,
                         tmp[0].z, tmp[1].z, tmp[2].z, tmp[3].z);
    ((Unk802B82A0*)pObj)->VF_0x80(&mtx);
    return pObj;
}

// Extern Functions
extern "C" u32 createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a4,
                            int a5, int a6, int a7, int a8, int a9);

// Extern Data
extern "C" const char* lbl_804BE8A8;
extern "C" const char* lbl_804BE8AC;
extern "C" const char* lbl_804BE8B0;

/**
 * @brief Sets up this object's models
 */
extern "C" void fn_802B76D4(u8* pObj) {
    u32 model = createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
        lbl_804BE8A8, 0);
    fn_802908E8(pObj, (u16)model, lbl_804BE8AC, 0, 0, 1, 0, 0, 1);
    fn_802908E8(pObj + 0x50, (u16)model, lbl_804BE8B0, 0, 0, 1, 0, 0, 1);
}


// Extern Functions
extern "C" void fn_80290580(void* pObj);

// Extern Data
extern "C" const char* lbl_803C81D8[];

// Object whose virtual function is called
struct Unk802B6F30 {
    u8 pad_00[0x68];

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual f32 VF_0x58(int, int);
};

/**
 * @brief Updates this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_802B6F30(u8* pObj) {
    if (*(u32*)(pObj + 0x18) != 0) {
        fn_80290580(*(void**)(pObj + 4));
        fn_80290580(*(void**)(pObj + 0xC));
        fn_80290580(*(void**)(pObj + 8));
        fn_80290580(*(void**)(pObj + 0x10));
        fn_80290580(*(void**)(pObj + 0x14));
        f32 frame = ((Unk802B6F30*)*(u8**)(*(u8**)(*(u8**)(pObj + 4) + 4) +
                                          0x2C))->VF_0x58(0, 0);
        RPGrpModelResManager::GetCurrent()->GetResultTransform(
            *(u16*)(pObj + 0x1C), lbl_803C81D8[*(u32*)(pObj + 0x18)], 0, frame,
            (EGG::Matrix34f*)(pObj + 0x20), NULL, NULL, NULL);
    }
}

// Object whose virtual function is called
struct Unk802B7888Child {
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38(int, f32);
};

// Extern Data
extern "C" f32 lbl_804C4938;
extern "C" f32 lbl_804C4940;
extern "C" f32 lbl_804C4944;
extern "C" f32 lbl_804C493C;
extern "C" f32 lbl_804C4950;
extern "C" f32 lbl_804C4954;
extern "C" f32 lbl_804C4958;
extern "C" f32 lbl_804C4960;

// Object whose virtual functions are called
struct Unk802B7888 {
    u8 pad_00[0x78];

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38(int, f32);
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void* VF_0x60(int, int);
};


// Object whose virtual functions are called
struct Unk802B7AD0 {
    u8 pad_00[0x78];

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void* VF_0x60(int, int);
    virtual void VF_0x64();
    virtual void VF_0x68();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void VF_0x74();
    virtual void VF_0x78();
    virtual void VF_0x7C();
    virtual void* VF_0x80(int, int);
};


/**
 * @brief Updates an animation selected by type
 *
 * @param pObj Object
 * @param type Animation type
 * @param frame Animation frame
 */
extern "C" void fn_802B7C0C(u8* pObj, u32 type, f32 frame) {
    if (frame < lbl_804C493C) {
        return;
    }
    Unk802B7AD0* pSelf = (Unk802B7AD0*)pObj;
    void* pSub;
    f32 f;
    switch (type) {
    case 1:
        pSub = pSelf->VF_0x60(0x2B, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 2:
    case 4:
    case 8:
        pSub = pSelf->VF_0x60(0x2D, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 3:
    case 16:
        pSub = pSelf->VF_0x60(0x2E, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 6:
    case 9:
        pSub = pSelf->VF_0x60(0x2C, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 7:
        pSub = pSelf->VF_0x60(0x30, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 10:
        pSub = pSelf->VF_0x60(0x3B, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 11:
        pSub = pSelf->VF_0x60(0x36, 0);
        f = lbl_804C4958 * frame + lbl_804C4954;
        break;
    case 12:
        pSub = pSelf->VF_0x60(0x2F, 0);
        f = lbl_804C4944 * frame + lbl_804C4940;
        break;
    case 5:
        return;
    default:
        return;
    }
    if (pSub != NULL) {
        if (f > lbl_804C4950) {
            f = lbl_804C4950;
        }
        if (f < lbl_804C4938) {
            f = lbl_804C4938;
        }
        Unk802B7888Child* pChild = *(Unk802B7888Child**)pSub;
        if (pChild != NULL) {
            pChild->VF_0x38(0, f);
        }
    }
}

/**
 * @brief Updates an animation selected by type
 *
 * @param pObj Object
 * @param type Animation type
 * @param frame Animation frame
 */
extern "C" void fn_802B7AD0(u8* pObj, u32 type, f32 frame) {
    if (frame < lbl_804C493C) {
        return;
    }
    Unk802B7AD0* pSelf = (Unk802B7AD0*)pObj;
    void* pSub;
    switch (type) {
    case 1:
        pSub = pSelf->VF_0x80(0x31, 0);
        break;
    case 2:
    case 4:
    case 8:
        pSub = pSelf->VF_0x80(0x33, 0);
        break;
    case 3:
    case 16:
        pSub = pSelf->VF_0x80(0x34, 0);
        break;
    case 6:
    case 9:
    case 10:
    case 11:
        pSub = pSelf->VF_0x80(0x32, 0);
        break;
    case 12:
        pSub = pSelf->VF_0x80(0x35, 0);
        break;
    case 5:
        return;
    default:
        return;
    }
    if (pSub != NULL) {
        if (frame < lbl_804C4938) {
            frame = lbl_804C4938;
        }
        if (frame > lbl_804C4950) {
            frame = lbl_804C4950;
        }
        Unk802B7888Child* pChild = *(Unk802B7888Child**)pSub;
        if (pChild != NULL) {
            pChild->VF_0x38(0, frame);
        }
    }
}


// Extern Functions
extern "C" void* fn_802AADEC(void* pObj, const char* pName, ...);
extern "C" void fn_80290778(void* pObj, u8* pArg2, u32 arg3, u16 model,
                            void* pName, int a6, int a7, int a8, int a9,
                            int a10);
extern "C" void fn_80290588(void* pObj, u16 model, int a3, void* pName,
                            int a5);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_80290A48(void* pBlock);
extern "C" void fn_802A6504(f32* pOut, void* pArg, const f32* pIn);

// Extern Data
extern "C" const char* lbl_804BE8A0;
extern "C" u8 lbl_804C4900;
extern "C" char lbl_8038EF38[];
extern "C" void* lbl_804BF918;
extern "C" u8 lbl_804C3F78;
extern "C" u8 lbl_804C3F79;
extern "C" u8 lbl_804C3F7C;
extern "C" f32 lbl_804C4904;
extern "C" f32 lbl_804C490C;


// Extern Functions
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut, void* pIn);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);

// Extern Data
extern "C" f32 lbl_804C4908;
extern "C" u32 lbl_8038EEF8[];


// Extern Functions
extern "C" void fn_802B7458(u8* pObj);

/**
 * @brief Copies a position into the object's matrix and rebuilds it
 *
 * @param pObj Object
 * @param pSrc Source position
 */
extern "C" void fn_802B7670(u8* pObj, const nw4r::math::VEC3* pSrc) {
    nw4r::math::VEC3* pDst = *(nw4r::math::VEC3**)(pObj + 0x4C);
    pDst->x = pSrc->x;
    pDst->y = pSrc->y;
    pDst->z = pSrc->z;
    fn_802B7458(pObj);
}
