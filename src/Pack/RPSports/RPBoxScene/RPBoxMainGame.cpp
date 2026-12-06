#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPGraphics/RPGrpDrawPath.h>
#include <Pack/RPGraphics/RPGrpDrawPath.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Extern Data
//! @brief Resource file names for this scene
extern char lbl_8038FB10[];
//! @brief Default value returned when the object at 0xAC is not ready
extern f32 lbl_804BDC30;
//! @brief Current game mode
extern s32 lbl_804BDC0C;
//! @brief Current state of the box scene
extern u8 lbl_804BF615;

// Forward declarations
struct Unk802CA8D0;

// Extern Functions
//! @brief Tests whether the object at 0xAC is ready
extern "C" int fn_802CE2D0(void* pObj);
extern "C" void fn_802EBEC8(void* pObj);
extern "C" void fn_802EBF18(void* pObj);
extern "C" void fn_802EBECC(void* pObj);
extern "C" void fn_802ED8C8(void* pObj);
extern "C" void fn_802F5818(void* pObj);
extern "C" void fn_802F6E80(void* pObj);
extern "C" void fn_802F6D0C(void* pObj);
extern "C" void fn_8030673C(void* pObj);
extern "C" int fn_802DFA40(void* pObj);
extern "C" void fn_802CA990(Unk802CA8D0* pUnk, int mode);

/**
 * @brief Object operated on by this unit
 */
class UnkBoxVtObjA;
class UnkBoxVtObjB;

struct Unk802CA8D0 {
    u8 pad_00[0x34];         // offset 0x0, size 0x34
    RPSysEffectCreator* pEffect_0x34; // offset 0x34, size 0x4
    u8 pad_38[0x64];         // offset 0x38, size 0x64
    UnkBoxVtObjA* pObj_0x9C; // offset 0x9C, size 0x4
    void* pObj_0xA0;         // offset 0xA0, size 0x4
    void* pObj_0xA4;         // offset 0xA4, size 0x4
    void* pObj_0xA8;         // offset 0xA8, size 0x4
    UnkBoxVtObjB* pObj_0xAC; // offset 0xAC, size 0x4
    u8* pObj_0xB0;           // offset 0xB0, size 0x4
    void* pObj_0xB4;         // offset 0xB4, size 0x4
    u8 pad_B8[0x4];          // offset 0xB8, size 0x4
    void* pObj_0xBC;         // offset 0xBC, size 0x4
    u8 pad_C0[0xC];          // offset 0xC0, size 0xC
    void* pObj_0xCC;         // offset 0xCC, size 0x4
    void* pObj_0xD0;         // offset 0xD0, size 0x4
    void* pObj_0xD4;         // offset 0xD4, size 0x4
    u8 pad_D8[0x24];         // offset 0xD8, size 0x24
    s32 field_0xFC;          // offset 0xFC, size 0x4
    u16 field_0x100;         // offset 0x100, size 0x2
    u8 pad_102[0x2];         // offset 0x102, size 0x2
    u32 field_0x104;         // offset 0x104, size 0x4
    u32 field_0x108;         // offset 0x108, size 0x4
};

/**
 * @brief Object held at 0x9C, whose vtable pointer is at 0x408
 */
class UnkBoxVtObjA {
public:
    u8 pad_00[0x408];

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
    virtual void vf09(); // at 0x2C
    virtual void vf10(); // at 0x30
    virtual void vf11(); // at 0x34

    void* field_0x40C; // at 0x40C
};

/**
 * @brief Object held at 0xAC, whose vtable pointer is at 0xEC
 */
class UnkBoxVtObjB {
public:
    u8 pad_00[0xEC];

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
};

/**
 * @brief Sub-object held at 0xB0
 */
struct Unk802CACB8Sub {
    u8 pad_00[0xC]; // offset 0x0, size 0xC
    f32 field_0xC;  // offset 0xC, size 0x4
};

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA8D0(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive(lbl_8038FB10), pName, NULL);
}

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA910(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive(lbl_8038FB10), pName, NULL);
}

/**
 * @brief Loads a file from this scene's common archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA950(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameCommonArchive(-1, NULL), pName, NULL);
}

/**
 * @brief Gets the frame value of the object at 0xB0
 *
 * @param pUnk Object
 */
extern "C" f32 fn_802CACB8(Unk802CA8D0* pUnk) {
    f32 value;

    if (fn_802CE2D0(pUnk->pObj_0xAC) != 0) {
        value = ((Unk802CACB8Sub*)pUnk->pObj_0xB0)->field_0xC;
    } else {
        value = lbl_804BDC30;
    }

    return value;
}

/**
 * @brief Tests whether the low bit of 0x104 is clear
 *
 * @param pUnk Object
 */
