#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>

// Extern Data
extern "C" RPTnsSndMgr* lbl_804BF768;
extern "C" nw4r::math::VEC3 lbl_804A4770;

// Extern Functions
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_802191E0(void* pObj, void* pArg, BOOL flag);
extern "C" void fn_80222088(Unk803C40B8* pObj);
extern "C" void fn_8022209C(Unk803C40B8* pObj);

//! Stand-in for the objects whose virtuals are called
//! TODO(fork): R13 kept, the class behind these virtuals is not identified.
class RPTnsDummy {
public:
    virtual void v0();  // at 0x08
    virtual void v1();  // at 0x0C
    virtual void v2();  // at 0x10
    virtual void v3();  // at 0x14
    virtual void v4();  // at 0x18
    virtual void v5();  // at 0x1C
    virtual void v6();  // at 0x20
    virtual void v7();  // at 0x24
    virtual void v8();  // at 0x28
    virtual void v9();  // at 0x2C
    virtual void v10(); // at 0x30
    virtual void v11(); // at 0x34
    virtual void v12(); // at 0x38
    virtual void v13(); // at 0x3C
    virtual void v14(); // at 0x40
    virtual void v15(); // at 0x44
};

//! Stand-in for the objects whose virtuals take one argument
//! TODO(fork): R13 kept, the class behind these virtuals is not identified.
class RPTnsDummyArg {
public:
    virtual void v0(void* pArg);  // at 0x08
    virtual void v1(void* pArg);  // at 0x0C
    virtual void v2(void* pArg);  // at 0x10
    virtual void v3(void* pArg);  // at 0x14
    virtual void v4(void* pArg);  // at 0x18
    virtual void v5(void* pArg);  // at 0x1C
    virtual void v6(void* pArg);  // at 0x20
    virtual void v7(void* pArg);  // at 0x24
    virtual void v8(void* pArg);  // at 0x28
    virtual void v9(void* pArg);  // at 0x2C
    virtual void v10(void* pArg); // at 0x30
    virtual void v11(void* pArg); // at 0x34
    virtual void v12(void* pArg); // at 0x38
    virtual void v13(void* pArg); // at 0x3C
    virtual void v14(void* pArg); // at 0x40
    virtual void v15(void* pArg); // at 0x44
};

//! One entry of the manager's table at RPTnsSndMgr+0x18
struct RPTnsSndTableEntry {
    char unk0[0xC]; // at 0x0
    void* mpUnk0C;  // at 0xC
    void* mpUnk10;  // at 0x10
};

//! One keyframe of the curve at lbl_8038B228 (fabricated)
struct RPTnsCurve {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    f32 unk24; // at 0x24
    f32 unk28; // at 0x28
    f32 unk2C; // at 0x2C
    f32 unk30; // at 0x30
    f32 unk34; // at 0x34
};

extern "C" RPTnsCurve lbl_8038B228[3];

// Extern Functions
extern "C" void* fn_8022C708(void* pObj);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80220AD4(void* pObj, void* pArg);
extern "C" void fn_802240C0(void* pObj, nw4r::math::VEC3* pVec, f32 value);
extern "C" void fn_802218FC(u8* pObj);
extern "C" s32 fn_80248BB8(void* pObj);

//! Vtable of the object at 0x4, reached at 0x78 + 0x60 (fabricated)
struct Unk8021C4BCVtbl {
    char pad_00[0x60];                              // at 0x0
    void (*field_60)(void* pThis, s32, s32);         // at 0x60
};

//! Object at 0x4 of the sound object, as this function sees it (fabricated)
struct Unk8021C4BCObj {
    char pad_00[0x78];            // at 0x0
    Unk8021C4BCVtbl* mpVtbl;      // at 0x78
};

