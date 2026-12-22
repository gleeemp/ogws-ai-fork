#ifndef RP_GOL_MAP_OBJ_MATO_H
#define RP_GOL_MAP_OBJ_MATO_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

#include <egg/math/eggMatrix.h>
#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (the target cup)
 *
 * fabricated: name taken from the unit this class's constructor and update
 * functions live in; the class itself is unnamed in the binary (constructor
 * __ct__15RPGolMapObjMatoFv, vtable
 * __vt__15RPGolMapObjMato).
 * Evidence for the layout: the constructor allocates two models and stores
 * them in the node array at 0x4 and 0x10 and clears the other three entries;
 * fn_802B6F30 walks the five entries, reads the model count at 0x18, the
 * animation resource handle at 0x1C and passes 0x20 as the matrix the
 * animation transform is written into; the field manager stores these
 * objects 0x50 bytes apart.
 *
 * The destructor is the only slot the class overrides. The
 * retail vtable object's last word is a zero that no declared virtual accounts
 * for, so it keeps its binary contents (config/RSPE01_01/symbols.txt) and only
 * the constructor and the destructor are C++ here.
 */
class RPGolMapObjMato : public RPGolStubHead {
public:
    RPGolMapObjMato();
    virtual ~RPGolMapObjMato() {} // at 0x8

    RPGolMapObjBase* mpNodes[5]; // at 0x4 (the 0x50 block each call builds)
    s32 mModelNum;               // at 0x18
    RPGrpHandle mAnmHandle;      // at 0x1C
    u8 unk1E[0x20 - 0x1E];
    EGG::Matrix34f mMtx; // at 0x20
};

//! @}

#endif
