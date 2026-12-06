#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Extern Functions
extern "C" void fn_801F133C(void* pObj, int arg);

/**
 * @brief Interface of the virtual object at offset 0x14
 */
class Unk801F14F0Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801F14F0 {
    // total size: 0x44
    u32 field_0x0;                 // offset 0x0, size 0x4
    RPSysLayout* pLayout;          // offset 0x4, size 0x4
    nw4r::lyt::Pane* pPane;        // offset 0x8, size 0x4
    RPSysLytBounding* pBounding;   // offset 0xC, size 0x4
    u32 field_0x10;                // offset 0x10, size 0x4
    Unk801F14F0Iface* pIface;      // offset 0x14, size 0x4
    u32 field_0x18;                // offset 0x18, size 0x4
    u32 field_0x1C;                // offset 0x1C, size 0x4
    u32 field_0x20;                // offset 0x20, size 0x4
    u32 field_0x24;                // offset 0x24, size 0x4
    //! Animation objects, ordered newest first
    RPSysLytAnmObj* anmObjs[3];    // offset 0x28, size 0xC
    s32 state;                     // offset 0x34, size 0x4
    u32 flags;                     // offset 0x38, size 0x4
    u32 field_0x3C;                // offset 0x3C, size 0x4
    u32 field_0x40;                // offset 0x40, size 0x4
};

/**
 * @brief Calls the virtual function at offset 0x14 of the object at 0x14
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801F18E8(Unk801F14F0* pObj) {
    pObj->pIface->unk14();
}

extern "C" {
extern const f32 lbl_804C2038;
}

/**
 * @brief Resets the animation objects and starts the layout
 */
extern "C" void fn_801F1770(Unk801F14F0* pObj) {
    s32 i = 2;

    do {
        pObj->anmObjs[i]->setFrame(lbl_804C2038);
    } while (--i >= 0);
    pObj->state = 1;
    fn_801F133C(pObj, 1);
    pObj->flags = 0;
}
