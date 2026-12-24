#include <Pack/types_pack.h>
#include <nw4r/math.h>
#include <nw4r/snd.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolArrayEntry12.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMato.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

// Extern Functions
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_802902CC(void* pObj);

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

// Extern Functions

/**
 * @brief Constructor
 */
// Extern Functions
// TODO(fork): R13 kept in the constructors below: they are RPSysEffect's subclass, whose only
// override is this unit's destructor (lbl_803C82C8 names RPSysEffect's own methods in every
// other slot), but the class is used as a raw stack buffer by the ball unit
// (RPGolMapObjBall.cpp), so declaring it means renaming these symbols there too.
extern "C" void __ct__11RPSysEffectFPCcUlUl(void* pObj, const char* pName, u32 arg, u32 arg2);

// Extern Data
extern "C" u32 lbl_803C82C8[];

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

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__11RPSysEffectFv(void* pObj, int flag);

// Extern Functions
extern "C" void fn_802958B8(f32* pMtx, const nw4r::math::VEC3* pVec);

// Extern Functions
extern "C" void fn_80295B24(f32* pMtx);

// Extern Data
extern "C" RPGolArrayEntry12 lbl_804A89E4;

// Extern Functions
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a4,
                            int a5, int a6, int a7, int a8, int a9);

// Extern Data
const char* lbl_804BE8A8 = "G3D/glf_cup.brres";
const char* lbl_804BE8AC = "glf_cup";
extern "C" const char* lbl_804BE8B0;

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
    virtual void VF_0x3C(f32);
};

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
    virtual void* VF_0x5C(u32, u32);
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

// Extern Functions
extern "C" void fn_802B7458(RPGolFieldPair* pObj);

// Extern Functions
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pIn);
extern "C" void fn_802A5324(RPGolClub7E88* pObj, const f32* pPos, f32 value);
extern "C" bool fn_802A431C(RPGolClub7E88* pObj);
extern "C" void fn_802A4194(RPGolClub7E88* pObj);
extern "C" u16 fn_802A3F78(RPGolClub7E88* pObj);
extern "C" f32 fn_8029792C();
extern "C" s32 fn_802A4068(RPGolClub7E88* pObj, f32 value);
extern "C" void fn_802A402C(u8* pOut, RPGolClub7E88* pObj);
extern "C" u8* fn_802A3F94(RPGolClub7E88* pObj);
extern "C" void fn_802A5E38(RPGolClub7E88* pObj, const f32* pPos,
                            f32 value0, f32 value1);
extern "C" void fn_802A5E2C(RPGolClub7E88* pObj);

// Extern Data
extern "C" RPGolClub7E88* lbl_804BF908;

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

/**
 * @brief Constructor
 */
