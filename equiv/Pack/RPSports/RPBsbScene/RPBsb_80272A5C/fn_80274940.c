// Behaviour-equivalent tier: the baseball state machine's per-frame step, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>

// Object reached through the pointer at 0x14: the state machine's layout, whose animation
// start helpers (fn_8027C028, fn_8027C034) load the layout at 0x18
struct RPBsbStateLayout {
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    void* mpLayout; // at 0x18
};

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(RPBsbState* pObj);
extern "C" void fn_8027C034(RPBsbStateLayout* pLayout);
extern "C" void fn_8027C028(RPBsbStateLayout* pLayout);

// Declarations of data defined in other units
extern "C" s32 lbl_804BE380;
extern "C" f32 lbl_804BE384;
extern "C" f32 lbl_804C38D8;
extern "C" f32 lbl_804C38DC;

/**
 * @brief Advances the state machine's mode every frame and returns zero
 *
 * @param pObj State object
 */
extern "C" s32 fn_80274940(RPBsbState* pObj) {
    switch (pObj->mMode) {
    case 0:
        if (pObj->mRequest == lbl_804BE380) {
            fn_8027C034((RPBsbStateLayout*)pObj->mp14);
        }
        pObj->mMode++;
        break;
    case 2:
        if (pObj->mRequest == lbl_804BE380) {
            fn_8027C028((RPBsbStateLayout*)pObj->mp14);
        }
        pObj->mFrame = lbl_804C38D8;
        pObj->mMode++;
        break;
    case 3:
        pObj->mFrame -= lbl_804BE384;
        if (pObj->mFrame < lbl_804C38DC) {
            pObj->mFrame = lbl_804C38DC;
            pObj->mMode++;
            fn_801BFD20(pObj);
        }
        break;
    }
    return 0;
}