extern "C" void fn_80216D48(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" s32 fn_80248BB8(void* pObj);
extern "C" void fn_8022A3AC(void* pObj, s32 index, void* pRef, f32 value);

/**
 * @brief Returns the slot after one, wrapping at the end
 *
 * @param pp Slot
 */
inline RPTnsSndEntry** RPTnsSndEntryList::Next(RPTnsSndEntry** pp) {
    pp++;
    if (pp > mpEnd) {
        pp = mpBase;
    }
    return pp;
}

/**
 * @brief Returns the slot before one, wrapping at the start
 *
 * @param pp Slot
 */
inline RPTnsSndEntry** RPTnsSndEntryList::Prev(RPTnsSndEntry** pp) {
    pp--;
    if (pp < mpBase) {
        pp = mpEnd;
    }
    return pp;
}

/**
 * @brief Removes an entry from the ring, shifting the rest down
 *
 * @param pEntry Entry to remove
 * @return Whether the entry was in the ring
 */
inline bool RPTnsSndEntryList::Remove(RPTnsSndEntry* pEntry) {
    RPTnsSndEntry** pIt = mpHead;
    while (pIt != mpTail) {
        if (pEntry == *pIt) {
            RPTnsSndEntry** pNext = Next(pIt);
            while (pNext != mpTail) {
                if (pNext == mpFree) {
                    mpFree = pIt;
                }
                *pIt = *pNext;
                pIt = pNext;
                pNext = Next(pNext);
            }
            if (mpTail == mpFree) {
                mpTail = Prev(mpTail);
                mpFree = mpTail;
            } else {
                mpTail = Prev(mpTail);
            }
            return true;
        }
        pIt = Next(pIt);
    }
    return false;
}

/**
 * @brief Tests whether an entry is in the used range of the ring
 *
 * @param pEntry Entry to look for
 */
inline bool RPTnsSndEntryList::Contains(RPTnsSndEntry* pEntry) {
    RPTnsSndEntry** pIt = mpHead;
    while (pIt != mpTail) {
        if (pEntry == *pIt) {
            return true;
        }
        pIt = Next(pIt);
    }
    return false;
}

/**
 * @brief Appends an entry unless it is already there or the ring is full
 *
 * @param pEntry Entry to append
 */
inline void RPTnsSndEntryList::Append(RPTnsSndEntry* pEntry) {
    if (Contains(pEntry)) {
        return;
    }
    if (Next(mpTail) == mpHead) {
        return;
    }
    *mpTail = pEntry;
    mpTail = Next(mpTail);
}

//! Returns the sound object at 0x4 in this unit's stand-in view (fabricated)
static inline Unk8021C4BCObj* SndView(RPTnsSndObject* pObj) {
    return (Unk8021C4BCObj*)*(void**)((u8*)pObj + 0x4);
}

// TODO(fork): 93.45% registers: retail re-stores the vector's y in the mirror
// branch and keeps the x/y temporaries in f4/f3, ours in f3/f0.
/**
 * @brief Starts a sound entry from this object's position and selects its animations
 *
 * @param pObj Object
 * @param value Blend value
 * @return Whether an entry was started
 */
extern "C" s32 fn_8021C4BC(RPTnsSndObject* pObj, f32 value) {
    if ((pObj->mFlagsC0 & 1) == 0) {
        return 0;
    }
    if (pObj->mpEntryC8 != NULL) {
        return 0;
    }

    f32 scale = pObj->mpUnk38->mUnk14 != 0 ? (-5.0f) : 5.0f;

    nw4r::math::VEC3 vec;
    vec.x = pObj->mpUnk0C->mVecs[0].x - scale * pObj->mpUnk0C->mVecs[2].x;
    vec.y = 5.0f + pObj->mpUnk0C->mVecs[0].y;
    vec.z = 2.0f * pObj->mpUnk0C->mVecs[4].z + pObj->mpUnk0C->mVecs[0].z;

    u32* pFlags =
        &lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40];
    if (*pFlags & 1) {
        vec.x = -vec.x;
        vec.z = -vec.z;
    }

    RPTnsSndEntry* pEntry =
        (RPTnsSndEntry*)fn_8022C708(*(void**)((u8*)lbl_804BF768 + 0x1C));
    if (pEntry == NULL) {
        return 0;
    }
    fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 9);
    fn_80220AD4((void*)lbl_804BF768->mpTable, pEntry);
    pObj->mpEntryC8 = pEntry;
    fn_802240C0(pEntry, &vec, value);
    ((RPTnsDummy*)pObj->mpUnk08)->v6();
    fn_802218FC((u8*)pObj->mpUnk14);

    if (pObj->mUnk30 == 1) {
        *(s32*)((u8*)SndView(pObj) + 0x80) = fn_80248BB8(pObj->mpUnk38);
        SndView(pObj)->mpVtbl->field_60(SndView(pObj), 0xE, 0);
        SndView(pObj)->mpVtbl->field_60(SndView(pObj), 0xF, 0);
    } else {
        SndView(pObj)->mpVtbl->field_60(SndView(pObj), 0x10, 0);
    }
    return 1;
}

