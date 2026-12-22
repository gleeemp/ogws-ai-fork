#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPSports/RPBsbScene/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027A510.h>

// Extern Functions
extern "C" void fn_80285678();
extern "C" void* fn_801BFE4C(void* pObj);
extern "C" void fn_801BFD44(void* pObj, const char* pName);
extern "C" void* fn_8027A87C(void* pObj);
extern "C" void fn_801C1710();
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);

// Extern Data
extern RPBsbEnvironment* lbl_804BF840;
extern u8 lbl_8038C8A0[];
extern u8 __vt__11Unk803C3860[];
extern u8 lbl_803C4FC8[];
extern void* spInstance__13RPSndAudioMgr;

/**
 * @brief Sound hook object created by fn_8024E6D8, derived from EGG::Disposer
 *
 * Its vtable is lbl_803C4FC8 and the base class's is __vt__11Unk803C3860; both
 * are stored by hand, in the order retail stores them.
 */
struct Unk8024E6D8FxHook {
    void* vptr;             // at 0x00
    u8 pad04[0xC];          // at 0x04 (EGG::Disposer)
    s32 field_0x10;         // at 0x10, -1
    void* mpSoundMgr;       // at 0x14, the sound manager
};

/**
 * @brief Object created by fn_8024E6D8, called through its virtual table
 */
class Unk8024E6D8VObj {
public:
    virtual void v8();  // at 0x8
    virtual void vC();  // at 0xC
};

typedef void (*Unk8024E6D8VFn)(void* pThis, s32 arg);

/**
 * @brief Creates the callback and sets up the sound and effects
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_8024E6D8(RPBsbScene* pObj) {
    fn_80285678();
    lbl_804BF840->unk40();

    void* pNode = ::operator new(0x14);
    if (pNode != NULL) {
        pNode = fn_801BFE4C(pNode);
    }
    pObj->mpUnk9C = pNode;
    fn_801BFD44(pNode, (const char*)(lbl_8038C8A0 + 0x4D));

    void* pState = ::operator new(0x34);
    if (pState != NULL) {
        pState = fn_8027A87C(pState);
    }
    pObj->mpUnkA0 = (Unk8027A510Obj*)pState;
    ((Unk8024E6D8VObj*)pState)->vC();

    fn_801C1710();
    ((RPSndAudioMgr*)spInstance__13RPSndAudioMgr)->configureMiniGame(1);

    Unk8024E6D8FxHook* pFx = (Unk8024E6D8FxHook*)::operator new(0x18);
    if (pFx != NULL) {
        __ct__Q23EGG8DisposerFv(pFx);
        *(void**)pFx = __vt__11Unk803C3860;
        pFx->mpSoundMgr = spInstance__13RPSndAudioMgr;
        pFx->field_0x10 = -1;
        pFx->vptr = lbl_803C4FC8;
    }
    pObj->mpUnkA4 = pFx;
    ((Unk8024E6D8VFn*)(*(void**)pFx))[3](pFx, 0);
}