// TODO(fork): 98.65% layout/types: the basis array sits at 0x78 where retail's
// is at 0x48 (declaration order), so the r1 offsets after it differ; every
// instruction otherwise matches.
extern "C" u8* fn_802B7FEC(RPSysEffect* pEffect, const char* pName, f32 scale,
                          const nw4r::math::VEC3* pPos,
                          const nw4r::math::VEC3* pUp) {
    __ct__11RPSysEffectFPCcUlUl(pEffect, pName, 0, 0);
    *(u32*)pEffect = (u32)lbl_803C82C8;
    pEffect->create();
    nw4r::math::VEC3 rows[3] = {lbl_804A89E4.mPos, *pUp, lbl_804A89E4.mPos};
    nw4r::math::VEC3 tmp[4] = {rows[0], rows[1], rows[2], *pPos};
    fn_80295B24(&tmp[0].x);
    f32 negScale = -scale;
    tmp[3].x += pUp->x * negScale;
    tmp[3].y += pUp->y * negScale;
    tmp[3].z += pUp->z * negScale;
    nw4r::math::MTX34 mtx(tmp[0].x, tmp[1].x, tmp[2].x, tmp[3].x,
                         tmp[0].y, tmp[1].y, tmp[2].y, tmp[3].y,
                         tmp[0].z, tmp[1].z, tmp[2].z, tmp[3].z);
    pEffect->setMtx(mtx);
    return (u8*)pEffect;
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

/**
 * @brief Destructor
 */
extern "C" u8* fn_802B7E9C(u8* pObj, int flag) {
    if (pObj != NULL) {
        *(u32*)pObj = (u32)lbl_803C82C8;
        ((Unk802B82A0*)pObj)->VF_0x88(flag);
        __dt__11RPSysEffectFv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Calls a function through this object's vtable
 *
 * @param pObj Object
 */
extern "C" void fn_802B7E8C(Unk802B7E8C* pObj) {
    pObj->VF_0x3C();
}

/**
 * @brief Writes variables into a sequence sound
 */
// TODO(fork): R13 kept: slot 0x4C of the object returns the sequence sound handle for an id
// (0x67), which is not RPSysEffect's setVelocity that this unit's other functions see in the
// same slot, and the class that does own it is not declared anywhere in the tree.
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
 * @brief Updates an animation selected by type
 *
 * @param pObj Object
 * @param type Animation type
 * @param frame Animation frame
 */
// TODO(fork): R13 kept: the object is the one the ball unit passes at +0x144 (its data runs to
// 0x78 and its vtable follows it, slots 0x60/0x80 returning the animation object whose slot
// 0x38 takes a frame); no class in the tree declares that layout.
extern "C" void fn_802B7C0C(u8* pObj, u32 type, f32 frame) {
    if (frame < 0.002f) {
        return;
    }
    Unk802B7AD0* pSelf = (Unk802B7AD0*)pObj;
    void* pSub;
    f32 f;
    switch (type) {
    case 1:
        pSub = pSelf->VF_0x60(0x2B, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 2:
    case 4:
    case 8:
        pSub = pSelf->VF_0x60(0x2D, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 3:
    case 16:
        pSub = pSelf->VF_0x60(0x2E, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 6:
    case 9:
        pSub = pSelf->VF_0x60(0x2C, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 7:
        pSub = pSelf->VF_0x60(0x30, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 10:
        pSub = pSelf->VF_0x60(0x3B, 0);
        f = 0.8f * frame + 0.2f;
        break;
    case 11:
        pSub = pSelf->VF_0x60(0x36, 0);
        f = 0.1f * frame + 0.9f;
        break;
    case 12:
        pSub = pSelf->VF_0x60(0x2F, 0);
        f = 0.8f * frame + 0.2f;
        break;
    default:
        return;
    case 5:
        return;
    }
    if (pSub != NULL) {
        if (f > 1.0f) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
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
// TODO(fork): R13 kept, same object as fn_802B7C0C above (+0x144 of the ball).
extern "C" void fn_802B7AD0(u8* pObj, u32 type, f32 frame) {
    if (frame < 0.002f) {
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
    default:
        return;
    case 5:
        return;
    }
    if (pSub != NULL) {
        if (frame < 0.0f) {
            frame = 0.0f;
        }
        if (frame > 1.0f) {
            frame = 1.0f;
        }
        Unk802B7888Child* pChild = *(Unk802B7888Child**)pSub;
        if (pChild != NULL) {
            pChild->VF_0x38(0, frame);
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
// TODO(fork): R13 kept, same sound object as fn_802B7770 above.
extern "C" void fn_802B7888(u8* pObj, u32 type, f32 frame) {
    Unk802B7888* pSelf = (Unk802B7888*)pObj;
    if (frame < 0.002f) {
        return;
    }
    void* pSub;
    switch (type) {
    case 1:
        pSelf->VF_0x60(0x0F, 0);
        pSub = pSelf->VF_0x60(0x10, 0);
        break;
    case 2:
    case 4:
    case 8:
        pSelf->VF_0x60(0x13, 0);
        pSub = pSelf->VF_0x60(0x14, 0);
        break;
    case 3:
    case 16:
        pSelf->VF_0x60(0x15, 0);
        pSub = pSelf->VF_0x60(0x16, 0);
        break;
    case 6:
    case 9:
    case 10:
    case 11:
        pSelf->VF_0x60(0x11, 0);
        pSub = pSelf->VF_0x60(0x12, 0);
        break;
    case 7:
        pSelf->VF_0x60(0x17, 0);
        pSub = pSelf->VF_0x60(0x18, 0);
        break;
    case 15:
        pSelf->VF_0x60(0x0D, 0);
        pSub = pSelf->VF_0x60(0x0E, 0);
        break;
    case 12:
        pSelf->VF_0x60(0x19, 0);
        pSub = pSelf->VF_0x60(0x1A, 0);
        break;
    case 0:
    case 13:
    default:
        return;
    case 5:
    case 14:
        return;
    }
    if (pSub != NULL) {
        f32 f = 0.5f * frame + 0.5f;
        if (f > 1.0f) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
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
// TODO(fork): R13 kept: the object is the club's sound object (RPGolClubSound,
// vtable at +0x78), whose slots past 0x48 are not declared in RPGolClub.h, and
// the animation object it returns is not declared anywhere in the tree.
extern "C" void fn_802B7770(u8* pObj, u32 type, f32 frame) {
    if (frame < 0.002f) {
        return;
    }
    Unk802B7888* pSelf = (Unk802B7888*)pObj;
    void* pSub = pSelf->VF_0x5C(type, 0);
    if (pSub == NULL) {
        return;
    }
    Unk802B7888Child** ppChild = (Unk802B7888Child**)pSub;

    f32 f;
    if (type == 5) {
        f = 0.75f * frame + 0.25f;
    } else {
        f = 0.1f * frame + 0.9f;
    }
    f = 0.75f * frame + 0.25f;
    if (f > 1.0f) {
        f = 1.0f;
    }
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (*ppChild != NULL) {
        (*ppChild)->VF_0x38(0, f);
    }

    f32 f2 = 0.1f * frame + 0.9f;
    if (f > 2.0f) {
        f = 2.0f;
    }
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (*ppChild != NULL) {
        (*ppChild)->VF_0x3C(f2);
    }
}

/**
 * @brief Sets up the models of a pair of objects
 *
 * @param pObj Objects
 */
extern "C" void fn_802B76D4(RPGolMapObjMato* pObj) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE8A8, RPGolResourceManager::EArchive_GameCommon);
    fn_802908E8(&pObj[0], model, lbl_804BE8AC, 0, 0, 1, 0, 0, 1);
    fn_802908E8(&pObj[1], model, lbl_804BE8B0, 0, 0, 1, 0, 0, 1);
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

/**
 * @brief Copies a position into the object's position and rebuilds its matrix
 *
 * @param pObj Object
 * @param pSrc Source position
 */
extern "C" void fn_802B7670(RPGolFieldPair* pObj,
                            const nw4r::math::VEC3* pSrc) {
    nw4r::math::VEC3* pDst = pObj->mpUnk4C;
    pDst->x = pSrc->x;
    pDst->y = pSrc->y;
    pDst->z = pSrc->z;
    fn_802B7458(pObj);
}

/**
 * @brief Rebuilds the aim matrix of the pair from the collision object's
 * nearest entry and stores the resulting position
 *
 * @param pObj Pair object
 */
extern "C" void fn_802B7458(RPGolFieldPair* pObj) {
    pObj->mUnkA0 = 0;
    nw4r::math::VEC2 v2;
    RPGolClub7E88* pKCol = lbl_804BF908;
    fn_802A39E0(&v2, pObj->mpUnk4C);
    fn_802A5324(pKCol, &v2.x, 0.01f);

    while (fn_802A431C(pKCol)) {
        fn_802A4194(pKCol);
        if (fn_802A3F78(pKCol) != 6) {
            continue;
        }
        f32 radius = fn_8029792C() + 1.5f;
        if (fn_802A4068(pKCol, radius) == 0) {
            continue;
        }
        f32 vec[3];
        fn_802A402C((u8*)vec, pKCol);
        pObj->mpUnk4C->y = vec[1];

        nw4r::math::VEC3* pSrc = (nw4r::math::VEC3*)pObj->mUnk50.mpUnk48;
        nw4r::math::VEC3 rows[3] = {pSrc[0], pSrc[1], pSrc[2]};
        nw4r::math::VEC3* pAxis = (nw4r::math::VEC3*)fn_802A3F94(pKCol);
        rows[1].x = pAxis->x;
        rows[1].y = pAxis->y;
        rows[1].z = pAxis->z;
        fn_80295B24(&rows[0].x);
        rows[1].x = 0.0f;
        rows[1].y = 1.0f;
        rows[1].z = 0.0f;
        f32* pMtx = &rows[0].x;
        f32* pDst = pObj->mUnk50.mpUnk48;
        for (int j = 0; j < 9; j++) {
            pDst[j] = pMtx[j];
        }

        pObj->mUnkA0 = 1;
        fn_802A5E38(pKCol, (const f32*)pObj->mpUnk4C, 1.5f, 3.0f);
    }

    if (pObj->mUnkA0 == 0) {
        fn_802A5E2C(pKCol);
    }
    nw4r::math::VEC3* pDstPos = pObj->mUnk50.mpUnk4C;
    *pDstPos = *pObj->mpUnk4C;
}

/**
 * @brief Returns a float constant
 */
extern "C" f32 fn_802B7450() {
    return 1.5f;
}

/**
 * @brief Returns a float constant
 */
extern "C" f32 fn_802B7448() {
    return 1.5f;
}

// Extern Data
extern "C" f32 lbl_804BF940;
f32 lbl_804A92C0[4];

// Extern Functions

// Extern Functions
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                                        const nw4r::math::VEC3* pA,
                                        const nw4r::math::VEC3* pB);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn,
                          nw4r::math::VEC3* pOut);

// Extern Data
extern "C" const u32 lbl_8038EEF8[];
extern "C" const char* lbl_803C81D8[];

// Extern Functions
extern "C" void fn_80290580(void* pObj);

// Extern Data
extern "C" const char* lbl_803C81D8[];

// Extern Functions
extern "C" void* fn_802AADEC(void* pObj, const char* pName, ...);
extern "C" void fn_80290778(void* pObj, u8* pArg2, u32 arg3, u16 model,
                            void* pName, int a6, int a7, int a8, int a9,
                            int a10);
extern "C" void fn_80290588(void* pObj, u16 model, int a3, void* pName,
                            int a5);
extern "C" void fn_802A6504(f32* pOut, void* pArg, const f32* pIn);

// Extern Data
extern "C" const char* lbl_804BE8A0;
extern "C" const s8 lbl_804C4900[4];
extern "C" const char lbl_8038EF38[];
extern "C" void* lbl_804BF918;
extern "C" const u8 lbl_804C3F78;
extern "C" const u8 lbl_804C3F79;
extern "C" const u8 lbl_804C3F7C;

// Extern Functions
extern "C" nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                                        const nw4r::math::VEC3* pA,
                                        const nw4r::math::VEC3* pB);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);

// Extern Data
extern "C" const u32 lbl_8038EEF8[];

/**
 * @brief Initializes this unit's data
 */
extern "C" void fn_802B7414() {
    lbl_804BF940 = 18.288f;
    lbl_804A92C0[0] = 45.72f;
    lbl_804A92C0[1] = 137.16f;
    lbl_804A92C0[2] = 228.6f;
    lbl_804A92C0[3] = 320.04f;
}

/**
 * @brief Constructor
 */
RPGolMapObjMato::RPGolMapObjMato() {
    mpNodes[0] = new RPGolMapObjBase();
    mpNodes[3] = new RPGolMapObjBase();
    mpNodes[1] = NULL;
    mpNodes[2] = NULL;
    mpNodes[4] = NULL;
}

/**
 * @brief Builds the models of this cup target for a model number
 *
 * @param pObj Object
 * @param pArg2 First model argument
 * @param arg3 Second model argument
 * @param modelNum Model number (0..3)
 */
extern "C" void fn_802B7094(RPGolMapObjMato* pObj, u8* pArg2, u32 arg3,
                            int modelNum) {
    pObj->mAnmHandle = RPGolResourceManager::createModel(
        lbl_804BE8A0, RPGolResourceManager::EArchive_GameCommon);

    void* pName0 =
        fn_802AADEC(lbl_804BF918, lbl_8038EF38 + 0x35, lbl_804C4900[modelNum]);
    void* pName1 =
        fn_802AADEC(lbl_804BF918, lbl_8038EF38 + 0x41, lbl_804C4900[modelNum]);
    void* pName2 =
        fn_802AADEC(lbl_804BF918, lbl_8038EF38 + 0x52, lbl_804C4900[modelNum]);

    fn_80290778(pObj->mpNodes[0], pArg2, arg3, pObj->mAnmHandle, pName0, 0, 0,
                1, 0, 0);
    if (modelNum != 0) {
        fn_80290588(pObj->mpNodes[0], pObj->mAnmHandle, 0, pName0, 1);
    }
    pObj->mpNodes[0]->mpModel->unk4 = lbl_804C3F79;

    if (modelNum != 0) {
        pObj->mpNodes[2] = new RPGolMapObjBase();
        fn_80290778(pObj->mpNodes[2], pArg2, arg3, pObj->mAnmHandle, pName2, 1, 0,
                    1, 0, 0);
        fn_80290588(pObj->mpNodes[2], pObj->mAnmHandle, 3, pName2, 1);
        pObj->mpNodes[2]->mpModel->unk4 = lbl_804C3F7C;
    }

    if (modelNum != 0) {
        pObj->mpNodes[1] = new RPGolMapObjBase();
        fn_80290778(pObj->mpNodes[1], pArg2, arg3, pObj->mAnmHandle, pName1, 1, 0,
                    1, 0, 0);
        fn_80290588(pObj->mpNodes[1], pObj->mAnmHandle, 3, pName1, 1);
        pObj->mpNodes[1]->mpModel->unk4 = lbl_804C3F78;
    }

    fn_80290778(pObj->mpNodes[3], pArg2, arg3, pObj->mAnmHandle, pName0, 0, 1,
                1, 0, 0);
    if (modelNum != 0) {
        fn_80290588(pObj->mpNodes[3], pObj->mAnmHandle, 0, pName0, 1);
    } else {
        nw4r::math::VEC3 vec(0.0f, 100.0f, 0.0f);
        nw4r::math::VEC3 out;
        fn_802A6504(&out.x, pObj->mpNodes[3]->mpUnk4C, &vec.x);
        *pObj->mpNodes[3]->mpUnk4C = out;
        fn_802904BC(pObj->mpNodes[3]);
    }

    if (modelNum != 0) {
        pObj->mpNodes[4] = new RPGolMapObjBase();
        fn_80290778(pObj->mpNodes[4], pArg2, arg3, pObj->mAnmHandle, pName2, 0, 1,
                    1, 0, 0);
        fn_80290588(pObj->mpNodes[4], pObj->mAnmHandle, 3, pName2, 1);
    }

    pObj->mModelNum = modelNum;
}

/**
 * @brief Calculates and enters this object's models
 *
 * @param pObj Object
 * @param flag Whether to skip the secondary models
 */
extern "C" void fn_802B701C(RPGolMapObjMato* pObj, int flag) {
    fn_802902CC(pObj->mpNodes[0]);
    if (flag == 0) {
        fn_802902CC(pObj->mpNodes[3]);
    }
    if (pObj->mModelNum != 0) {
        fn_802902CC(pObj->mpNodes[2]);
        if (flag == 0) {
            fn_802902CC(pObj->mpNodes[4]);
        }
        fn_802902CC(pObj->mpNodes[1]);
    }
}

/**
 * @brief Updates this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_802B6F30(RPGolMapObjMato* pObj) {
    if (pObj->mModelNum != 0) {
        fn_80290580(pObj->mpNodes[0]);
        fn_80290580(pObj->mpNodes[2]);
        fn_80290580(pObj->mpNodes[1]);
        fn_80290580(pObj->mpNodes[3]);
        fn_80290580(pObj->mpNodes[4]);
        f32 frame =
            pObj->mpNodes[0]->mpModel->GetModelAnm()->GetFrame(
                RPGrpModelAnm::Anm_Chr, 0);
        RPGrpModelResManager::GetCurrent()->GetResultTransform(
            pObj->mAnmHandle, lbl_803C81D8[pObj->mModelNum], 0, frame,
            &pObj->mMtx, NULL, NULL, NULL);
    }
}

/**
 * @brief Gets the position of this object's first model
 *
 * @param pObj Object
 */
extern "C" nw4r::math::VEC3* fn_802B6F24(RPGolMapObjMato* pObj) {
    return pObj->mpNodes[0]->mpUnk4C;
}

/**
 * @brief Finds the cup ring that holds a point and returns its direction
 *
 * @param pObj Object
 * @param pIn Input position
 * @param pOut Direction of the found point
 * @param pOutDist Distance or height of the found point
 * @param pOutType Type of the found ring (0 when the point is inside)
 * @param pOutPos Position of the point in model space
 * @param frame Animation frame
 * @return Whether a ring was found
 */
// TODO(fork): 98.57% registers: i and pEntry swap r6/r7 in the found loop
// (retail keeps pEntry in r6, i in r7); every instruction otherwise matches.
extern "C" BOOL fn_802B6C40(RPGolMapObjMato* pObj, const nw4r::math::VEC3* pIn,
                            nw4r::math::VEC3* pOut, f32* pOutDist,
                            u32* pOutType, nw4r::math::VEC3* pOutPos,
                            f32 frame) {
    nw4r::math::VEC3 pos;
    fn_80296E30(&pos, pIn, pObj->mpNodes[0]->mpUnk4C);

    RPGolMapObjBase* pNode = pObj->mpNodes[0];
    f32 scaleX = pNode->mScale.x;
    f32 scaleY = pNode->mScale.y;
    EGG::Matrix34f mtx;
    Mtx inv;

    if (pObj->mModelNum != 0) {
        f32 anmFrame =
            pNode->mpModel->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Chr, 0);
        RPGrpModelResManager::GetCurrent()->GetResultTransform(
            pObj->mAnmHandle, lbl_803C81D8[pObj->mModelNum], 0, anmFrame,
            &mtx, NULL, NULL, NULL);
        PSMTXInverse((const f32(*)[4])&mtx, inv);
        PSMTXMultVec(inv, (const Vec*)&pos, (Vec*)&pos);
        *pOutPos = pos;
    }

    BOOL found = FALSE;
    f32 height = lbl_804BF940 * scaleY + frame - pos.y;
    if (height < 0.0f) {
        return FALSE;
    }

    nw4r::math::VEC2 v(pos.x, pos.z);
    f32 radius = nw4r::math::VEC2Len(&v);

    for (int i = 0; i < 4; i++) {
        const u32* pEntry = &lbl_8038EEF8[pObj->mModelNum * 4];
        if (pEntry[i] == 0) {
            break;
        }
        f32 f = scaleX * lbl_804A92C0[i] - radius;
        if (f > 0.0f) {
            BOOL isLast = i == 3 || pEntry[i + 1] == 0;
            if (isLast && height > f) {
                pos.y = 0.0f;
                fn_8029605C(&pos, pOut);
                *pOutDist = f;
                *pOutType = 0;
            } else {
                pOut->x = 0.0f;
            pOut->y = 1.0f;
            pOut->z = 0.0f;
                *pOutDist = height;
                *pOutType = lbl_8038EEF8[pObj->mModelNum * 4 + i];
            }
            found = TRUE;
            break;
        }
    }

    if (!found) {
        return FALSE;
    }
    if (pObj->mModelNum != 0) {
        nw4r::math::VEC3TransformNormal(pOut, &mtx, pOut);
    }
    return TRUE;
}

/**
 * @brief Transforms a vector with this object's matrix and adds its position
 *
 * @param pObj Object
 * @param pIn Input vector
 * @param pOut Output vector
 */
extern "C" void fn_802B6BD0(RPGolMapObjMato* pObj, const nw4r::math::VEC3* pIn,
                           nw4r::math::VEC3* pOut) {
    if (pObj->mModelNum != 0) {
        nw4r::math::VEC3Transform(pOut, &pObj->mMtx, pIn);
        nw4r::math::VEC3* pOffset = pObj->mpNodes[0]->mpUnk4C;
        nw4r::math::VEC3Add(pOut, pOut, pOffset);
    }
}
