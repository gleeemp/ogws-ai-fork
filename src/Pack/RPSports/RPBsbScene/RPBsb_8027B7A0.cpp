#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027B7A0.h>
#include <Pack/RPUtility/RPUtlObject.h>

extern "C" void* lbl_804BF818;

const char* lbl_804BE518 = "baseball.arc";
const char* lbl_804BE51C = "bblCommon_00.brlyt";
const char* lbl_804BE520 = "bblCommon_00_inoutSpeed_00.brlan";
const char* lbl_804BE524 = "bblCommon_00_inoutFeet_00.brlan";

//! Names of the text boxes; no code reads them
static const char* const sTextBoxNames[] = {
    "T_feet_00",
    "T_feet_01",
    "T_feetScore_00",
    "T_feetScore_01",
    "T_ballName_00",
    "T_ballName_01",
    "T_ballSpeed_00",
    "T_ballSpeed_01",
    "T_mph_00",
    "T_mph_01",
};

//! Digits of the ball speed
wchar_t lbl_804A8718[0x20];

// Declarations of functions defined in this unit
extern "C" void fn_8027B8F0(Unk8027B9C0Obj* pObj, s32 value,
                            const void* pColor) DECOMP_DONT_INLINE;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C4188(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C41F0(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C4308(Unk8027B9C0Entry* pEntry, const char* pName);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index,
                            nw4r::lyt::Pane* pPane);
extern "C" Unk8027B9C0Entry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                         const char* pName, s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" RPSysLytTextBox* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Constructor
 */
Unk8027B9C0Obj::Unk8027B9C0Obj() : mUnk2C(0.0f) {}

/**
 * @brief Destructor
 */
Unk8027B9C0Obj::~Unk8027B9C0Obj() {}

/**
 * @brief Allocates the layout's two entries and ten panes
 */
void Unk8027B9C0Obj::create() {
    fn_801C446C(this, 2, 0xA);
}

/**
 * @brief Sets up the layout entries
 */
void Unk8027B9C0Obj::init() {
    fn_801C45D4(this, lbl_804BE518, lbl_804BE51C);

    fn_801C4308(fn_801C43E4(this, 0, lbl_804BE520, -1), "N_ballSpeed_00");
    fn_801C4308(fn_801C43E4(this, 1, lbl_804BE524, -1), "N_feet_00");

    findPanes();
}

/**
 * @brief Resets the animation frame of two layout entries
 */
void Unk8027B9C0Obj::reset() {
    fn_801C4538(this, 0)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(this, 1)->mpAnmObj->mFrameCtrl.reset();

    Unk803C19A8::calc();
}

/**
 * @brief Locks the layout
 */
int Unk8027B9C0Obj::calc() {
    return Unk803C19A8::calc();
}

/**
 * @brief Releases the layout
 */
void Unk8027B9C0Obj::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Sets the color of a layout entry
 */
extern "C" void fn_8027BC30(Unk8027B9C0Obj* pObj, s32 value, int flag) {
    if (flag != 0) {
        u32 color = 0xFF0000FF;
        fn_8027B8F0(pObj, value, &color);
    } else {
        s32 color = -1;
        fn_8027B8F0(pObj, value, &color);
    }

    fn_801C41F0(fn_801C4538(pObj, 0));
}

/**
 * @brief Enables a layout entry
 */
extern "C" void fn_8027BC08(Unk8027B9C0Obj* pObj) {
    fn_801C4188(fn_801C4538(pObj, 0));
}

/**
 * @brief Sets the text of two layout boxes
 */
extern "C" void fn_8027BB94(Unk8027B9C0Obj* pObj, s32 text) {
    wchar_t buf[0x20];

    RPSysStringUtility::GetStringFullSizeNumber(text, buf, 0x20);
    fn_801C4528(pObj, 2)->setText(buf, 0);
    fn_801C4528(pObj, 3)->setText(buf, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BAF8(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 4)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 5)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BA5C(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 6)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 7)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027B9C0(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 8)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 9)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Unknown function
 */
extern "C" void fn_8027B998(Unk8027B9C0Obj* pObj) {
    fn_801C41F0(fn_801C4538(pObj, 1));
}

/**
 * @brief Unknown function
 */
extern "C" void fn_8027B970(Unk8027B9C0Obj* pObj) {
    fn_801C4188(fn_801C4538(pObj, 1));
}

/**
 * @brief Formats the specified number into both text boxes
 *
 * @param value Number to format
 */
extern "C" void fn_8027B8F0(Unk8027B9C0Obj* pObj, s32 value,
                            const void*) {
    RPSysStringUtility::GetStringHalfSizeNumber(value, lbl_804A8718, 0x20);

    fn_801C4528(pObj, 0)->setText(lbl_804A8718, 0);
    fn_801C4528(pObj, 1)->setText(lbl_804A8718, 0);
}

/**
 * @brief Finds and stores the text boxes of the layout
 */
void Unk8027B9C0Obj::findPanes() {
    fn_801C43D0(this, 0,
                mpLayout->findTextBox("T_ballSpeed_00"));
    fn_801C43D0(this, 1,
                mpLayout->findTextBox("T_ballSpeed_01"));
    fn_801C43D0(this, 2,
                mpLayout->findTextBox("T_feetScore_00"));
    fn_801C43D0(this, 3,
                mpLayout->findTextBox("T_feetScore_01"));
    fn_801C43D0(this, 4,
                mpLayout->findTextBox("T_ballName_00"));
    fn_801C43D0(this, 5,
                mpLayout->findTextBox("T_ballName_01"));
    fn_801C43D0(this, 6,
                mpLayout->findTextBox("T_mph_00"));
    fn_801C43D0(this, 7,
                mpLayout->findTextBox("T_mph_01"));
    fn_801C43D0(this, 8,
                mpLayout->findTextBox("T_feet_00"));
    fn_801C43D0(this, 9,
                mpLayout->findTextBox("T_feet_01"));
}
