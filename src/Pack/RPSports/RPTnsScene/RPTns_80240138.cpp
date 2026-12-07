#include <types.h>

// CodeWarrior runtime routines, as this unit calls them
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

// Declarations of functions defined in other units
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_802400A4(void* pObj);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);

// Declarations of data defined in other units
extern "C" void* lbl_803C4B78[];
extern "C" void* lbl_803C4C10[];

/**
 * @brief Object with a layout at offset 0x8
 */
struct Unk802417C0 {
    u8 pad_00[0x8];
    void* mpLayout; // offset 0x8, size 0x4
};

extern "C" void fn_802417C0(Unk802417C0* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

/**
 * @brief Object with a word at offset 0x60
 */
struct Unk80240AF8 {
    u8 pad_00[0x60];
    u32 mField; // offset 0x60, size 0x4
};

extern "C" void fn_80240AF8(Unk80240AF8* pObj) {
    pObj->mField = 0;
}

/**
 * @brief Object with words at offsets 0x2c and 0x34
 */
struct Unk80241B08 {
    u8 pad_00[0x2c];
    u32 mField2C; // offset 0x2c, size 0x4
    u8 pad_30[0x4];
    u32 mField34; // offset 0x34, size 0x4
};

extern "C" void fn_80241B08(Unk80241B08* pObj) {
    pObj->mField2C = 0;
    pObj->mField34 = 4;
}

/**
 * @brief Three-word structure built by fn_8024177C
 */
struct Unk8024177C {
    void* mpData; // offset 0x0, size 0x4
    u32 mField4;  // offset 0x4, size 0x4
    u32 mField8;  // offset 0x8, size 0x4
};

extern "C" Unk8024177C* fn_802427DC(Unk8024177C* pObj);

extern "C" Unk8024177C* fn_8024177C(Unk8024177C* pObj) {
    pObj->mpData = ::operator new(4);
    pObj->mField4 = 0;
    pObj->mField8 = 0;
    return pObj;
}

extern "C" void* fn_80241C78(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_80240F20(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Object with a vtable at offset 0x0 and a word at offset 0x34
 */
struct Unk80241C34 {
    void* mpVtable; // offset 0x0, size 0x4
    u8 pad_04[0x30];
    u32 mField34; // offset 0x34, size 0x4
};

extern "C" Unk80241C34* fn_80241C34(Unk80241C34* pObj) {
    fn_802400A4(pObj);
    pObj->mField34 = 0;
    pObj->mpVtable = lbl_803C4C10;
    return pObj;
}

extern "C" void* fn_80240EE4(void* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4B78;
    return pObj;
}

/**
 * @brief Node of the lists walked by this unit
 */
struct ListNode {
    void** mpValue;   // offset 0x0, size 0x4
    ListNode* mpNext; // offset 0x4, size 0x4
};

/**
 * @brief List cursor at offset 0x20 of the list object
 */
struct ListState {
    u8 pad_00[0xC];
    ListNode* mpHead;    // offset 0xC, size 0x4
    u8 pad_10[0x10];
    ListNode* mpCurrent; // offset 0x20, size 0x4
    ListNode* mpNext;    // offset 0x24, size 0x4
};

/**
 * @brief Object holding the list object at offset 0xC
 */
struct ListHolder {
    u8 pad_00[0xC];
    ListState* mpList; // offset 0xC, size 0x4
};

/**
 * @brief Owner of a ListHolder at offset 0x8
 */
struct ListOwner {
    u8 pad_00[0x8];
    ListHolder* mpHolder; // offset 0x8, size 0x4
};

extern "C" void fn_80240008(void* pValue);
extern "C" void fn_8024002C(void* pValue);

static inline void* NextListValue(ListState* pList) {
    ListNode* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return *pNode->mpValue;
}

extern "C" void fn_802411C4(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    void* pValue;
    while ((pValue = NextListValue(pOwner->mpHolder->mpList)) != NULL) {
        fn_80240008(pValue);
    }
}

extern "C" void fn_80241244(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    void* pValue;
    while ((pValue = NextListValue(pOwner->mpHolder->mpList)) != NULL) {
        fn_8024002C(pValue);
    }
}

extern "C" void fn_80242224(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    void* pValue;
    while ((pValue = NextListValue(pOwner->mpHolder->mpList)) != NULL) {
        fn_80240008(pValue);
    }
}

extern "C" void fn_802422A4(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    void* pValue;
    while ((pValue = NextListValue(pOwner->mpHolder->mpList)) != NULL) {
        fn_8024002C(pValue);
    }
}

/**
 * @brief Element flagged by fn_80240FE0
 */
struct FlaggedEntry {
    u8 pad_00[0x34];
    u32 mFlags; // offset 0x34, size 0x4
};

static inline FlaggedEntry* NextFlaggedEntry(ListState* pList) {
    ListNode* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return (FlaggedEntry*)*pNode->mpValue;
}

extern "C" void fn_80240FE0(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    FlaggedEntry* pEntry;
    while ((pEntry = NextFlaggedEntry(pOwner->mpHolder->mpList)) != NULL) {
        pEntry->mFlags &= ~1;
    }
}

/**
 * @brief Object with an array of four pointers at offset 0x4 of its member
 */
struct ArrayOwner {
    u8 pad_00[0x8];
    struct ArrayHolder* mpHolder; // offset 0x8, size 0x4
};

struct ArrayHolder {
    u8 pad_00[0x4];
    void** mpEntries; // offset 0x4, size 0x4
};

extern "C" void fn_80240090(void* pValue);

extern "C" void fn_8024141C(ArrayOwner* pOwner) {
    for (s32 i = 3; i >= 0; i--) {
        fn_80240090(pOwner->mpHolder->mpEntries[i]);
    }
}

extern "C" void fn_8024247C(ArrayOwner* pOwner) {
    for (s32 i = 3; i >= 0; i--) {
        fn_80240090(pOwner->mpHolder->mpEntries[i]);
    }
}

extern "C" void* fn_80241CD0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_80241D2C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_801C7E14(void* pObj);
extern "C" void fn_801C7D34(void* pObj, int arg);
extern "C" void fn_801C74F8(void* pObj, float value);
extern "C" void fn_801C7C48(void* pObj, float value);
extern "C" void fn_801C7D28(void* pObj);
extern "C" float lbl_804C2D80;
extern "C" float lbl_804C2D84;

/**
 * @brief Object with floats at offsets 0xC and 0x2C
 */
struct Unk80240138 {
    u8 pad_00[0xC];
    float mField0C; // offset 0xC, size 0x4
    u8 pad_10[0x1C];
    float mField2C; // offset 0x2C, size 0x4
};

extern "C" void fn_80240138(Unk80240138* pObj, int count) {
    fn_801C7E14(pObj);
    pObj->mField2C = pObj->mField0C;
    while (--count >= 0) {
        fn_801C7D34(pObj, 0);
    }
    fn_801C74F8(pObj, lbl_804C2D80);
    fn_801C7C48(pObj, lbl_804C2D84);
    fn_801C7D28(pObj);
}

extern "C" void fn_80242820(Unk802417C0* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_801C81B4(void* pObj, int arg1, int arg2);
extern "C" void* lbl_803C4B68[];
extern "C" float lbl_804C2D88;

/**
 * @brief Object with a vtable at offset 0x0 and floats at offsets 0x2C and 0x30
 */
struct Unk80240404 {
    void* mpVtable; // offset 0x0, size 0x4
    u8 pad_04[0x28];
    float mField2C; // offset 0x2C, size 0x4
    float mField30; // offset 0x30, size 0x4
};

extern "C" Unk80240404* fn_80240404(Unk80240404* pObj) {
    fn_801C81B4(pObj, 0x12C, 0xC);
    float value = lbl_804C2D88;
    pObj->mpVtable = lbl_803C4B68;
    pObj->mField2C = value;
    pObj->mField30 = value;
    return pObj;
}

extern "C" float lbl_804A4770[3];
extern "C" float lbl_804BF670[2];
extern "C" float lbl_804C2D9C;
extern "C" float lbl_804C2DA0;

/**
 * @brief Object with floats at offsets 0x38 and 0x90..0xB4
 */
struct Unk80240D58 {
    u8 pad_00[0x38];
    float mField38; // offset 0x38, size 0x4
    u8 pad_3C[0x90 - 0x3C];
    float mField90; // offset 0x90, size 0x4
    float mField94; // offset 0x94, size 0x4
    float mField98; // offset 0x98, size 0x4
    float mField9C; // offset 0x9C, size 0x4
    float mFieldA0; // offset 0xA0, size 0x4
    float mFieldA4; // offset 0xA4, size 0x4
    float mFieldA8; // offset 0xA8, size 0x4
    float mFieldAC; // offset 0xAC, size 0x4
    float mFieldB0; // offset 0xB0, size 0x4
    u32 mFieldB4;   // offset 0xB4, size 0x4
};

// TODO(fork): 88.33% registers: the 0xB0 constant is loaded just before its store; retail hoists it to the
// top and keeps it in f0 while the main sequence uses f1.
extern "C" void fn_80240D58(Unk80240D58* pObj) {
    pObj->mField38 = lbl_804C2DA0;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mFieldB0 = lbl_804C2D9C;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 1;
}

extern "C" f32 lbl_804C2DD8;
extern "C" u32 lbl_804A47AC[];

/**
 * @brief Nine-word block copied verbatim from lbl_804A47AC
 */
struct Unk36 {
    u32 words[9];
};

/**
 * @brief Object initialized with the shared transform values
 */
struct Unk80240DD0 {
    u8 pad_00[0x8];
    f32 mField08;   // offset 0x8, size 0x4
    f32 mField0C;   // offset 0xC, size 0x4
    f32 mField10;   // offset 0x10, size 0x4
    Unk36 mField14; // offset 0x14, size 0x24
    f32 mField38;   // offset 0x38, size 0x4
    u8 pad_3C[0x24];
    u32 mField60;   // offset 0x60, size 0x4
    Unk36 mField64; // offset 0x64, size 0x24
    u8 pad_88[0x8];
    f32 mField90;   // offset 0x90, size 0x4
    f32 mField94;   // offset 0x94, size 0x4
    f32 mField98;   // offset 0x98, size 0x4
    f32 mField9C;   // offset 0x9C, size 0x4
    f32 mFieldA0;   // offset 0xA0, size 0x4
    f32 mFieldA4;   // offset 0xA4, size 0x4
    f32 mFieldA8;   // offset 0xA8, size 0x4
    f32 mFieldAC;   // offset 0xAC, size 0x4
    f32 mFieldB0;   // offset 0xB0, size 0x4
    u32 mFieldB4;   // offset 0xB4, size 0x4
};

// TODO(fork): 84.07% registers: retail keeps lbl_804C2DA0 in f1 and lbl_804C2DD8 in f0 from the prologue
// while this spelling loads each next to its store, so two loads land later than retail's.
extern "C" void fn_80240DD0(Unk80240DD0* pObj) {
    pObj->mField08 = lbl_804A4770[0];
    pObj->mFieldB0 = lbl_804C2DD8;
    pObj->mField0C = lbl_804A4770[1];
    pObj->mField10 = lbl_804A4770[2];
    pObj->mField14 = *(Unk36*)lbl_804A47AC;
    pObj->mField64 = pObj->mField14;
    pObj->mField38 = lbl_804C2DA0;
    pObj->mField60 = 0;
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 0;
}


extern "C" float lbl_804A6178[15];
extern "C" float lbl_804C2D98;
extern "C" float lbl_804C2DBC;
extern "C" float lbl_804C2DC4;
extern "C" float lbl_804C2E08;
extern "C" float lbl_804C2E0C;
extern "C" float lbl_804C2E10;
extern "C" float lbl_804C2E14;

extern "C" void fn_80240F7C() {
    lbl_804A6178[0] = lbl_804C2E08;
    lbl_804A6178[1] = lbl_804C2E0C;
    lbl_804A6178[2] = lbl_804C2D98;
    lbl_804A6178[3] = lbl_804C2E08;
    lbl_804A6178[4] = lbl_804C2E10;
    lbl_804A6178[5] = lbl_804C2DBC;
    lbl_804A6178[6] = lbl_804C2E08;
    lbl_804A6178[7] = lbl_804C2E10;
    lbl_804A6178[8] = lbl_804C2DC4;
    lbl_804A6178[9] = lbl_804C2D98;
    lbl_804A6178[10] = lbl_804C2E14;
    lbl_804A6178[11] = lbl_804C2DBC;
    lbl_804A6178[12] = lbl_804C2D98;
    lbl_804A6178[13] = lbl_804C2E14;
    lbl_804A6178[14] = lbl_804C2DC4;
}

extern "C" void* __construct_new_array(void* pBlock, void* pCtor, u32 arg3, u32 elemSize, u32 count);


/**
 * @brief Node of the list initialized by fn_8024169C
 */
struct Unk8024169C_Node {
    u32* mpValue;             // offset 0x0, size 0x4
    Unk8024169C_Node* mpNext; // offset 0x4, size 0x4
    Unk8024169C_Node* mpPrev; // offset 0x8, size 0x4
};

/**
 * @brief Array and two small pools initialized by fn_8024169C
 */
struct Unk8024169C_List {
    Unk8024169C_Node* mpNodeArray; // offset 0x0, size 0x4
    Unk8024169C_Node* mpLastNode;  // offset 0x4, size 0x4
    Unk8024169C_Node mHead;        // offset 0x8, size 0xC
    u32* mpValue;                  // offset 0x14, size 0x4
    Unk8024169C_Node* mpFreeNode;  // offset 0x18, size 0x4
    u32 mField1C;                  // offset 0x1C, size 0x4
    Unk8024169C_Node* mpCurrent;   // offset 0x20, size 0x4
    Unk8024169C_Node* mpNext;      // offset 0x24, size 0x4
};

/**
 * @brief Initializes a node list with numNodes nodes
 */
extern "C" Unk8024169C_List* fn_8024169C(Unk8024169C_List* pObj, s32 numNodes) {
    pObj->mHead.mpValue = (u32*)::operator new(4);
    pObj->mHead.mpNext = NULL;
    pObj->mHead.mpPrev = NULL;
    pObj->mpValue = (u32*)::operator new(4);
    pObj->mpFreeNode = NULL;
    pObj->mField1C = 0;

    Unk8024169C_Node* pNodeArray = (Unk8024169C_Node*)__construct_new_array(
        ::operator new[](numNodes * sizeof(Unk8024169C_Node) + 0x10),
        (void*)fn_8024177C, NULL, sizeof(Unk8024169C_Node), numNodes);

    pObj->mpNodeArray = pNodeArray;
    pObj->mHead.mpNext = NULL;
    pObj->mHead.mpPrev = NULL;
    pObj->mpLastNode = pNodeArray + numNodes - 1;
    pObj->mField1C = 0;
    pObj->mpFreeNode = pNodeArray;

    Unk8024169C_Node* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pObj->mpLastNode);

    pNode->mpNext = NULL;
    pObj->mpCurrent = 0;
    pObj->mpNext = 0;
    return pObj;
}

/**
 * @brief Object updated by fn_8024037C
 */
struct Unk8024037C {
    u8 pad_00[0x4];
    u16 mField04; // offset 0x4, size 0x2
    u8 pad_06[0x6];
    f32 mField0C; // offset 0xC, size 0x4
    u8 pad_10[0x4];
    s32 mField14; // offset 0x14, size 0x4
    u8 pad_18[0x14];
    f32 mField2C; // offset 0x2C, size 0x4
    f32 mField30; // offset 0x30, size 0x4
};

extern "C" void fn_801C7FC0(void* pObj);



// Declarations of data and functions used by fn_80241B1C
extern "C" char lbl_8038BB08[];
extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor,
                                                          void* pFile,
                                                          const char* pName);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout,
                                               const char* pName);

/**
 * @brief Creates this unit's title layout and looks up its panes
 */
struct Unk80241B1C {
    u8 pad_00[0x8];
    void* mpLayout; // offset 0x8, size 0x4
    void* mField0C; // offset 0xC, size 0x4
    void* mField10; // offset 0x10, size 0x4
    void* mField14; // offset 0x14, size 0x4
    void* mField18; // offset 0x18, size 0x4
    void* mField1C; // offset 0x1C, size 0x4
    void* mField20; // offset 0x20, size 0x4
    void* mField24; // offset 0x24, size 0x4
    void* mField28; // offset 0x28, size 0x4
};

extern "C" void fn_80241B1C(Unk80241B1C* pObj) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(void**)((u8*)spInstance__20RPUtlGameResourceMgr + 0x8), lbl_8038BB08,
        NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_8038BB08 + 0xF);
    pObj->mField0C =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->mpLayout, NULL, pAccessor, lbl_8038BB08 + 0x23);
    pObj->mField10 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->mpLayout, NULL, pAccessor, lbl_8038BB08 + 0x40);
    pObj->mField14 =
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->mpLayout, NULL, pAccessor, lbl_8038BB08 + 0x5B);

    pObj->mField18 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_8038BB08 + 0x75);
    pObj->mField1C = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_8038BB08 + 0x85);
    pObj->mField20 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_8038BB08 + 0x95);
    pObj->mField24 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_8038BB08 + 0xA5);
    pObj->mField28 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_8038BB08 + 0xA5);
}

