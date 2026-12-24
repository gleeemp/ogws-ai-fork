#ifndef RP_BOX_802C7924_H
#define RP_BOX_802C7924_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
struct Unk802C9830_98;
struct Unk802C9830_9C;
struct Unk802C9830_A0;

/**
 * @brief State machine object updated by fn_802C7924
 */
struct Unk802C7924 {
    s32 state;     // at 0x0
    f32 unk4;      // at 0x4
    f32 unk8;      // at 0x8
    f32 unkC;      // at 0xC
    f32 unk10;     // at 0x10
    f32 unk14;     // at 0x14
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 unk1A[0x2]; // at 0x1A
    f32 unk1C;     // at 0x1C
    s8 unk20;      // at 0x20
};

/**
 * @brief Host I/O socket constructed by fn_802C9A24 (vtable at lbl_803C8958)
 */
class Unk802C9B34Socket : public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     */
    Unk802C9B34Socket() {}

    /**
     * @brief Destructor
     */
    virtual ~Unk802C9B34Socket(); // at 0x8

private:
    u8 unk4[0x38 - 0x4]; // at 0x4
};

/**
 * @brief Base of the interface reached through Unk802C9A24Obj::unkC
 */
class Unk802C7BB8Base {
public:
    u8 unk0[0x10]; // at 0x0
};

/**
 * @brief Interface reached through Unk802C9A24Obj::unkC and unk14
 */
class Unk802C7BB8IF : public Unk802C7BB8Base {
public:
    virtual void destroy();                     // at 0x8
    virtual void clear();                       // at 0xC
    virtual void push(void* pValue);            // at 0x10
    virtual void set(u8* pValue, u32 index);    // at 0x14
    virtual void average(void* pOut, u32 count); // at 0x18
    virtual void zero(void* pOut);              // at 0x1C
    virtual nw4r::math::VEC3* GetVec(u32 i);    // at 0x20
};

/**
 * @brief Object constructed by fn_802C9A24 (0xA4 bytes, vtable at 0x40)
 */
struct Unk802C9A24Obj {
    u16 unk0;              // at 0x0
    u8 unk2[0x2];          // at 0x2
    f32 unk4;              // at 0x4
    u8 unk8[0x4];          // at 0x8
    Unk802C7BB8IF* unkC;   // at 0xC
    u8 unk10[0x4];         // at 0x10
    Unk802C7BB8IF* unk14;  // at 0x14
    nw4r::math::VEC3 mPos; // at 0x18
    nw4r::math::VEC3 mPrevPos; // at 0x24
    nw4r::math::VEC3 mDelta;   // at 0x30
    f32 mMag;              // at 0x3C
    void* unk40;           // at 0x40
    u8 unk44;              // at 0x44
    u8 unk45[0x3];         // at 0x45
    u16 unk48;             // at 0x48
    u8 unk4A[0x2];         // at 0x4A
    f32 unk4C;             // at 0x4C
    f32 unk50;             // at 0x50
    f32 unk54;             // at 0x54
    u8 unk58[0x1C];        // at 0x58
    void* unk74;           // at 0x74
    u32 unk78;             // at 0x78
    u16 unk7C;             // at 0x7C
    u8 unk7E[0x2];         // at 0x7E
    u32 unk80;             // at 0x80
    u8 unk84[0x4];         // at 0x84
    s32 unk88;             // at 0x88
    f32 unk8C;             // at 0x8C
    u16 unk90;             // at 0x90
    s16 unk92;             // at 0x92
    s16 unk94;             // at 0x94
    u16 unk96;             // at 0x96
    Unk802C9830_98* unk98; // at 0x98
    Unk802C9830_9C* unk9C; // at 0x9C
    Unk802C9830_A0* unkA0; // at 0xA0
};

/**
 * @brief Base of the host-object interface view, up to its vtable at 0x40
 */
