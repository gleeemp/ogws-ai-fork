#include <Pack/RPUtility.h>
#include <Pack/RPKernel.h>
#include <decomp/decomp.h>
#include <egg/math/eggVector.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub, int freeFlag);

extern "C" char lbl_803C1A60[];
extern "C" const f32 lbl_804C1B88;
extern "C" const f32 lbl_804C1B8C;
extern "C" const f32 lbl_804C1B90;
extern "C" const f32 lbl_804C1B98;
extern "C" void fn_801C2FDC(void* pThis, const void* pArg);

/**
 * @brief Constructs the rigid model
 *
 * @param pThis Object to construct
 * @param pArg Source parameters
 * @return Constructed object
 */
extern "C" void* fn_801C6464(void* pThis, const void* pArg) {
    u8* p = (u8*)pThis;
    const u8* q = (const u8*)pArg;

    fn_801C2FDC(pThis, pArg);

    u32 src0 = *(const u32*)(q + 0x0);
    f32 f8 = *(const f32*)(q + 0x4);
    f32 f7 = *(const f32*)(q + 0x8);
    f32 f6 = *(const f32*)(q + 0xC);
    f32 f5 = *(const f32*)(q + 0x10);
    f32 f4 = *(const f32*)(q + 0x14);
    f32 f3 = *(const f32*)(q + 0x18);
    f32 f2 = *(const f32*)(q + 0x1C);

    f32 f9 = lbl_804C1B90;
    f32 f0 = lbl_804C1B98 * f8 * f6;
    f32 f1 = f6 * f0;

    *(f32*)(p + 0x70) = lbl_804C1B88;
    *(f32*)(p + 0x74) = lbl_804C1B88;
    *(f32*)(p + 0x78) = f9;
    *(f32*)(p + 0x7C) = f9;
    *(char**)(p + 0x0) = lbl_803C1A60;
    *(char**)(p + 0x4) = lbl_803C1A60 + 0xC;
    *(char**)(p + 0xC) = lbl_803C1A60 + 0x20;
    *(u32*)(p + 0x60) = src0;
    *(f32*)(p + 0x64) = f8;
    *(f32*)(p + 0x68) = f7;
    *(f32*)(p + 0x6C) = f6;
    *(f32*)(p + 0x70) = f5;
    *(f32*)(p + 0x74) = f4;
    *(f32*)(p + 0x78) = f3;
    *(f32*)(p + 0x7C) = f2;

    *(f32*)(p + 0xE0) = EGG::Vector3f::zero.x;
    *(f32*)(p + 0xE4) = EGG::Vector3f::zero.y;
    *(f32*)(p + 0xE8) = EGG::Vector3f::zero.z;
    *(f32*)(p + 0xEC) = f1;
    *(f32*)(p + 0x10) = EGG::Vector3f::zero.x;
    *(f32*)(p + 0x14) = EGG::Vector3f::zero.y;
    *(f32*)(p + 0x18) = EGG::Vector3f::zero.z;
    *(f32*)(p + 0x1C) = EGG::Vector3f::zero.x;
    *(f32*)(p + 0x20) = EGG::Vector3f::zero.y;
    *(f32*)(p + 0x24) = EGG::Vector3f::zero.z;

    *(f32*)(p + 0x4C) = f0;
    *(f32*)(p + 0x50) = f9;
    *(f32*)(p + 0x54) = f9;
    *(f32*)(p + 0x40) = f9;
    *(f32*)(p + 0x44) = f0;
    *(f32*)(p + 0x48) = f9;
    *(f32*)(p + 0x34) = f9;
    *(f32*)(p + 0x38) = f9;
    *(f32*)(p + 0x3C) = f0;
    *(f32*)(p + 0x80) = f0;
    *(f32*)(p + 0x90) = f9;
    *(f32*)(p + 0xA0) = f9;
    *(f32*)(p + 0x84) = f9;
    *(f32*)(p + 0x94) = f0;
    *(f32*)(p + 0xA4) = f9;
    *(f32*)(p + 0x88) = f9;
    *(f32*)(p + 0x98) = f9;
    *(f32*)(p + 0xA8) = f0;

    *(f32*)(p + 0x8C) = EGG::Vector3f::zero.x;
    *(f32*)(p + 0x9C) = EGG::Vector3f::zero.y;
    *(f32*)(p + 0xAC) = EGG::Vector3f::zero.z;

    *(f32*)(p + 0xB0) = *(f32*)(p + 0x80);
    *(f32*)(p + 0xB4) = *(f32*)(p + 0x90);
    *(f32*)(p + 0xB8) = *(f32*)(p + 0xA0);
    *(f32*)(p + 0xC0) = *(f32*)(p + 0x84);
    *(f32*)(p + 0xC4) = *(f32*)(p + 0x94);
    *(f32*)(p + 0xC8) = *(f32*)(p + 0xA4);
    *(f32*)(p + 0xD0) = *(f32*)(p + 0x88);
    *(f32*)(p + 0xD4) = *(f32*)(p + 0x98);
    *(f32*)(p + 0xD8) = *(f32*)(p + 0xA8);

    *(f32*)(p + 0xBC) = EGG::Vector3f::zero.x;
    *(f32*)(p + 0xCC) = EGG::Vector3f::zero.y;
    *(f32*)(p + 0xDC) = EGG::Vector3f::zero.z;

    EGG::Vector3f* pVec = new EGG::Vector3f[2];
    pVec[0] = EGG::Vector3f::zero;
    pVec[1] = EGG::Vector3f::zero;
    *(EGG::Vector3f**)(p + 0xFC) = pVec;

    pVec = new EGG::Vector3f[2];
    pVec[0] = EGG::Vector3f::zero;
    pVec[1] = EGG::Vector3f::zero;
    *(EGG::Vector3f**)(p + 0x100) = pVec;

    pVec = new EGG::Vector3f[2];
    pVec[0] = EGG::Vector3f::zero;
    pVec[1] = EGG::Vector3f::zero;
    *(EGG::Vector3f**)(p + 0x104) = pVec;

    return pThis;
}

/**
 * @brief Object operated on by this unit
 */
class Unk801C6464 : public RP_DEBUG_STUB_1 {
public:
    u8 pad_04[0x104]; // at 0x4
};

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk801C6464* fn_801C673C(Unk801C6464* pObj,
                                    int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801C6464* fn_801C673C(Unk801C6464* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)((u8*)pObj + 0x4),
                                         0);
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object at the first adjusted base of the specified object
 *
 * @param pObj First adjusted base of the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801C6464* fn_801C67A8(Unk801C6464* pObj, int freeFlag);
extern "C" Unk801C6464* fn_801C67A8(Unk801C6464* pObj, int freeFlag) {
    return fn_801C673C((Unk801C6464*)((u8*)pObj - 4), freeFlag);
}

/**
 * @brief Destroys the object at the second adjusted base of the specified object
 *
 * @param pObj Second adjusted base of the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801C6464* fn_801C67B0(Unk801C6464* pObj, int freeFlag);
extern "C" Unk801C6464* fn_801C67B0(Unk801C6464* pObj, int freeFlag) {
    return fn_801C673C((Unk801C6464*)((u8*)pObj - 8), freeFlag);
}