extern "C" void fn_80240074(void* pValue);

/**
 * @brief Constructs one node of the array allocated by fn_802426FC
 */
extern "C" Unk8024177C* fn_802427DC(Unk8024177C* pObj) {
    pObj->mpData = ::operator new(4);
    pObj->mField4 = 0;
    pObj->mField8 = 0;
    return pObj;
}

/**
 * @brief Initializes a node list with numNodes nodes
 */
extern "C" Unk8024169C_List* fn_802426FC(Unk8024169C_List* pObj, s32 numNodes) {
    pObj->mHead.mpValue = (u32*)::operator new(4);
    pObj->mHead.mpNext = NULL;
    pObj->mHead.mpPrev = NULL;
    pObj->mpValue = (u32*)::operator new(4);
    pObj->mpFreeNode = NULL;
    pObj->mField1C = 0;

    Unk8024169C_Node* pNodeArray = (Unk8024169C_Node*)__construct_new_array(
        ::operator new[](numNodes * sizeof(Unk8024169C_Node) + 0x10),
        (void*)fn_802427DC, NULL, sizeof(Unk8024169C_Node), numNodes);

    pObj->mpNodeArray = pNodeArray;
    pObj->mHead.mpNext = NULL;
    pObj->mHead.mpPrev = NULL;
    pObj->mpLastNode = pNodeArray + numNodes - 1;
    pObj->mField1C = 0;
    pObj->mpFreeNode = pNodeArray;

    Unk8024169C_Node* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pObj->mpLastNode);

    pNode->mpNext = NULL;
    pObj->mpCurrent = 0;
    pObj->mpNext = 0;
    return pObj;
}

