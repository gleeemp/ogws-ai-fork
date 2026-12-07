#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
extern "C" void fn_802D907C(void* p);
extern "C" void fn_802D930C(void* p);
extern "C" void fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801C01C8(void* pArg, void* pData, f32 value);
extern "C" void fn_802DF174(void* p);
extern "C" void fn_801C2A20(void* p);

// Extern Data
extern f32 lbl_804C4F20;
extern const f32 lbl_804C4F34;
extern u8 lbl_803C9100[];
extern u8 lbl_803C9168[];

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DD558 {
    u8 pad00[0x18];  // at 0x00
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    union {
        u32 unk20; // at 0x20
        f32 flt20; // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u8 unk64;        // at 0x64
    u8 pad65[0x23];  // at 0x65
    u32 unk88;       // at 0x88
    void* unk8C;     // at 0x8C
    void* arr90[5];  // at 0x90
    u8 padA4[0x4];   // at 0xA4
    u8 unkA8;        // at 0xA8
};

/**
 * @brief Object built by fn_802E0C58
 */
struct Unk802E0C58 {
    void* vtable;    // at 0x0
    u8 pad04[0x14];  // at 0x4
    u32 unk18;       // at 0x18
    u32 unk1C;       // at 0x1c
    u32 unk20;       // at 0x20
    u32 unk24;       // at 0x24
    u32 unk28;       // at 0x28
    u32 unk2C;       // at 0x2c
    u32 unk30;       // at 0x30
    u32 unk34;       // at 0x34
    u8 pad38[0x70];  // at 0x38
    u8 unkA8;        // at 0xa8
    u32 unkAC;       // at 0xac
    u32 unkB0;       // at 0xb0
    u32 unkB4;       // at 0xb4
    u32 unkB8;       // at 0xb8
    f32 unkBC;       // at 0xbc
    f32 unkC0;       // at 0xc0
    u32 unkC4;       // at 0xc4
    void* unkC8;     // at 0xc8
};

/**
 * @brief Three-dimensional vector
 */
struct Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Chain of globals read by fn_802E0364
 */
struct Unk802E0364_Src {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;      // at 0x138
};

struct Unk802E0364_Mid {
    u8 pad00[0x414];           // at 0x00
    Unk802E0364_Src* unk414;   // at 0x414
};

/**
 * @brief Sub-object holding the vector fn_802E0364 writes
 */
struct Unk802E0364_Dst {
    u8 pad00[0x8]; // at 0x0
    Vec vec;       // at 0x8
};

struct Unk802E0364_Glb {
    u8 pad00[0x9C];           // at 0x00
    Unk802E0364_Mid* unk9C;   // at 0x9C
};

// Extern Data
extern Unk802E0364_Glb* lbl_804BF958;

/**
 * @brief Entry allocated by fn_802DF11C
 */
struct Unk802DF11C_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    u32 unkC;   // at 0xC
};

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE044(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE084(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE0C4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE104() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE108() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE10C() {}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE110(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE150(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE190() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE198(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE1D8() {}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE1DC() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE1E4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE224(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE264() {
    return 1;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE26C() {
    return 1;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE274(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2B4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns two
 */
extern "C" int fn_802DE2F4() {
    return 2;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2FC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE5E4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Calls fn_802D907C on the base object
 */
extern "C" void fn_802DE624(void* p) {
    fn_802D907C((u8*)p - 0x10);
}

/**
 * @brief Calls fn_802D930C on the base object
 */
extern "C" void fn_802DE62C(void* p) {
    fn_802D930C((u8*)p - 0x10);
}

extern "C" void* fn_802DDED0(void* pObj, int freeFlag);

/**
 * @brief Calls fn_802DDED0 on the base object
 */
extern "C" void* fn_802DE634(void* p, int freeFlag) {
    void* (*pDtor)(void*, int) = fn_802DDED0;
    return pDtor((u8*)p - 0x10, freeFlag);
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802DDED0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DF090(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Clears the floating-point fields of the object
 */
extern "C" void fn_802DF0D0(Unk802DD558* pObj) {
    f32 value = lbl_804C4F20;

    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
    pObj->flt20 = value;
    pObj->unk1C = value;
    pObj->unk18 = value;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DF0F0() {}

/**
 * @brief Resets the object
 */
extern "C" void fn_802DF0F4(Unk802DD558* pObj) {
    f32 value = lbl_804C4F20;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Allocates and fills the entry held by the object
 */
extern "C" void fn_802DF11C(Unk802DD558* pObj) {
    Unk802DF11C_Entry* pEntry = (Unk802DF11C_Entry*)::operator new(0x10);

    pEntry->unk0 = 1;
    pEntry->unk4 = 0;
    pEntry->unk6 = pObj->unk64;
    pEntry->unk8 = 0;
    pEntry->unkC = pObj->unk60;
    pObj->unk40 = pEntry;
}

/**
 * @brief Object of fn_802DF8D8
 */
struct Unk802DF8D8_Sub {
    u8 pad0[8]; // at 0x0
    u16 unk8;   // at 0x8
};

struct Unk802DF8D8_Entry {
    u8 pad0[8];                  // at 0x0
    Unk802DF8D8_Sub* unk8;      // at 0x8
    Unk802DF8D8_Sub* unkC;      // at 0xC
};

struct Unk802DF8D8 {
    u8 pad00[0xC];               // at 0x00
    u16 unkC;                    // at 0x0C
    u8 pad0E[0xE];               // at 0x0E
    Unk802DF8D8_Sub* unk1C;      // at 0x1C
    Unk802DF8D8_Sub* unk20;      // at 0x20
    Unk802DF8D8_Sub* unk24;      // at 0x24
    Unk802DF8D8_Sub* unk28;      // at 0x28
    Unk802DF8D8_Sub* unk2C;      // at 0x2C
    Unk802DF8D8_Sub* unk30;      // at 0x30
    u8 pad34[4];                 // at 0x34
    Unk802DF8D8_Entry* arr[4];   // at 0x38
    u8 pad48[0x40];              // at 0x48
    u32 unk88;                   // at 0x88
    u8 pad8C[0x18];              // at 0x8C
    void* unkA4;                 // at 0xA4
};

extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern "C" void Capture__19RPGrpCaptureTextureFi(void* pTexture, s32 format);
extern "C" void fn_802DF590(Unk802DF8D8* pObj);

/**
 * @brief Updates the object's entries and captures the texture when needed
 */
extern "C" void fn_802DF8D8(Unk802DF8D8* pObj) {
    if (!(pObj->unkC & 1)) {
        return;
    }

    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 2 && pObj->unk88 == 0) {
            Unk802DF8D8_Entry* pEntry;

            pObj->unk1C->unk8 &= 0xFFFE;
            pObj->unk20->unk8 &= 0xFFFE;

            pEntry = pObj->arr[0];
            pEntry->unk8->unk8 |= 1;
            pEntry->unkC->unk8 |= 1;
            pEntry = pObj->arr[1];
            pEntry->unk8->unk8 |= 1;
            pEntry->unkC->unk8 |= 1;
            pEntry = pObj->arr[2];
            pEntry->unk8->unk8 |= 1;
            pEntry->unkC->unk8 |= 1;
            pEntry = pObj->arr[3];
            pEntry->unk8->unk8 |= 1;
            pEntry->unkC->unk8 |= 1;

            pObj->unk24->unk8 |= 1;
            pObj->unk28->unk8 |= 1;
            pObj->unk2C->unk8 |= 1;
            pObj->unk30->unk8 |= 1;
        }

        if (lbl_804BDC0C == 3) {
            Capture__19RPGrpCaptureTextureFi(pObj->unkA4, -1);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (lbl_804BDC0C == 2 && pObj->unk88 == 0) {
            fn_802DF590(pObj);
        }
        break;
    }
}

/**
 * @brief Tests bit 2 of field 0xA8
 */
extern "C" u32 fn_802DFA40(Unk802DD558* pObj) {
    return (pObj->unkA8 >> 2) & 1;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DFA4C() {}

/**
 * @brief Sets the flags and value of the entries' sub-objects
 */
struct Unk802DFA50_Flags {
    u16 unk0;   // at 0x0
    u8 pad2[2]; // at 0x2
    f32 unk4;   // at 0x4
};

struct Unk802DFA50_Inner {
    u8 pad00[0x38];          // at 0x00
    Unk802DFA50_Flags* unk38; // at 0x38
};

struct Unk802DFA50_Entry {
    u8 pad00[0x8];           // at 0x00
    Unk802DFA50_Inner* unk8; // at 0x8
    Unk802DFA50_Inner* unkC; // at 0xC
};

struct Unk802DFA50 {
    u8 pad00[0x38];             // at 0x00
    Unk802DFA50_Entry* arr[4]; // at 0x38
    u8 pad48[0x40];             // at 0x48
    u32 unk88;                  // at 0x88
};

extern "C" Unk802DFA50* fn_802DFA50(Unk802DFA50* pObj, f32 value) {
    if (pObj->unk88 != 0) {
        return pObj;
    }

    Unk802DFA50_Entry* pEntry = pObj->arr[0];
    Unk802DFA50_Flags* pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;

    pEntry = pObj->arr[1];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;

    pEntry = pObj->arr[2];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;

    pEntry = pObj->arr[3];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 2;
    pFlags->unk4 = value;

    return pObj;
}

/**
 * @brief Sets the flags and id of the entries' sub-objects
 */
struct Unk802DFB30_Flags {
    u16 unk0;      // at 0x0
    u8 pad2[0x3E]; // at 0x2
    u16 unk40;     // at 0x40
};

struct Unk802DFB30_Inner {
    u8 pad00[0x38];          // at 0x00
    Unk802DFB30_Flags* unk38; // at 0x38
};

struct Unk802DFB30_Entry {
    u8 pad00[0x8];           // at 0x00
    Unk802DFB30_Inner* unk8; // at 0x8
    Unk802DFB30_Inner* unkC; // at 0xC
};

struct Unk802DFB30 {
    u8 pad00[0x38];             // at 0x00
    Unk802DFB30_Entry* arr[4]; // at 0x38
    u8 pad48[0x40];             // at 0x48
    u32 unk88;                  // at 0x88
};

extern "C" Unk802DFB30* fn_802DFB30(Unk802DFB30* pObj, u16 id) {
    if (pObj->unk88 != 0) {
        return pObj;
    }

    Unk802DFB30_Entry* pEntry = pObj->arr[0];
    Unk802DFB30_Flags* pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;

    pEntry = pObj->arr[1];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;

    pEntry = pObj->arr[2];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;

    pEntry = pObj->arr[3];
    pFlags = pEntry->unk8->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;
    pFlags = pEntry->unkC->unk38;
    pFlags->unk0 |= 1;
    pFlags->unk40 = id;

    return pObj;
}

extern "C" void fn_802DFEDC(Unk802DD558* pObj, void* pArg) {
    fn_801C0FF4(pArg, pObj->unk8C, lbl_804C4F34);

    switch (pObj->unk88) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C0FF4(pArg, pObj->arr90[i], lbl_804C4F34);
        }
        break;
    }
}

/**
 * @brief Sets the value of the object's ground and of its five entries
 */
extern "C" void fn_802DFF60(Unk802DD558* pObj, void* pArg) {
    fn_801C01C8(pArg, pObj->unk8C, lbl_804C4F34);

    switch (pObj->unk88) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C01C8(pArg, pObj->arr90[i], lbl_804C4F34);
        }
        break;
    }
}

/**
 * @brief Resets the entries and notifies the manager
 */
struct Unk802E02E8_Mgr {
    u8 pad00[0x5C]; // at 0x00
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

struct Unk802E02E8 {
    u8 pad00[0x38];         // at 0x00
    void* arr38[4];         // at 0x38
    u8 pad48[0x40];         // at 0x48
    u32 unk88;              // at 0x88
    Unk802E02E8_Mgr* unk8C;  // at 0x8C
};

extern "C" void fn_802DEB34(void* p);

extern "C" void fn_802E02E8(Unk802E02E8* pObj) {
    switch (pObj->unk88) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DEB34(pObj->arr38[i]);
        }
        break;
    }

    Unk802E02E8_Mgr* pMgr = (Unk802E02E8_Mgr*)pObj->unk8C;
    pMgr->v2();
}

/**
 * @brief Refreshes the object's models and appends them to the global list
 */

/**
 * @brief Applies the cross product and magnitude of the entries' vectors
 */

/**
 * @brief Initializes the object and its fields
 *
 * @param pObj Object to initialize
 * @return The initialized object
 */
extern "C" void* fn_802E0C58(Unk802E0C58* pObj) {
    fn_801C2A20(pObj);

    pObj->vtable = (void*)lbl_803C9100;
    pObj->unkA8 = 0;
    pObj->unkC8 = (void*)lbl_803C9168;
    pObj->unkB0 = 0xFFFFFFFF;
    pObj->unkB8 = 0xFFFFFFFF;
    pObj->unkB4 = 0xFFFFFFFF;
    pObj->unkAC = 0xFFFFFFFF;
    pObj->unkC0 = 0.0f;
    pObj->unkBC = 0.0f;
    pObj->unkC4 = 0;
    pObj->unk18 = 0;
    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 0;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk34 = 0;

    return pObj;
}

/**
 * @brief Sets the object's vector to the value held by the global manager
 */
extern "C" void fn_802E0364(Unk802DD558* pObj) {
    Unk802E0364_Dst* pDst = (Unk802E0364_Dst*)pObj->unk8C;
    f32 value = lbl_804BF958->unk9C->unk414->unk138;
    Vec vec;

    vec.x = 0.0f;
    vec.z = 0.0f;
    vec.y = value;

    pDst->vec = vec;
}

/**
 * @brief Resets the object when it is not running
 */
extern "C" void fn_802E03A0(Unk802DD558* pObj) {
    switch (pObj->unk88) {
    case 0:
        fn_802DF174(pObj);
        break;
    }
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0CEC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0D2C(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0BFC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the array held by the object and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0D6C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0x10, (void*)fn_802DF090, 0x30, 9);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
