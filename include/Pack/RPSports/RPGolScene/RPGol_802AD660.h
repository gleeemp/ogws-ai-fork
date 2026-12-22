#ifndef RP_GOL_802AD660_H
#define RP_GOL_802AD660_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

//! @addtogroup rp_gol_scene
//! @{

//! Head of the debug stub objects RPGol_802AD660.cpp destroys: the
//! RP_DEBUG_STUB_1 base they all have at +0x0. Its destructor reaches that base
//! through this class, which is the one form that passes a zero free flag to
//! RP_DEBUG_STUB_1 (a written destructor call passes -1).
//! fabricated: name only; the object at +0x0 is the RP_DEBUG_STUB_1 base.
class RPGolStubHead : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolStubHead() {}
};

//! Sub-object the stub objects below hold at +0x4 and up: 0x14 bytes, two
//! virtuals, and a deleting destructor that fn_802AB32C
//! (RPGol_802AAF88.cpp) implements.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStubObj : public RP_DEBUG_STUB_1 {
public:
    char unk04[0x14 - 0x4]; // at 0x4
};

//! Stub object whose deleting destructor is fn_802ADAC8: five RPGolStubObj
//! members from +0x4 on, vtable lbl_803C7F38.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStub5 : public RPGolStubHead {
public:
    RPGolStubObj m04; // at 0x4
    RPGolStubObj m18; // at 0x18
    RPGolStubObj m2C; // at 0x2C
    RPGolStubObj m40; // at 0x40
    RPGolStubObj m54; // at 0x54
};

//! Stub object whose deleting destructor is fn_802AD6D8: eight RPGolStubObj
//! members from +0x4 on, vtable lbl_803C7F08.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStub8A : public RPGolStubHead {
public:
    RPGolStubObj m04; // at 0x4
    RPGolStubObj m18; // at 0x18
    RPGolStubObj m2C; // at 0x2C
    RPGolStubObj m40; // at 0x40
    RPGolStubObj m54; // at 0x54
    RPGolStubObj m68; // at 0x68
    RPGolStubObj m7C; // at 0x7C
    RPGolStubObj m90; // at 0x90
};

//! Stub object whose deleting destructor is fn_802AD7BC: the same eight
//! RPGolStubObj members as RPGolStub8A, vtable lbl_803C7F14.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStub8B : public RPGolStubHead {
public:
    RPGolStubObj m04; // at 0x4
    RPGolStubObj m18; // at 0x18
    RPGolStubObj m2C; // at 0x2C
    RPGolStubObj m40; // at 0x40
    RPGolStubObj m54; // at 0x54
    RPGolStubObj m68; // at 0x68
    RPGolStubObj m7C; // at 0x7C
    RPGolStubObj m90; // at 0x90
};

//! Stub object whose deleting destructor is fn_802AD8A0: eleven RPGolStubObj
//! members up to +0xCC, vtable lbl_803C7F20.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStub11A : public RPGolStubHead {
public:
    RPGolStubObj m04; // at 0x4
    RPGolStubObj m18; // at 0x18
    RPGolStubObj m2C; // at 0x2C
    RPGolStubObj m40; // at 0x40
    RPGolStubObj m54; // at 0x54
    RPGolStubObj m68; // at 0x68
    RPGolStubObj m7C; // at 0x7C
    RPGolStubObj m90; // at 0x90
    RPGolStubObj mA4; // at 0xA4
    RPGolStubObj mB8; // at 0xB8
    RPGolStubObj mCC; // at 0xCC
};

//! Stub object whose deleting destructor is fn_802AD9B4: the same eleven
//! RPGolStubObj members as RPGolStub11A, vtable lbl_803C7F2C.
//! fabricated: name and body; the class itself is unnamed in the binary.
class RPGolStub11B : public RPGolStubHead {
public:
    RPGolStubObj m04; // at 0x4
    RPGolStubObj m18; // at 0x18
    RPGolStubObj m2C; // at 0x2C
    RPGolStubObj m40; // at 0x40
    RPGolStubObj m54; // at 0x54
    RPGolStubObj m68; // at 0x68
    RPGolStubObj m7C; // at 0x7C
    RPGolStubObj m90; // at 0x90
    RPGolStubObj mA4; // at 0xA4
    RPGolStubObj mB8; // at 0xB8
    RPGolStubObj mCC; // at 0xCC
};

//! @}

#endif
