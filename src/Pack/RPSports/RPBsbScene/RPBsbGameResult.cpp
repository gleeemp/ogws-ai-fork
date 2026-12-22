#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameResult.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Declarations of data defined in other units
extern "C" const char lbl_8038DB20[];
extern "C" u32 lbl_803C7578[];
extern "C" const f32 lbl_804C3E08;
extern "C" void* lbl_804BF818;

//! Layout file names of the batting scene (lbl_8038DB20 + 0x0 and +0xD) and
//! the five animation files its entries play (+0x21 .. +0x9F)
extern "C" const char* lbl_804BE7A0;
extern "C" const char* lbl_804BE7A4;
extern "C" const char* lbl_804BE7A8;
extern "C" const char* lbl_804BE7AC;
extern "C" const char* lbl_804BE7B0;
extern "C" const char* lbl_804BE7B4;
extern "C" const char* lbl_804BE7B8;

//! This unit's own row vtables
extern "C" void* lbl_803C75D0[];
extern "C" void* lbl_803C75A8[];

// Declarations of functions defined in other units
extern "C" int fn_801BFD0C(Unk803C75D0* pRow);
extern "C" void fn_801BFD20(RPBsbGameResultLyt* pObj);
extern "C" void fn_801BFD48(Unk803C75D0* pRow, s32 frame, s32 arg);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" RPBsbAnmEntry* fn_801C43E4(RPBsbGameResultLyt* pObj, s32 index,
                                      const char* pName, s32 count);
extern "C" void fn_801C4308(RPBsbAnmEntry* pEntry, const char* pPaneName);
extern "C" void fn_801C446C(RPBsbGameResultLyt* pObj, s32 numEntries,
                            s32 numPanes);
