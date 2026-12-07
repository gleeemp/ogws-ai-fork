#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/types_pack.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void fn_801F7FB0(void);
extern "C" void fn_801F9390(void* pObj);

// Declarations of functions defined in this unit
extern "C" void* fn_802CB95C(void* pObj, int freeFlag) DECOMP_DONT_INLINE;

// Extern Data
extern void* lbl_804BF740;

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802CB95C(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__Q23EGG5SceneFv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor of the base subobject at offset 0x24
 *
 * @param pObj Base subobject
 * @param freeFlag Whether to free the object
 */
extern "C" void fn_802CB9BC(void* pObj, int freeFlag) {
    fn_802CB95C((u8*)pObj - 0x24, freeFlag);
}

/**
 * @brief Always returns FALSE
 */
extern "C" BOOL fn_802CB9C4() {
    return FALSE;
}

/**
 * @brief Tears down and rebuilds the state owned by this unit
 */
extern "C" void fn_802CB9CC() {
    fn_801F9390(lbl_804BF740);
    fn_801F7FB0();
}

// Extern Functions for fn_802CB7F4
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 drawScene);
extern "C" void fn_802CB344(void* pObj);
extern "C" void* fn_802CF864(void* pObj);
extern "C" void* fn_801C2E04(void* pObj);
extern "C" void* fn_802EC78C(void* pObj);
extern "C" void* fn_802F5A68();
extern "C" void* fn_802EE1DC(void* pObj);
extern "C" void* fn_802F7138(void* pObj);
extern "C" void* fn_803069C8(void* pObj);

// Extern Data for fn_802CB7F4
extern void* lbl_804BF958;
extern u8 lbl_803C89C8[];

/**
 * @brief Non-polymorphic base carrying the object's vtable pointer at 0xEC
 */
struct Unk802CB7F4BaseEC {
    char pad0[0xEC]; // at 0x0
};

/**
 * @brief Object created at scene offset 0xAC
 */
class Unk802CB7F4SubEC : public Unk802CB7F4BaseEC {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
};

/**
 * @brief Non-polymorphic base carrying the object's vtable pointer at 0x408
 */
struct Unk802CB7F4Base408 {
    char pad0[0x408]; // at 0x0
};

/**
 * @brief Object created at scene offset 0x9C
 */
class Unk802CB7F4Sub408 : public Unk802CB7F4Base408 {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
};

/**
 * @brief Object operated on by fn_802CB7F4
 */
struct Unk802CB7F4Scene {
    char pad0[0x9C];   // at 0x0
    void* mp9C;        // at 0x9C
    void* mpA0;        // at 0xA0
    void* mpA4;        // at 0xA4
    void* mpA8;        // at 0xA8
    void* mpAC;        // at 0xAC
    void* mpB0;        // at 0xB0
    void* mpB4;        // at 0xB4
    char padB8[0xF8 - 0xB8]; // at 0xB8
    u32 mF8;           // at 0xF8
    u32 mFC;           // at 0xFC
    u16 m100;          // at 0x100
};

/**
 * @brief Initializes the scene and creates the objects it owns
 *
 * @param pScene Scene
 */
extern "C" void fn_802CB7F4(Unk802CB7F4Scene* pScene) {
    lbl_804BF958 = pScene;

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, (void*)0x67, (void*)3, NULL, NULL);

    RPSysKokeshiManager::CreateLightTexture(0);
    *(u8*)((u8*)RPSysKokeshiManager::instance() + 0x34) = 0x32;

    fn_802CB344(pScene);

    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    void* pObj = ::operator new(0xF0);
    if (pObj != NULL) {
        pObj = fn_802CF864(pObj);
    }
    pScene->mpAC = pObj;
    ((Unk802CB7F4SubEC*)pObj)->vf01();

    pObj = ::operator new(0x43C);
    if (pObj != NULL) {
        fn_801C2E04(pObj);
        *(void**)((u8*)pObj + 0x408) = lbl_803C89C8;
    }
    pScene->mp9C = pObj;
    ((Unk802CB7F4Sub408*)pObj)->vf01();

    pObj = ::operator new(0x70);
    if (pObj != NULL) {
        pObj = fn_802EC78C(pObj);
    }
    pScene->mpA0 = pObj;

    pObj = ::operator new(0x1C);
    if (pObj != NULL) {
        pObj = fn_802F5A68();
    }
    pScene->mpA8 = pObj;

    pObj = ::operator new(0x78);
    if (pObj != NULL) {
        pObj = fn_802EE1DC(pObj);
    }
    pScene->mpA4 = pObj;

    pObj = ::operator new(0x3C);
    if (pObj != NULL) {
        pObj = fn_802F7138(pObj);
    }
    pScene->mpB0 = pObj;

    pObj = ::operator new(0x4C);
    if (pObj != NULL) {
        pObj = fn_803069C8(pObj);
    }
    pScene->mpB4 = pObj;

    pScene->m100 = 1;
    pScene->mF8 = 0;
    pScene->mFC = 1;
}
