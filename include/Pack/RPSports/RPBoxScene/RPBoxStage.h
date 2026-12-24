#ifndef RP_SPORTS_BOX_STAGE_H
#define RP_SPORTS_BOX_STAGE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
class RPGrpCaptureTexture;
class RPGrpModel;
struct Unk802E5B24Obj;
struct Unk80311040Owner;

/**
 * @brief Control point of a stage pair with its bounding box
 *
 * fn_802DE868 projects the point onto the pair's axes and grows these boxes
 * with the intersection it finds.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class RPBoxStageEntry {
public:
    RPBoxStageEntry();
    ~RPBoxStageEntry();

    nw4r::math::VEC3 mPos;   // at 0x0
    nw4r::math::VEC3 mUnk0C; // at 0xC
    nw4r::math::VEC3 mMin;   // at 0x18
    nw4r::math::VEC3 mMax;   // at 0x24

    /**
     * @brief Adds an acceleration to the velocity
     *
     * @param rAccel Acceleration
     * @param dt Time step
     */
    void Accelerate(const nw4r::math::VEC3& rAccel, f32 dt) { // fabricated
        mUnk0C.x += rAccel.x * dt;
        mUnk0C.y += rAccel.y * dt;
        mUnk0C.z += rAccel.z * dt;
    }

    /**
     * @brief Moves the point by its velocity
     *
     * @param dt Time step
     */
    void Move(f32 dt) { // fabricated
        mPos.x += mUnk0C.x * dt;
        mPos.y += mUnk0C.y * dt;
        mPos.z += mUnk0C.z * dt;
    }

    /**
     * @brief Grows the bounding box with the position
     *
     * @param rPos Position to include
     */
    void Add(const nw4r::math::VEC3& rPos) {
        f32 z = rPos.z;
        f32 y = rPos.y;
        f32 x = rPos.x;

        if (x < mMin.x) {
            mMin.x = x;
        } else if (x > mMax.x) {
            mMax.x = x;
        }

        if (y < mMin.y) {
            mMin.y = y;
        } else if (y > mMax.y) {
            mMax.y = y;
        }

        if (z < mMin.z) {
            mMin.z = z;
        } else if (z > mMax.z) {
            mMax.z = z;
        }
    }
};

extern RPBoxBallModelList* lbl_804BF6B8;
extern f32 lbl_804BDC30;

/**
 * @brief Element of the four-entry array at 0x38 of RPBoxStage
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class RPBoxStagePair : public IRPGrpModelCallback {
public:
    /**
     * @brief Constructor
     *
     * @param index Rope index
     */
    RPBoxStagePair(u8 index) DECOMP_DONT_INLINE;

    /**
     * @brief Destructor
     */
    virtual ~RPBoxStagePair(); // at 0x8

    virtual void EditWorldMtx(RPGrpModel* pModel); // at 0x14

    /**
     * @brief Calculates the pair's models and appends them to the global list
     */
    void AppendModels() { // fabricated
        for (int i = 0; i < 2; i++) {
            mpModels[i]->Calc();
            lbl_804BF6B8->Append(mpModels[i]);
        }
    }

    /**
     * @brief Pushes the inner control points along their box centers, with a
     * small pull against the pair's normal
     *
     * @param pull Weight of the normal against gravity
     * @param rate Weight of the result added to each point's velocity
     */
    void UpdateEntries(f32 pull, f32 rate) { // fabricated
        nw4r::math::VEC3 cross;
        PSVECCrossProduct(mAxisX, mAxisZ, cross);

        for (int j = 1; j < 8; j++) {
            nw4r::math::VEC3 sum;
            sum.x = mEntries[j].mMin.x + mEntries[j].mMax.x;
            sum.y = mEntries[j].mMin.y + mEntries[j].mMax.y;
            sum.z = mEntries[j].mMin.z + mEntries[j].mMax.z;

            if (PSVECMag(sum) > 0.0f) {
                nw4r::math::VEC3Add(&mEntries[j].mPos, &mEntries[j].mPos, &sum);

                f32 scale = pull * lbl_804BDC30;

                sum.x += cross.x * scale;
                sum.y += cross.y * scale;
                sum.z += cross.z * scale;

                mEntries[j].mUnk0C.x += sum.x * rate;
                mEntries[j].mUnk0C.y += sum.y * rate;
                mEntries[j].mUnk0C.z += sum.z * rate;
            }
        }
    }

    u8 mIndex;                   // at 0x4
    RPGrpModel* mpModels[2];     // at 0x8
    RPBoxStageEntry mEntries[9]; // at 0x10
    nw4r::math::VEC3 mAxisX;     // at 0x1C0
    nw4r::math::VEC3 mAxisZ;     // at 0x1CC
};