/**
 * @brief Object holding two node lists, an object array and its count
 */
struct Unk80242600_Holder {
    void* mpVtable;             // offset 0x0, size 0x4
    void** mpObjects;           // offset 0x4, size 0x4
    s32 mNumObject;             // offset 0x8, size 0x4
    Unk8024169C_List* mpList[2]; // offset 0xC, size 0x8
};

/**
 * @brief Resets both node lists and refills the second one
 */
extern "C" void fn_80242600(Unk80242600_Holder* pObject) {
    {
        Unk8024169C_List* pList = pObject->mpList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    {
        Unk8024169C_List* pList = pObject->mpList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    Unk8024169C_List* pList;
    void* pObject2;
    Unk8024169C_Node* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pObject->mpList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObjects + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}

/**
 * @brief Object with a holder at offset 0x8
 */
struct Unk80242324 {
    u8 pad_00[0x8];
    Unk80242600_Holder* mpHolder; // offset 0x8, size 0x4
};

/**
 * @brief Resets both node lists, refills the second one and frees four entries
 */
extern "C" void fn_80242324(Unk80242324* pObj) {
    Unk80242600_Holder* pHolder = pObj->mpHolder;
    {
        Unk8024169C_List* pList = pHolder->mpList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    {
        Unk8024169C_List* pList = pHolder->mpList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    Unk8024169C_List* pList;
    void* pObject2;
    Unk8024169C_Node* pFreeNode;
    s32 offset;
    s32 i = pHolder->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pHolder->mpObjects + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);

    for (s32 j = 3; j >= 0; j--) {
        fn_80240074(pObj->mpHolder->mpObjects[j]);
    }
}
extern "C" void* lbl_803C4BEC[];
extern "C" void* lbl_803C4BE0[];
extern "C" void fn_802415A0(Unk80242600_Holder* pObject);

/**
 * @brief Object holding four entries and the two node lists that walk them
 */
class RP_DEBUG_STUB_2 {
public:
    RP_DEBUG_STUB_2();             // defined in another unit
    void* mpVtable;                // offset 0x0, size 0x4
    void** mpObjects;              // offset 0x4, size 0x4
    s32 mNumObject;                // offset 0x8, size 0x4
    Unk8024169C_List* mpList[2];   // offset 0xC, size 0x8
};

/**
 * @brief Entry object created by fn_80241C34
 */
struct Unk80241C34Entry {
    u8 pad_00[0x38];
    RP_DEBUG_STUB_2* mpOwner; // offset 0x38, size 0x4
};

/**
 * @brief Object with a vtable and a holder at offset 0x8
 */
struct Unk80241478 {
    void* mpVtable;               // offset 0x0, size 0x4
    u8 pad_04[0x4];
    RP_DEBUG_STUB_2* mpHolder;    // offset 0x8, size 0x4
};

// TODO(fork): 76.09% registers: the only byte-identical spelling calls the base constructor by its
// mangled name (R13: `__ct__15RP_DEBUG_STUB_2Fv`); `new RP_DEBUG_STUB_2` moves that call before the
// null check and costs a wider frame, so the class spelling stays and the rest of the shape matches.
/**
 * @brief Constructs this object and its holder
 */
extern "C" Unk80241478* fn_80241478(Unk80241478* pObj) {
    fn_802400A4(pObj);
    pObj->mpVtable = lbl_803C4BEC;

    RP_DEBUG_STUB_2* pHolder = new RP_DEBUG_STUB_2;
    if (pHolder != NULL) {
        pHolder->mpVtable = lbl_803C4BE0;
        pHolder->mNumObject = 4;
        pHolder->mpObjects = (void**)::operator new[](0x10);

        s32 offset;
        s32 i = pHolder->mNumObject - 1;
        offset = i * 4;
        do {
            Unk80241C34* pEntry = (Unk80241C34*)::operator new(0x3C);
            if (pEntry != NULL) {
                pEntry = fn_80241C34(pEntry);
            }
            *(Unk80241C34**)((u8*)pHolder->mpObjects + offset) = pEntry;
            i--;
            offset -= 4;
        } while (i >= 0);

        Unk8024169C_List* pList0 = (Unk8024169C_List*)::operator new(0x28);
        if (pList0 != NULL) {
            pList0 = fn_8024169C(pList0, pHolder->mNumObject);
        }
        pHolder->mpList[0] = pList0;

        Unk8024169C_List* pList1 = (Unk8024169C_List*)::operator new(0x28);
        if (pList1 != NULL) {
            pList1 = fn_8024169C(pList1, pHolder->mNumObject);
        }
        pHolder->mpList[1] = pList1;

        fn_802415A0((Unk80242600_Holder*)pHolder);
    }
    pObj->mpHolder = pHolder;

    s32 offset;
    RP_DEBUG_STUB_2* pOwner;
    s32 i = 3;
    offset = 0xC;
    do {
        pOwner = pObj->mpHolder;
        i--;
        ((Unk80241C34Entry*)*(void**)((u8*)pOwner->mpObjects + offset))->mpOwner =
            pOwner;
        offset -= 4;
    } while (i >= 0);

    return pObj;
}

/**
 * @brief Entry object created by fn_80242B3C
 */
struct Unk80242828 {
    void** ppVtbl;   // offset 0x0, size 0x4
    u8 pad_04[0x4];
    void* pObjs[4];  // offset 0x8, size 0x10
    f32 field_0x18;  // offset 0x18, size 0x4
    f32 field_0x1C;  // offset 0x1C, size 0x4
    f32 field_0x20;  // offset 0x20, size 0x4
    u32 field_0x24;  // offset 0x24, size 0x4
    u32 field_0x28;  // offset 0x28, size 0x4
    void* pField2C;  // offset 0x2C, size 0x4
    s32 field_0x30;  // offset 0x30, size 0x4
    void* pField34;  // offset 0x34, size 0x4
};

// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
extern "C" Unk80242828* fn_80242B3C(Unk80242828* pObj);
extern "C" void* lbl_803C4C38[];
extern "C" void* lbl_803C4C44[];

/**
 * @brief Object with a vtable and a holder at offset 0x8
 */
struct Unk802424D8 {
    void* mpVtable;              // offset 0x0, size 0x4
    u8 pad_04[0x4];
    Unk80242600_Holder* mpHolder; // offset 0x8, size 0x4
};

/**
 * @brief Constructs this object and its holder
 */
extern "C" Unk802424D8* fn_802424D8(Unk802424D8* pObj) {
    fn_802400A4(pObj);
    pObj->mpVtable = lbl_803C4C44;

    Unk80242600_Holder* pHolder = (Unk80242600_Holder*)::operator new(0x14);
    if (pHolder != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(pHolder);
        pHolder->mpVtable = lbl_803C4C38;
        pHolder->mNumObject = 4;
        pHolder->mpObjects = (void**)::operator new[](0x10);

        s32 offset;
        s32 i = pHolder->mNumObject - 1;
        offset = i * 4;
        do {
            Unk80242828* pEntry = (Unk80242828*)::operator new(0x38);
            if (pEntry != NULL) {
                pEntry = fn_80242B3C(pEntry);
            }
            *(Unk80242828**)((u8*)pHolder->mpObjects + offset) = pEntry;
            i--;
            offset -= 4;
        } while (i >= 0);

        Unk8024169C_List* pList0 = (Unk8024169C_List*)::operator new(0x28);
        if (pList0 != NULL) {
            pList0 = fn_802426FC(pList0, pHolder->mNumObject);
        }
        pHolder->mpList[0] = pList0;

        Unk8024169C_List* pList1 = (Unk8024169C_List*)::operator new(0x28);
        if (pList1 != NULL) {
            pList1 = fn_802426FC(pList1, pHolder->mNumObject);
        }
        pHolder->mpList[1] = pList1;

        fn_80242600(pHolder);
    }
    pObj->mpHolder = pHolder;

    s32 offset;
    Unk80242600_Holder* pOwner;
    s32 i = 3;
    offset = 0xC;
    do {
        pOwner = pObj->mpHolder;
        i--;
        ((Unk80242828*)*(void**)((u8*)pOwner->mpObjects + offset))->pField2C = pOwner;
        offset -= 4;
    } while (i >= 0);

    return pObj;
}

extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMessage, u32 id, u32 id2, s32 arg, ...);
extern "C" u32 lbl_8038BBC0[3];
extern "C" u32 lbl_8038BBCC[3];
extern "C" u8* lbl_804BF768;

/**
 * @brief Sports Pack context, as seen by the message functions
 */
struct Unk80241D88_CtxSub {
    u8 pad_00[0x20];
    void* field_0x20; // offset 0x20, size 0x4
};

struct Unk80241D88_Ctx {
    u8 pad_00[0x14];
    Unk80241D88_CtxSub* field_0x14; // offset 0x14, size 0x4
    u8 pad_18[0x1C];
    void* field_0x34;              // offset 0x34, size 0x4
};

/**
 * @brief Holder of two node lists and an entry array
 */
struct Unk80241D88_Holder {
    void* mpVtable;              // offset 0x0, size 0x4
    Unk80242828** mpEntries;     // offset 0x4, size 0x4
    s32 mNumEntry;               // offset 0x8, size 0x4
    Unk8024169C_List* mpList[2];  // offset 0xC, size 0x8
};

struct Unk80241D88 {
    u8 pad_00[0x8];
    Unk80241D88_Holder* mpHolder; // offset 0x8, size 0x4
};

static inline Unk80242828* NextEntry(Unk8024169C_List* pList) {
    Unk8024169C_Node* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return (Unk80242828*)*pNode->mpValue;
}

/**
 * @brief Hands the next free entry the given transform and message ids
 */
extern "C" void fn_80241D88(Unk80241D88* pObj, f32* pVec, s32 index, u32 value) {
    pObj->mpHolder->mpList[0]->mpCurrent = NULL;
    pObj->mpHolder->mpList[0]->mpNext =
        pObj->mpHolder->mpList[0]->mHead.mpNext;

    Unk80242828* pEntry;
    while ((pEntry = NextEntry(pObj->mpHolder->mpList[0])) != NULL) {
        pEntry->field_0x28 &= ~1;
    }

    s32 count =
        ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x14->field_0x20 != 0;
    do {
        Unk8024169C_Node* pNode = pObj->mpHolder->mpList[1]->mHead.mpNext;
        if (pNode == NULL) {
            pEntry = NULL;
        } else {
            pEntry = (Unk80242828*)*pNode->mpValue;
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pObj->mpHolder->mpList[1]->mpNext) {
                pObj->mpHolder->mpList[1]->mpNext = pNode->mpNext;
            }
            pNode->mpNext = pObj->mpHolder->mpList[1]->mpFreeNode;
            pObj->mpHolder->mpList[1]->mpFreeNode = pNode;
        }

        if (pEntry != NULL) {
            Unk8024169C_Node* pFreeNode = pObj->mpHolder->mpList[0]->mpFreeNode;
            if (pFreeNode != NULL) {
                pObj->mpHolder->mpList[0]->mpFreeNode = pFreeNode->mpNext;
            }
            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = (u32)pEntry;
                pFreeNode->mpNext = pObj->mpHolder->mpList[0]->mHead.mpNext;
                pFreeNode->mpPrev = &pObj->mpHolder->mpList[0]->mHead;
                if (pObj->mpHolder->mpList[0]->mHead.mpNext != NULL) {
                    pObj->mpHolder->mpList[0]->mHead.mpNext->mpPrev = pFreeNode;
                }
                pObj->mpHolder->mpList[0]->mHead.mpNext = pFreeNode;
            }
        }

        if (pEntry != NULL) {
            fn_80240074(pEntry);
            pEntry->field_0x24 = count;
            pEntry->field_0x18 = pVec[0];
            pEntry->field_0x1C = pVec[1];
            pEntry->field_0x20 = pVec[2];
            pEntry->field_0x30 = value;
            pEntry->pField34 = pVec;

            u32 ids1[3] = {lbl_8038BBC0[0], lbl_8038BBC0[1], lbl_8038BBC0[2]};
            u32 ids2[3] = {lbl_8038BBCC[0], lbl_8038BBCC[1], lbl_8038BBCC[2]};

            setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
                pEntry->pObjs[2], ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34,
                ids1[index], ids2[index], 0);
            setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
                pEntry->pObjs[3], ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34,
                ids1[index], ids2[index], 0);

            pEntry->field_0x28 |= 1;
        }
        count--;
    } while (count >= 0);
}

