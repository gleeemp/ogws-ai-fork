#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

// Forward declarations
struct Unk8028A6C4;
struct Unk8028A6E8;
struct Unk8028A6F8;

/**
 * @brief Animation slot referenced by this unit
 */
struct Unk8028A6E8 {
    // total size: 0x14
    u8 pad_00[0x4];    // at 0x0
    void* pAnmObj;     // at 0x4
    u8 pad_08[0xC];    // at 0x8
};

/**
 * @brief Object referenced by this unit at offset 0x34
 */
struct Unk8028A6F8 {
    // total size: 0x18
    u8 pad_00[0x14];    // at 0x0
    u32 field_0x14;     // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8028A6C4 {
    // total size: 0x38
    u8 pad_00[0x24];                // at 0x0
    RPSysLytTextBox** ppTextBoxes;  // at 0x24
    u8 pad_28[0xC];                 // at 0x28
    Unk8028A6F8* pUnk34;            // at 0x34
};

// Declarations of functions defined in other units
extern "C" RPSysLytTextBox* fn_801C4528(Unk8028A6C4* pObj, s32 idx);
extern "C" Unk8028A6E8* fn_801C4538(Unk8028A6C4* pObj, s32 idx);
extern "C" void fn_801C4188(Unk8028A6E8* pAnm);
extern "C" void fn_801C41F0(Unk8028A6E8* pAnm);
extern "C" void fn_801C42F0(Unk8028A6E8* pAnm, RPSysLytTextBox* pTextBox);
extern "C" BOOL fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 unk1, u32 unk2);
extern "C" s32 fn_8027402C(void* pObj);

// Extern Data
extern void* lbl_804BF818;

/**
 * @brief Plays the unit's third animation
 *
 * @param pObj Object
 */
extern "C" void fn_8028A850(Unk8028A6C4* pObj) {
    fn_801C4188(fn_801C4538(pObj, 2));
}

/**
 * @brief Binds the unit's score text boxes to its animation slots
 *
 * @param pObj Object
 */
extern "C" void fn_8028A878(Unk8028A6C4* pObj) {
    fn_801C41F0(fn_801C4538(pObj, 2));

    fn_801C42F0(fn_801C4538(pObj, 4), fn_801C4528(pObj, 5));
    fn_801C42F0(fn_801C4538(pObj, 3), fn_801C4528(pObj, 5));
    fn_801C42F0(fn_801C4538(pObj, 3), fn_801C4528(pObj, 6));
}

/**
 * @brief Sets the unit's half-width number text boxes
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A79C(Unk8028A6C4* pObj, s32 value) {
    wchar_t buffer[0x20];
    Unk8028A6F8* pUnk34 = pObj->pUnk34;

    if (!fn_801BFD0C(pUnk34)) {
        pUnk34->field_0x14 = 0;
        fn_801BFD48(pUnk34, 0x4000, 0);
    }

    RPSysStringUtility::GetStringHalfSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    fn_801C4528(pObj, 7)->setText(buffer, 0);
    fn_801C4528(pObj, 8)->setText(buffer, 0);
}

/**
 * @brief Sets the unit's first full-width number text box
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A730(Unk8028A6C4* pObj, s32 value) {
    wchar_t buffer[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    fn_801C4528(pObj, 0)->setText(buffer, 0);
}

/**
 * @brief Sets the unit's second full-width number text box
 *
 * @param pObj Object
 * @param value Number to display
 */
extern "C" void fn_8028A6C4(Unk8028A6C4* pObj, s32 value) {
    wchar_t buffer[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer,
                                                ARRAY_SIZE(buffer));

    fn_801C4528(pObj, 2)->setText(buffer, 0);
}
