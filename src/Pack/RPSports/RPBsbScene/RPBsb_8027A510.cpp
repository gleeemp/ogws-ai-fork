#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027A510.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Declarations of data defined in this unit
extern "C" u8 lbl_803C6A20[];

// Declarations of data defined in other units
extern u32 lbl_804A4830[];
extern Unk803C65C0* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(Unk803C17F8* pNode);
extern "C" void fn_801BFD48(void* pNode, u32 mask, int value);
extern "C" Unk803C17F8* fn_801BFE4C(Unk803C17F8* pNode);
extern "C" void fn_802731B4(RPBsbTimer* pObj);
extern "C" RPBsbTimer* fn_80273290(RPBsbTimer* pObj);
extern "C" void fn_802743D0();
extern "C" void fn_80274414();
extern "C" void fn_8027A3C4(Unk8027A510Obj* pObj, RPBsbTimer* pTimer);
extern "C" void fn_8027AE18(Unk8027A8DC* pObj, RPBsbTimer* pTimer);
extern "C" Unk8027A8DC* fn_8027B020(Unk8027A8DC* pObj);

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_8027A510(Unk8027A510Obj* pObj) {
    if (pObj->mpUnk28 != NULL) {
        pObj->mpUnk28->unk24();
    }

    fn_802743D0();

    if (pObj->mpUnk2C != NULL) {
        pObj->mpUnk2C->unk58();
    }

    if (pObj->mpUnk30 != NULL) {
        pObj->mpUnk30->unk24();
    }

    fn_801BFD20(pObj);
}

/**
 * @brief Unused
 */
extern "C" s32 fn_8027A59C() {
    return 0;
}

/**
 * @brief Starts the fade of this object
 *
 * @param pObj Object to fade
 * @return Always 0
 */
extern "C" s32 fn_8027A5A4(Unk8027A510Obj* pObj) {
    switch (pObj->mUnk14) {
    case 0: {
        fn_801BFD48(&pObj->mpUnk2C->mNode, 0x4000, 0);
        fn_801BFD48(pObj->mpUnk28, 0x3FFE, 0);
        pObj->mUnk14++;
        break;
    }
    case 1: {
        break;
    }
    }

    return 0;
}

/**
 * @brief Shows the icons of this object
 *
 * @param pObj Object to show
 */
extern "C" void fn_8027A61C(Unk8027A510Obj* pObj) {
    pObj->mUnk14 = 0;

    Unk8026E440* pIcon = pObj->mpUnk20;

    pIcon->mpUnk30 = (Unk8026E440Target*)lbl_804A4830[0];
    pIcon->mpUnk34 = (Unk8026E440Angle*)lbl_804A4830[2];

    pIcon = pObj->mpUnk24;

    pIcon->mpUnk30 = (Unk8026E440Target*)lbl_804A4830[1];
    pIcon->mpUnk34 = (Unk8026E440Angle*)lbl_804A4830[3];

    if (pObj->mpUnk2C != NULL) {
        pObj->mpUnk2C->unk48();
    }

    if (pObj->mpUnk28 != NULL) {
        pObj->mpUnk28->unk14();
    }

    if (pObj->mpUnk30 != NULL) {
        pObj->mpUnk30->unk14();
    }
}

/**
 * @brief Hides the icons of this object
 *
 * @param pObj Object to hide
 */
extern "C" void fn_8027A6D0(Unk8027A510Obj* pObj) {
    if (pObj->mpUnk2C != NULL) {
        pObj->mpUnk2C->unk44();
    }

    if (pObj->mpUnk28 != NULL) {
        pObj->mpUnk28->unk10();
    }

    if (pObj->mpUnk30 != NULL) {
        pObj->mpUnk30->unk10();
    }
}

/**
 * @brief Creates the objects of this unit
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8027A750(Unk8027A510Obj* pObj) {
    RPBsbTimer* pTimer = (RPBsbTimer*)::operator new(0x2C);

    if (pTimer != NULL) {
        pTimer = fn_80273290(pTimer);
    }

    pObj->mpTimer = pTimer;

    fn_802731B4(pObj->mpTimer);
    fn_8027A3C4(pObj, pObj->mpTimer);

    Unk8026E440* pIcon = new Unk8026E440();

    pObj->mpUnk20 = pIcon;
    pObj->mpTimer->mpUnk08 = pIcon;

    pIcon = new Unk8026E440();

    pObj->mpUnk24 = pIcon;
    pObj->mpTimer->mpUnk0C = pIcon;

    fn_80274414();

    pObj->mpUnk28 = lbl_804BF818;
    pObj->mpUnk28->unk0C();

    Unk8027A8DC* pObj2C = (Unk8027A8DC*)::operator new(0x94);

    if (pObj2C != NULL) {
        pObj2C = fn_8027B020(pObj2C);
    }

    pObj->mpUnk2C = pObj2C;

    fn_8027AE18(pObj2C, pObj->mpTimer);
}

/**
 * @brief Destructor
 */
Unk8027A510Obj::~Unk8027A510Obj() {}

/**
 * @brief Constructs this object
 *
 * @param pObj Object to construct
 */
extern "C" Unk8027A510Obj* fn_8027A87C(Unk8027A510Obj* pObj) {
    fn_801BFE4C(pObj);

    pObj->mUnk14 = 0;
    // The constructor's implicit vtable store; the unit owns lbl_803C6A20 as data.
    *(void**)pObj = lbl_803C6A20;
    pObj->mpTimer = NULL;
    pObj->mpUnk1C = NULL;
    pObj->mpUnk28 = NULL;
    pObj->mpUnk2C = NULL;
    pObj->mpUnk30 = NULL;
    pObj->mpUnk20 = NULL;
    pObj->mpUnk24 = NULL;

    return pObj;
}
