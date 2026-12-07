#include <Pack/RPSports/RPGolScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

/**
 * @brief Object with a vtable as its first member
 */
class UnkCourseSelectVtObj {
public:
    virtual void vf00(void* pArg); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
};

/**
 * @brief One course select entry slot
 */
struct UnkCourseSelectEntry {
    s32 unk00;        // at 0x0
    s32 unk04;        // at 0x4
    void* pAnm08;     // at 0x8
    void* pAnm0C;     // at 0xC
    void* pBounding10; // at 0x10
    void* pPane14;    // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct UnkCourseSelect {
    u8 pad_00[0x44];                 // offset 0x0, size 0x44
    void* pUnk44;                    // offset 0x44, size 0x4
    u8 field_0x48;                   // offset 0x48, size 0x1
    u8 pad_49[0x3];                  // offset 0x49, size 0x3
    RPSysLayout* pLayout4C;          // offset 0x4C, size 0x4
    RPSysLytResAccessor* pAccessor50; // offset 0x50, size 0x4
    void* pAnm54;                    // offset 0x54, size 0x4
    void* pAnm58;                    // offset 0x58, size 0x4
    s32 unk5C;                       // offset 0x5C, size 0x4
    void* pPane60;                   // offset 0x60, size 0x4
    UnkCourseSelectEntry entries[4]; // offset 0x64, size 0x60
    u8 unkC4;                        // offset 0xC4, size 0x1
    u8 pad_C5[0x3];                  // offset 0xC5, size 0x3
    s32 unkC8;                       // offset 0xC8, size 0x4
    s32 unkCC;                       // offset 0xCC, size 0x4
    UnkCourseSelectVtObj* pObjD0;     // offset 0xD0, size 0x4
    UnkCourseSelectVtObj* pObjD4;     // offset 0xD4, size 0x4
    s32 unkD8;                       // offset 0xD8, size 0x4
    u8 unkDC;                        // offset 0xDC, size 0x1
    u8 pad_DD[0x3];                  // offset 0xDD, size 0x3
    s32 unkE0;                       // offset 0xE0, size 0x4
};

// Declarations of functions defined in other units
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void fn_802AEA24(void* pObj) DECOMP_DONT_INLINE;
extern "C" u32 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, int, RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void* fn_801D13BC(void* pObj, int value);
extern "C" void fn_801E72D0(void* pObj);
extern "C" void fn_801C970C(void* pObj, int value);
extern "C" void fn_801C4034(void* pArchive, const char* pName,
                          RPSysLytResAccessor* pAccessor);

/**
 * @brief Mode object pointed to by lbl_804BF708
 */
struct UnkGolModeObj {
    u8 pad_00[0x8]; // at 0x0
    s32 unk08;      // at 0x8
    s32 unk0C;      // at 0xC
};

// Extern Data
extern "C" UnkGolModeObj* lbl_804BF708;
extern "C" const char lbl_8038EAE0[];

/**
 * @brief Resets the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AF37C(UnkCourseSelect* pObj) {
    pObj->pUnk44 = NULL;

    UnkGolModeObj* pMode = lbl_804BF708;

    fn_801E72D0(pMode);
    pMode->unk08 = 2;

    pObj->pLayout4C->reset();

    pObj->field_0x48 = 0;
    pObj->unk5C = 0;
    pObj->unkC4 = 0;
    pObj->unkC8 = 1;
    pObj->unkCC = 1;
    pObj->unkE0 = 0;

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    pObj->pObjD0->vf01();
    fn_801C970C(pObj->pObjD0, 0);
    pObj->pObjD4->vf01();

    pObj->unkD8 = 0;
    pObj->unkDC = 0;

    RPSndAudioMgr::instance()->startStream(0x6B);
}

/**
 * @brief Loads the course select resources and creates the layout objects
 *
 * @param pObj Object
 */
