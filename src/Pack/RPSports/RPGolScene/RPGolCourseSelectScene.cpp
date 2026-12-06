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
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
};

/**
 * @brief Object operated on by this unit
 */
struct UnkCourseSelect {
    u8 pad_00[0x48];                // offset 0x0, size 0x48
    u8 field_0x48;                  // offset 0x48, size 0x1
    u8 pad_49[0x3];                 // offset 0x49, size 0x3
    RPSysLayout* pLayout4C;         // offset 0x4C, size 0x4
    RPSysLytResAccessor* pAccessor50; // offset 0x50, size 0x4
    u8 pad_54[0x7C];                // offset 0x54, size 0x7C
    UnkCourseSelectVtObj* pObjD0;   // offset 0xD0, size 0x4
    UnkCourseSelectVtObj* pObjD4;   // offset 0xD4, size 0x4
};

// Declarations of functions defined in other units
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_802AEA24(void* pObj) DECOMP_DONT_INLINE;
extern "C" u32 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, int, RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void* fn_801D13BC(void* pObj, int value);
extern "C" void* __nw__FUl(u32 size);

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

    pCursor = (UnkCourseSelectVtObj*)__nw__FUl(0x258);
    if (pCursor != NULL) {
        pCursor = (UnkCourseSelectVtObj*)fn_801C9C8C(pCursor);
    }
    pObj->pObjD0 = pCursor;

    pDpd = (UnkCourseSelectVtObj*)__nw__FUl(0x30);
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
            __dl__FPv(pObj);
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
