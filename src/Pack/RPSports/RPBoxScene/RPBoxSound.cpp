#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndActor.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/types_pack.h>

#include <egg/core.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): mangled dtor kept: `pObj->~RPSndAudioActorBase()` calls the
// virtual destructor through the vtable and passes freeFlag -1 where retail
// passes 0 (fn_802EE130 measured 100% -> 83.60%), and `delete` passes 1. 0 is
// only produced inside a destructor body, and these two functions are not
// destructor bodies: retail stores each sub-object's vtable pointer itself,
// before its own statements.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, s32 freeFlag);
// TODO(fork): mangled ctor/dtor kept: this unit passes its address to
// __destroy_arr, and a destructor's address has no C++ spelling.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);

// Extern Data
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling
// outside the class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 lbl_803C954C[];
extern u8 lbl_80390B10[];

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" Unk802EE130Obj* fn_802EE130(Unk802EE130Obj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (&pObj->mHandles != NULL) {
            pObj->mHandles.mHandleCount = 0;
            pObj->mHandles.unkC = 0;
            __destroy_arr(pObj->mHandles.mSoundHandles,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 0xC);
        }

        if (pObj != NULL) {
            pObj->mpBaseVtable = __vt__19RPSndAudioActorBase;
            nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(), pObj);
            __dt__Q23EGG8DisposerFv(reinterpret_cast<EGG::Disposer*>(pObj), 0);
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" Unk802EEB1CObj* fn_802EE024(Unk802EEB1CObj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        pObj->mVtable = lbl_803C954C;
        pObj->mpBaseVtable = lbl_803C954C + 8;
        // TODO(fork): R4 kept, the handle set's own vtable pointer (at 0x4C) is
        // what the compiler's inlined destructor stores in retail, and a
        // polymorphic base's vptr has no C++ spelling.
        *(void**)((u8*)pObj + 0x4C) = lbl_803C954C + 0x2C;

        for (u32 i = 0; i < RPSndUtility::getPlayer()->GetSoundPlayerCount();
             i++) {
            RPSndUtility::getPlayer()->GetSoundPlayer(i).StopAllSound(0);
        }

        if (pObj != NULL) {
            if (&pObj->mpBaseVtable != NULL) {
                if (&pObj->mHandles != NULL) {
                    pObj->mHandles.mHandleCount = 0;
                    pObj->mHandles.unkC = 0;
                    __destroy_arr(pObj->mHandles.mSoundHandles,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0xC);
                }

                if (&pObj->mpBaseVtable != NULL) {
                    pObj->mpBaseVtable = __vt__19RPSndAudioActorBase;
                    nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(),
                                          &pObj->mpBaseVtable);
                    __dt__Q23EGG8DisposerFv(
                        reinterpret_cast<EGG::Disposer*>(&pObj->mpBaseVtable),
                        0);
                }
            }
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C3860.h>

#include <nw4r/math.h>

// Sound object of the boxing scene, built by fn_802EE1DC: the object
// RPBoxSoundBgm.h views as Unk802EE1DCObj (0x34-byte per-player entries at
// 0x4 and 0x38, a sound actor at 0x6C, a word at 0x70) plus a vtable pointer
// at 0x74 (the class has no primary base, so MWCC appends its vtable).
namespace {

struct Unk802EE1DCEntry {
    // total size: 0x34
    void* mpUnk0;              // at 0x0
    void* mpActors[2];         // at 0x4
    void* mpUnkC;              // at 0xC
    nw4r::math::VEC3 mVec10;   // at 0x10
    nw4r::math::VEC3 mVecs[2]; // at 0x1C

    Unk802EE1DCEntry() {}
};

/**
 * @brief Sound effect hook of the boxing scene
 */
class Unk802EE324Obj : public Unk803C3860 {
public:
    Unk802EE324Obj() {
        mpAudioMgr = RPSndAudioMgr::instance();
        mUnk10 = -1;
    }

    virtual void vf0C(s32 arg); // at 0xC

public:
    s32 mUnk10;                // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

/**
 * @brief Data part of the boxing scene's sound object
 */
class Unk802EE1DCBase {
public:
    Unk802EE1DCBase() : mpUnk0(NULL), mpActor(NULL) {}

public:
    void* mpUnk0;                  // at 0x0
    Unk802EE1DCEntry mEntries[2];  // at 0x4
    void* mpActor;                // at 0x6C
    s32 mUnk70;                   // at 0x70
};

/**
 * @brief Boxing scene's sound object, with its vtable at 0x74
 */
class Unk802EE1DCObj : public Unk802EE1DCBase {
public:
    Unk802EE1DCObj();
    virtual ~Unk802EE1DCObj();
};

} // namespace

Unk802EE1DCObj::Unk802EE1DCObj() {
    RPSndAudioMgr::instance()->configureMiniGame(1);
    mpUnk0 = new Unk802EE324Obj;
    static_cast<Unk802EE324Obj*>(mpUnk0)->vf0C(0);
}

// TODO(fork): 78.40% other: the retail body keeps the empty construct-array
// skeleton of the entry array (its element constructor has no code) and
// orders the 0x74 vtable store before it; this compiler drops the skeleton.
extern "C" Unk802EE1DCObj* fn_802EE1DC(Unk802EE1DCObj* pObj) {
    return new (pObj) Unk802EE1DCObj;
}

// TODO(fork): 99.98% other: the loop-hoisted address of the sixteen-handle
// actor's handle-set vtable is an absolute immediate in the reference object
// while our object keeps a relocation to the vtable symbol.
/**
 * @brief Sets up the boxing scene's sound actors
 *
 * @param pObj Sound object
 */
extern "C" void fn_802EDB50(Unk802EE1DCObj* pObj) {
    RPSndAudioMgr::instance()->attachArchive((const char*)lbl_80390B10 + 0xD,
                                             false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u, NULL, 0);

    for (s32 i = 0; i < 2; i++) {
        pObj->mEntries[i].mpUnk0 = new RPBoxSoundActor();
        pObj->mEntries[i].mVec10 = RPUtlDohMath::VEC3_ZERO;
        for (s32 j = 0; j < 2; j++) {
            pObj->mEntries[i].mpActors[j] = new RPBoxSoundActor();
            pObj->mEntries[i].mVecs[j] = RPUtlDohMath::VEC3_ZERO;
        }
        pObj->mEntries[i].mpUnkC = new RPBoxSoundActor16();
    }

    pObj->mpActor = new RPBoxSoundActor16();
}
