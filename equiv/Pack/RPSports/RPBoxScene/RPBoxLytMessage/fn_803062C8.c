// Behaviour-equivalent tier: the box state update over the two players. For each player
// whose entry has its low flag set, the entry's controller bits are copied into the box
// state's bit fields (bit i for player i); the counters and the copied byte follow the
// other player's table. Then the state's counter and its run value are updated.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene.h>

extern RPBoxScene* lbl_804BF958;

extern "C" int fn_802D98BC(void* pArg, int id);

//! Box state; the fields this body touches
struct Unk80305E5C {
    s32 m00;          // at 0x0
    s32 m04;          // at 0x4
    u8 pad08[0x28 - 0x8]; // at 0x8
    u8 m28;           // at 0x28
    u8 m29;           // at 0x29
    u8 m2A;           // at 0x2A
    u8 m2B;           // at 0x2B
    u8 m2C;           // at 0x2C
    u8 m2D;           // at 0x2D
    u8 m2E;           // at 0x2E
    u8 m2F;           // at 0x2F
    u8 m30;           // at 0x30
    u8 m31;           // at 0x31
    u8 m32;           // at 0x32
    u8 m33;           // at 0x33
    u8 m34;           // at 0x34
    u8 m35;           // at 0x35
    u8 pad36;         // at 0x36
    u8 m37;           // at 0x37
    u8 m38;           // at 0x38
    u8 m39;           // at 0x39
    u8 m3A;           // at 0x3A
    u8 m3B;           // at 0x3B
    u8 m3C;           // at 0x3C
    u8 pad3D[0x3];    // at 0x3D
    s32 m40;          // at 0x40
    u32 m44;          // at 0x44
};

//! Sub object reached through an entry's table; the word at 0x3E4 is read whole
struct Unk803062C8Sub {
    u8 pad000[0x3E4]; // at 0x0
    u32 m3E4;         // at 0x3E4
};

//! Entry tested for each player; the table of sub objects spans 0xE8 up to the index at 0x3D4
struct Unk803062C8Entry {
    u8 pad000[0xC];                  // at 0x0
    u16 m00C;                        // at 0xC
    u8 pad00E[0xE8 - 0xE];           // at 0xE
    Unk803062C8Sub* mp0E8[(0x3D4 - 0xE8) / 4]; // at 0xE8
    s32 m3D4;                        // at 0x3D4
};

//! Scene's per-player entry list, at 0x414
struct Unk803062C8Base {
    u8 pad000[0x414];                // at 0x0
    Unk803062C8Entry* entries[2];    // at 0x414
};

static inline void SetBoxFlag(u8* pFlag, u8 i, int on) {
    if (on != 0) {
        *pFlag |= 1 << i;
    } else {
        *pFlag &= ~(1 << i);
    }
}

extern "C" void fn_803062C8(Unk80305E5C* pObj) {
    pObj->m00 = 0;
    for (u8 i = 0; i < 2; i++) {
        Unk803062C8Base* pBase = (Unk803062C8Base*)lbl_804BF958->mp9C;
        Unk803062C8Entry* pEntry = pBase->entries[i];
        Unk803062C8Entry* pOther = pBase->entries[i == 0];

        if ((pEntry->m00C & 1) == 0) {
            continue;
        }

        SetBoxFlag(&pObj->m28, i, fn_802D98BC(pEntry, 0));
        int flag10;
        if (fn_802D98BC(pEntry, 0x10) != 0) {
            flag10 = 1;
            pObj->m31 |= 1 << i;
        } else {
            flag10 = 0;
            pObj->m31 &= ~(1 << i);
        }
        if (flag10 != 0) {
            pObj->m40 = 0;
        }
        SetBoxFlag(&pObj->m2B, i, fn_802D98BC(pEntry, 0x14));
        SetBoxFlag(&pObj->m2C, i, fn_802D98BC(pEntry, 0x15));
        SetBoxFlag(&pObj->m30, i, fn_802D98BC(pEntry, 0x18));
        int flagD;
        if (fn_802D98BC(pEntry, 0xD) != 0) {
            flagD = 1;
            pObj->m32 |= 1 << i;
        } else {
            flagD = 0;
            pObj->m32 &= ~(1 << i);
        }
        if (flagD != 0) {
            pObj->m3B = (u8)pOther->mp0E8[pOther->m3D4]->m3E4;
        }
        SetBoxFlag(&pObj->m33, i, fn_802D98BC(pEntry, 0x8));
        SetBoxFlag(&pObj->m34, i, fn_802D98BC(pEntry, 0x7));
        if (fn_802D98BC(pEntry, 0x7) != 0) {
            pObj->m3C = pObj->m3C + 1;
        }
        SetBoxFlag(&pObj->m35, i, fn_802D98BC(pEntry, 0x9));
        SetBoxFlag(&pObj->m29, i, fn_802D98BC(pEntry, 0x2));
        SetBoxFlag(&pObj->m2A, i, fn_802D98BC(pEntry, 0x4));
        SetBoxFlag(&pObj->m37, i, fn_802D98BC(pEntry, 0x1A));
        SetBoxFlag(&pObj->m39, i, fn_802D98BC(pEntry, 0x1E));
        SetBoxFlag(&pObj->m2E, i, fn_802D98BC(pEntry, 0x16));
        SetBoxFlag(&pObj->m2F, i, fn_802D98BC(pEntry, 0x17));
        SetBoxFlag(&pObj->m2D, i, fn_802D98BC(pEntry, 0x19));
        SetBoxFlag(&pObj->m3A, i, fn_802D98BC(pEntry, 0x1B));
    }

    if (pObj->m37 != 0) {
        pObj->m38 = pObj->m37;
    }

    if (pObj->m04 == 0) {
        if ((pObj->m44 & 1) != 0) {
            if (pObj->m31 != 0) {
                pObj->m40 = pObj->m40 + 1;
            } else {
                pObj->m40 = 0;
            }
        } else {
            pObj->m40 = 0;
        }
    } else {
        pObj->m40 = 0;
    }
}
