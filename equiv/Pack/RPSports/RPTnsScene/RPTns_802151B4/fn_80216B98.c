// Behaviour-equivalent tier: offsets a position argument by the scene manager's
// reference height and hands the result, with the caller's index and value, to
// the message/list manager.
#include <Pack/types_pack.h>

struct Vec3f {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! Object holding the position at +0x8
struct Unk80216B98Arg {
    u8 pad00[0x8]; // at 0x0
    Vec3f mPos;    // at 0x8
};

//! Sub-object at +0x1C of the scene manager
struct Unk80216B98Height {
    u8 pad00[0xC]; // at 0x0
    f32 mBaseY;    // at 0xC
};

//! Sub-object at +0x30 of the scene manager
struct Unk80216B98List {
    u8 pad00[0xC];     // at 0x0
    void* mpManager;   // at 0xC
};

//! Scene manager at lbl_804BF768, as fn_80216B98 sees it
struct Unk80216B98Mgr {
    u8 pad00[0x1C];                 // at 0x0
    Unk80216B98Height* mpHeight;    // at 0x1C
    u8 pad20[0x30 - 0x20];          // at 0x20
    Unk80216B98List* mpList;        // at 0x30
};

extern "C" void* lbl_804BF768;

extern "C" void fn_80241FD4(void* pObj, f32* pVec, s32 index, u32 value);

extern "C" void fn_80216B98(void*, Unk80216B98Arg* pArg, s32 index,
                            u32 value) {
    Unk80216B98Mgr* pMgr = (Unk80216B98Mgr*)lbl_804BF768;

    Vec3f pos = pArg->mPos;
    pos.y -= pMgr->mpHeight->mBaseY;

    fn_80241FD4(pMgr->mpList->mpManager, &pos.x, index, value);
}
