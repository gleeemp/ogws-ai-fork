#ifndef RP_UTILITY_UNK_803C1910_H
#define RP_UTILITY_UNK_803C1910_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpDrawObject.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <egg/math/eggVector.h>

// Forward declarations
class RPGrpModel;

//! @addtogroup rp_utility
//! @{

/**
 * @brief Object that owns one model and drives its world matrix from three axis
 * vectors and a translation (0x60 bytes, three bases)
 *
 * Evidence: its constructor stores the three base vtables (at 0x0, 0x4 and 0xC) and
 * sets the vectors to zero, the X axis (0x4C) to (1, 0, 0), the Y axis (0x40) to
 * (0, 1, 0), the Z axis (0x34) to (0, 0, 1) and the float at 0x58 to 1; its update
 * packs the axes and the translation into a MTX34 for the model's scene object, then
 * sets the model's scale from the float at 0x58 (clamped to 0.001) and runs the
 * model's UpdateFrame, Calc and Entry.
 *
 * The base layout is the one IRPGrpDrawObject records (its mpNext sits at 0x8, its
 * vtable pointer at 0xC), so the derived members start at 0x10.
 *
 * TODO(fork): placeholder name, taken from the vtable label. No string or symbol
 * carries the class's name. The field names describe the code, not the game.
 */
class Unk803C1910 : public RP_DEBUG_STUB_1, public IRPSysHostIOSocket, public IRPGrpDrawObject {
public:
    Unk803C1910();
    virtual EGG::Vector3f& GetPos() {
        return mPos;
    }
    virtual void SetPos(const EGG::Vector3f& rV) {
        mPos = rV;
    }
    virtual EGG::Vector3f& GetVec1C() {
        return mVec1C;
    }
    virtual void SetVec1C(const EGG::Vector3f& rV) {
        mVec1C = rV;
    }
    virtual EGG::Vector3f& GetVec28() {
        return mVec28;
    }
    virtual void SetVec28(const EGG::Vector3f& rV) {
        mVec28 = rV;
    }
    virtual EGG::Vector3f& GetAxisZ() {
        return mAxisZ;
    }
    virtual void SetAxisZ(const EGG::Vector3f& rV) {
        mAxisZ = rV;
    }
    virtual EGG::Vector3f& GetAxisY() {
        return mAxisY;
    }
    virtual void SetAxisY(const EGG::Vector3f& rV) {
        mAxisY = rV;
    }
    virtual EGG::Vector3f& GetAxisX() {
        return mAxisX;
    }
    virtual void SetAxisX(const EGG::Vector3f& rV) {
        mAxisX = rV;
    }
    virtual f32 GetScale() {
        return mScale;
    }
    virtual void SetScale(f32 scale) {
        mScale = scale;
    }
    virtual RPGrpModel* GetModel() {
        return mpModel;
    }
    virtual void SetModel(RPGrpModel* pModel) {
        mpModel = pModel;
    }

    virtual void Update(); // at 0x74

    EGG::Vector3f mPos;     // at 0x10
    EGG::Vector3f mVec1C;   // at 0x1C
    EGG::Vector3f mVec28;   // at 0x28
    EGG::Vector3f mAxisZ;   // at 0x34
    EGG::Vector3f mAxisY;   // at 0x40
    EGG::Vector3f mAxisX;   // at 0x4C
    f32 mScale;                // at 0x58
    RPGrpModel* mpModel;       // at 0x5C
};

//! @}

#endif
