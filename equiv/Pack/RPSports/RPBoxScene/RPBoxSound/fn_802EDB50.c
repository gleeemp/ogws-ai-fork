#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <egg/core.h>

// Extern Functions
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);
extern "C" void __ct__17RPSndMoveValueF32Fv(void* pObj);
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(
    nw4r::snd::SoundHandle* pHandle);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(
    nw4r::snd::SoundHandle* pHandle);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  s32 size, s32 count);

// Extern Data
extern u8 lbl_80390B10[];
extern u8 lbl_803C4080[];
extern u8 lbl_803C4098[];
extern u8 lbl_803C93F8[];
extern u8 lbl_803C9460[];
extern u8 lbl_803C9470[];
extern u8 lbl_803C9628[];
extern u8 lbl_803C9660[];
extern u8 __vt__19RPSndAudioActorBase[];

/**
 * @brief The 3D-manager list a sound actor draws its managers from
 */
class Unk802EDB50AudioActor : public EGG::AudioSoundActorBaseWithCamera<4> {
public:
    static nw4r::snd::Sound3DManager* getManager(int index) {
        return smCommon3DManager[index];
    }
};

//! The vtable address the original object holds without a relocation: its
//! code keeps the handle set's base address as an absolute immediate, so the
//! equivalent body has to write the same number.
static const u32 kHandleSetVtable = 0x803C9460;

//! A sound handle set: vtable, counts, then the handles
struct Unk802EDB50Handles {
    void* mpVtable;                     // at 0x0
    s32 mHandleCount;                   // at 0x4
    s32 mHandleUnkC;                    // at 0x8
    nw4r::snd::SoundHandle mHandles[12]; // at 0xC
};

//! The RPSndAudioActorBase part: an EGG::Disposer, its fields, a move
//! value and the handle set
struct Unk802EDB50AudioActorBase {
    void* mpVtable;                    // at 0x0
    char unk04[0x10 - 0x04];            // at 0x4
    bool mIsSilenced;                  // at 0x10
    char unk11[0x14 - 0x11];            // at 0x11
    u32 mWord14;                       // at 0x14
    char unk18[0x20 - 0x18];            // at 0x18
    RPSndMoveValueF32 mVolume;          // at 0x20
    Unk802EDB50Handles mHandles;        // at 0x3C
};

//! The 0xA0-byte sound actor the constructors build: a 3D actor part, an
//! RPSndAudioActorBase part and the unit's own vtable at 0x88
struct Unk802EDB50Actor {
    // total size: 0xA0
    nw4r::snd::Sound3DActor* mSound3DActors[4]; // at 0x0
    Unk802EDB50AudioActorBase mBase;            // at 0x10
    void* mpVtable88;                          // at 0x88
    bool mUnk8C;                               // at 0x8C
    char unk8D[0x90 - 0x8D];                    // at 0x8D
    u32 mRemoteFlag;                           // at 0x90
    s32 mUnk94;                                // at 0x94
    s32 mUnk98;                                // at 0x98
    s32 mUnk9C;                                // at 0x9C
};

//! The 0x98-byte sound actor: an RPSndAudioActorBase part and a
//! sixteen-handle set.
struct Unk802EDB50Actor16 {
    // total size: 0x98
    void* mpVtable;                          // at 0x0
    char unk04[0x10 - 0x04];                  // at 0x4
    bool mIsSilenced;                        // at 0x10
    char unk11[0x14 - 0x11];                  // at 0x11
    u32 mWord14;                             // at 0x14
    char unk18[0x20 - 0x18];                  // at 0x18
    RPSndMoveValueF32 mVolume;                // at 0x20
    void* mpHandlesVtable;                   // at 0x3C
    s32 mHandleCount;                        // at 0x40
    s32 mHandleUnkC;                         // at 0x44
    nw4r::snd::SoundHandle mSoundHandles[16]; // at 0x48
    u32 mUnk88;                              // at 0x88
    s32 mUnk8C;                              // at 0x8C
    s32 mUnk90;                              // at 0x90
    s32 mUnk94;                              // at 0x94
};

//! One per-player sound entry of the boxing scene's sound object
struct Unk802EDB50Entry {
    // total size: 0x34
    void* mpUnk0;              // at 0x0
    void* mpActors[2];         // at 0x4
    void* mpUnkC;              // at 0xC
    nw4r::math::VEC3 mVec10;   // at 0x10
    nw4r::math::VEC3 mVecs[2]; // at 0x1C
};

//! The boxing scene's sound object
struct Unk802EDB50Obj {
    // total size: 0x70
    void* mpUnk0;                 // at 0x0
    Unk802EDB50Entry mEntries[2]; // at 0x4
    void* mpActor;                // at 0x6C
};

/**
 * @brief Builds one 0xA0 actor, the inlined RPBoxSoundActor constructor
 *
 * @param pActor The actor
 */