extern "C" RPSysLytTextBox* fn_801C4528(RPBsbGameResultLyt* pObj, s32 index);
extern "C" RPBsbAnmEntry* fn_801C4538(RPBsbGameResultLyt* pObj, s32 index);
extern "C" void fn_801C45A0(RPBsbGameResultLyt* pObj);
extern "C" void fn_801C45D4(RPBsbGameResultLyt* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" void fn_801C46AC(RPBsbGameResultLyt* pObj);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Constructor
 */
inline Unk803C75D0::Unk803C75D0() {
    fn_801BFE4C(this);
    mpVTable = lbl_803C75D0;
    mUnk14 = 0;
    mUnk18 = lbl_804C3E08;
    mUnk1C = 0;
    mUnk20 = 0;
    mpEntry = NULL;
    mpTextBox = NULL;
    mpOwner = NULL;
}

/**
 * @brief Constructor
 */
inline Unk803C75A8::Unk803C75A8() {
    fn_801BFE4C(this);
    mpVTable = lbl_803C75A8;
    mUnk14 = 0;
    mpEntry0 = NULL;
    mpEntry1 = NULL;
    mpTextBox0 = NULL;
    mpTextBox1 = NULL;
}

/**
 * @brief Constructs the layout wrapper
 *
 * @param pObj Layout wrapper to construct
 */
extern "C" RPBsbGameResultLyt* fn_8028AE9C(RPBsbGameResultLyt* pObj) {
    fn_801C46AC(pObj);
    *(void**)pObj = lbl_803C7578;
    pObj->mpUnk2C = NULL;
    pObj->mpUnk30 = NULL;
    pObj->mpUnk34 = NULL;
    pObj->mUnk38 = 0.0f;
    return pObj;
}

/**
 * @brief Destructor
 */
RPBsbGameResultLyt::~RPBsbGameResultLyt() {}

/**
 * @brief Allocates the layout's five entries and nine panes and its rows
 *
 * @param pObj Layout wrapper
 */
extern "C" void fn_8028AD30(RPBsbGameResultLyt* pObj) {
    fn_801C446C(pObj, 5, 9);

    pObj->mpUnk2C = new Unk803C75D0();
    pObj->mpUnk30 = new Unk803C75D0();
    pObj->mpUnk34 = new Unk803C75A8();
}

/**
 * @brief Sets up the animation entries of the layout
 *
 * @param pObj Layout wrapper
 */
extern "C" void fn_8028AB94(RPBsbGameResultLyt* pObj) {
    fn_801C45D4(pObj, lbl_804BE7A0, lbl_804BE7A4);

    fn_801C4308(fn_801C43E4(pObj, 0, lbl_804BE7A8, -1), lbl_8038DB20 + 0x252);
    fn_801C4308(fn_801C43E4(pObj, 1, lbl_804BE7AC, -1), lbl_8038DB20 + 0x25C);
    fn_801C4308(fn_801C43E4(pObj, 2, lbl_804BE7B0, -1), lbl_8038DB20 + 0x265);
    fn_801C43E4(pObj, 3, lbl_804BE7B4, -1);
    fn_801C43E4(pObj, 4, lbl_804BE7B8, -1);

    pObj->findPanes();

    pObj->mpUnk34->mpEntry0 = fn_801C4538(pObj, 3);
    pObj->mpUnk34->mpEntry1 = fn_801C4538(pObj, 4);
    pObj->mpUnk34->mpTextBox0 = fn_801C4528(pObj, 5);
    pObj->mpUnk34->mpTextBox1 = fn_801C4528(pObj, 6);
    pObj->mpUnk2C->mpEntry = fn_801C4538(pObj, 0);
    pObj->mpUnk2C->mpTextBox = fn_801C4528(pObj, 0);
    pObj->mpUnk2C->mpOwner = pObj;
    pObj->mpUnk2C->mUnk20 = 0;
    pObj->mpUnk30->mpEntry = fn_801C4538(pObj, 1);
    pObj->mpUnk30->mpTextBox = fn_801C4528(pObj, 2);
    pObj->mpUnk30->mpOwner = pObj;
    pObj->mpUnk30->mUnk20 = 1;
}

/**
 * @brief Rewinds the animation frames and sets up the hit text boxes
 *
 * @param pObj Layout wrapper
 */
extern "C" void fn_8028AA10(RPBsbGameResultLyt* pObj) {
    fn_801C4538(pObj, 0)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(pObj, 1)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(pObj, 2)->mpAnmObj->mFrameCtrl.reset();

    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    pObj->mpLayout->findTextBox(lbl_8038DB20 + 0x2A7)->setMessage(pMsg, 0x5848,
                                                                  0, 0);
    pObj->mpLayout->findTextBox(lbl_8038DB20 + 0x2B1)->setMessage(pMsg, 0x5852,
                                                                  0, 0);
    pObj->mpLayout->findTextBox(lbl_8038DB20 + 0x2BA)->setMessage(pMsg, 0x5854,
                                                                  0, 0);
    pObj->mpLayout->findTextBox(lbl_8038DB20 + 0x2C4)->setMessage(pMsg, 0x5854,
                                                                  0, 0);

    fn_801C45A0(pObj);
}

/**
 * @brief Forwards to the base layout wrapper's implementation
 *
 * @param pObj Layout wrapper
 */
extern "C" void fn_8028AA0C(RPBsbGameResultLyt* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Forwards to the object node's implementation
 *
 * @param pObj Layout wrapper
 */
extern "C" void fn_8028AA08(RPBsbGameResultLyt* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Starts the dynamic animation of the layout in
 *
 * @param pObj Layout wrapper to animate
 */
extern "C" void fn_8028A9FC(RPBsbGameResultLyt* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the dynamic animation of the layout out
 *
 * @param pObj Layout wrapper to animate
 */
extern "C" void fn_8028A9F0(RPBsbGameResultLyt* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Starts the count text animation of the second row
 *
 * @param pObj Layout to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A988(RPBsbGameResultLyt* pObj, u32 arg) {
    Unk803C75D0* pRow = pObj->mpUnk2C;

    if (fn_801BFD0C(pRow) == 0) {
        pRow->mUnk14 = 0;
        pRow->mUnk18 = 0.0f;
        pRow->mUnk1C = arg;
        fn_801BFD48(pRow, 0x4000, 0);
    }
}

/**
 * @brief Starts the count text animation of the first row
 *
 * @param pObj Layout to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A920(RPBsbGameResultLyt* pObj, u32 arg) {
    Unk803C75D0* pRow = pObj->mpUnk30;

    if (fn_801BFD0C(pRow) == 0) {
        f32 value = 0.0f;

        pRow->mUnk14 = 0;
        pRow->mUnk18 = value;
        pRow->mUnk1C = arg;
        fn_801BFD48(pRow, 0x4000, 0);
    }
}
