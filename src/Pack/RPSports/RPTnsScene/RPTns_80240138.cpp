#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80242828.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <types.h>
#include <math.h>

// CodeWarrior runtime routines, as this unit calls them
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

// Declarations of functions defined in other units
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_802400A4(void* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_803C4B78[];
extern "C" void* lbl_803C4C10[];

#include <revolution/MTX/vec.h>

/**
 * @brief Object at lbl_804BF768, as seen by fn_80240B04
 */
struct Unk80240B04_Sub {
    u8 pad_00[0x178];
    u8* mp178; // offset 0x178, size 0x4
};

struct Unk80240B04_Sub2 {
    u8 pad_00[0xA8];
    f32 mUnkA8; // offset 0xA8, size 0x4
};

struct Unk80240B04_Ctx {
    u8 pad_00[0x24];
    Unk80240B04_Sub* mp24; // offset 0x24, size 0x4
};

/**
 * @brief Object fn_80240B04 updates
 */
struct Unk80240B04 {
    u8 pad_00[0x8];
    f32 m08;     // at 0x8
    f32 m0C;     // at 0xC
    f32 m10;     // at 0x10
    f32 m14[3];  // at 0x14
    f32 m20[3];  // at 0x20
    f32 m2C[3];  // at 0x2C
    f32 m38;     // at 0x38
    u8 pad_3C[0x24]; // at 0x3C
    u8* mp60;    // at 0x60
    f32 m64[3];  // at 0x64
    f32 m70[3];  // at 0x70
    f32 m7C[3];  // at 0x7C
    f32 m88;     // at 0x88
    f32 m8C;     // at 0x8C
    nw4r::math::VEC2 mVec90; // at 0x90
    f32 m98;     // at 0x98
    f32 m9C;     // at 0x9C
    f32 mA0;     // at 0xA0
    f32 mA4;     // at 0xA4
    f32 mA8;     // at 0xA8
    f32 mAC;     // at 0xAC
    f32 mB0;     // at 0xB0
    u32 mB4;     // at 0xB4
};

extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
float lbl_804A6178[16];
extern "C" const float lbl_804C2D98;
extern "C" u8* lbl_804BF768;
extern "C" f32 lbl_804A477C[];
extern "C" f32 lbl_804A4788[];
extern "C" f32 lbl_804A4794[];
extern "C" int fn_801BE1A8(f32* pDst, f32* pSrc);
extern "C" void fn_802281FC(void* pObj, f32* p1, f32* p2, f32* p3, f32* p4);
extern "C" void fn_801BDDE0(f32* pOut, f32* pBasis, nw4r::math::MTX34* pMtx);
extern "C" double pow(double x, double y);

/**
 * @brief Object with a layout at offset 0x8
 */
struct Unk802417C0 {
    char unk0[0x8];        // at 0x0
    RPSysLayout* mpLayout; // at 0x8
};

/**
 * @brief Object with a word at offset 0x60
 */
struct Unk80240AF8 {
    u8 pad_00[0x60];
    u32 mField; // offset 0x60, size 0x4
};

/**
 * @brief Object with words at offsets 0x2c and 0x34
 */
struct Unk80241B08 {
    u8 pad_00[0x2c];
    u32 mField2C; // offset 0x2c, size 0x4
    u8 pad_30[0x4];
    u32 mField34; // offset 0x34, size 0x4
};

/**
 * @brief Three-word structure built by fn_8024177C
 */
struct Unk8024177C {
    void* mpData; // offset 0x0, size 0x4
    u32 mField4;  // offset 0x4, size 0x4
    u32 mField8;  // offset 0x8, size 0x4
};

extern "C" Unk8024177C* fn_802427DC(Unk8024177C* pObj);

/**
 * @brief Object with a vtable at offset 0x0 and a word at offset 0x34
 */
struct Unk80241C34 {
    void* mpVtable; // offset 0x0, size 0x4
    u8 pad_04[0x30];
    u32 mField34; // offset 0x34, size 0x4
};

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

/**
 * @brief Element flagged by fn_80240FE0
 */
struct FlaggedEntry {
    u8 pad_00[0x34];
    u32 mFlags; // offset 0x34, size 0x4
};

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

extern "C" void fn_801C7E14(void* pObj);
extern "C" void fn_801C7D34(void* pObj, int arg);
extern "C" void fn_801C74F8(void* pObj, float value);
extern "C" void fn_801C7C48(void* pObj, float value);
extern "C" void fn_801C7D28(void* pObj);

/**
 * @brief Object with floats at offsets 0xC and 0x2C
 */
struct Unk80240138 {
    u8 pad_00[0xC];
    float mField0C; // offset 0xC, size 0x4
    u8 pad_10[0x1C];
    float mField2C; // offset 0x2C, size 0x4
};

extern "C" void fn_801C81B4(void* pObj, int arg1, int arg2);
extern "C" void* lbl_803C4B68[];

/**
 * @brief Object with a vtable at offset 0x0 and floats at offsets 0x2C and 0x30
 */
struct Unk80240404 {
    void* mpVtable; // offset 0x0, size 0x4
    u8 pad_04[0x28];
    float mField2C; // offset 0x2C, size 0x4
    float mField30; // offset 0x30, size 0x4
};

#include <Pack/RPKernel/RPSysEffectBase.h>

extern "C" char lbl_8038BAE0[];
extern "C" void fn_8023C0F8(RPSysEffect* pEffect, s32 flag, f32 value);
extern "C" void fn_8022A988(void* pObj);

/**
 * @brief Subobject of the Sports Pack context at 0x28 (fabricated: only the
 * pointer at 0x2C is read)
 */
struct Unk802401B0_Sub {
    char unk00[0x2C]; // at 0x0
    void* mpUnk2C;    // at 0x2C
};

/**
 * @brief Sports Pack context as fn_802401B0 reads it (fabricated)
 */
struct Unk802401B0_Ctx {
    char unk00[0x28];           // at 0x0
    Unk802401B0_Sub* mpUnk28;   // at 0x28
};

extern "C" float lbl_804A4770[3];
extern "C" float lbl_804BF670[2];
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


extern "C" const float lbl_804C2D98;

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

/**
 * @brief The game resource manager, as far as the archive list is concerned
 *
 * TODO(fork): placeholder name; RPUtlGameResourceMgr's own header cannot be
 * included while this unit still holds a copy of its base class, and the class
 * reaches its archive list after the vtable pointer it inherits.
 */
struct Unk803C4B58 {
    void* mpVtable;      // at 0x0
    void* mpArchives[5]; // at 0x4
};

struct Unk80242600_Holder;

/**
 * @brief Object the server icon aims at, read through its vector at 0x44
 */
struct Unk802417C8Target {
    u8 pad_00[0x44];     // at 0x0
    EGG::Vector3f mVec44; // at 0x44
};

/**
 * @brief The server icon layout of the tennis scene, as fn_80241B1C fills it
 *
 * TODO(fork): placeholder name; the class is the one of vtable lbl_803C4C10.
 * fn_80241B1C loads the "serverIcon" archive and keeps what it finds: the
 * layout at 0x8, the point/out/in animations at 0xC to 0x14, the N_, W_ and
 * P_ panes at 0x18 to 0x24 and the T_ textbox at 0x28.
 */
struct Unk80241B1C {
    char unk0[0x8];               // at 0x0
    RPSysLayout* mpLayout;        // at 0x8
    RPSysLytAnmObj* mpAnmObj0C;   // at 0xC
    RPSysLytAnmObj* mpAnmObj10;   // at 0x10
    RPSysLytAnmObj* mpAnmObj14;   // at 0x14
    nw4r::lyt::Pane* mpPaneN;     // at 0x18
    nw4r::lyt::Pane* mpPaneW;     // at 0x1C
    nw4r::lyt::Pane* mpPaneP;     // at 0x20
    nw4r::lyt::Pane* mpPaneUnk24; // at 0x24
    RPSysLytTextBox* mpTextBoxT;  // at 0x28
    Unk802417C8Target* mpTarget;  // at 0x2C
    s32 mScreen;                  // at 0x30
    u32 mFlags;                   // at 0x34
    Unk80242600_Holder* mpHolder; // at 0x38
};

//! @brief Context object at lbl_804BF768, as the screen projection reads it
struct Unk802417C8Ctx {
    u8 pad_00[0x14]; // at 0x0
    void* mpUnk14;   // at 0x14
};

extern "C" s32 fn_8023198C(void* pMgr, s32 index,
                           const EGG::Vector3f* pSrc, EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);

extern "C" void fn_80240074(void* pValue);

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
 * @brief Object with a holder at offset 0x8
 */
struct Unk80242324 {
    u8 pad_00[0x8];
    Unk80242600_Holder* mpHolder; // offset 0x8, size 0x4
};
extern "C" void* lbl_803C4BEC[];
extern "C" void* lbl_803C4BE0[];
extern "C" void fn_802415A0(Unk80242600_Holder* pObject);

struct Unk80241478_Holder;

/**
 * @brief Entry object created by fn_80241C34
 */
struct Unk80241C34Entry {
    u8 pad_00[0x38];
    Unk80241478_Holder* mpOwner; // offset 0x38, size 0x4
};

/**
 * @brief Object with a vtable and a holder at offset 0x8
 */
struct Unk80241478 {
    void* mpVtable;               // offset 0x0, size 0x4
    u8 pad_04[0x4];
    Unk80241478_Holder* mpHolder; // offset 0x8, size 0x4
};

struct Unk80241478_Holder {
    void* mpVtable;                // offset 0x0, size 0x4
    void** mpObjects;              // offset 0x4, size 0x4
    s32 mNumObject;                // offset 0x8, size 0x4
    Unk8024169C_List* mpList[2];   // offset 0xC, size 0x8
};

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

extern "C" u32 lbl_804C2E18;
extern "C" u32 lbl_804C2E1C;

/**
 * @brief Object with a vtable and a holder at offset 0x8
 */
struct Unk802412C4 {
    u8 pad_00[0x8];
    Unk80242600_Holder* mpHolder; // offset 0x8, size 0x4
};

extern "C" void fn_801C7FC0(void* pObj);

static inline void* NextListValue(ListState* pList) {
    ListNode* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return *pNode->mpValue;
}

static inline FlaggedEntry* NextFlaggedEntry(ListState* pList) {
    ListNode* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return (FlaggedEntry*)*pNode->mpValue;
}

static inline Unk80242828* NextEntry(Unk8024169C_List* pList) {
    Unk8024169C_Node* pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    pList->mpCurrent = pNode;
    pList->mpNext = pNode->mpNext;
    return (Unk80242828*)*pNode->mpValue;
}

// TODO(fork): the object is the class of vtable lbl_803C4C68, whose declaration
// is local to RPTns_80242828.cpp; it keeps its layout pointer at 0x8 too, so this
// unit's placeholder stands in for it.
extern "C" void fn_80242820(Unk802417C0* pObj) {
    pObj->mpLayout->draw();
}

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

extern "C" void fn_8024247C(ArrayOwner* pOwner) {
    for (s32 i = 3; i >= 0; i--) {
        fn_80240090(pOwner->mpHolder->mpEntries[i]);
    }
}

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

extern "C" void fn_802422A4(ListOwner* pOwner) {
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

/**
 * @brief Hands pEntry to the free list of pList, or returns NULL without one
 */
static inline Unk80242828* PushEntry(Unk8024169C_List* pList,
                                     Unk80242828* pEntry) {
    if (pEntry == NULL) {
        return NULL;
    }
    Unk8024169C_Node* pFreeNode = pList->mpFreeNode;
    if (pFreeNode != NULL) {
        pList->mpFreeNode = pFreeNode->mpNext;
    }
    if (pFreeNode != NULL) {
        *pFreeNode->mpValue = (u32)pEntry;
        pFreeNode->mpNext = pList->mHead.mpNext;
        pFreeNode->mpPrev = &pList->mHead;
        if (pList->mHead.mpNext != NULL) {
            pList->mHead.mpNext->mpPrev = pFreeNode;
        }
        pList->mHead.mpNext = pFreeNode;
    }
    return pEntry;
}

/**
 * @brief Takes the next node of pList out of it and returns its entry
 */
static inline Unk80242828* PopEntry(Unk80241D88_Holder* pHolder) {
    Unk8024169C_List* pList = pHolder->mpList[1];
    Unk8024169C_Node* pNode = pList->mHead.mpNext;
    if (pNode == NULL) {
        return NULL;
    }
    Unk80242828* pEntry = (Unk80242828*)*pNode->mpValue;
    if (pNode->mpNext != NULL) {
        pNode->mpNext->mpPrev = pNode->mpPrev;
    }
    if (pNode->mpPrev != NULL) {
        pNode->mpPrev->mpNext = pNode->mpNext;
    }
    if (pNode == pList->mpNext) {
        pList->mpNext = pNode->mpNext;
    }
    pNode->mpNext = pList->mpFreeNode;
    pList->mpFreeNode = pNode;
    return pEntry;
}

/**
 * @brief Hands the next free entry the given transform and message ids
 */
// TODO(fork): 96.65% registers: the list helpers' scratch registers are permuted from
// retail's and the pVec stores are scheduled differently.
extern "C" void fn_80241FD4(Unk80241D88* pObj, f32* pVec, s32 index, u32 value) {
    {
        Unk8024169C_List* pList = pObj->mpHolder->mpList[0];
        pList->mpCurrent = NULL;
        pList->mpNext = pList->mHead.mpNext;
    }

    Unk80242828* pEntry;
    while ((pEntry = NextEntry(pObj->mpHolder->mpList[0])) != NULL) {
        pEntry->field_0x28 &= ~1;
    }

    s32 count =
        ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x14->field_0x20 != 0;
    do {
        Unk80241D88_Holder* pHolder = pObj->mpHolder;
        pEntry = PopEntry(pHolder);

        pEntry = PushEntry(pHolder->mpList[0], pEntry);

        if (pEntry == NULL) {
            break;
        }
        fn_80240074(pEntry);
        pEntry->field_0x24 = count;
        pEntry->field_0x18 = pVec[0];
        pEntry->field_0x1C = pVec[1];
        pEntry->field_0x20 = pVec[2];
        pEntry->field_0x30 = value;
        pEntry->pField34 = NULL;

        u32 ids2[3];
        u32 ids1[3];
        *(UnkRow*)ids1 = *(UnkRow*)lbl_8038BBC0;
        *(UnkRow*)ids2 = *(UnkRow*)lbl_8038BBCC;
        void* pField34 = ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34;

        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            pEntry->pObjs[2], pField34, ids1[index], ids2[index], 0);
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            pEntry->pObjs[3], pField34, ids1[index], ids2[index], 0);

        pEntry->field_0x28 |= 1;
        count--;
    } while (count >= 0);
}