class Unk802C9A24ObjVtBase {
public:
    char unk0[0x40]; // at 0x0
};

/**
 * @brief Virtual interface of Unk802C9A24Obj (vtable at 0x40)
 */
class Unk802C9A24ObjVt : public Unk802C9A24ObjVtBase {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void update(); // at 0x10
    virtual void unk14(); // at 0x14
};

/**
 * @brief Sub-object reached through Unk802C7924Obj::unk418
 */
struct Unk802C9BCC_Sub {
    u8 unk0[0xC];          // at 0x0
    u16 unkC;              // at 0xC
    u8 unkE[0x14 - 0xE];    // at 0xE
    u32 unk14;             // at 0x14
    u8 unk18[0x1A - 0x18];  // at 0x18
    s8 unk1A;              // at 0x1A
    s8 unk1B;              // at 0x1B
    u8 unk1C;              // at 0x1C
    u8 unk1D[0x1E - 0x1D];  // at 0x1D
    u16 unk1E;             // at 0x1E
    u8 unk20[0x54 - 0x20];  // at 0x20
    s32 unk54;             // at 0x54
    u8 unk58[0xB4 - 0x58];  // at 0x58
    void* unkB4;           // at 0xB4
    void* unkB8;           // at 0xB8
    u8 unkBC[0xFC - 0xBC];  // at 0xBC
    void* unkFC;           // at 0xFC
    void* unk100;          // at 0x100
    void* unk104;          // at 0x104
};

/**
 * @brief Entry returned by fn_802C9BCC
 */
class Unk802C9BCC_Entry {
public:
    u8 unk0[0xC]; // at 0x0

    virtual void v0(); // at vtable 0x8
    virtual void v1(); // at vtable 0xC
    virtual void v2(); // at vtable 0x10
};

/**
 * @brief Object holding an entry at +0x10
 */
struct Unk802C9BCC_EntryHolder {
    u8 unk0[0xC];            // at 0x0
    u16 unkC;                // at 0xC
    u8 unkE[0x10 - 0xE];      // at 0xE
    Unk802C9BCC_Entry entry; // at 0x10
};

class Unk803C9718;
class Unk803C9828;

/**
 * @brief Object operated on by this unit (vtable at lbl_803C8970, 0x438+ bytes)
 */
struct Unk802C7924Obj {
    u8 unk0[0x40C];                  // at 0x0
    void* unk40C;                    // at 0x40C
    Unk803C9828* unk410; // at 0x410
    Unk802C9BCC_Sub* unk414;         // at 0x414
    Unk802C9BCC_Sub* unk418;         // at 0x418
    Unk802C9BCC_Sub* unk41C[3];      // at 0x41C
    Unk803C9718* unk428; // at 0x428
    Unk802C9BCC_EntryHolder* unk42C; // at 0x42C
    Unk802C9BCC_EntryHolder* unk430; // at 0x430
    void* unk434;                    // at 0x434
    void* unk438;                    // at 0x438
};

/**
 * @brief State object reached through Unk804BF958_Mgr::unkAC and unkB0
 */
struct Unk804BF958_State {
    s32 unk0;       // at 0x0
    u8 unk4;        // at 0x4
    u8 unk5[0x2];   // at 0x5
    u8 unk7;        // at 0x7
    f32 unk8;       // at 0x8
    u8 unkC[0x10];  // at 0xC
    s32 unk1C;      // at 0x1C
    u8 unk20[0x18]; // at 0x20
    s32 unk38;      // at 0x38
};

/**
 * @brief Manager at lbl_804BF958
 */
struct Unk804BF958_Mgr {
    u8 unk0[0x9C];            // at 0x0
    Unk802C7924Obj* unk9C;    // at 0x9C
    u8 unkA0[0xC];            // at 0xA0
    Unk804BF958_State* unkAC; // at 0xAC
    Unk804BF958_State* unkB0; // at 0xB0
};

//! @}

#endif
