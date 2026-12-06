#include <Pack/types_pack.h>

//! Object with a virtual table used to reproduce virtual dispatches
class VtObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
};

// Declarations of functions defined in other units
extern "C" s32 fn_80216E00(void* pObj);
extern "C" void fn_80216E14(void* pObj);
extern "C" void fn_802330D0(void* pObj, s32 id);
extern "C" void fn_80233168(void* pObj);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 remote);
extern "C" s32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(void* pArchive, const char* pLabel);
extern "C" void system_halt(const char* pFile, s32 line, const char* pExpr, const char* pMsg, ...);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, s32 index);
extern "C" void startDpdCheck__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void createPlayerCursor__18RPSysCursorDrawMgrFQ218RPSysCursorDrawMgr7EPlayer(void* pMgr, s32 player);

// Declarations of data defined in other units
extern "C" u8* lbl_804BF768;
extern "C" u8* lbl_804BF770;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u8* sInstance__Q23EGG17CoreControllerMgr;
extern "C" u8* spInstance__18RPSysCursorDrawMgr;
extern "C" u8 lbl_8038B828[];

//! A key/value pair stored in the object's table
struct IdValue {
    s32 id;     // offset 0x0, size 0x4
    s32 value;  // offset 0x4, size 0x4
};

//! Object operated on by this unit
struct Unk80233F68 {
    u8 pad_00[0x78];      // offset 0x0, size 0x78
    void* pUnk_0x78;      // offset 0x78, size 0x4
    s32 field_0x7C;       // offset 0x7C, size 0x4
    s32 field_0x80;       // offset 0x80, size 0x4
    IdValue entries[30];  // offset 0x84, size 0xF0
    IdValue* pEnd;        // offset 0x174, size 0x4
    u8 pad_178[0x18C - 0x178];
    void* field_18C[0x1A0 - 0x18C >> 2];  // offset 0x18C
    void* field_0x1A0;                   // offset 0x1A0
};

/**
 * @brief Tests whether one of the four controllers of the object is active
 */
extern "C" s32 fn_802340D4() {
    u8* pObj = lbl_804BF768;
    u8* pGroup = *(u8**)(pObj + 0x18);

    return (*(s32*)(*(u8**)(pGroup + 0x4) + 0x30) == 1 ||
            *(s32*)(*(u8**)(pGroup + 0xC) + 0x30) == 1) &&
           (*(s32*)(*(u8**)(pGroup + 0x8) + 0x30) == 1 ||
            *(s32*)(*(u8**)(pGroup + 0x10) + 0x30) == 1);
}

/**
 * @brief Stores a value in the object
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_80234128(Unk80233F68* pObj, s32 value) {
    pObj->field_0x80 = value;
}

/**
 * @brief Sets the value of an entry in the table
 *
 * @param pObj Object
 * @param id Entry id
 * @param value New value
 */
extern "C" void fn_80234130(Unk80233F68* pObj, s32 id, s32 value) {
    IdValue* pEntry = pObj->pEnd;

    while (--pEntry >= pObj->entries) {
        if (pEntry->id == id) {
            pEntry->value = value;
            return;
        }
    }
}

/**
 * @brief Looks up an entry, appending it with value 1 when missing
 *
 * @param pObj Object
 * @param id Entry id
 *
 * @return Whether the entry's value is non-zero
 */
extern "C" s32 fn_80234160(Unk80233F68* pObj, s32 id) {
    IdValue* pNew = pObj->pEnd;
    IdValue* pEntry = pNew;

    while (--pEntry >= pObj->entries) {
        if (pEntry->id == id) {
            return pEntry->value > 0;
        }
    }

    pObj->pEnd++;
    pNew->id = id;
    pNew->value = 1;

    return 1;
}

/**
 * @brief Appends an entry to the table when it is missing
 *
 * @param pObj Object
 * @param id Entry id
 *
 * @return Whether the entry was appended
 */
extern "C" s32 fn_802341BC(Unk80233F68* pObj, s32 id) {
    IdValue* pNew = pObj->pEnd;
    IdValue* pEntry = pNew;

    while (--pEntry >= pObj->entries) {
        if (pEntry->id == id) {
            return 0;
        }
    }

    pObj->pEnd++;
    pNew->id = id;

    return 1;
}

/**
 * @brief Decrements an entry, appending it when missing
 *
 * @param pObj Object
 * @param id Entry id
 * @param value Value used when the entry is appended
 *
 * @return Whether the entry's value is still non-zero
 */
extern "C" s32 fn_80234204(Unk80233F68* pObj, s32 id, s32 value) {
    IdValue* pNew = pObj->pEnd;
    IdValue* pEntry = pNew;

    while (--pEntry >= pObj->entries) {
        if (pEntry->id == id) {
            if (--pEntry->value <= 0) {
                pEntry->value = 0;
                return 0;
            }

            return 1;
        }
    }

    pObj->pEnd++;
    pNew->id = id;
    pNew->value = value;

    return value != 0;
}

/**
 * @brief Forwards to the object at the end of this one
 *
 * @param pObj Object
 */
extern "C" s32 fn_80234278(Unk80233F68* pObj) {
    return fn_80216E00(pObj->field_0x1A0);
}

/**
 * @brief Activates the pending entry and dispatches it
 *
 * @param pObj Object
 */
extern "C" void fn_80234280(Unk80233F68* pObj) {
    if (pObj->field_0x80 >= 0) {
        pObj->field_0x7C = pObj->field_0x80;
        pObj->pUnk_0x78 = *(void**)((u8*)pObj + pObj->field_0x80 * 4 + 4);
        pObj->pEnd = pObj->entries;
        pObj->field_0x80 = -1;
    }

    ((VtObject*)pObj->pUnk_0x78)->v1();
}
