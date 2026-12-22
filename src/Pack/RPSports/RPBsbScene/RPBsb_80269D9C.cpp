#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <egg/math/eggVector.h>

// Extern Data
extern "C" const f32 lbl_804C36F8;
extern "C" f32 lbl_804BF7E8;
f32 lbl_804BE220 = 80.0f;
extern "C" u8 lbl_803C5D58[];
extern "C" u8 lbl_803C5DAC[];
extern "C" u8 lbl_803C5E30[];
extern "C" const u8 __ptmf_null[];

// Extern Functions
extern "C" void fn_80263878(void* pObj, int arg);
extern "C" void fn_802638D0(void* pObj);

/**
 * @brief 3-word member function pointer
 */
struct UnkPtmf80269DF4 {
    u32 w0; // at 0x0
    u32 w1; // at 0x4
    u32 w2; // at 0x8
};

/**
 * @brief Initializes the sub-objects and the state of the object
 */
extern "C" void fn_80269DF4(u8* pObj) {
    fn_802638D0(pObj);

    *(u8**)(pObj + 0x28) = lbl_803C5DAC;
    *(u8**)(pObj + 0x2C) = lbl_803C5DAC + 0x18;

    *(u8**)(pObj + 0x414) = lbl_803C5E30;
    *(u32*)(pObj + 0x418) = 0;
    *(UnkPtmf80269DF4*)(pObj + 0x41C) = *(UnkPtmf80269DF4*)__ptmf_null;
    *(UnkPtmf80269DF4*)(pObj + 0x428) = *(UnkPtmf80269DF4*)__ptmf_null;
    *(u8**)(pObj + 0x434) = lbl_803C5E30;
    *(u32*)(pObj + 0x438) = 0;
    *(UnkPtmf80269DF4*)(pObj + 0x43C) = *(UnkPtmf80269DF4*)__ptmf_null;
    *(UnkPtmf80269DF4*)(pObj + 0x448) = *(UnkPtmf80269DF4*)__ptmf_null;
    *(u8**)(pObj + 0x454) = lbl_803C5E30;
    *(u32*)(pObj + 0x458) = 0;
    *(UnkPtmf80269DF4*)(pObj + 0x45C) = *(UnkPtmf80269DF4*)__ptmf_null;
    *(UnkPtmf80269DF4*)(pObj + 0x468) = *(UnkPtmf80269DF4*)__ptmf_null;

    *(u8*)(pObj + 0x474) = 1;
    *(f32*)(pObj + 0x478) = lbl_804C36F8;
    *(u8*)(pObj + 0x484) = 0;
    *(u8*)(pObj + 0x485) = 0;
    *(f32*)(pObj + 0x488) = lbl_804BF7E8;
    *(f32*)(pObj + 0x48C) = lbl_804BE220;
    *(u32*)(pObj + 0x490) = 0;

    UnkPtmf80269DF4 h0 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x18);
    UnkPtmf80269DF4 h1 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x0C);
    UnkPtmf80269DF4 h2 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x30);
    UnkPtmf80269DF4 h3 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x24);
    UnkPtmf80269DF4 h4 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x48);
    UnkPtmf80269DF4 h5 = *(UnkPtmf80269DF4*)(lbl_803C5D58 + 0x3C);

    *(UnkPtmf80269DF4*)(pObj + 0x41C) = h0;
    *(UnkPtmf80269DF4*)(pObj + 0x428) = h1;
    *(u32*)(pObj + 0x438) = (u32)pObj;
    *(UnkPtmf80269DF4*)(pObj + 0x43C) = h2;
    *(UnkPtmf80269DF4*)(pObj + 0x448) = h3;
    *(u32*)(pObj + 0x458) = (u32)pObj;
    *(UnkPtmf80269DF4*)(pObj + 0x45C) = h4;
    *(UnkPtmf80269DF4*)(pObj + 0x468) = h5;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80269D9C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80263878(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object whose member function is called by the functions below
 */
class Unk8026A028Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk8026A068 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    void (Unk8026A028Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk8026A098 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk8026A028Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_8026A028(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A068(Unk8026A068* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

// Static vectors of the unit
static RPUtlVec3 sVec7424(1.0f, 0.0f, 1.0f);
static RPUtlVec3 sVec743C(3.5f, 3.5f, 3.5f);
static RPUtlVec3 sVec7454(0.0f, 11.0f, 0.0f);
static RPUtlVec3 sVec746C(0.875f, 0.0f, 0.25f);

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A098(Unk8026A098* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026A198() {}

extern "C" void fn_8026A190(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80269D9C;
    fn((u8*)pObj - 0x2c, freeFlag);
}