// TODO(fork): 96.63% registers: the list helpers' scratch registers are permuted from
// retail's and the pVec stores are scheduled differently.
extern "C" void fn_80241D88(Unk80241D88* pObj, f32* pVec, s32 index, u32 value) {
    {
        Unk8024169C_List* pList = pObj->mpHolder->mpList[0];
        pList->mpCurrent = NULL;
        pList->mpNext = pList->mHead.mpNext;
    }

    Unk80242828* pEntry;
    while ((pEntry = NextEntry(pObj->mpHolder->mpList[0])) != NULL) {
        pEntry->field_0x28 &= ~1;
    }

    s32 count =
        ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x14->field_0x20 != 0;
    do {
        Unk80241D88_Holder* pHolder = pObj->mpHolder;
        pEntry = PopEntry(pHolder);

        pEntry = PushEntry(pHolder->mpList[0], pEntry);

        if (pEntry == NULL) {
            break;
        }
        fn_80240074(pEntry);
        pEntry->field_0x24 = count;
        pEntry->field_0x18 = pVec[0];
        pEntry->field_0x1C = pVec[1];
        pEntry->field_0x20 = pVec[2];
        pEntry->field_0x30 = value;
        pEntry->pField34 = pVec;

        u32 ids2[3];
        u32 ids1[3];
        *(UnkRow*)ids1 = *(UnkRow*)lbl_8038BBC0;
        *(UnkRow*)ids2 = *(UnkRow*)lbl_8038BBCC;
        void* pField34 = ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34;

        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            pEntry->pObjs[2], pField34, ids1[index], ids2[index], 0);
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            pEntry->pObjs[3], pField34, ids1[index], ids2[index], 0);

        pEntry->field_0x28 |= 1;
        count--;
    } while (count >= 0);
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

