#ifndef RP_BSB_80264194_H
#define RP_BSB_80264194_H
#include <Pack/types_pack.h>

// Forward declarations
struct RPBsbField;
struct Unk80260314Obj;

/**
 * @brief Object managed by RPBsb_80264194.cpp
 */
struct Unk80264194 {
    void* mpVtbl;                 // at 0x0
    s32 mState;                   // at 0x4
    s32 m08;                      // at 0x8
    s32 mIndex;                   // at 0xC
    f32 m10;                      // at 0x10
    RPBsbField* mp14;             // at 0x14 (source of the copies)
    RPBsbField* mp18;             // at 0x18
    RPBsbField* mp1C;             // at 0x1C
    Unk80260314Obj* mpModels[9];  // at 0x20
    void* mp44;                   // at 0x44
    s32 m48;                      // at 0x48
    s32 m4C[9];                   // at 0x4C
    s32 m70[9];                   // at 0x70
    s32 m94[9];                   // at 0x94
    f32 mB8;                      // at 0xB8
    f32 mBC;                      // at 0xBC
    f32 mC0;                      // at 0xC0
    f32 mC4;                      // at 0xC4
    f32 mC8;                      // at 0xC8
    f32 mCC;                      // at 0xCC
    f32 mD0;                      // at 0xD0
    f32 mD4;                      // at 0xD4
    f32 mD8;                      // at 0xD8
};

#endif
