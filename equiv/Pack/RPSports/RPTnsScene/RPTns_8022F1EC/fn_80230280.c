// Behaviour-equivalent tier: builds the tennis scene's effect table (an
// Unk803C4564 of 50 entries) and loads the two models that use it. Types and
// externs as the unit RPTns_8022F1EC declares them.
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlModel.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <nw4r/math.h>

/**
 * @brief Node of a list
 */
struct TListNode80230654 {
    u32* mpValue;              // at 0x0
    TListNode80230654* mpNext; // at 0x4
    TListNode80230654* mpPrev; // at 0x8
};

/**
 * @brief List of nodes
 */
struct TListNodeList80230574 {
    TListNode80230654* mpNodeArray; // at 0x0
    TListNode80230654* mpLastNode;  // at 0x4
    TListNode80230654 mHead;        // at 0x8
    u32* mpValue;                  // at 0x14
    TListNode80230654* mpFreeNode;  // at 0x18
    u32 field_0x1C;                 // at 0x1C
    u32 field_0x20;                 // at 0x20
    u32 field_0x24;                 // at 0x24
};

/**
 * @brief Object refilled by fn_80230478, as seen by the table
 */
struct Unk80230478 {
    u8 pad_00[0x4];                       // at 0x0
    void** mpObject;                      // at 0x4
    s32 mNumValues;                       // at 0x8
    TListNodeList80230574* mpNodeList[2]; // at 0xC
};

/**
 * @brief Entry of the effect table
 */
struct Unk803C4564Entry {
    RPSysEffect* mpEffect;   // at 0x0
    nw4r::math::VEC3 mPos;   // at 0x4
    char unk10[0x14 - 0x10]; // at 0x10
};

/**
 * @brief The object this function fills: the table at 0x30, the models after it
 */
struct Unk80230280Obj {
    u8 unk00[0x30];           // at 0x0
    Unk803C4564* mpTable;     // at 0x30
    Unk803C17E8* mpModels[2]; // at 0x34
};

// Extern Data
extern "C" u8 lbl_8038B630[];
extern "C" f32 lbl_804A4770[];
extern "C" u8 lbl_803C4564[]; // the table's vtable, as the retail object names it

// Extern Functions
extern "C" void* fn_80230698(void* pEntry);
extern "C" TListNodeList80230574* fn_80230574(TListNodeList80230574* pList,
                                              s32 numNodes);
extern "C" void fn_80230478(Unk80230478* pObject);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                           s32 arg4, s32 arg5, s32 arg6);

/**
 * @brief Builds the effect table and loads the two models of the tennis scene
 *
 * The table's vtable is the retail label lbl_803C4564, so its base is
 * constructed in place and the vptr set from that label, as the inlined
 * constructor did in the original.
 *
 * @param pObjArg Object
 */
extern "C" void fn_80230280(Unk80230280Obj* pObj) {
    Unk803C4564* pTable = (Unk803C4564*)::operator new(0x14);
    if (pTable != NULL) {
        ::new (pTable) RP_DEBUG_STUB_2();
        *(void**)pTable = lbl_803C4564;
        pTable->mCount = 0x32;
        pTable->mppEffectEntries = new Unk803C4564Entry*[pTable->mCount];

        s32 i = pTable->mCount - 1;
        do {
            Unk803C4564Entry* pEntry = (Unk803C4564Entry*)::operator new(0x14);
            if (pEntry != NULL) {
                pEntry = (Unk803C4564Entry*)fn_80230698(pEntry);
            }
            pTable->mppEffectEntries[i] = pEntry;
        } while (--i >= 0);

        TListNodeList80230574* pList =
            (TListNodeList80230574*)::operator new(0x28);
        if (pList != NULL) {
            pList = fn_80230574(pList, pTable->mCount);
        }
        pTable->mpNodeList[0] = pList;

        pList = (TListNodeList80230574*)::operator new(0x28);
        if (pList != NULL) {
            pList = fn_80230574(pList, pTable->mCount);
        }
        pTable->mpNodeList[1] = pList;

        fn_80230478((Unk80230478*)pTable);
    }
    pObj->mpTable = pTable;

    s32 i = pTable->mCount - 1;
    do {
        Unk803C4564Entry* pEntry = pObj->mpTable->mppEffectEntries[i];
        pEntry->mpEffect =
            new RPSysEffect((const char*)(lbl_8038B630 + 0xF), 0, 0);
        pEntry->mPos.x = lbl_804A4770[0];
        pEntry->mPos.y = lbl_804A4770[1];
        pEntry->mPos.z = lbl_804A4770[2];
    } while (--i >= 0);

    void* pFile =
        RPUtlGameResourceMgr::instance()->getFile((const char*)(lbl_8038B630 + 0x1D), 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    for (s32 j = 1; j >= 0; j--) {
        Unk803C17E8* pModel = pObj->mpModels[j];
        fn_801BE3CC(pModel, handle, (const char*)(lbl_8038B630 + 0x30), 2, -1, 0, 0);
        RPGrpModelAnm* pAnm = pModel->mpModel->GetModelAnm();
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                                (const char*)(lbl_8038B630 + 0x30));
    }
}
