// Behaviour-equivalent tier: the unit's own entry-list builder for fn_80213B60.
#include <Pack/types_pack.h>

struct Unk80213B60Entry {
    u16 mA;  // at 0x0
    u16 mB;  // at 0x2
    u32 mC;  // at 0x4
    u32 mD;  // at 0x8
    u32 mE;  // at 0xC
};

struct Unk80213B60List {
    u32 mCount;                  // at 0x0
    s32 m4;                      // at 0x4
    Unk80213B60Entry mEntries[]; // at 0x8
};

struct Unk80213B60Obj {
    u8 pad_00[0x28];
    u8 m28; // at 0x28
    u8 m29; // at 0x29
    u8 pad_2A[0x37 - 0x2A];
    u8 m37; // at 0x37
    u8 m38; // at 0x38
};

// Functions defined in other units
extern "C" u8 fn_801F7FE4(Unk80213B60Obj* p);
extern "C" u16 fn_801F8010(Unk80213B60Obj* p);

static void AddEntry(Unk80213B60List* pList, u32 c, u32 d, u32 e) {
    Unk80213B60Entry& entry = pList->mEntries[pList->mCount];
    entry.mA = 0;
    entry.mB = 0;
    entry.mC = c;
    entry.mD = d;
    entry.mE = e;
    pList->mCount++;
}

extern "C" void fn_80213B60(u32, Unk80213B60List* pList, Unk80213B60Obj* pObj, u32, u32, s32 flag) {
    pList->m4 = 4 - fn_801F7FE4(pObj);

    if (flag != 0 && fn_801F7FE4(pObj) == 0) {
        pList->m4 = 0;
    }

    if ((pObj->m28 != 0 || flag != 0) &&
        (fn_801F7FE4(pObj) >= 2 || flag != 0)) {
        AddEntry(pList, 0x15, 0x15, 0x15);
    }

    if (flag != 0 || (pObj->m37 != 0 && pObj->m38 == 0)) {
        AddEntry(pList, 0x16, -1, 0x1E);
    }

    if (flag != 0 || pObj->m38 != 0) {
        AddEntry(pList, 0x17, -1, 0x1F);
    }

    if ((pObj->m29 != 0 && fn_801F7FE4(pObj) >= 3 && fn_801F8010(pObj) > 1) ||
        flag != 0) {
        AddEntry(pList, 0x14, 0x14, 0x14);
    }
}