/**
 * @brief Object at 0x8C of RPBoxStage
 *
 * fn_802E0364 writes the position at 0x8 and fn_802E02E8 calls the third
 * virtual of the vtable at 0x5C (this class declares no member before it, so
 * MWCC puts the vtable pointer where the slot at 0x10 ends up).
 *
 * TODO(fork): placeholder name, and placeholder slot names: the class is not
 * named in symbols.txt and only the slot at 0x10 is known to be called.
 */
class RPBoxStageObject {
public:
    u8 mFlags;                // at 0x0
    u8 unk1;                  // at 0x1
    char unk2[0x4 - 0x2];     // at 0x2
    s32 unk4;                 // at 0x4
    nw4r::math::VEC3 mPos;    // at 0x8
    nw4r::math::VEC3 mScale;  // at 0x14
    s32 unk20;                // at 0x20
    char unk24[0x44 - 0x24];  // at 0x24
    f32 unk44;                // at 0x44
    f32 unk48;                // at 0x48
    f32 unk4C;                // at 0x4C
    char unk50[0x5C - 0x50];  // at 0x50

    //! Moves the object
    void SetPos(const nw4r::math::VEC3& rPos) { // fabricated
        mPos = rPos;
    }

    virtual void VF_0x8();  // at 0x8
    virtual void VF_0xC();  // at 0xC
    virtual void VF_0x10(); // at 0x10
};

/**
 * @brief Boxing stage (vtable lbl_803C8DD0)
 *
 * TODO(fork): lbl_803C8DD0 is UnkBoxer's table, so this class is a view of
 * the boxer. The object UnkBoxer::UnkBoxer constructs; UnkBoxer::unk0C fills the four pairs at 0x38
 * and the parts at 0x1C..0x30, and fn_802DF8D8, fn_802DFA50 and fn_802DFB30
 * drive their flag words.
 *
 * TODO(fork): the name comes from the unit's own file name in splits.txt; no
 * symbol proves a class of this name. The vtable's seven slots after the
 * destructor (fn_802DD558 at 0xC to fn_802DC510 at 0x24) are not declared
 * yet, so the interface of this class is open naming work.
 */
class RPBoxStage : public RP_DEBUG_STUB_1 {
public:
    char unk4[0xC - 0x4];                   // at 0x4
    u16 mFlags;                             // at 0xC
    char unkE[0x18 - 0xE];                  // at 0xE
    RPGrpModel* mpModels[8];                // at 0x18
    RPBoxStagePair* mpPair[4];              // at 0x38
    char unk48[0x4C - 0x48];                // at 0x48
    nw4r::math::VEC3 mCorners[4];           // at 0x4C
    char unk7C[0x88 - 0x7C];                // at 0x7C
    u32 mMode;                              // at 0x88
    RPBoxStageObject* mpObject;             // at 0x8C
    RPBoxStageObject* mpObjects[5];         // at 0x90
    RPGrpCaptureTexture* mpCaptureTexture;  // at 0xA4
    u8 mUnkA8;                              // at 0xA8
    char unkA9[0xB4 - 0xA9];                // at 0xA9
    Unk80311040Owner* mpB4;                 // at 0xB4
    IRPGrpModelCallback* mpB8;             // at 0xB8
    Unk802E5B24Obj* mpBC;                   // at 0xBC

    virtual ~RPBoxStage(); // at 0x8
};

/**
 * @brief Object fn_802E0C58 constructs (vtable lbl_803C9100)
 *
 * fn_802E0C58 stores lbl_803C9168 at 0xC8, the vtable of a second base this
 * unit does not describe (its destructor is fn_802E0CEC).
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk802E0C58Obj : public RP_DEBUG_STUB_1 {
public:
    char unk4[0x18 - 0x4];                   // at 0x4
    RPGrpModel* mpModels[7];                 // at 0x18
    RPGrpModel* mpExtraModel;                // at 0x34
    RPBoxStagePair* mpPair[4];              // at 0x38
    u16 mHandles[2];                         // at 0x48
    char unk4C[0x88 - 0x4C];                 // at 0x4C
    u32 mMode;                               // at 0x88
    RPBoxStageObject* mpObject;              // at 0x8C
    RPBoxStageObject* mpObjects[5];          // at 0x90
    RPGrpCaptureTexture* mpCaptureTexture;   // at 0xA4
    u8 mUnkA8;                               // at 0xA8
    char unkA9[0xAC - 0xA9];                 // at 0xA9
    RPUtlStateBase<ERPBoxState> mState;      // at 0xAC
    void* mpVtbl;                            // at 0xC8
    u8 mUnkCC;                               // at 0xCC
    char unkCD[0x3];                         // at 0xCD
    f32 mUnkD0;                              // at 0xD0

    virtual ~Unk802E0C58Obj(); // at 0x8
};

//! @}

#endif
