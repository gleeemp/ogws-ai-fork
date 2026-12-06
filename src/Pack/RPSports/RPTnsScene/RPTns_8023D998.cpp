#include <Pack/RPSports/RPTnsScene.h>

#include <nw4r/math.h>

// Extern Data
extern "C" u8 lbl_8038BA80[];   // Names of the animation files
extern "C" u8 lbl_803C4A90[];   // Virtual function tables
extern "C" f32 lbl_804A4794[3]; // Reference direction
extern "C" u8* lbl_804BF768;    // Message holder
extern "C" f32 lbl_804C2C98;
extern "C" f32 lbl_804C2CA0;
extern "C" f32 lbl_804C2CAC;
extern "C" f32 lbl_804C2CC8;

/**
 * @brief Entry of the animation array of this unit
 */
struct Unk8023D998Entry {
    nw4r::math::VEC3 pos;    // at 0x0
    u8 pad_0C[0xC];
    nw4r::math::MTX33 rot;  // at 0x18
    u8 pad_3C[0xC];
    u16 id;                 // at 0x48
};

/**
 * @brief 3x4 matrix
 */
struct Mtx34 {
    f32 m[3][4]; // at 0x0
};

/**
 * @brief Animation object driven by this unit
 */
struct Unk8023E0F0Anim {
    u8 pad_00[0x44];
    void** ppVtbl; // at 0x44
};

typedef Mtx34* (*GetMtxFn)(void* pAnim, u16 id);

/**
 * @brief Object operated on by this unit
 */
struct Unk8023D998 {
    void** ppVtbl;              // at 0x0
    u8 pad_04[0x18];
    u8* pData;                  // at 0x1C
    u8 pad_20[0x24];
    void** ppVtbl2;             // at 0x44
    Unk8023D998Entry* pEntries; // at 0x48
    u32 count;                  // at 0x4C
    u32 field_0x50;             // at 0x50
};

// Extern Functions
extern "C" void fn_801BE444(Unk8023D998* pObj);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void fn_8023E284(u8* pData, const char* pName);
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" s32 fn_80223F7C(void* pObj, f32* pVec, f32 a, f32 b);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_8023D998(Unk8023D998* pObj, void* pArg);
extern "C" void fn_801BE098(Mtx34* pDst, f32* pPos, f32* pRot);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pStub, int freeFlag);

extern "C" Unk8023D998* fn_8023E4C8(Unk8023D998* pObj) DECOMP_DONT_INLINE;
extern "C" Unk8023D998* fn_8023E094(Unk8023D998* pObj, int freeFlag)
    DECOMP_DONT_INLINE;

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk8023D998* fn_8023E4C8(Unk8023D998* pObj) {
    fn_801BE444(pObj);

    pObj->ppVtbl = (void**)lbl_803C4A90;
    pObj->ppVtbl2 = (void**)(lbl_803C4A90 + 0xC);

    return pObj;
}

/**
 * @brief Creates the animation array of the object
 *
 * @param pObj Object
 */
extern "C" Unk8023D998* fn_8023E038(Unk8023D998* pObj) {
    pObj->ppVtbl = NULL;
    pObj->pData = (u8*)__construct_new_array(
        ::operator new[](0x10C), (void*)fn_8023E4C8, (void*)fn_8023E094, 0x54, 3);

    return pObj;
}

/**
 * @brief Destroys and optionally frees the object
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk8023D998* fn_8023E094(Unk8023D998* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object tested by fn_8023DE04
 */
struct Unk8023DE04View {
    u8 pad_00[0x8];
    s32 field_0x8;  // at 0x8
    f32 field_0xC;  // at 0xC
    f32 field_0x10; // at 0x10
    f32 field_0x14; // at 0x14
};

/**
 * @brief Object updated by fn_8023DE04
 */
struct Unk8023DE04Arg {
    u8 pad_00[0x8];
    f32 field_0x8;    // at 0x8
    f32 field_0xC;    // at 0xC
    f32 field_0x10;   // at 0x10
    u8 pad_14[0x1C8];
    u32 field_0x1DC;  // at 0x1DC
    u32 pad_1E0;
    u32 field_0x1E4;  // at 0x1E4
    u32 field_0x1E8;  // at 0x1E8
};

/**
 * @brief Two-dimensional vector
 */