extern "C" void* fn_80241C78(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" Unk80241C34* fn_80241C34(Unk80241C34* pObj) {
    fn_802400A4(pObj);
    pObj->mField34 = 0;
    pObj->mpVtable = lbl_803C4C10;
    return pObj;
}

extern "C" void fn_80241B1C(Unk80241B1C* pObj) {
    // TODO(fork): R13 kept: RPSysLytResAccessor's and RPSysResourceManager's own
    // headers pull RP_DEBUG_STUB_2.h, which this unit's copy of that class still
    // redefines, so these two calls keep their mangled declarations for now.
    RPSysLytResAccessor* pAccessor =
        (RPSysLytResAccessor*)create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        ((Unk803C4B58*)spInstance__20RPUtlGameResourceMgr)->mpArchives[1],
        lbl_8038BB08, NULL);

    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038BB08 + 0xF);
    pObj->mpAnmObj0C =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038BB08 + 0x23);
    pObj->mpAnmObj10 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038BB08 + 0x40);
    pObj->mpAnmObj14 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038BB08 + 0x5B);

    pObj->mpPaneN = pObj->mpLayout->findPane(lbl_8038BB08 + 0x75);
    pObj->mpPaneW = pObj->mpLayout->findPane(lbl_8038BB08 + 0x85);
    pObj->mpPaneP = pObj->mpLayout->findPane(lbl_8038BB08 + 0x95);
    pObj->mpPaneUnk24 = pObj->mpLayout->findPane(lbl_8038BB08 + 0xA5);
    pObj->mpTextBoxT = pObj->mpLayout->findTextBox(lbl_8038BB08 + 0xA5);
}

