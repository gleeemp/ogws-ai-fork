#ifndef RP_GOL_MAP_OBJ_MATO_H
#define RP_GOL_MAP_OBJ_MATO_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <egg/math/eggMatrix.h>
#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

class RPGrpModel;

/**
 * @brief One model instance of a golf map object
 *
 * fabricated: the class has no name in the binary. Its constructor is
 * fn_80290A48 and its deleting destructor fn_80290AE4, both in
 * RPGolMapObjBase.cpp, and its vtable is lbl_803C77E8. The layout is the one
 * the constructor fills: the model at 0x4, a 3x3 rotation at 0xC immediately
 * followed by the translation that is composed with it into a matrix at 0xC,
 * and the two pointers to those blocks at 0x48/0x4C (fn_80290658 writes
 * through them, fn_802904BC reads 0xC..0x38 as one 3x4 matrix).
 */
class RPGolMapObjNode : public RP_DEBUG_STUB_1 {
public:
    RPGrpModel* mpModel;           // at 0x4
    void* mpData;                  // at 0x8
    nw4r::math::MTX33 mRotate;     // at 0xC
    nw4r::math::VEC3 mTranslate;   // at 0x30
    nw4r::math::VEC3 unk3C;        // at 0x3C
    nw4r::math::MTX33* mpRotate;   // at 0x48
    nw4r::math::VEC3* mpTranslate; // at 0x4C
};

/**
 * @brief Golf map object (the target cup)
 *
 * fabricated: name taken from the unit this class's constructor and update
 * functions live in; the class itself is unnamed in the binary (constructor
 * __ct__15RPGolMapObjMatoFv, deleting destructor fn_80291D80, vtable
 * __vt__15RPGolMapObjMato).
 * Evidence for the layout: the constructor allocates two models and stores
 * them in the node array at 0x4 and 0x10 and clears the other three entries;
 * fn_802B6F30 walks the five entries, reads the model count at 0x18, the
 * animation resource handle at 0x1C and passes 0x20 as the matrix the
 * animation transform is written into; the field manager stores these
 * objects 0x50 bytes apart.
 *
 * The destructor is the only slot the class overrides (fn_80291D80). The
 * retail vtable object's last word is a zero that no declared virtual accounts
 * for, so it keeps its binary contents (config/RSPE01_01/symbols.txt) and only
 * the constructor and the destructor are C++ here.
 */
class RPGolMapObjMato : public RP_DEBUG_STUB_1 {
public:
    RPGolMapObjMato();
    virtual ~RPGolMapObjMato(); // at 0x8

    RPGolMapObjNode* mpNodes[5]; // at 0x4
    u32 mModelNum;               // at 0x18
    RPGrpHandle mAnmHandle;      // at 0x1C
    u8 unk1E[0x20 - 0x1E];
    EGG::Matrix34f mMtx; // at 0x20
};

//! @}

#endif
