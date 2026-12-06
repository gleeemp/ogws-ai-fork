#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

/**
 * @brief Object operated on by this unit
 */
struct Gol802ADB7CObj {
    u8 pad_00[0xBC]; // at 0x0
    f32 mMtx[4][3];  // at 0xBC
};

/**
 * @brief Adds to this object's value, saturating it at 1.0
 *
 * @param pObj Object
 * @param value Value to add
 */
extern "C" void fn_802ADB7C(u8* pObj, f32 value) {
    f32 result = *(f32*)(pObj + 0xB8) + value;
    *(f32*)(pObj + 0xB8) = (result > 1.0f) ? 1.0f : result;
}

/**
 * @brief Tests a point against this object's plane and returns the contact
 *
 * @param pObj Object
 * @param pVec Point to test
 * @param pOut Contact normal
 * @param pDist Contact distance
 * @return Whether the point touches the plane
 */
extern "C" int fn_802ADBA0(Gol802ADB7CObj* pObj, const Vec* pVec, Vec* pOut,
                          f32* pDist) {
    Mtx mtx;
    Mtx inv;
    Vec vec;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            mtx[i][j] = pObj->mMtx[j][i];
        }
    }

    PSMTXInverse(mtx, inv);
    PSMTXMultVec(inv, pVec, &vec);

    if (vec.z * vec.z > 7.84f) {
        return 0;
    }

    if (vec.y * vec.y > 7.84f) {
        return 0;
    }

    if (vec.x * vec.x > 4.0f) {
        return 0;
    }

    if (vec.x > 0.0f) {
        pOut->x = pObj->mMtx[0][0];
        pOut->y = pObj->mMtx[0][1];
        pOut->z = pObj->mMtx[0][2];
        *pDist = vec.x - 1.0f;
    } else {
        pOut->x = -pObj->mMtx[0][0];
        pOut->y = -pObj->mMtx[0][1];
        pOut->z = -pObj->mMtx[0][2];
        *pDist = -vec.x - 1.0f;
    }

    return 1;
}

// Declarations of data defined in other units
extern "C" f32 lbl_8038EA00[16];
extern "C" f32 lbl_8038EA40[16];
extern "C" f32 lbl_804C4500;

// Declarations of functions defined in other units
extern "C" void fn_802956EC(f32* pMtx, f32 angle);

//! Virtual object reached through this unit's object (fabricated)
class Gol802ADD2CVirt {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void v00();               // at 0x8
    virtual void v01();               // at 0xC
    virtual void v02();               // at 0x10
    virtual void v03();               // at 0x14
    virtual void v04(int, u8, u8);     // at 0x18
    virtual void v05(int, u8, u8);     // at 0x1C
    virtual void v06(int, u8, u8, f32); // at 0x20
    virtual void v07();               // at 0x24
    virtual void v08();               // at 0x28
    virtual void v09();               // at 0x2C
    virtual void v10();               // at 0x30
    virtual void v11();               // at 0x34
    virtual void v12();               // at 0x38
    virtual void v13();               // at 0x3C
    virtual void v14();               // at 0x40
    virtual void v15();               // at 0x44
    virtual void v16();               // at 0x48
    virtual void v17();               // at 0x4C
    virtual void v18();               // at 0x50
    virtual void v19();               // at 0x54
    virtual void v20();               // at 0x58
    virtual void v21(int, u8, f32);    // at 0x5C
};

//! Inner object reached through this unit's object
struct Gol802ADD2CInner {
    u8 pad_00[0x2C];         // at 0x0
    Gol802ADD2CVirt* mp2C;   // at 0x2C
};

//! Object operated on by this unit
struct Gol802ADD2CObj {
    u8 pad_00[0x4];          // at 0x0
    Gol802ADD2CInner* mp04;  // at 0x4
    u8 pad_08[0x40];         // at 0x8
    f32* mp48;               // at 0x48
    u8 pad_4C[0x68];         // at 0x4C
    f32 mB4;                 // at 0xB4
};

/**
 * @brief Sets up the blend weights at the specified index
 *
 * @param pObj Object
 * @param index Table index
 * @param value Angle
 */
extern "C" void fn_802ADD2C(Gol802ADD2CObj* pObj, int index, f32 value) {
    Gol802ADD2CVirt* pVirt = pObj->mp04->mp2C;
    f32 a = lbl_8038EA00[index];
    f32 b = lbl_8038EA40[index];
    f32 w[3];

    if (a < 1.0f) {
        w[1] = a;
        w[0] = 1.0f - a;
        w[2] = 0.0f;
    } else {
        w[0] = 0.0f;
        w[1] = 2.0f - a;
        w[2] = a - 1.0f;
    }

    for (u8 i = 0; i < 3; i++) {
        if (w[i] <= 0.0f) {
            pVirt->v05(0, i, 0);
        } else {
            pVirt->v04(0, i, i);
            pVirt->v06(0, i, 0, w[i]);
        }
        pVirt->v21(0, i, b);
    }

    pVirt->v21(5, 0, lbl_8038EA40[index]);
    fn_802956EC(pObj->mp48, value);
    pObj->mB4 = (f32)index / lbl_804C4500;
}