/**
 * @brief Hands the next free entry the given transform and message ids
 */
extern "C" void fn_80241FD4(Unk80241D88* pObj, f32* pVec, s32 index, u32 value) {
    pObj->mpHolder->mpList[0]->mpCurrent = NULL;
    pObj->mpHolder->mpList[0]->mpNext =
        pObj->mpHolder->mpList[0]->mHead.mpNext;

    Unk80242828* pEntry;
    while ((pEntry = NextEntry(pObj->mpHolder->mpList[0])) != NULL) {
        pEntry->field_0x28 &= ~1;
    }

    s32 count =
        ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x14->field_0x20 != 0;
    do {
        Unk8024169C_Node* pNode = pObj->mpHolder->mpList[1]->mHead.mpNext;
        if (pNode == NULL) {
            pEntry = NULL;
        } else {
            pEntry = (Unk80242828*)*pNode->mpValue;
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pObj->mpHolder->mpList[1]->mpNext) {
                pObj->mpHolder->mpList[1]->mpNext = pNode->mpNext;
            }
            pNode->mpNext = pObj->mpHolder->mpList[1]->mpFreeNode;
            pObj->mpHolder->mpList[1]->mpFreeNode = pNode;
        }

        if (pEntry != NULL) {
            Unk8024169C_Node* pFreeNode = pObj->mpHolder->mpList[0]->mpFreeNode;
            if (pFreeNode != NULL) {
                pObj->mpHolder->mpList[0]->mpFreeNode = pFreeNode->mpNext;
            }
            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = (u32)pEntry;
                pFreeNode->mpNext = pObj->mpHolder->mpList[0]->mHead.mpNext;
                pFreeNode->mpPrev = &pObj->mpHolder->mpList[0]->mHead;
                if (pObj->mpHolder->mpList[0]->mHead.mpNext != NULL) {
                    pObj->mpHolder->mpList[0]->mHead.mpNext->mpPrev = pFreeNode;
                }
                pObj->mpHolder->mpList[0]->mHead.mpNext = pFreeNode;
            }
        }

        if (pEntry != NULL) {
            fn_80240074(pEntry);
            pEntry->field_0x24 = count;
            pEntry->field_0x18 = pVec[0];
            pEntry->field_0x1C = pVec[1];
            pEntry->field_0x20 = pVec[2];
            pEntry->field_0x30 = value;
            pEntry->pField34 = NULL;

            u32 ids1[3] = {lbl_8038BBC0[0], lbl_8038BBC0[1], lbl_8038BBC0[2]};
            u32 ids2[3] = {lbl_8038BBCC[0], lbl_8038BBCC[1], lbl_8038BBCC[2]};

            setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
                pEntry->pObjs[2], ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34,
                ids1[index], ids2[index], 0);
            setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
                pEntry->pObjs[3], ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34,
                ids1[index], ids2[index], 0);

            pEntry->field_0x28 |= 1;
        }
        count--;
    } while (count >= 0);
}

