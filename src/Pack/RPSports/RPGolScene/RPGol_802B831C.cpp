#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" {
void fn_8029484C(void* pRoot);
void fn_80295768(void* pMtx, f32 angle);
void fn_8029BE8C(void* pObj);
void* fn_8029C0A0(void* pObj);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
}

// Declarations of data defined in other units
extern "C" {
void* lbl_804BF870;
f32 lbl_804C4968;
f32 lbl_804C496C;
f32 lbl_804C4970;
f32 lbl_804C4974;
f32 lbl_804C4978;
f32 lbl_804C497C;
f32 lbl_804C4980;
f32 lbl_804C4984;
f32 lbl_804C4988;
u32 lbl_803C8360[];
u32 lbl_803C8380[];
}

/**
 * @brief Object handing the camera angle over to this unit
 */
struct Unk804BF870Target {
    u8 pad_00[0x24];  // at 0x0
    f32 field_0x24;   // at 0x24
};

/**
 * @brief Root of the object handing the camera angle over to this unit
 */
struct Unk804BF870 {
    u8 pad_00[0x14];             // at 0x0
    Unk804BF870Target* pTarget;  // at 0x14
};

/**
 * @brief Camera object operated on by this unit
 */
struct Unk802B831C {
    u32* pVtbl;             // at 0x0
    u32 field_0x04;         // at 0x4
    f32 mtx[4][3];          // at 0x8
    f32 field_0x38;         // at 0x38
    nw4r::math::VEC3* pRow; // at 0x3C
    nw4r::math::VEC3* pPos; // at 0x40
};

/**
 * @brief Empty virtual function of the camera object
 */
extern "C" void fn_802B831C() {}

// TODO(fork): 96.25% registers: retail keeps pPos in r5 and pObj in r4 (a dead
// copy), and the three stores use r5; register allocation only.
/**
 * @brief Places the camera behind the object it follows
 *
 * @param pObj Camera object
 */
extern "C" void fn_802B8320(Unk802B831C* pObj) {
    Unk804BF870* pRoot = (Unk804BF870*)lbl_804BF870;
    nw4r::math::VEC3 offset;
    nw4r::math::VEC3* pRow;
    nw4r::math::VEC3* pPos;

    pRoot->pTarget->field_0x24 = -40.0f;

    fn_80295768(pObj->pRow, -0.4886922f);

    pPos = pObj->pPos;
    pRow = pObj->pRow;

    offset.x = 0.0f;
    offset.y = 30.0f;
    offset.z = 0.0f;

    pPos->x = offset.x;
    pPos->y = offset.y;
    pPos->z = offset.z;

    pPos->x = offset.x + pRow[2].x * 120.0f;
    pPos->y = offset.y + pRow[2].y * 120.0f;
    pPos->z = offset.z + pRow[2].z * 120.0f;

    pObj->field_0x38 = 20.0f;

    fn_8029484C(lbl_804BF870);
    fn_8029BE8C(pObj);
}

/**
 * @brief Constructor
 *
 * @param pObj Camera object
 * @return Camera object
 */
extern "C" Unk802B831C* fn_802B83D0(Unk802B831C* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x04 = 8;
    pObj->pVtbl = lbl_803C8360;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified camera object
 *
 * @param pObj Camera object
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802B8414(Unk802B831C* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty virtual function of the second camera object
 */
extern "C" void fn_802B8474() {}

/**
 * @brief Constructor of the second camera object
 *
 * @param pObj Camera object
 * @return Camera object
 */
extern "C" Unk802B831C* fn_802B8478(Unk802B831C* pObj) {
    f32* pRow;
    f32* pPos;

    fn_8029C0A0(pObj);

    pObj->field_0x04 = 7;
    pObj->pVtbl = lbl_803C8380;

    pRow = (f32*)pObj->pRow;
    pRow[0] = 1.0f;
    pRow[1] = 0.0f;
    pRow[2] = 0.0f;
    pRow[3] = 0.0f;
    pRow[4] = 1.0f;
    pRow[5] = 0.0f;
    pRow[6] = 0.0f;
    pRow[7] = 0.0f;
    pRow[8] = 1.0f;

    pPos = (f32*)pObj->pPos;
    pPos[0] = 0.0f;
    pPos[1] = 0.0f;
    pPos[2] = 100.0f;

    fn_8029BE8C(pObj);

    return pObj;
}

/**
 * @brief Destroys and optionally frees the second camera object
 *
 * @param pObj Camera object
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802B8508(Unk802B831C* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
