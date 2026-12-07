#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <egg/gfxe.h>
#include <nw4r/math.h>
#include <types.h>

/**
 * @brief Object with a virtual table at 0x0
 */
class Unk801FA5B8Vt {
public:
    virtual void mUnk08(s32 arg); // at 0x8
    virtual void mUnk0C();       // at 0xC
    virtual void mUnk10();       // at 0x10
    virtual void mUnk14();       // at 0x14
};

/**
 * @brief Layout owner drawn by fn_801FA5B8
 */
struct Unk801FA5B8Obj {
    u8 pad_00[0xC0];           // at 0x0
    s32 unkC0;                 // at 0xC0
    u8 pad_C4[0xF0 - 0xC4];    // at 0xC4
    RPSysLayout* mpLayout;     // at 0xF0
    RPSysLytAnmObj* mpAnm;     // at 0xF4
    Unk801FA5B8Vt mUnkF8;      // at 0xF8
    u8 pad_FC[0x5A4 - 0xFC];   // at 0xFC
    RPSysMessage* mpMessageA;  // at 0x5A4
    RPSysMessage* mpMessageB;  // at 0x5A8
    RPSysLytResAccessor* mpAccessor; // at 0x5AC
    Unk801FA5B8Vt* mpUnk5B0;   // at 0x5B0
};

/**
 * @brief Object read by fn_801F99C0
 */
struct Unk801F99C0Obj {
    u8 pad_00[0x98];             // at 0x0
    void* mp98;                  // at 0x98
    u8 pad_9C[0x54];             // at 0x9C
    RPSysLayout* mpLayout;       // at 0xF0
};

// Declarations of functions defined in other units
extern "C" void fn_801CE28C(void* pObj, void* pPos, RPSysLayout* pLayout);
extern "C" void fn_801F9BA0(Unk801FA5B8Obj* pObj, RPSysLayout* pLayout, s16 frame,
                            RPSysLytAnmObj* pAnm);
extern "C" char lbl_80388624[];

/**
 * @brief Empty stub
 */
extern "C" void fn_801FA5B4() {}

/**
 * @brief Draws the layout and its sub objects
 */
extern "C" void fn_801FA5B8(Unk801FA5B8Obj* pObj) {
    pObj->mpLayout->draw();
    pObj->mpUnk5B0->mUnk14();
    pObj->mUnkF8.mUnk14();
}

/**
 * @brief Converts a position to normalized screen coordinates
 */
extern "C" void fn_801F9710(nw4r::math::VEC2* pOut, u32 unused,
                            const nw4r::math::VEC2* pIn) DECOMP_DONT_INLINE {
    (void)unused;
    pOut->x = pIn->x / (f32)(u16)((u32)EGG::Screen::GetSizeXMax() >> 1);
    pOut->y = pIn->y / (f32)(u16)((u32)EGG::Screen::GetSizeYMax() >> 1);
}

/**
 * @brief Copies the position and hands it to the layout helper
 */
extern "C" void fn_801F99C0(Unk801F99C0Obj* pObj, const u32* pPos) {
    u32 pos[2] = {pPos[0], pPos[1]};
    fn_801CE28C(pObj->mp98, pos, pObj->mpLayout);
}

/**
 * @brief Creates the layout resource accessor
 */