struct UnkVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4

    UnkVec2(f32 ax, f32 ay) {
        x = ax;
        y = ay;
    }

    f32 LengthSq() const {
        return y * y + x * x;
    }
};

extern "C" void fn_8023DE04(Unk8023D998* pObj, Unk8023DE04Arg* pArg,
                            int flag) {
    Unk8023DE04View* pView = (Unk8023DE04View*)pObj;

    if (!((pView->field_0x8 == 0) | (pView->field_0x8 == 1))) {
        return;
    }

    f32 f29 = lbl_804C2CA0 + pView->field_0x14;
    f32 f30 = *(f32*)(*(u8**)(lbl_804BF768 + 0x1C) + 0xC);

    if (pArg->field_0x10 >= f29 + f30) {
        return;
    }

    UnkVec2 delta(pArg->field_0xC - pView->field_0x10,
               pArg->field_0x8 - pView->field_0xC);
    f32 f31 = delta.LengthSq();
    f32 f2 = lbl_804C2CAC;

    if (lbl_804C2CAC < f31) {
        f2 = f31 * FrSqrt__Q24nw4r4mathFf(f31);
    } else {
        f2 = lbl_804C2CAC;
    }

    if (f2 >= lbl_804C2C98 + f30) {
        return;
    }

    f32 f1 = f2 - lbl_804C2C98;
    f32 f0 = pArg->field_0x10 - f29;

    if (lbl_804C2CAC < f1) {
        return;
    }

    if (f1 > f0) {
        return;
    }

    f32 sp8 = lbl_804A4794[0];
    f32 spC = lbl_804A4794[1];
    f32 sp10 = lbl_804A4794[2];

    if (fn_80223F7C(pArg, &sp8, f30 - f0, lbl_804C2CC8) == 0) {
        return;
    }

    pArg->field_0x1DC = 0;
    pArg->field_0x1E4 |= 0x10;
    pArg->field_0x1E8 |= 0x10;

    if (flag == 0) {
        return;
    }

    fn_8023D998(pObj, pArg);
    fn_80216C9C(*(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x188), pArg, 0xB);
}

/**
 * @brief Copies the matrices of the animations into the entries of the object
 *
 * @param pObj Object
 * @param pAnim Animation object
 */
extern "C" void fn_8023E0F0(Unk8023D998* pObj, Unk8023E0F0Anim* pAnim) {
    Unk8023D998Entry* pEntry;

    switch (pObj->field_0x50) {
    case 0:
        pEntry = &pObj->pEntries[pObj->count - 1];
        do {
            nw4r::math::MTX34* pMtx = (nw4r::math::MTX34*)(
                *(GetMtxFn*)((u8*)pAnim->ppVtbl + 0x44))(pAnim, pEntry->id);

            pEntry->pos = nw4r::math::VEC3(pMtx->_03, pMtx->_13, pMtx->_23);

            nw4r::math::MTX33 rot;
            rot._00 = pMtx->_00;
            rot._01 = pMtx->_10;
            rot._02 = pMtx->_20;
            rot._10 = pMtx->_01;
            rot._11 = pMtx->_11;
            rot._12 = pMtx->_21;
            rot._20 = pMtx->_02;
            rot._21 = pMtx->_12;
            rot._22 = pMtx->_22;
            pEntry->rot = rot;

            pEntry--;
        } while (pEntry >= pObj->pEntries);
        break;

    case 1:
        pEntry = &pObj->pEntries[pObj->count - 1];
        do {
            nw4r::math::MTX34* pMtx = (nw4r::math::MTX34*)(
                *(GetMtxFn*)((u8*)pAnim->ppVtbl + 0x44))(pAnim, pEntry->id);

            fn_801BE098((Mtx34*)pMtx, &pEntry->pos.x, pEntry->rot.a);

            pEntry--;
        } while (pEntry >= pObj->pEntries);
        break;
    }
}

/**
 * @brief Loads the three animations of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8023DFD4(Unk8023D998* pObj) {
    fn_8023E284(pObj->pData, (const char*)(lbl_8038BA80 + 0x21));
    fn_8023E284(pObj->pData + 0x54, (const char*)(lbl_8038BA80 + 0x2C));
    fn_8023E284(pObj->pData + 0xA8, (const char*)(lbl_8038BA80 + 0x37));
}
