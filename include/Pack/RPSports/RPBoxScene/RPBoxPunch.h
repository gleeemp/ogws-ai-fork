#ifndef RP_BOX_PUNCH_H
#define RP_BOX_PUNCH_H
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Base of the elements the boxing stage units allocate
 *
 * TODO(fork): placeholder name from the vtable label (0x803C9080, defined by
 * another unit). Only the constructor's stores and the vtable slots are known.
 */
class Unk803C9080 {
public:
    Unk803C9080()
        : mFlags(0), unk1(1), unk4(0) {
        mPos.x = 0.0f;
        mPos.y = 0.0f;
        mPos.z = 0.0f;
        mScale.x = 0.0f;
        mScale.y = 0.0f;
        mScale.z = 0.0f;
        unk24 = unk28 = unk2C = unk30 = unk34 = unk38 = 0.0f;
        unk40 = NULL;
    }

    u8 mFlags;                  // at 0x0
    u8 unk1;                    // at 0x1
    s32 unk4;                   // at 0x4
    nw4r::math::VEC3 mPos;      // at 0x8
    nw4r::math::VEC3 mScale;    // at 0x14
    s32 unk20;                  // at 0x20
    f32 unk24;                  // at 0x24
    f32 unk28;                  // at 0x28
    f32 unk2C;                  // at 0x2C
    f32 unk30;                  // at 0x30
    f32 unk34;                  // at 0x34
    f32 unk38;                  // at 0x38
    char unk3C[0x40 - 0x3C];    // at 0x3C
    void* unk40;                // at 0x40
    f32 unk44;                  // at 0x44
    char unk48[0x5C - 0x48];    // at 0x48

    //! Forgets the pushes collected by the last test
    void ResetPush() { // fabricated
        unk20 = 0;
        unk24 = unk28 = unk2C = unk30 = unk34 = unk38 = 0.0f;
    }

    /**
     * @brief Grows the collected push range with a scaled vector
     *
     * @param rPos Vector to include
     * @param rate Scale applied to it
     */
    void AddPush(const nw4r::math::VEC3& rPos, f32 rate) { // fabricated
        f32 z = rPos.z * rate;
        f32 y = rPos.y * rate;
        f32 x = rPos.x * rate;
        if (x < unk24) {
            unk24 = x;
        } else if (x > unk30) {
            unk30 = x;
        }
        if (y < unk28) {
            unk28 = y;
        } else if (y > unk34) {
            unk34 = y;
        }
        if (z < unk2C) {
            unk2C = z;
        } else if (z > unk38) {
            unk38 = z;
        }
    }

    //! Sets the radius; the size vector follows unless it is fixed
    void SetRadius(f32 radius) {
        unk4 = 1;
        unk44 = radius;
        if (!(mFlags & 1)) {
            mScale.x = mScale.y = mScale.z = radius;
        }
    }

    virtual ~Unk803C9080() {} // at 0x8
    virtual void unk0C();     // at 0xC
    virtual void unk10();     // at 0x10
    virtual void unk14();     // at 0x14
    virtual void unk18();     // at 0x18
    virtual void unk1C();     // at 0x1C
};

/**
 * @brief Data block an element keeps at 0x40
 */
struct Unk803C9CB8Attr {
    u32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u8 unk6;   // at 0x6
    u16 unk8;  // at 0x8
    void* unkC; // at 0xC
};

/**
 * @brief Element of a punch (vtable 0x803C9CB8)
 */
class Unk803C9CB8 : public Unk803C9080 {
public:
    Unk803C9CB8(void* pOwner) : mpOwner(pOwner) {
        Unk803C9CB8Attr* pAttr = new Unk803C9CB8Attr;
        pAttr->unk0 = 0;
        pAttr->unk4 = 0xFF;
        pAttr->unk6 = 7;
        pAttr->unk8 = 0;
        pAttr->unkC = mpOwner;
        unk40 = pAttr;
    }