static inline void initActor(Unk802EDB50Actor* pActor) {
    Unk802EDB50AudioActorBase* pBase = &pActor->mBase;

    nw4r::snd::SoundArchivePlayer* pPlayer =
        &RPSndAudioMgr::instance()->getPlayer();
    for (s32 i = 0; i < 4; i++) {
        if (Unk802EDB50AudioActor::getManager(i) == NULL) {
            system_halt((char*)lbl_803C4098, 0x177, (char*)lbl_803C4080);
        }
        pActor->mSound3DActors[i] = new nw4r::snd::Sound3DActor(
            *pPlayer, *Unk802EDB50AudioActor::getManager(i));
    }

    __ct__Q23EGG8DisposerFv(pBase);
    pBase->mpVtable = __vt__19RPSndAudioActorBase;
    __ct__17RPSndMoveValueF32Fv(&pBase->mVolume);
    pBase->mIsSilenced = false;
    pBase->mWord14 = 0;
    nw4r::ut::List_Append(&RPSndAudioActorBase::getActorList(), pBase);

    pBase->mHandles.mpVtable = lbl_803C9660;
    __construct_array(&pBase->mHandles.mHandles[0],
                      (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                      (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 0xC);
    pBase->mHandles.mHandleCount = 0xC;
    pBase->mHandles.mHandleUnkC = 0xC;
    pBase->mpVtable = lbl_803C9628;
    pBase->mHandles.mpVtable = lbl_803C9628 + 0x24;
    pActor->mUnk8C = false;
    pActor->mRemoteFlag = 0xF;
    pActor->mpVtable88 = lbl_803C9470;
    pBase->mpVtable = lbl_803C9470 + 8;
    pBase->mHandles.mpVtable = lbl_803C9470 + 0x2C;
    lbl_804BF960 = 0;
    pActor->mUnk94 = 0;
    pActor->mUnk98 = 0;
    pActor->mUnk9C = 0;
}

/**
 * @brief Builds one 0x98 actor, the inlined RPBoxSoundActor16 constructor
 *
 * @param pActor The actor
 * @param vtable The handle set's first vtable address
 */
static inline void initActor16(Unk802EDB50Actor16* pActor, void* vtable) {
    __ct__Q23EGG8DisposerFv(pActor);
    pActor->mpVtable = __vt__19RPSndAudioActorBase;
    __ct__17RPSndMoveValueF32Fv(&pActor->mVolume);
    pActor->mIsSilenced = false;
    pActor->mWord14 = 1;
    nw4r::ut::List_Append(&RPSndAudioActorBase::getActorList(), pActor);

    pActor->mpHandlesVtable = vtable;
    __construct_array(&pActor->mSoundHandles[0],
                      (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                      (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 0x10);
    pActor->mHandleCount = 0x10;
    pActor->mHandleUnkC = 0x10;
    pActor->mpVtable = lbl_803C93F8;
    pActor->mpHandlesVtable = lbl_803C93F8 + 0x24;
    lbl_804BF968 = 0;
    pActor->mUnk8C = 0;
    pActor->mUnk90 = 0;
    pActor->mUnk94 = 0;
}

/**
 * @brief Sets up the boxing scene's sound actors
 *
 * @param pObj Sound object
 */
extern "C" void fn_802EDB50(Unk802EDB50Obj* pObj) {
    RPSndAudioMgr* pAudioMgr = RPSndAudioMgr::instance();
    pAudioMgr->attachArchive((const char*)lbl_80390B10 + 0xD, false, NULL);
    pAudioMgr->loadGroup(0u, NULL, 0);

    for (s32 i = 0; i < 2; i++) {
        Unk802EDB50Entry* pEntry = &pObj->mEntries[i];

        Unk802EDB50Actor* pActor = (Unk802EDB50Actor*)::operator new(0xA0);
        if (pActor != NULL) {
            initActor(pActor);
        }
        pEntry->mpUnk0 = pActor;
        pEntry->mVec10 = RPUtlDohMath::VEC3_ZERO;

        for (s32 j = 0; j < 2; j++) {
            pActor = (Unk802EDB50Actor*)::operator new(0xA0);
            if (pActor != NULL) {
                initActor(pActor);
            }
            pEntry->mpActors[j] = pActor;
            pEntry->mVecs[j] = RPUtlDohMath::VEC3_ZERO;
        }

        Unk802EDB50Actor16* pActor16 =
            (Unk802EDB50Actor16*)::operator new(0x98);
        if (pActor16 != NULL) {
            initActor16(pActor16, (void*)kHandleSetVtable);
        }
        pEntry->mpUnkC = pActor16;
    }

    Unk802EDB50Actor16* pActor16 = (Unk802EDB50Actor16*)::operator new(0x98);
    if (pActor16 != NULL) {
        initActor16(pActor16, lbl_803C9460);
    }
    pObj->mpActor = pActor16;
}