/**
 * @brief Object with a vtable and a holder at offset 0x8
 */
struct Unk802412C4 {
    u8 pad_00[0x8];
    Unk80242600_Holder* mpHolder; // offset 0x8, size 0x4
};

/**
 * @brief Resets both node lists, refills the second one and frees four entries
 *
 * @param pObj Object
 */
extern "C" void fn_802412C4(Unk802412C4* pObj) {
    Unk80242600_Holder* pHolder = pObj->mpHolder;
    {
        Unk8024169C_List* pList = pHolder->mpList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    {
        Unk8024169C_List* pList = pHolder->mpList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    Unk8024169C_List* pList;
    void* pObject;
    Unk8024169C_Node* pFreeNode;
    s32 offset;
    s32 i = pHolder->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpList[1];
        pFreeNode = pList->mpFreeNode;
        pObject = *(void**)((u8*)pHolder->mpObjects + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);

    for (s32 j = 3; j >= 0; j--) {
        fn_80240074(pObj->mpHolder->mpObjects[j]);
    }
}

/**
 * @brief Resets both node lists and refills the second one
 *
 * @param pObject Object
 */
extern "C" void fn_802415A0(Unk80242600_Holder* pObject) {
    {
        Unk8024169C_List* pList = pObject->mpList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    {
        Unk8024169C_List* pList = pObject->mpList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mField1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        Unk8024169C_Node* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->mpCurrent = 0;
        pList->mpNext = 0;
    }

    Unk8024169C_List* pList;
    void* pObject2;
    Unk8024169C_Node* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pObject->mpList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObjects + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}

extern "C" void fn_801C7FC0(void* pObj);
extern "C" float lbl_804C2D90;

/**
 * @brief Updates the state of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8024037C(Unk8024037C* pObj) {
    fn_801C7FC0(pObj);

    switch (pObj->mField14) {
    case 0:
        break;
    case 1: {
        f32 f2;
        f32 f3 = pObj->mField0C;
        f2 = pObj->mField2C;

        if (f3 > f2) {
            pObj->mField30 = f2 + ((f32)pObj->mField04 - f3);
        } else {
            pObj->mField30 = f2 - f3;
        }
        break;
    }
    case 2:
        break;
    }
}