extern "C" u32 fn_802CAD00(Unk802CA8D0* pUnk) {
    return (pUnk->field_0x104 & 1) ^ 1;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802CAD10() {}

/**
 * @brief Updates the state and sub-objects of this scene
 *
 * @param pUnk Object
 */
extern "C" void fn_802CABD4(Unk802CA8D0* pUnk) {
    if (lbl_804BDC0C == 1) {
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

        switch (lbl_804BF615) {
        case 0:
        case 1:
            fn_802CA990(pUnk, 2);
            break;
        case 2:
        case 3:
        case 4:
            if (pUnk->field_0x100 & 8) {
                fn_802CA990(pUnk, 1);
            } else if (pUnk->field_0x100 & 0x20) {
                fn_802CA990(pUnk, 3);
            } else {
                fn_802CA990(pUnk, 0);
            }
            break;
        }
    }

    pUnk->pObj_0x9C->vf11();
    pUnk->pObj_0xAC->vf08();
    fn_802EBEC8(pUnk->pObj_0xA0);
}

/**
 * @brief Runs one frame of this scene
 *
 * @param pUnk Object
 */
extern "C" void fn_802CAD14(Unk802CA8D0* pUnk) {
    f32 frameRate;

    pUnk->pObj_0x9C->vf04();
    pUnk->pObj_0xAC->vf04();
    fn_802F5818(pUnk->pObj_0xA8);
    fn_802EBF18(pUnk->pObj_0xA0);
    fn_802F6E80(pUnk->pObj_0xB0);

    if (fn_802CE2D0(pUnk->pObj_0xAC) != 0) {
        frameRate = ((Unk802CACB8Sub*)pUnk->pObj_0xB0)->field_0xC;
    } else {
        frameRate = lbl_804BDC30;
    }
    pUnk->pEffect_0x34->setFrameRate(frameRate);

    pUnk->pObj_0x9C->vf05();
    pUnk->pObj_0xAC->vf05();
    pUnk->pObj_0x9C->vf06();
    fn_802F6D0C(pUnk->pObj_0xB0);
    pUnk->pObj_0x9C->vf07();
    fn_8030673C(pUnk->pObj_0xB4);
    fn_802EBECC(pUnk->pObj_0xA0);
    fn_802ED8C8(pUnk->pObj_0xA4);
    pUnk->pObj_0xAC->vf06();

    if (*(s32*)pUnk->pObj_0xA0 == 3) {
        ((u8*)pUnk->pObj_0xD4)[1] = 6;
        ((u8*)pUnk->pObj_0xCC)[1] = 0xFF;
        ((u8*)pUnk->pObj_0xD0)[1] = 0xFF;
    } else {
        ((u8*)pUnk->pObj_0xD4)[1] = 0xFF;
        ((u8*)pUnk->pObj_0xCC)[1] = 6;
        ((u8*)pUnk->pObj_0xD0)[1] = 7;
    }

    if (((u8*)pUnk->pObj_0xAC)[4] == 0) {
        pUnk->field_0x100 |= 0x20;
    } else {
        pUnk->field_0x100 &= ~0x20;
    }

    bool flag = false;
    if (!(pUnk->field_0x100 & 8) && (pUnk->field_0x104 & 1) == 1 &&
        fn_802DFA40(pUnk->pObj_0x9C->field_0x40C) != 0) {
        flag = true;
    }

    if (flag) {
        *(u16*)((u8*)pUnk->pObj_0xBC + 4) |= 1;
    } else {
        *(u16*)((u8*)pUnk->pObj_0xBC + 4) &= ~1;
    }

    pUnk->field_0x104++;
    pUnk->field_0x108++;
}

/**
 * @brief Sets the draw path state of this scene
 *
 * @param pUnk Object
 * @param mode Draw mode
 */
extern "C" void fn_802CA990(Unk802CA8D0* pUnk, int mode) {
    RPGrpDrawPathManager* pMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    u8* pXlu = *(u8**)((u8*)pMgr + 0x20);

    *(u8*)(*(u8**)(pXlu + 0xC) + 0x7C) |= 4;

    switch (mode) {
    case 0:
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x1C))->On();
        if (pUnk->field_0xFC == 1) {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->On();
        } else {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->Off();
        }
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x2C))->On();
        if (*(s32*)(pUnk->pObj_0xB0 + 0x1C) == 1) {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x30))->On();
        } else {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x30))->Off();
        }
        break;

    case 1:
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x1C))->On();
        if (pUnk->field_0xFC == 1) {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->On();
        } else {
            (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->Off();
        }
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x2C))->On();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x30))->Off();
        break;

    case 2:
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x1C))->Off();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->Off();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x2C))->Off();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x30))->Off();
        break;

    case 3:
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x1C))->On();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x20))->Off();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x2C))->On();
        (*(RPGrpDrawPath**)((u8*)pMgr + 0x30))->Off();
        break;
    }
}
