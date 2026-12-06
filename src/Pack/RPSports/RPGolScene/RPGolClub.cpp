#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

extern "C" {
// Extern Functions
void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
void __dl__FPv(void* pBlock);
void* __nw__FUl(u32 size);
void* fn_802AA714(void* pObj);

// Extern Data
void* lbl_804BF900;
void* lbl_804BF908;
void* lbl_804BF910;
u32 lbl_803C795C[];
u32 lbl_803C7E98[];
}

/**
 * @brief Object with a virtual function table, as seen by this unit
 */
class UnkGolClubItem {
public:
    virtual void v00();       // at 0x8
    virtual void v04();       // at 0xC
    virtual void v08();       // at 0x10
    virtual void v0C();       // at 0x14
    virtual f32 v10();        // at 0x18
    virtual void v14(f32);    // at 0x1C
    virtual f32 v18();        // at 0x20
    virtual void v1C();       // at 0x24
    virtual void v20();       // at 0x28
    virtual s32 v24();        // at 0x2C
    virtual void v28();       // at 0x30
    virtual void v2C();       // at 0x34
    virtual void v30();       // at 0x38
    virtual void v34();       // at 0x3C
    virtual void v38();       // at 0x40
    virtual void v3C();       // at 0x44
    virtual void v40();       // at 0x48
};

/**
 * @brief Club object layout, as seen by this unit
 */
struct UnkGolClub {
    u8 pad_0x00[0xC5C];        // at 0x0
    s32 table[0x101];          // at 0xC5C
    s32 field_0x1060[0x101];   // at 0x1060
    s32 field_0x1464[0x101];   // at 0x1464
};

/**
 * @brief Base object with a virtual table
 */
struct UnkDebugStub1Obj {
    virtual ~UnkDebugStub1Obj();  // at 0x8
    virtual void VF_0x00();       // at 0xC
    virtual void VF_0x04();       // at 0x10
};

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" void* fn_802AA2A4(void* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(u32**)pObj = lbl_803C795C;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA2E0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AA33C() {
    delete (UnkDebugStub1Obj*)lbl_804BF900;
    lbl_804BF900 = NULL;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA5B8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802AA6B0() {}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA6B4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor triple checks the pointer it receives
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AABCC() {
    delete (UnkDebugStub1Obj*)lbl_804BF908;
    lbl_804BF908 = NULL;
}

/**
 * @brief Creates the singleton
 */
extern "C" void fn_802AAC10() {
    void* pObj = __nw__FUl(0x2A4);
    if (pObj != NULL) {
        pObj = fn_802AA714(pObj);
    }
    lbl_804BF908 = pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802AAC44() {}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AAC48(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AACA4() {
    delete (UnkDebugStub1Obj*)lbl_804BF910;
    lbl_804BF910 = NULL;
}

/**
 * @brief Creates the singleton
 */
extern "C" void fn_802AACE8() {
    void* pObj = __nw__FUl(0x4);
    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        *(u32**)pObj = lbl_803C7E98;
    }
    lbl_804BF910 = pObj;
}

extern "C" {
// Extern Functions (continued)
u8* fn_802A7A40(u8* pObj);

// Extern Data (continued)
void* lbl_804BF918;
void* lbl_804BF948;
f32 lbl_804C43A4;
f32 lbl_804C43B0;
f32 lbl_804C43B8;
f32 lbl_804C43F8;
f32 lbl_804C44AC;
u32 lbl_803C7EA8[];
}

/**
 * @brief Forwards a scaled value to the current object
 *
 * @param pObj Object
 */
extern "C" void fn_802A7C74(u8* pObj, int) {
    UnkGolClubItem* pItem =
        *(UnkGolClubItem**)(pObj + 0xC + *(u32*)(pObj + 0x1C) * 4);

    f32 value = (f32)(*(s32*)(pObj + 0x1870)) * lbl_804C43B8;
    pItem->v14(value);
}

/**
 * @brief Gets the clamped value of the current object
 *
 * @param pObj Object
 * @return Clamped value
 */
extern "C" f32 fn_802A8110(u8* pObj) {
    UnkGolClubItem* pItem =
        *(UnkGolClubItem**)(pObj + 0xC + *(u32*)(pObj + 0x1C) * 4);
    f32 value = pItem->v10();

    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > lbl_804C44AC) {
        value = lbl_804C44AC;
    }

    return value;
}

