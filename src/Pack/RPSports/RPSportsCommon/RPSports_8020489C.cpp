#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <egg/core/eggController.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8020489C {
    u8 pad_0x00[0x4];  // offset 0x0, size 0x4
    s32 state;         // offset 0x4, size 0x4
    u8 pad_0x08[0x5C];  // offset 0x8, size 0x5C
    s32 field_0x64;    // offset 0x64, size 0x4
    s32 field_0x68;    // offset 0x68, size 0x4
    s32 field_0x6C;    // offset 0x6C, size 0x4
    s32 field_0x70;    // offset 0x70, size 0x4
    u8 field_0x74;     // offset 0x74, size 0x1
    u8 field_0x75;     // offset 0x75, size 0x1
};

/**
 * @brief Tests whether the object is in the result state
 *
 * @param pObj Object
 */
extern "C" bool fn_80205504(Unk8020489C* pObj) {
    return (pObj->state - 3) == 0;
}

/**
 * @brief Tests whether the object is in the play state
 *
 * @param pObj Object
 */
extern "C" bool fn_80205518(Unk8020489C* pObj) {
    return (pObj->state - 1) == 0;
}

/**
 * @brief 2D vector
 */
struct Unk8020572CVec2 {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
};

/**
 * @brief Object with a layout and cursor target
 */
struct Unk8020572C {
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    void* pLayout;     // offset 0x10, size 0x4
    u8 pad_0x14[0x94 - 0x14];
    s32 field_0x94; // offset 0x94, size 0x4
};

extern "C" void fn_801CE28C(void* pObj, Unk8020572CVec2 vec, s32 arg);

/**
 * @brief Sets the cursor target position
 *
 * @param pObj Object
 * @param pVec Cursor position
 */
extern "C" void fn_8020572C(Unk8020572C* pObj, const Unk8020572CVec2* pVec) {
    fn_801CE28C(pObj->pLayout, *pVec, pObj->field_0x94);
}

/**
 * @brief Object whose cursor position is refreshed by fn_8020576C
 */
struct Unk8020576C {
    u8 pad_0x00[0x80];         // offset 0x0, size 0x80
    nw4r::math::VEC2 pos;      // offset 0x80, size 0x8
    f32 field_0x88;           // offset 0x88, size 0x4
    f32 field_0x8C;           // offset 0x8C, size 0x4
};

extern "C" void fn_801D017C(Vec2* pDst, const Vec2* pSrc);

/**
 * @brief Refreshes the cursor position of the player select screen
 *
 * @param pObj Object
 * @return Whether the pointer is on screen
 */
extern "C" u8 fn_8020576C(Unk8020576C* pObj) {
    EGG::CoreStatus status =
        *((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();

    pObj->pos.x = -5000.0f;
    pObj->pos.y = -5000.0f;

    if (status.dpd_valid_fg > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->pos.x = rCursor.x;
        pObj->pos.y = rCursor.y;

        nw4r::math::VEC2 pos = pObj->pos;
        Vec2 out;

        fn_801D017C(&out, (const Vec2*)&pos);
        pObj->field_0x88 = out.x;
        pObj->field_0x8C = out.y;

        return 1;
    }

    return 0;
}

/**
 * @brief Moves the cursor of the result screen with the controller
 *
 * @param pObj Object
 * @param cur Current cursor position
 * @return New cursor position
 */
extern "C" s32 fn_8020566C(Unk8020489C* pObj, s32 cur) {
    EGG::CoreStatus* pStatus;
    u32 hold;
    s32 v;

    if (pObj->field_0x75 == 1) {
        pStatus = ((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();
        hold = pStatus->getTrigger();
        v = pObj->field_0x6C;

        if ((hold & (EGG::cCORE_FSSTICK_UP | EGG::cCORE_BUTTON_UP)) && v == 0) {
            v++;
        } else if ((hold & (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) && v == 1) {
            v--;
        }

        v %= 2;
        pObj->field_0x6C = v;
        return v;
    }

    pStatus = ((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();
    hold = pStatus->getTrigger();

    if ((hold & (EGG::cCORE_FSSTICK_UP | EGG::cCORE_BUTTON_UP)) ||
        (hold & (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) ||
        (hold & (EGG::cCORE_FSSTICK_LEFT | EGG::cCORE_BUTTON_LEFT)) ||
        (hold & (EGG::cCORE_FSSTICK_RIGHT | EGG::cCORE_BUTTON_RIGHT))) {
        pObj->field_0x75 = 1;
        pObj->field_0x6C = pObj->field_0x64;
        return pObj->field_0x64;
    }

    return cur;
}