extern "C" void fn_80241B08(Unk80241B08* pObj) {
    pObj->mField2C = 0;
    pObj->mField34 = 4;
}

//! @brief Moves one entry node from the active list to its free list
static inline bool RemoveEntry802417C8(Unk8024169C_List* pList,
                                       Unk8024169C_Node* pNode,
                                       Unk80241B1C* pObj) {
    while (pNode != NULL) {
        if ((Unk80241B1C*)*pNode->mpValue == pObj) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pList->mpNext) {
                pList->mpNext = pNode->mpNext;
            }
            pNode->mpNext = pList->mpFreeNode;
            pList->mpFreeNode = pNode;
            return true;
        }
        pNode = pNode->mpNext;
    }
    return false;
}

// TODO(fork): 99.42% registers: the list search's holder, list and node land in
// r6/r7/r5 instead of retail's r5/r6/r7; the rest of the function matches.
/**
 * @brief Updates the server icon animation, aim and screen position
 *
 * @param pObj Object
 */
extern "C" void fn_802417C8(Unk80241B1C* pObj) {
    u32 flags = pObj->mFlags;

    if (flags & 1) {
        if (!(flags & 2)) {
            pObj->mFlags = (flags | 2) & ~4;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneW, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneP, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneUnk24,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPaneP, true);
            pObj->mpAnmObj0C->restart();
            pObj->mpAnmObj14->restart();
        } else if (pObj->mpAnmObj14->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        if (flags & 2) {
            pObj->mFlags &= ~6;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneW, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneP, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneUnk24,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPaneP, true);
            pObj->mpAnmObj10->restart();
        } else if (pObj->mpAnmObj10->isFinished()) {
            pObj->mFlags |= 4;

            Unk80242600_Holder* pHolder = pObj->mpHolder;
            Unk8024169C_List* pList0 = pHolder->mpList[0];
            Unk8024169C_Node* pNode = pList0->mHead.mpNext;

            if (RemoveEntry802417C8(pList0, pNode, pObj)) {
                Unk8024169C_List* pList1 = pHolder->mpList[1];
                Unk8024169C_Node* pFreeNode = pList1->mpFreeNode;
                if (pFreeNode != NULL) {
                    pList1->mpFreeNode = pFreeNode->mpNext;
                }
                if (pFreeNode != NULL) {
                    *pFreeNode->mpValue = (u32)pObj;
                    pFreeNode->mpNext = pList1->mHead.mpNext;
                    pFreeNode->mpPrev = &pList1->mHead;
                    if (pList1->mHead.mpNext != NULL) {
                        pList1->mHead.mpNext->mpPrev = pFreeNode;
                    }
                    pList1->mHead.mpNext = pFreeNode;
                }
            }
        } else {
            pObj->mFlags &= ~4;
        }
    }

    EGG::Vector3f vec = pObj->mpTarget->mVec44;
    vec.y += 14.0f;

    EGG::Vector3f out;
    s32 result = fn_8023198C(
        ((Unk802417C8Ctx*)lbl_804BF768)->mpUnk14, pObj->mScreen, &vec, &out);

    pObj->mpPaneN->SetVisible(result != 0);
    fn_8023191C(((Unk802417C8Ctx*)lbl_804BF768)->mpUnk14, &out, &out);
    pObj->mpPaneN->SetTranslate(out);
    pObj->mpLayout->calc();
}