/**
 * @brief Calls a function through a vtable
 *
 * @param pObj Object
 */
struct UnkGolClubBase78 {
    u8 pad[0x78]; // at 0x0
};

class UnkGolClubSub : public UnkGolClubBase78 {
public:
    virtual void s00(); // at 0x8
    virtual void s04(); // at 0xC
    virtual void s08(); // at 0x10
    virtual void s0C(); // at 0x14
    virtual void s10(); // at 0x18
    virtual void s14(); // at 0x1C
    virtual void s18(); // at 0x20
    virtual void s1C(); // at 0x24
    virtual void s20(); // at 0x28
    virtual void s24(); // at 0x2C
    virtual void s28(); // at 0x30
    virtual void s2C(); // at 0x34
    virtual void s30(); // at 0x38
    virtual void s34(); // at 0x3C
    virtual void s38(); // at 0x40
    virtual void s3C(); // at 0x44
    virtual void s40(); // at 0x48
};

extern "C" void fn_802A9840(u8* pObj) {
    UnkGolClubSub* pItem = *(UnkGolClubSub**)(pObj + 0x4);

    pItem->s40();
}

/**
 * @brief Stores a byte in the current object
 *
 * @param pObj Object
 * @param value Value to store
 */
extern "C" void fn_802A9854(u8* pObj, u8 value) {
    u8* pItem = fn_802A7A40(*(u8**)(pObj + 0xC + *(u32*)(pObj + 0x1C) * 4));

    *(u8*)(*(u8**)(pItem + 0x4) + 0x2) = value;
}

/**
 * @brief Gets the next or current object
 *
 * @param pObj Object
 * @param next Whether to advance to the next object
 * @return Object
 */
extern "C" u8* fn_802A9898(int next) {
    u8* pBase = (u8*)lbl_804BF900;
    s32 index;

    if (next != 0) {
        index = (*(s32*)(pBase + 0x1C) + 1) % 4;
    } else {
        index = *(s32*)(pBase + 0x1C);
    }

    return fn_802A7A40(*(u8**)(pBase + 0xC + index * 4));
}

/**
 * @brief Gets the value of the current object as a float
 *
 * @return Value
 */
extern "C" f32 fn_802A98D8() {
    UnkGolClubItem* pItem = *(UnkGolClubItem**)(
        (u8*)lbl_804BF900 + 0xC + *(u32*)((u8*)lbl_804BF900 + 0x1C) * 4);

    return (f32)pItem->v24() * lbl_804C43F8;
}

/**
 * @brief Frees the object if requested
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 * @return Object
 */
extern "C" void* fn_802AAEC0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AAF00() {
    delete (UnkDebugStub1Obj*)lbl_804BF918;
    lbl_804BF918 = NULL;
}

/**
 * @brief Creates the singleton
 */
extern "C" void fn_802AAF44() {
    void* pObj = __nw__FUl(0x668);
    if (pObj != NULL) {
        *(u32**)pObj = lbl_803C7EA8;
        *(u32*)((u8*)pObj + 0x604) = 0;
    }
    lbl_804BF918 = pObj;
}

extern "C" {
// Extern Functions (continued)
void fn_802B7770(void* pMgr, int id);

// Extern Data (continued)
void* lbl_804BF8D0;
f32 lbl_804C44A0;
f32 lbl_804C44A4;
}

/**
 * @brief Gets the item selected by the object's current state
 *
 * @param pObj Object
 * @return Item
 */
static inline UnkGolClubItem* GetItem(u8* pObj) {
    return *(UnkGolClubItem**)(pObj + 0xC + *(u32*)(pObj + 0x1C) * 4);
}

/**
 * @brief Updates the sound according to the current item's state
 *
 * @param pObj Object
 */