/**
 * @brief Compares the selected slot's flag with the current entries
 *
 * @param pObj Object
 */
extern "C" u32 fn_8021C480(RPTnsSndObject* pObj) {
    RPTnsSndInfoArray* pArray = lbl_804BF768->mpInfoHolder->mpInfo;
    u32* pFlags = &pArray->mFlags[pObj->mUnk40];

    return (pArray->mUnk14 ^ (*pFlags & 1)) == pArray->mUnk10;
}

/**
 * @brief Advances one entry's animation and its sound-table slots
 *
 * @param pObj Object
 * @param pEntry Entry
 */
// TODO(fork): 89.31% registers: the fn_8022A3AC argument loads come in a
// different order and the index locals sit one register step apart.
extern "C" void fn_8021C1D4(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry) {
    if (pObj->mUnkBC == 1) {
        ((RPTnsDummy*)pObj->mpUnk10)->v6();
        fn_80216D48(lbl_804BF768->mpInfoHolder->mpInfo, pObj, 0);
        fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 7);

        s32 index2;
        s32 index1;
        s32 index3;
        if (pEntry->mUnk1C8 & 4) {
            index1 = 5;
            index2 = 6;
            index3 = 7;
        } else {
            index1 = 2;
            index2 = 3;
            index3 = 4;
        }

        if (pObj->mUnk30 == 1) {
            *(s32*)(*(u8**)((u8*)pObj + 0x4) + 0x80) =
                fn_80248BB8(pObj->mpUnk38);
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), index1,
                        (void*)pObj->mUnk40, pEntry->mUnk1D8);
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), index2,
                        (void*)pObj->mUnk40, pEntry->mUnk1D8);
        } else {
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), index3,
                        (void*)pObj->mUnk40, pEntry->mUnk1D8);
        }
    } else {
        ((RPTnsDummy*)pObj->mpUnk10)->v7();
        fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 8);

        if (pObj->mUnk30 == 1) {
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), 8, (void*)pObj->mUnk40,
                        pEntry->mUnk1D8);
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), 9, (void*)pObj->mUnk40,
                        pEntry->mUnk1D8);
        } else {
            fn_8022A3AC(*(void**)((u8*)pObj + 0x4), 0xA, (void*)pObj->mUnk40,
                        pEntry->mUnk1D8);
        }
    }

    u32* pFlags = &lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40];
    fn_802191E0(pEntry->mpUnk1E0, pEntry, !(*pFlags & 1));

    RPTnsSndTableEntry* pEntry1 =
        ((RPTnsSndTableEntry**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 1) + 1];
    RPTnsSndTableEntry* pEntry2 =
        ((RPTnsSndTableEntry**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 3) + 1];

    ((RPTnsDummyArg*)pEntry1->mpUnk0C)->v6(pEntry);
    ((RPTnsDummyArg*)pEntry1->mpUnk10)->v9(pEntry);
    ((RPTnsDummyArg*)pEntry2->mpUnk0C)->v6(pEntry);
    ((RPTnsDummyArg*)pEntry2->mpUnk10)->v9(pEntry);

    ((RPTnsDummyArg*)((RPTnsSndTableEntry**)lbl_804BF768->mpTable)
         [(pObj->mUnk40 ^ 2) + 1]
             ->mpUnk0C)
        ->v8(pEntry);
    ((RPTnsDummyArg*)pObj->mpUnk0C)->v8(pEntry);

    fn_80216D48(lbl_804BF768->mpInfoHolder->mpInfo, pObj, 1);
}

