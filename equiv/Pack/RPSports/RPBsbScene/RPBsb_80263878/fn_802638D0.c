// Behaviour-equivalent tier: the scene object's constructor, written from the disassembly and
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <egg/math/eggMatrix.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

/**
 * @brief Global state of the unit, at lbl_804A70C8
 */
struct Unk802638D0Globals {
    u8 unk0[0xF0];            // at 0x0
    Mtx mF0;                  // at 0xF0 (3x4 matrix)
    u8 unk120[0x270 - 0x120]; // at 0x120
    f32 mChain[3];            // at 0x270
    EGG::Vector3f mVec;       // at 0x27C
};

/**
 * @brief Object constructed by fn_802638D0
 */
struct Unk802638D0 {
    u8 unk0[0x28];            // at 0x0
    u32 mVtbl28;              // at 0x28
    u32 mVtbl2C;              // at 0x2C
    u8 unk30[0x230 - 0x30];    // at 0x30
    s32 m230;                 // at 0x230
    s32 m234;                 // at 0x234
    s32 m238;                 // at 0x238
    s32 m23C;                 // at 0x23C
    s32 m240;                 // at 0x240
    s32 m244;                 // at 0x244
    u8 m248;                  // at 0x248
    u8 unk249[0x24C - 0x249];  // at 0x249
    s32 m24C;                 // at 0x24C
    s32 m250;                 // at 0x250
    s32 m254;                 // at 0x254
    s32 m258;                 // at 0x258
    u8 unk25C[0x28C - 0x25C];  // at 0x25C
    s32 m28C;                 // at 0x28C
    s32 m290;                 // at 0x290
    u8 unk294[0x3E0 - 0x294];  // at 0x294
    u8 m3E0;                  // at 0x3E0
    u8 unk3E1[0x3E4 - 0x3E1];  // at 0x3E1
    f32 m3E4;                 // at 0x3E4
    f32 m3E8;                 // at 0x3E8
    u8 unk3EC[0x3F8 - 0x3EC];  // at 0x3EC
    f32 m3F8;                 // at 0x3F8
    u8 m3FC;                  // at 0x3FC
    u8 unk3FD[0x3FE - 0x3FD];  // at 0x3FD
    u8 m3FE;                  // at 0x3FE
    u8 m3FF;                  // at 0x3FF
    s32 m400;                 // at 0x400
    s32 m404;                 // at 0x404
    u8 m408;                  // at 0x408
    u8 m409;                  // at 0x409
};

extern Unk802638D0Globals lbl_804A70C8;
extern s8 lbl_804BF7CD;
extern u32 lbl_803C5B7C[];
extern f32 lbl_804C3660;
extern f32 lbl_804C367C;
extern f32 lbl_804C3684;
extern f32 lbl_804C3688;
extern "C" void fn_80259AAC(void* pObj);
extern "C" void fn_801BEB18(void* pMtx, void* pVec);
extern "C" void fn_801BEB00(void* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_801BEA7C();
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

/**
 * @brief Constructs the object and sets up its transform
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_802638D0(Unk802638D0* pObj) {
    EGG::Matrix34f mtx;
    Unk802638D0Globals* pGlobals = &lbl_804A70C8;

    fn_80259AAC(pObj);
    pObj->mVtbl28 = (u32)lbl_803C5B7C;
    pObj->mVtbl2C = (u32)lbl_803C5B7C + 0x18;
    pObj->m230 = 0;
    pObj->m234 = 0;
    pObj->m238 = 0;
    pObj->m23C = 0;
    pObj->m240 = 0;
    pObj->m244 = 0;
    pObj->m248 = 0;
    pObj->m24C = -1;
    pObj->m250 = 0;
    pObj->m254 = 0;
    pObj->m258 = 0;
    pObj->m28C = 0;
    pObj->m290 = 0;

    f32 zero = lbl_804C3660;

    pObj->m3E0 = 0;
    pObj->m3E4 = zero;
    pObj->m3E8 = zero;
    pObj->m3F8 = zero;
    pObj->m3FC = 1;
    pObj->m3FE = 0;
    pObj->m3FF = 0;
    pObj->m400 = -1;
    pObj->m404 = -1;
    pObj->m408 = 0;
    pObj->m409 = 0;

    fn_801BEB18(pGlobals->mF0, NULL);
    fn_801BEB00(pGlobals->mF0, lbl_804C3684, lbl_804C3660, lbl_804C3660);

    if (lbl_804BF7CD == 0) {
        pGlobals->mVec.x = lbl_804C3688;
        pGlobals->mVec.y = lbl_804C367C;
        pGlobals->mVec.z = lbl_804C3688;
        __register_global_object(&pGlobals->mVec, (void*)fn_801BEA7C, pGlobals->mChain);
        lbl_804BF7CD = 1;
    }

    mtx.makeS(pGlobals->mVec);
    PSMTXConcat(mtx, pGlobals->mF0, pGlobals->mF0);
    return pObj;
}