extern "C" void fn_802A9744(u8* pObj) {
    f32 value = GetItem(pObj)->v18();

    *(u32*)(*(u8**)(pObj + 0x4) + 0x80) =
        1 << *(u32*)(*(u8**)((u8*)lbl_804BF8D0 + 0x334) + 0x84);

    switch (*(s32*)((u8*)GetItem(pObj) + 0x4)) {
    case 0:
        fn_802B7770(*(u8**)(pObj + 0x4), 0x7);
        ((void (*)(void*, int, f32))fn_802B7770)(*(u8**)(pObj + 0x4), 0x8, value);
        break;
    case 1:
    case 2:
        fn_802B7770(*(u8**)(pObj + 0x4), 0x9);
        ((void (*)(void*, int, f32))fn_802B7770)(*(u8**)(pObj + 0x4), 0xA, value);
        break;
    case 3:
        fn_802B7770(*(u8**)(pObj + 0x4), 0xB);
        ((void (*)(void*, int, f32))fn_802B7770)(*(u8**)(pObj + 0x4), 0xC, value);
        break;
    }
}

extern "C" {
// Extern Functions (continued)
void fn_802A58F4(void* pObj, void* pArg, f32 value, int a, int b);
void fn_802A58CC(void* pObj, void* pArg, f32 value);
u16 fn_802A6528(void* pObj);
}

/**
 * @brief Sets up and waits for a golf shot
 *
 * @param pObj Object
 * @param pArg Argument
 * @param mode Mode
 * @return Final mode or state
 */
extern "C" u32 fn_802AA614(u8* pObj, u8* pArg, u32 mode) {
    if (mode != 3) {
        return mode;
    }

    fn_802A58F4(pObj, pArg, lbl_804C44A0, 0x6, 0x0);
    fn_802A58CC(pObj, pArg, lbl_804C44A4);

    for (;;) {
        u32 value = fn_802A6528(pObj);
        if ((u16)value == 0) {
            return mode;
        }
        if ((u16)(value + 0xFFFF) <= 1) {
            return value;
        }
    }
}

/**
 * @brief Builds the value and neighbour tables of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802A8170(UnkGolClub* pObj) {
    s32 index = 0;

    pObj->table[0] = 0;

    for (s32 level = 0x100; level > 0; level >>= 1) {
        pObj->table[++index] = level;

        s32 value = level;
        for (;;) {
            value += level * 2;
            if (value >= 0x101) {
                break;
            }
            pObj->table[++index] = value;
        }
    }

    pObj->field_0x1060[0] = -9999;
    pObj->field_0x1464[0] = -9999;
    pObj->field_0x1060[0x100] = 0;
    pObj->field_0x1464[0x100] = -9999;

    for (s32 i = 2; i < 0x101; i++) {
        s32 value = pObj->table[i];
        s32 lower = 0;
        s32 upper = 0x100;

        for (s32 j = 0; j < i; j++) {
            s32 entry = pObj->table[j];

            if (lower < entry && entry < value) {
                lower = entry;
            }
            if (value < entry && entry < upper) {
                upper = entry;
            }
        }

        pObj->field_0x1060[value] = lower == value - 1 ? -9999 : lower;
        pObj->field_0x1464[value] = upper == value + 1 ? -9999 : upper;
    }
}

extern "C" {
// Extern Functions (continued)
int vsnprintf(char* pDst, u32 size, const char* pFmt, std::va_list args);

// Extern Data (continued)
u8 lbl_8038E9A8[];
}

/**
 * @brief Message queue layout, as seen by this unit
 */
struct UnkGolMessageQueue {
    u8 pad_0x00[0x4];         // at 0x0
    char buffer[0x20][0x30];  // at 0x4
    s32 count;               // at 0x604
};

/**
 * @brief Formats a string into one of the object's buffers
 *
 * @param pObj Object
 * @param index Buffer index
 * @param pFmt Format string
 * @return Start of the written buffer
 */
extern "C" char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);

    vsnprintf((char*)(pObj + 0x608 + index * 0x30), 0x30, pFmt, args);

    va_end(args);
    return (char*)(pObj + 0x608 + index * 0x30);
}

/**
 * @brief Formats and appends a string to the object's message queue
 *
 * @param pObj Object
 * @param pFmt Format string
 * @return Start of the written buffer, or the overflow message
 */
extern "C" char* fn_802AADEC(UnkGolMessageQueue* pObj, const char* pFmt, ...) {
    if (pObj->count >= 0x20) {
        return (char*)lbl_8038E9A8;
    }

    std::va_list args;
    va_start(args, pFmt);
    vsnprintf(pObj->buffer[pObj->count], 0x30, pFmt, args);
    va_end(args);

    return pObj->buffer[pObj->count++];
}