extern "C" void fn_802AF4C0(UnkCourseSelect* pObj) {
    char name[0x40];

    void* pArchive =
        RPSysResourceManager::LoadGameLocalArchive();

    fn_801C4034(pArchive, lbl_8038EAE0, pObj->pAccessor50);

    pObj->pLayout4C = RPSysLayout::create(NULL, pObj->pAccessor50, lbl_8038EAE0 + 0x9);
    pObj->pAnm54 = pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, lbl_8038EAE0 + 0x22);
    pObj->pAnm58 = pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, lbl_8038EAE0 + 0x41);
    pObj->pPane60 = pObj->pLayout4C->findPane(lbl_8038EAE0 + 0x60);

    UnkCourseSelectEntry* pEntry = pObj->entries;
    for (int i = 0; i < 4; i++) {
        pEntry->pAnm08 =
            pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, lbl_8038EAE0 + 0x68);
        pEntry->pAnm0C =
            pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, lbl_8038EAE0 + 0x8B);

        sprintf(name, lbl_8038EAE0 + 0xAC, i);
        pEntry->pBounding10 = pObj->pLayout4C->findBounding(name);

        sprintf(name, lbl_8038EAE0 + 0xBC, i);
        pEntry->pPane14 = pObj->pLayout4C->findPane(name);

        pEntry++;
    }

    void* pMessageRes = RPSysResourceManager::GetMessageResource(lbl_8038EAE0 + 0xCC);
    RPSysMessage* pMessage = new RPSysMessage(pMessageRes, NULL);

    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0xDF)->setMessage(pMessage, 0x5A3C, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0xE9)->setMessage(pMessage, 0x5A3C, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0xF3)->setMessage(pMessage, 0x5A3D, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0xFF)->setMessage(pMessage, 0x5A3F, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0x10B)->setMessage(pMessage, 0x5A40, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0x117)->setMessage(pMessage, 0x5A41, 0, 0);
    pObj->pLayout4C->findTextBox(lbl_8038EAE0 + 0x123)->setMessage(pMessage, 0x5A3E, 0, 0);

    pObj->pObjD0->vf00(*(void**)((u8*)RPSysResourceManager::instance() + 0x30));
    pObj->pObjD4->vf00(pArchive);

    RPSndAudioMgr::instance()->attachArchive(lbl_8038EAE0 + 0x12E, false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u);
}

/**
 * @brief Creates the objects used by the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AF790(UnkCourseSelect* pObj) {
    RPGrpRenderer* pRenderer;
    RPGrpScreen* pScreen;
    UnkCourseSelectVtObj* pCursor;
    UnkCourseSelectVtObj* pDpd;

    pObj->pAccessor50 = RPSysLytResAccessor::create(NULL);

    pRenderer = RPGrpRenderer::GetCurrent();
    pScreen = new RPGrpScreen();

    if (*(void**)((u8*)pScreen + 0x4) != NULL) {
        *(u16*)((u8*)pScreen + 0x34) |= 1;
        *(void**)((u8*)pScreen + 0x4) = NULL;
    }

    fn_801AF58C(pRenderer, 0, pScreen);
    fn_801AF454(pRenderer);

    pCursor = (UnkCourseSelectVtObj*)::operator new(0x258);
    if (pCursor != NULL) {
        pCursor = (UnkCourseSelectVtObj*)fn_801C9C8C(pCursor);
    }
    pObj->pObjD0 = pCursor;

    pDpd = (UnkCourseSelectVtObj*)::operator new(0x30);
    if (pDpd != NULL) {
        pDpd = (UnkCourseSelectVtObj*)fn_801D13BC(pDpd, 1);
    }
    pObj->pObjD4 = pDpd;

    RPSndAudioMgr::instance()->configureMiniGame(1);
}

/**
 * @brief Draws the course select scene while it is idle
 *
 * @param pObj Object
 */
extern "C" void fn_802AEA24(void* pObjV) DECOMP_DONT_INLINE;
extern "C" void fn_802AEA24(void* pObjV) {
    UnkCourseSelect* pObj = (UnkCourseSelect*)pObjV;

    if (!(u8)fn_801CEA8C() && fn_801CEA94() == 5 && pObj->field_0x48 == 0) {
        pObj->pLayout4C->draw();
        pObj->pObjD4->vf03();
        pObj->pObjD0->vf03();
    }
}

/**
 * @brief Leaves the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AE9EC(UnkCourseSelect* pObj) {
    pObj->pObjD4->vf04();
    RPSndAudioMgr::instance()->changeScene();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_802AF87C(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void* fn_802AF87C(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjustor thunk for fn_802AEA24
 *
 * @param pObj Sub-object
 */
extern "C" void fn_802AF8D8(void* pObj) {
    fn_802AEA24((u8*)pObj - 0x24);
}

/**
 * @brief Adjustor thunk for fn_802AF87C
 *
 * @param pObj Sub-object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_802AF8E0(void* pObj, int freeFlag) {
    fn_802AF87C((u8*)pObj - 0x24, freeFlag);
}