/**
 * @brief Advances this object's two animation tracks and the slot's two entries
 *
 * @param pObj Object
 * @param pArg Object the calls are forwarded to
 */
extern "C" void fn_8021C0F0(RPTnsSndObject* pObj, RPTnsSndEntry* pArg) {
    RPTnsSndInfoArray* pArray = lbl_804BF768->mpInfoHolder->mpInfo;
    u32* pFlags = &pArray->mFlags[pObj->mUnk40];

    fn_802191E0(pArg->mpUnk1E0, pArg, !(*pFlags & 1));
    ((RPTnsDummyArg*)pObj->mpUnk0C)->v13(pArg);
    ((RPTnsDummyArg*)((RPTnsSndTableEntry**)lbl_804BF768->mpTable)
         [(pObj->mUnk40 ^ 1) + 1]
             ->mpUnk0C)
        ->v12(pArg);
    ((RPTnsDummyArg*)((RPTnsSndTableEntry**)lbl_804BF768->mpTable)
         [(pObj->mUnk40 ^ 3) + 1]
             ->mpUnk0C)
        ->v12(pArg);
}

/**
 * @brief Calls the virtual at 0x44 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021C0DC(RPTnsSndObject* pObj) {
    ((RPTnsDummy*)pObj->mpUnk0C)->v15();
}

/**
 * @brief Appends an entry to the ring unless it is there or the ring is full
 *
 * @param pObj Object
 * @param pEntry Entry to append
 */
extern "C" void fn_8021C04C(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry) {
    pObj->mpUnkC4->Append(pEntry);
}

// TODO(fork): 96.30% registers: every instruction is identical, but MWCC
// colours three values one step apart (the ring sits in r5 where retail has r6,
// the next slot in r6 where retail has r7, the tail re-read in r7 where retail
// has r5): the temps' band order is what differs, not the code.
/**
 * @brief Returns an entry to the ring and updates the current-entry pointers
 *
 * @param pObj Object
 * @param pEntry Entry
 * @param arg Whether the entry becomes the current one
 */
extern "C" void fn_8021BE50(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry,
                           s32 arg) {
    if (arg != 0) {
        if (pObj->mpUnkC4->Remove(pEntry)) {
            pObj->mpEntryCC = pEntry;
        }
    } else {
        pObj->mpUnkC4->Remove(pEntry);
        if (pObj->mpEntryCC == pEntry) {
            pObj->mpEntryCC = NULL;
        }
    }
    if (pObj->mpEntryC8 == pEntry) {
        pObj->mpEntryC8 = NULL;
    }
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BE0C(RPTnsSndObject* pObj) {
    ((RPTnsDummy*)pObj->mpUnk0C)->v9();
    fn_8022209C((Unk803C40B8*)pObj->mpUnk14);
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDC8(RPTnsSndObject* pObj) {
    ((RPTnsDummy*)pObj->mpUnk0C)->v10();
    fn_80222088((Unk803C40B8*)pObj->mpUnk14);
}

/**
 * @brief Calls the virtual at 0x24 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDB4(RPTnsSndObject* pObj) {
    ((RPTnsDummy*)pObj->mpUnk0C)->v7();
}

/**
 * @brief Calls the virtual at 0x40 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDA0(RPTnsSndObject* pObj) {
    ((RPTnsDummy*)pObj->mpUnk0C)->v14();
}

/**
 * @brief Gets the current entry, if any
 *
 * @param pObj Object
 */
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj) {
    RPTnsSndEntry* pEntry = pObj->mpEntryC8;

    if (pEntry != NULL) {
        return pEntry;
    }

    RPTnsSndEntryList* pList = pObj->mpUnkC4;
    RPTnsSndEntry** pIt = pList->mpHead;

    if (pIt == pList->mpTail) {
        pEntry = NULL;
    } else {
        pEntry = *pIt;
    }
    if (pEntry != NULL) {
        return pEntry;
    }

    pEntry = pObj->mpEntryCC;
    if (pEntry != NULL) {
        return pEntry;
    }
    return NULL;
}

// TODO(fork): 98.89% registers: every instruction, branch and referent is retail's, but the ring band
// differs (retail keeps the ring in r4 and its head in r5, MWCC here the other way round). The band is set
// by the declaration order inside fn_8021BD48's body, which is inlined here: declaring that body's ring
// iterator before its list pointer puts this function at 100% and takes fn_8021BD48 down to 98.64 (its own
// band mirrors), so both sites read one body and the pair cannot match from one spelling.
/**
 * @brief Gets the current entry's position, or the zero vector
 *
 * @param pObj Object
 */
extern "C" nw4r::math::VEC3* fn_8021BCDC(RPTnsSndObject* pObj) {
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj);

    return pEntry != NULL ? &pEntry->mVec08 : &lbl_804A4770;
}