extern "C" void fn_802417C0(Unk802417C0* pObj) {
    pObj->mpLayout->draw();
}

extern "C" Unk8024177C* fn_8024177C(Unk8024177C* pObj) {
    pObj->mpData = ::operator new(4);
    pObj->mField4 = 0;
    pObj->mField8 = 0;
    return pObj;
}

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

// TODO(fork): 76.09% registers: the only byte-identical spelling calls the base constructor by its
// mangled name (R13: `__ct__15RP_DEBUG_STUB_2Fv`); `new RP_DEBUG_STUB_2` moves that call before the
// null check and costs a wider frame, so the class spelling stays and the rest of the shape matches.
/**
 * @brief Constructs this object and its holder
 */
extern "C" Unk80241478* fn_80241478(Unk80241478* pObj) {
    fn_802400A4(pObj);
    pObj->mpVtable = lbl_803C4BEC;

    Unk80241478_Holder* pHolder =
        (Unk80241478_Holder*)::operator new(0x14);
    if (pHolder != NULL) {
        new (pHolder) RP_DEBUG_STUB_2();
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
    Unk80241478_Holder* pOwner;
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

extern "C" void fn_8024141C(ArrayOwner* pOwner) {
    for (s32 i = 3; i >= 0; i--) {
        fn_80240090(pOwner->mpHolder->mpEntries[i]);
    }
}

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

extern "C" void fn_80241244(ListOwner* pOwner) {
    ListState* pList = pOwner->mpHolder->mpList;
    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;
    void* pValue;
    while ((pValue = NextListValue(pOwner->mpHolder->mpList)) != NULL) {
        fn_8024002C(pValue);
    }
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

/**
 * @brief Hands the next free entry the given message and slot
 *
 * @param pObj Object
 * @param pMessage Message
 * @param index Message index
 */
// TODO(fork): 76.70% registers: the entry's 0x28 word is used as the text box
// and 0x34 as a flag word, which the shared entry type does not name, and the
// list walk's registers differ from retail's.
extern "C" void fn_80241044(Unk80241D88* pObj, void* pMessage, s32 index) {
    Unk80242828* pEntry;
    s32 count = ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x14->field_0x20 != 0;

    do {
        Unk80241D88_Holder* pHolder = pObj->mpHolder;
        Unk8024169C_List* pList1 = pHolder->mpList[1];
        Unk8024169C_Node* pNode = pList1->mHead.mpNext;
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
            if (pNode == pList1->mpNext) {
                pList1->mpNext = pNode->mpNext;
            }
            pNode->mpNext = pList1->mpFreeNode;
            pList1->mpFreeNode = pNode;
        }

        if (pEntry != NULL) {
            Unk8024169C_List* pList0 = pHolder->mpList[0];
            Unk8024169C_Node* pFreeNode = pList0->mpFreeNode;
            if (pFreeNode != NULL) {
                pList0->mpFreeNode = pFreeNode->mpNext;
            }
            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = (u32)pEntry;
                pFreeNode->mpNext = pList0->mHead.mpNext;
                pFreeNode->mpPrev = &pList0->mHead;
                if (pList0->mHead.mpNext != NULL) {
                    pList0->mHead.mpNext->mpPrev = pFreeNode;
                }
                pList0->mHead.mpNext = pFreeNode;
            }
        }

        if (pEntry == NULL) {
            break;
        }

        fn_80240074(pEntry);
        pEntry->field_0x30 = count;
        pEntry->pField2C = pMessage;

        u32 ids2[2];
        u32 ids1[2];
        ids1[0] = lbl_804C2E18;
        ids1[1] = lbl_804C2E1C;
        ids2[0] = 0;
        ids2[1] = 0;
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            (void*)pEntry->field_0x28,
            ((Unk80241D88_Ctx*)lbl_804BF768)->field_0x34, ids1[index],
            ids2[index], 0);
        *(u32*)&pEntry->pField34 |= 1;

        count--;
    } while (count >= 0);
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

extern "C" void fn_80240F7C() {
    lbl_804A6178[0] = 100.0f;
    lbl_804A6178[1] = 40.0f;
    lbl_804A6178[2] = 0.0f;
    lbl_804A6178[3] = 100.0f;
    lbl_804A6178[4] = 20.0f;
    lbl_804A6178[5] = 180.0f;
    lbl_804A6178[6] = 100.0f;
    lbl_804A6178[7] = 20.0f;
    lbl_804A6178[8] = -180.0f;
    lbl_804A6178[9] = 0.0f;
    lbl_804A6178[10] = 15.0f;
    lbl_804A6178[11] = 180.0f;
    lbl_804A6178[12] = 0.0f;
    lbl_804A6178[13] = 15.0f;
    lbl_804A6178[14] = -180.0f;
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

extern "C" void* fn_80240EE4(void* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4B78;
    return pObj;
}

extern "C" void fn_80240DD0(Unk80240DD0* pObj) {
    pObj->mField08 = lbl_804A4770[0];
    pObj->mField0C = lbl_804A4770[1];
    pObj->mField10 = lbl_804A4770[2];
    *(UnkRow*)&pObj->mField14.words[0] = *(UnkRow*)&lbl_804A47AC[0];
    *(UnkRow*)&pObj->mField14.words[3] = *(UnkRow*)&lbl_804A47AC[3];
    *(UnkRow*)&pObj->mField14.words[6] = *(UnkRow*)&lbl_804A47AC[6];
    *(UnkRow*)&pObj->mField64.words[0] = *(UnkRow*)&pObj->mField14.words[0];
    *(UnkRow*)&pObj->mField64.words[3] = *(UnkRow*)&pObj->mField14.words[3];
    *(UnkRow*)&pObj->mField64.words[6] = *(UnkRow*)&pObj->mField14.words[6];
    pObj->mField38 = 30.0f;
    pObj->mField60 = 0;
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mFieldB0 = 10.0f;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 0;
}

extern "C" void fn_80240D58(Unk80240D58* pObj) {
    pObj->mField38 = 30.0f;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mFieldB0 = 1.0f;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 1;
}

/**
 * @brief Advances the random table index and rebuilds the object's basis
 *
 * @param pObj Object
 */
extern "C" void fn_80240B04(Unk80240B04* pObj) {
    lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    if ((lbl_804BF67C & 1) != 0) {
        lbl_804BF67C ^= 0x11020;
    }
    lbl_804BF67C >>= 1;
    u32 r = lbl_804BF678 ^ lbl_804BF67C;
    s32 index = (s32)(r >> 1) % 5;
    pObj->m08 = lbl_804A6178[index * 3 + 0];
    pObj->m0C = lbl_804A6178[index * 3 + 1];
    pObj->m10 = lbl_804A6178[index * 3 + 2];
    u8* pCtx = lbl_804BF768;
    f32 scale = ((Unk80240B04_Sub2*)((Unk80240B04_Ctx*)pCtx)->mp24->mp178)->mUnkA8;
    if (pObj->m10 * scale < 0.0f) {
        if (pObj->m08 > 0.0f) {
            pObj->m0C += 25.0f;
        } else {
            pObj->m10 = -pObj->m10;
        }
    }
    u8* q = pObj->mp60;
    pObj->m2C[0] = pObj->m08 - *(f32*)(q + 0x1F8);
    pObj->m2C[1] = pObj->m0C - *(f32*)(q + 0x1FC);
    pObj->m2C[2] = pObj->m10 - *(f32*)(q + 0x200);

    if (fn_801BE1A8(pObj->m2C, pObj->m2C) == 0) {
        pObj->m2C[0] = lbl_804A4794[0];
        pObj->m2C[1] = lbl_804A4794[1];
        pObj->m2C[2] = lbl_804A4794[2];
    }

    pObj->m20[0] = lbl_804A4788[0];
    pObj->m20[1] = lbl_804A4788[1];
    pObj->m20[2] = lbl_804A4788[2];
    PSVECCrossProduct((Vec*)pObj->m20, (Vec*)pObj->m2C, (Vec*)pObj->m14);
    if (fn_801BE1A8(pObj->m14, pObj->m14) == 0) {
        pObj->m14[0] = lbl_804A477C[0];
        pObj->m14[1] = lbl_804A477C[1];
        pObj->m14[2] = lbl_804A477C[2];
    }

    PSVECCrossProduct((Vec*)pObj->m2C, (Vec*)pObj->m14, (Vec*)pObj->m20);

    pObj->m70[0] = lbl_804A4788[0];
    pObj->m70[1] = lbl_804A4788[1];
    pObj->m70[2] = lbl_804A4788[2];
    PSVECCrossProduct((Vec*)pObj->m70, (Vec*)pObj->m2C, (Vec*)pObj->m64);
    if (fn_801BE1A8(pObj->m64, pObj->m64) == 0) {
        pObj->m64[0] = lbl_804A477C[0];
        pObj->m64[1] = lbl_804A477C[1];
        pObj->m64[2] = lbl_804A477C[2];
    }

    PSVECCrossProduct((Vec*)pObj->m64, (Vec*)pObj->m70, (Vec*)pObj->m7C);
    fn_802281FC(pObj, pObj->m2C, pObj->m64, &pObj->m88, &pObj->m8C);
}

extern "C" void fn_80240AF8(Unk80240AF8* pObj) {
    pObj->mField = 0;
}

//! @brief Ground transform the ball update measures its position against
struct Unk80240454Ground {
    u8 pad_00[0x1F8]; // at 0x0
    f32 mPos[3];      // at 0x1F8
};

// TODO(fork): 92.51% registers: the pow(mag, 2) result lands in f31 instead of
// f30, and the delta/target temporaries take two registers swapped with retail.
/**
 * @brief Updates the ball's aim, rotation, spin and depth of field
 *
 * @param pObj Ball object
 */
extern "C" void fn_80240454(Unk80240B04* pObj) {
    if (pObj->mB4 != 0) {
        fn_80240B04(pObj);
        pObj->mB4 = 0;
    }

    Unk80240454Ground* pGround = (Unk80240454Ground*)pObj->mp60;
    Vec diff;
    diff.x = pObj->m08 - pGround->mPos[0];
    diff.y = pObj->m0C - pGround->mPos[1];
    diff.z = pObj->m10 - pGround->mPos[2];
    f32 mag = PSVECMag(&diff);

    Vec norm;
    if (mag == 0.0f) {
        norm.x = lbl_804A4794[0];
        norm.y = lbl_804A4794[1];
        norm.z = lbl_804A4794[2];
    } else {
        f32 scale = 1.0f / mag;
        norm.x = diff.x * scale;
        norm.y = diff.y * scale;
        norm.z = diff.z * scale;
    }

    if (mag == 0.0f) {
        pObj->m38 = 30.0f;
    } else {
        pObj->m38 = 30.0f * (f32)pow(150.0, 2.0) / (f32)pow((f64)mag, 2.0);
    }
    if (pObj->m38 < 5.0f) {
        pObj->m38 = 5.0f;
    } else if (pObj->m38 > 30.0f) {
        pObj->m38 = 30.0f;
    }

    f32 outX;
    f32 outY;
    fn_802281FC(pObj, (f32*)&norm, pObj->m64, &outX, &outY);

    f32 deltaX = outX - pObj->m88;
    f32 deltaY = outY - pObj->m8C;
    if (deltaX > 180.0f) {
        deltaX -= 360.0f;
    } else if (deltaX < -180.0f) {
        deltaX += 360.0f;
    }
    if (deltaY > 180.0f) {
        deltaY -= 360.0f;
    } else if (deltaY < -180.0f) {
        deltaY += 360.0f;
    }

    f32 targetX = pObj->m88 + deltaX;
    f32 targetY = pObj->m8C + deltaY;

    f32 limit = 3.0f * pObj->m38 / 30.0f;
    f32 angleX = pObj->m88;
    if (angleX > targetX + limit) {
        angleX = targetX + limit;
    } else if (angleX < targetX - limit) {
        angleX = targetX - limit;
    }
    f32 angleY = pObj->m8C;
    if (angleY > targetY + limit) {
        angleY = targetY + limit;
    } else if (angleY < targetY - limit) {
        angleY = targetY - limit;
    }

    f32 newX = 0.1f * (angleX - pObj->m88) + pObj->m88;
    f32 newY = 0.1f * (angleY - pObj->m8C) + pObj->m8C;
    f32 stepX = newX - pObj->m88;
    f32 stepY = newY - pObj->m8C;
    nw4r::math::VEC2 prevStep = pObj->mVec90;
    nw4r::math::VEC2 accel;
    accel.x = stepX - prevStep.x;
    accel.y = stepY - prevStep.y;
    pObj->m88 = newX;
    pObj->m8C = newY;
    pObj->mVec90.x = stepX;
    pObj->mVec90.y = stepY;

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34RotXYZFIdx(&mtx, 0.7111111f * newX,
                                 0.7111111f * newY, 0.0f);
    fn_801BDDE0(pObj->m14, pObj->m64, &mtx);

    pObj->mB0 -= 1.0f;
    if (pObj->mB0 <= 0.0f) {
        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if ((lbl_804BF67C & 1) != 0) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        u32 r = lbl_804BF678 ^ lbl_804BF67C;
        f32 delay = (f32)((r >> 1) & 0x7FFF) / 32767.0f;
        pObj->mB0 = 10.0f * delay;

        f32 spinSq = accel.x * accel.x + accel.y * accel.y;
        f32 spin = 0.002f * (1.0f - (pObj->m38 - 5.0f) / 25.0f);
        spin += 0.05f * nw4r::math::FSqrt(spinSq);

        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if ((lbl_804BF67C & 1) != 0) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        r = lbl_804BF678 ^ lbl_804BF67C;
        f32 randX = (f32)((s32)((r >> 1) & 0x7FFF) - 0x4000) / 16383.0f;
        pObj->mA4 += spin * randX;

        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if ((lbl_804BF67C & 1) != 0) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        r = lbl_804BF678 ^ lbl_804BF67C;
        f32 randY = (f32)((s32)((r >> 1) & 0x7FFF) - 0x4000) / 16383.0f;
        pObj->mA8 += spin * randY;

        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if ((lbl_804BF67C & 1) != 0) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        r = lbl_804BF678 ^ lbl_804BF67C;
        f32 randZ = (f32)((s32)((r >> 1) & 0x7FFF) - 0x4000) / 16383.0f;
        pObj->mAC += spin * randZ;
    }

    pObj->mA4 *= 0.5f;
    pObj->mA8 *= 0.5f;
    pObj->mAC *= 0.5f;
    f32 rx = pObj->mA4 - 0.2f * pObj->m98;
    f32 ry = pObj->mA8 - 0.2f * pObj->m9C;
    f32 rz = pObj->mAC - 0.2f * pObj->mA0;
    pObj->m98 = pObj->m98 + rx;
    pObj->m9C = pObj->m9C + ry;
    pObj->mA0 = pObj->mA0 + rz;
    pObj->mA4 = rx;
    pObj->mA8 = ry;
    pObj->mAC = rz;

    nw4r::math::VEC3Add((nw4r::math::VEC3*)pObj->m2C,
                        (nw4r::math::VEC3*)pObj->m2C,
                        (nw4r::math::VEC3*)&pObj->m98);

    if (fn_801BE1A8(pObj->m2C, pObj->m2C) == 0) {
        pObj->m2C[0] = lbl_804A4794[0];
        pObj->m2C[1] = lbl_804A4794[1];
        pObj->m2C[2] = lbl_804A4794[2];
    }

    pObj->m20[0] = lbl_804A4788[0];
    pObj->m20[1] = lbl_804A4788[1];
    pObj->m20[2] = lbl_804A4788[2];
    PSVECCrossProduct((Vec*)pObj->m20, (Vec*)pObj->m2C, (Vec*)pObj->m14);
    if (fn_801BE1A8(pObj->m14, pObj->m14) == 0) {
        pObj->m14[0] = lbl_804A477C[0];
        pObj->m14[1] = lbl_804A477C[1];
        pObj->m14[2] = lbl_804A477C[2];
    }
    PSVECCrossProduct((Vec*)pObj->m2C, (Vec*)pObj->m14, (Vec*)pObj->m20);

    RPGrpDrawPathDOF* pDrawPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    f32 depth = pObj->m2C[0] * diff.x + pObj->m2C[1] * diff.y +
                pObj->m2C[2] * diff.z;
    if (depth < 0.0001f) {
        depth = 0.0001f;
    }
    pDrawPath->mpDOF->mFocusDepth = depth;
    pDrawPath->mpDOF->mFocusRange = 200.0f;
    pDrawPath->mpDOF->unk90 = 1.8f;
}

extern "C" Unk80240404* fn_80240404(Unk80240404* pObj) {
    fn_801C81B4(pObj, 0x12C, 0xC);
    float value = 0.0f;
    pObj->mpVtable = lbl_803C4B68;
    pObj->mField2C = value;
    pObj->mField30 = value;
    return pObj;
}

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

/**
 * @brief Handles one effect event
 *
 * @param type Event type
 * @param pMtx Matrix the event carries
 * @param pEffect Effect the event acts on
 */
extern "C" void fn_802401B0(void*, s32 type, nw4r::math::MTX34* pMtx,
                            void* p6) {
    switch (type) {
    case 2: {
        RPSysEffect* pEff = (RPSysEffect*)p6;
        pEff->create();
        pEff->setMtx(*pMtx);
        pEff->update();
        break;
    }
    case 1:
        ((RPSysEffect*)p6)->fade();
        break;
    case 3: {
        RPSysEffect effect(lbl_8038BAE0, 0, 0);
        effect.create();
        nw4r::math::VEC3 pos;
        pos.x = pMtx->m[0][3];
        pos.y = pMtx->m[1][3];
        pos.z = pMtx->m[2][3];
        effect.setPos(pos);
        effect.update();
        break;
    }
    case 4:
        fn_8022A988(((Unk802401B0_Ctx*)lbl_804BF768)->mpUnk28->mpUnk2C);
        break;
    case 5:
        if (pMtx->m[2][3] >= 0.0f) {
            fn_8023C0F8((RPSysEffect*)p6, 0, 0.5f);
        } else {
            fn_8023C0F8((RPSysEffect*)p6, 1, 0.5f);
        }
        break;
    case 6: {
        RPSysEffect effect(lbl_8038BAE0 + 0x13, 0, 0);
        effect.create();
        nw4r::math::VEC3 pos;
        pos.x = pMtx->m[0][3];
        pos.y = pMtx->m[1][3];
        pos.z = pMtx->m[2][3];
        effect.setPos(pos);
        effect.update();
        break;
    }
    }
}

extern "C" void fn_80240138(Unk80240138* pObj, int count) {
    fn_801C7E14(pObj);
    pObj->mField2C = pObj->mField0C;
    while (--count >= 0) {
        fn_801C7D34(pObj, 0);
    }
    fn_801C74F8(pObj, -30.0f);
    fn_801C7C48(pObj, 0.5f);
    fn_801C7D28(pObj);
}