extern "C" void fn_801FAAF8(Unk801FA5B8Obj* pObj) {
    pObj->mpAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Frees an object when a size is given
 */
extern "C" void* fn_801FAB2C(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" u8* spActiveController__19RPSysCoreController;

struct Unk801FA610Obj {
    u8 pad_00[0xD8];           // at 0x0
    s32 fieldD8;               // at 0xD8
    void* fieldDC;             // at 0xDC
    u8 pad_E0[0xF0 - 0xE0];     // at 0xE0
    RPSysLayout* mpLayout;     // at 0xF0
    u8 pad_F4[0x4];            // at 0xF4
    Unk801FA5B8Vt mUnkF8;      // at 0xF8
    u8 pad_FC[0x5A4 - 0xFC];    // at 0xFC
    u32 field5A4;              // at 0x5A4
    u8 pad_5A8[0x5B0 - 0x5A8];  // at 0x5A8
    Unk801FA5B8Vt* mpUnk5B0;    // at 0x5B0
};

struct Unk803885C8 {
    u8 pad_00[0x38]; // at 0x0
    u32 field38;     // at 0x38
    u32 field3C;     // at 0x3C
};

extern "C" Unk803885C8 lbl_803885C8;
extern "C" void fn_801FA420(void* pObj);
extern "C" void fn_801D79F0(void* p);
extern "C" void fn_801D6AE4(void* p1, s32 a, s32 b, s32 c, s32 d, ...);

extern "C" void fn_801C8A08(void* p, void* arg);

extern "C" void fn_801FA610(Unk801FA610Obj* pObj) {
    fn_801FA420(pObj);
    s32 count = pObj->fieldD8;
    if (count == 0) {
        fn_801D79F0(pObj->mpUnk5B0);
        fn_801D6AE4(pObj->mpUnk5B0, 0, pObj->field5A4, lbl_803885C8.field38,
                    lbl_803885C8.field3C, 0);
        pObj->fieldD8 = pObj->fieldD8 - 1;
    } else if (count > 0) {
        pObj->fieldD8 = count - 1;
    }
    pObj->mpLayout->calc();
    if (pObj->fieldDC != 0) {
        fn_801C8A08(&pObj->mUnkF8, (void*)pObj->fieldDC);
    }
    pObj->mUnkF8.mUnk10();
    pObj->mpUnk5B0->mUnk10();
}


/**
 * @brief Controller state copied by fn_801F9784
 */
struct Unk801F9784Ctrl {
    u32 pad_00[0x17];   // at 0x0
    u8 pad_5C[0x2];     // at 0x5C
    s8 field5E;         // at 0x5E
    u8 pad_5F[0x84 - 0x5F]; // at 0x5F
};

/**
 * @brief Object updated by fn_801F9784
 */
struct Unk801F9784Obj {
    u8 pad_00[0xE0];             // at 0x0
    nw4r::math::VEC2 mCursorPos; // at 0xE0
    nw4r::math::VEC2 mScreenPos; // at 0xE8
};

/**
 * @brief Projects the active cursor position to screen coordinates
 */
extern "C" s32 fn_801F9784(Unk801F9784Obj* pObj) {
    Unk801F9784Ctrl ctrl =
        *(Unk801F9784Ctrl*)(spActiveController__19RPSysCoreController + 0x14);

    pObj->mCursorPos.x = -5000.0f;
    pObj->mCursorPos.y = -5000.0f;

    if (ctrl.field5E > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->mCursorPos.x = rCursor.x;
        pObj->mCursorPos.y = rCursor.y;

        nw4r::math::VEC2 pos = pObj->mCursorPos;
        nw4r::math::VEC2 screen;

        fn_801F9710(&screen, (u32)pObj, &pos);

        pObj->mScreenPos.x = screen.x;
        pObj->mScreenPos.y = screen.y;

        return 1;
    }

    return 0;
}















/**
 * @brief Builds the button layout, animation and messages
 */
extern "C" void fn_801FA9B8(Unk801FA5B8Obj* pObj, EGG::Archive* pArchive,
                            s32 arg2) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80388624 + 0x306), NULL);
    pObj->mpAccessor->mountArchive(pFile, NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pObj->mpAccessor, (const char*)(lbl_80388624 + 0x314));
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor, (const char*)(lbl_80388624 + 0x327));
    pObj->mpAnm->mFrameCtrl.mPlayMode = 0;
    pObj->mpLayout->bindAnmObjToPane(pObj->mpAnm, (const char*)(lbl_80388624 + 0x345), true);

    s16 startFrame = pObj->mpAnm->mFrameCtrl.mStartFrame;
    pObj->unkC0 = pObj->mpAnm->mFrameCtrl.mEndFrame - startFrame;
    fn_801F9BA0(pObj, pObj->mpLayout, startFrame, pObj->mpAnm);

    pObj->mUnkF8.mUnk08(arg2);

    void* pMessage = RPSysResourceManager::GetMessageResource((const char*)(lbl_80388624 + 0x350));
    pObj->mpMessageB = new RPSysMessage(pMessage, NULL);

    pMessage = RPSysResourceManager::GetMessageResource((const char*)(lbl_80388624 + 0x363));
    pObj->mpMessageA = new RPSysMessage(pMessage, NULL);
}
