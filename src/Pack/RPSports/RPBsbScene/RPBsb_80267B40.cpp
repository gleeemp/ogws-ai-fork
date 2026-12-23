#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

#include <nw4r/math/math_arithmetic.h>
#include <revolution/MTX/vec.h>

// Extern Data
//! @brief Threshold vector of fn_802685B0
extern "C" f32 lbl_804A740C[];

//! @brief Counter compared by fn_80268660
extern "C" s32 lbl_804BE1E4;

//! @brief Counter compared by fn_80268660
extern "C" s32 lbl_804BE1E8;

//! @brief Run difference that decides a close game
extern "C" s32 lbl_804BE1F0;

//! @brief Scale of fn_80268894
extern "C" f32 lbl_804C36E4;

//! @brief Angle of fn_80268894

//! @brief Rotation step of fn_80268894

//! @brief Rotation step of fn_80268894

//! @brief Offset of fn_80268894
f32 lbl_804BE1D0 = 6.0f;
f32 lbl_804BE1D4 = 9.0f;

//! @brief Offset of fn_80268894

//! @brief Offset of fn_80268894
extern "C" f32 lbl_804BE1E0;

// Extern Functions
extern "C" void fn_801BEABC(void* pOut, void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_801BEB18(void* pMtx, void* pVec);
extern "C" Vec fn_801BEC50(void* pA, void* pB);
extern "C" void fn_801BF308(void* pOut, void* pA, void* pMtx);
extern "C" void fn_801C48F4(void* pObj, void* pOther);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80254AD0(Vec* pOut, const RPBsbFieldData* pData);
extern "C" s32 fn_80289ACC(void* pObj);

/**
 * @brief Base whose data puts the vtable pointer of the objects below at 0x28
 */
struct Unk80267B40Pad {
    char pad0[0x28]; // at 0x0
};

/**
 * @brief Object with the vtable pointer at 0x28
 */
class Unk80267B40Vt : public Unk80267B40Pad {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C
    virtual void VF_30(); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(); // at 0x48
    virtual void VF_4C(); // at 0x4C
    virtual void VF_50(); // at 0x50
    virtual void VF_54(); // at 0x54
};

/**
 * @brief Score object the unit holds at 0x180
 *
 * TODO(fork): Unk80265870Score (RPBsb_80265870.h) models the same table, with
 * the two rows of ten counters at 0x14 that fn_80267B40 sums at a 0x28 stride.
 * This view stays local because the two disagree at the end of the table: its
 * rows reach 0x60, which fn_802687FC counts, and it stops at 0x64, which the
 * same function toggles.
 */
struct UnkScore80267B40 {
    char pad0[0x4];
    s32 mCount4;  // at 0x4
    s32 mCount8;  // at 0x8
    s32 mCountC;  // at 0xC
    s32 m10;          // at 0x10
    s32 mRows[2][10]; // at 0x14
    s32 mValue64;     // at 0x64
};

/**
 * @brief Object the unit holds at 0xF0
 */
struct Unk80267B40F0 : Unk80267B40Vt {};

/**
 * @brief Object operated on by the functions in this unit
 *
 * Unk80265870Obj (RPBsb_80265870.h) is the same object: its 0x2C states, 0xEC
 * context, 0xF0 judge, 0x180 score table and 0x188 flags match this view, and
 * that unit's fn_80268660 and SumRow are this file's functions.
 *
 * TODO(fork): still this local view: Unk80265870Obj declares no virtual
 * function, while fn_80268754 calls the slot at 0x0C through the pointer at
 * 0x28, and it carries none of the matrices at 0xF4 and 0x124 or the vectors
 * at 0x154 and 0x160 that fn_80268894 and fn_80268954 reach.
 */
struct Unk80267B40 : Unk80267B40Vt {
    char pad2C[0x4C - 0x2C];
    char m4C;       // at 0x4C
    char pad4D[0xEC - 0x4D];
    Unk80265870Context* mpContext; // at 0xEC
    Unk80267B40F0* mpF0;           // at 0xF0
    f32 mF4[12];    // at 0xF4 (3x4 matrix)
    Vec m124;       // at 0x124
    Vec m130;       // at 0x130
    Vec m13C;       // at 0x13C
    Vec m148;       // at 0x148
    Vec m154;       // at 0x154
    Vec m160;       // at 0x160
    s32 m16C;       // at 0x16C
    u8 m170;        // at 0x170
    u8 m171;        // at 0x171
    u8 m172;        // at 0x172
    char pad173;
    s32 m174;       // at 0x174
    s32 m178;       // at 0x178
    s32 m17C;       // at 0x17C
    UnkScore80267B40* mpScore; // at 0x180
    RPBsbField* mpUnk184;      // at 0x184
    u32 m188;                  // at 0x188
};

extern "C" s32 lbl_804BE1EC;

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802689F0(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Resets the object and its score
 */
extern "C" void fn_80268954(Unk80267B40* pObj) {
    UnkScore80267B40* pScore = pObj->mpScore;
    f32 f0 = lbl_804C36E4;
    s32 zero = 0;

    pObj->m16C = zero;
    pObj->m170 = 0;
    pObj->m171 = 0;
    pObj->m172 = 0;
    pObj->m174 = zero;
    pObj->m160.z = f0;
    pObj->m160.y = f0;
    pObj->m160.x = f0;
    pObj->m188 = zero;
    pObj->m178 = zero;
    pObj->m17C = zero;
    pScore->mCount4 = zero;
    pScore->mCount8 = zero;
    pScore->mCountC = zero;
    pScore->m10 = zero;
    pScore->mRows[0][0] = zero;
    pScore->mRows[0][1] = zero;
    pScore->mRows[0][2] = zero;
    pScore->mRows[0][3] = zero;
    pScore->mRows[0][4] = zero;
    pScore->mRows[0][5] = zero;
    pScore->mRows[0][6] = zero;
    pScore->mRows[0][7] = zero;
    pScore->mRows[0][9] = zero;
    pScore->mRows[1][0] = zero;
    pScore->mRows[1][1] = zero;
    pScore->mRows[1][2] = zero;
    pScore->mRows[1][3] = zero;
    pScore->mRows[1][4] = zero;
    pScore->mRows[1][5] = zero;
    pScore->mRows[1][6] = zero;
    pScore->mRows[1][7] = zero;
    pScore->mRows[1][9] = 1;
    pScore->mValue64 = zero;
    fn_801C4914(pObj);
}

/**
 * @brief Builds a rotation matrix from the position and orientation of the object
 */
extern "C" void fn_80268894(Unk80267B40* pObj, Vec* pPos) {
    Vec v;
    Vec cross;
    pObj->m154 = *pPos;
    v.x = lbl_804BE1E0;
    v.y = 0.5f * (lbl_804BE1D4 + lbl_804BE1D0);
    v.z = lbl_804BE1E0;
    fn_801BEB18(&pObj->mF4, pPos);
    fn_801BEB00(&pObj->mF4, 0.0f, 0.7853982f, 0.0f);
    fn_801BF308(&cross, pPos, &v);
    pObj->mF4[3] = cross.x;
    pObj->mF4[7] = cross.y;
    pObj->mF4[11] = cross.z;
    fn_801BEABC(&pObj->m124, &pObj->mF4);
}

/**
 * @brief Initializes the object and its attached layout
 */
extern "C" void fn_8026884C(Unk80267B40* pObj) {
    fn_801C48F4(pObj, &pObj->m4C);
    pObj->m188 = 0;
    pObj->m170 = 0;
    pObj->m171 = 0;
    pObj->m172 = 0;
    pObj->m174 = 0;
}

/**
 * @brief Clears two score counters
 */
extern "C" void fn_80268838(Unk80267B40* pObj) {
    UnkScore80267B40* pScore = pObj->mpScore;

    pScore->mCount4 = 0;
    pScore->mCount8 = 0;
}

/**
 * @brief Toggles a score state
 */
extern "C" void fn_802687FC(Unk80267B40* pObj) {
    UnkScore80267B40* pScore = pObj->mpScore;

    if (pScore->mValue64 == 1) {
        pScore->mRows[1][9]++;
    }
    pScore->mValue64 ^= 1;
    pScore->mCount4 = 0;
    pScore->mCount8 = 0;
    pScore->mCountC = 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802687F8() {}

/**
 * @brief Updates the virtual objects and the position of the object
 */
extern "C" void fn_80268754(Unk80267B40* pObj) {
    RPBsbFieldData* pData;
    Unk80265870Context* pContext;
    Vec v;

    pContext = pObj->mpContext;
    pData = pContext->mpField->mpData;
    pObj->VF_0C();
    if (pContext->mpUnk10 != NULL && fn_80289ACC(pContext->mpUnk10) != 0) {
        pObj->mpF0->VF_54();
    }
    fn_80254AD0(&v, pData);
    pObj->m160 = v;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80268750() {}

/**
 * @brief Clamps three counters and sets flags when they reach a limit
 */
extern "C" void fn_80268660(Unk80267B40* pObj, s32 arg1, s32 arg2, s32 arg3) {
    UnkScore80267B40* pScore = pObj->mpScore;

    if (arg3 != 0) {
        pScore->mCount4 = 0;
        pScore->mCount8 = 0;
        if (++pScore->mCountC > 3) {
            pScore->mCountC = 3;
        }
        if (lbl_804BE1E4 == pScore->mCountC) {
            pObj->m188 |= 0x40;
        }
    } else if (arg1 != 0) {
        pObj->m188 |= 0x1;
        if (++pScore->mCount4 > 3) {
            pScore->mCount4 = 3;
        }
        if (arg2 == 0 && lbl_804BE1E8 == pScore->mCount4) {
            pObj->m188 |= 0x8;
        }
    } else {
        pObj->m188 |= 0x2;
        if (++pScore->mCount8 > 4) {
            pScore->mCount8 = 4;
        }
        if (pScore->mCount8 == 4) {
            pObj->m188 |= 0x10;
        }
    }
}

/**
 * @brief Tests whether the field's position is inside the unit's box
 *
 * @param pObj Object
 * @param pField Field holding the position
 * @return Whether the position is inside the box
 */
extern "C" s32 fn_802685B0(Unk80267B40* pObj, RPBsbField* pField) {
    Vec v;
    Vec scaled;
    f32 x;
    f32 y;
    f32 z;
    s32 result;

    fn_80254AD0(&v, pField->mpData);
    result = 0;
    scaled = fn_801BEC50(&pObj->m124, &v);
    x = nw4r::math::FAbs(scaled.x) * 2.0f;
    y = nw4r::math::FAbs(scaled.y) * 2.0f;
    z = nw4r::math::FAbs(scaled.z) * 2.0f;

    if (x < lbl_804A740C[0] && y < lbl_804A740C[1] && z < lbl_804A740C[2]) {
        result = 1;
    }

    return result;
}

/**
 * @brief Copies the position of the object's field into a vector
 *
 * @param pOut Destination vector
 * @param pObj Object
 */
extern "C" void fn_802685A4(Vec* pOut, Unk80267B40* pObj) {
    fn_80254AD0(pOut, pObj->mpUnk184->mpData);
}

/**
 * @brief Sums the counters of one row of the score table
 *
 * @param pScore Score table
 * @param row Row index
 * @return Sum of the row
 */
static inline s32 SumRow(const UnkScore80267B40* pScore, s32 row) {
    s32 sum = 0;
    for (s32 i = 1; i <= lbl_804BE1EC; i++) {
        sum += pScore->mRows[row][i - 1];
    }
    return sum;
}

/**
 * @brief Tests whether the score, the score state and the runs decide the game
 *
 * @param pScore Score table
 * @return Whether the game is decided
 */
static inline bool IsGameDecided(UnkScore80267B40* pScore) {
    s32 diffA = SumRow(pScore, 0) - SumRow(pScore, 1);
    s32 diffB = SumRow(pScore, 1) - SumRow(pScore, 0);
    if (pScore->mRows[1][9] < lbl_804BE1EC && pScore->mValue64 == 1) {
        if (diffA >= lbl_804BE1F0) {
            if (lbl_804BE1E4 == pScore->mCountC) {
                return true;
            }
        } else if (diffB >= lbl_804BE1F0) {
            return true;
        }
    }
    return false;
}

extern "C" void fn_80267B40(Unk80267B40* pObj, s32 arg1) {
    UnkScore80267B40* pScore = pObj->mpScore;

    if (SumRow(pScore, arg1) < 99) {
        pScore->mRows[arg1][pScore->mRows[1][9] - 1]++;
    }

    if (IsGameDecided(pObj->mpScore)) {
        pObj->m188 |= 0x60000;
    }

    s32 diff = SumRow(pObj->mpScore, 1) - SumRow(pObj->mpScore, 0);
    if (arg1 == 1 && pObj->mpScore->mRows[1][9] >= lbl_804BE1EC && diff > 0) {
        pObj->m188 |= 0xA0000;
    }
}