/**
 * @brief Links a node at this+0x8 and calls its virtual at 0x28
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCC0(RPTnsSndObject* pObj, RPTnsSndPosSource* pNode) {
    pObj->mpUnk08 = pNode;
    pNode->mpOwner = pObj;
    ((RPTnsDummy*)pObj->mpUnk08)->v8();
}

/**
 * @brief Links a node at this+0x10
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCB4(RPTnsSndObject* pObj, RPTnsSndPosSource* pNode) {
    pObj->mpUnk10 = pNode;
    pNode->mpOwner = pObj;
}

/**
 * @brief Links a node at this+0x14
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCA8(RPTnsSndObject* pObj, RPTnsSndSub* pNode) {
    pObj->mpUnk14 = pNode;
    pNode->mpOwner = pObj;
}

/**
 * @brief Links a node at this+0xC
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BC9C(RPTnsSndObject* pObj, RPTnsSndPosSource* pNode) {
    pObj->mpUnk0C = pNode;
    pNode->mpOwner = pObj;
}

/**
 * @brief Interpolates the sound object's curve values at a frame
 *
 * @param pObj Object
 * @param frame Curve position
 */
// TODO(fork): 81.07% scheduling: pA's loads and the fmadds still interleave
// differently from retail.
extern "C" void fn_8021BB1C(RPTnsSndObject* pObj, f32 frame) {
    RPTnsCurve* pA;
    RPTnsCurve* pB;
    f32 w;
    f32 t;

    if (frame >= 1.0f) {
        pA = &lbl_8038B228[2];
        pB = &lbl_8038B228[1];
        t = frame - 1.0f;
    } else {
        pA = &lbl_8038B228[1];
        pB = &lbl_8038B228[0];
        t = frame;
    }

    w = 1.0f - t;

    f32 v0 = pB->unk04 * w + pA->unk04 * t;
    f32 v1 = pB->unk08 * w + pA->unk08 * t;
    f32 v2 = pB->unk0C * w + pA->unk0C * t;
    f32 v3 = pB->unk10 * w + pA->unk10 * t;

    pObj->mUnk84 = frame;
    pObj->mUnk88 = v0;
    pObj->mUnk8C = v1;
    pObj->mUnk90 = v2;
    pObj->mUnk94 = v3;

    if (pObj->mUnk30 == 0 &&
        (lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 2)) {
        f32 x = pB->unk28 * w + pA->unk28 * t;
        f32 y = pB->unk2C * w + pA->unk2C * t;
        pObj->mUnk98 = x;
        pObj->mUnk9C = y;
    } else {
        f32 x = pB->unk14 * w + pA->unk14 * t;
        f32 y = pB->unk18 * w + pA->unk18 * t;
        pObj->mUnk98 = x;
        pObj->mUnk9C = y;
    }

    f32 u0 = pB->unk1C * w + pA->unk1C * t;
    f32 u1 = pB->unk20 * w + pA->unk20 * t;
    f32 u2 = pB->unk24 * w + pA->unk24 * t;
    f32 u3 = pB->unk30 * w + pA->unk30 * t;
    f32 u4 = pB->unk34 * w + pA->unk34 * t;

    pObj->mUnkA0 = u0;
    pObj->mUnkA4 = u1;
    pObj->mUnkA8 = u2;
    pObj->mUnkB4 = u3;
    pObj->mUnkB8 = u4;
}