    virtual ~Unk803C9CB8() {} // at 0x8
    virtual void unk1C() {}   // at 0x1C

    /**
     * @brief Starts the element with the given scale
     */
    void Start(f32 scale) {
        unk4 = 1;
        unk44 = scale;
        if (!(mFlags & 1)) {
            mScale.x = mScale.y = mScale.z = scale;
        }
    }

    void* mpOwner; // at 0x60
};

/**
 * @brief States of one punch
 *
 * TODO(fork): placeholder names.
 */
enum ERPBoxPunchState {
    ERPBoxPunchState_Idle,
    ERPBoxPunchState_1,
    ERPBoxPunchState_2,
    ERPBoxPunchState_3,
    ERPBoxPunchState_4,

    ERPBoxPunchState_ForceS32 = 0x7FFFFFFF
};

/**
 * @brief State of one punch (vtable 0x803C9CD8)
 *
 * TODO(fork): placeholder name from the vtable label.
 */
class Unk803C9CD8 : public RPUtlStateBase<ERPBoxPunchState> {
public:
    Unk803C9CD8();

    virtual ~Unk803C9CD8() {} // at 0x8

    Unk803C9CB8* mpElem;          // at 0x20
    nw4r::math::VEC3 mPos;        // at 0x24
    char unk30[0x4C - 0x30];      // at 0x30
    u8 mIsEnabled;                // at 0x4C
};

/**
 * @brief Gauge that punches empty (vtable 0x803C9CE8)
 *
 * TODO(fork): placeholder name from the vtable label.
 */
class Unk803C9CE8 {
public:
    Unk803C9CE8();

    /**
     * @brief Goes back to the start of the current value
     */
    void Restart() {
        mPrevValue = mValue;
        mState = 0;
    }

    /**
     * @brief Clears the accumulated values and restarts
     */
    void Clear() {
        unk14 = 0.0f;
        unk24 = 0.0f;
        mState = 0;
        unk10 = 0.0f;
        mPrevValue = mValue;
    }

    /**
     * @brief Takes the next recovery step from the per-count tables
     */
    void Recover(const f32* pValueTbl, const f32* pRateTbl) {
        s32 idx = mCount;
        if (idx >= 5) {
            idx = 4;
        }

        f32 value = pValueTbl[idx];

        mPrevValue = 0.0f;
        mValue = 1.0f - value;
        unk10 += value;
        unk14 = 0.0f;
        unk18 = 0.0f;
        mState = 2;
        unk28 += value;
        unk2C = (1.0f - pRateTbl[idx]) / (1.0f - value);
    }

    s32 mState;      // at 0x0
    u8 mCount;       // at 0x4
    u16 unk6;        // at 0x6
    f32 mValue;      // at 0x8
    f32 mPrevValue;  // at 0xC
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    f32 mDamage;     // at 0x20
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C

    virtual ~Unk803C9CE8() {} // vtable after the members
};

/**
 * @brief Gauge that punches spend (vtable 0x803C9D1C)
 *
 * TODO(fork): placeholder name from the vtable label.
 */
class Unk803C9D1C {
public:
    Unk803C9D1C();

    bool IsEmpty() const {
        return mValue <= 0.01f;
    }

    s32 mState;    // at 0x0
    f32 mDelta;    // at 0x4
    f32 mValue;    // at 0x8
    f32 mSpeed;    // at 0xC
    f32 mSpeedSq;  // at 0x10
    u16 mFlags;    // at 0x14

    virtual ~Unk803C9D1C() {} // vtable after the members
};

/**
 * @brief Part of the manager that the punch functions read
 */
struct Unk804BF958PunchInfo {
    char unk0[0x4A]; // at 0x0
    u16 unk4A;       // at 0x4A
};

/**
 * @brief View of the object at lbl_804BF958 used by the punch functions
 */
struct Unk804BF958Punch {
    char unk0[0xB4];             // at 0x0
    Unk804BF958PunchInfo* unkB4; // at 0xB4
};

//! @}

#endif
