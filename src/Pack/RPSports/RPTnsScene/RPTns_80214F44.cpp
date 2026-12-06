#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <nw4r/snd.h>

// Declarations of functions defined in other units
extern "C" void fn_80216B20();
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub,
                                          int freeFlag);

// Vtable of the class implemented by this unit
extern void* lbl_803C3870[];

// Instance of the class implemented by this unit
extern void* lbl_804BF768;

/**
 * @brief Scene interface, as seen by this unit
 */
class IRPTnsScene {
public:
    virtual void destroyingDtor(u32 freeFlag); // at 0x8
};

/**
 * @brief Sound set, as seen by this unit
 */
class IRPTnsSoundSet {
public:
    virtual BOOL isSoundReady(); // at 0x8
};

/**
 * @brief Scene object operated on by this unit
 */
struct Unk80214F44 {
    // total size: 0x40
    void** pVtbl;    // offset 0x0, size 0x4
    u8 pad_04[0xC];  // offset 0x4, size 0xC
    s32 field_0x10;  // offset 0x10, size 0x4
    u8 pad_14[0x2C]; // offset 0x14, size 0x2C
};

/**
 * @brief Sound manager operated on by this unit
 */
struct Unk80215054 {
    u8 pad_00[0x20];                 // offset 0x0, size 0x20
    IRPTnsSoundSet mSoundSet;        // offset 0x20, size 0x4
    u8 pad_24[0x10];                 // offset 0x24, size 0x10
    f32 field_0x34;                  // offset 0x34, size 0x4
    u8 pad_38[0x8];                  // offset 0x38, size 0x8
    s32 field_0x40;                  // offset 0x40, size 0x4
    u8 pad_44[0x4];                  // offset 0x44, size 0x4
    nw4r::snd::SoundHandle handles[]; // offset 0x48
};

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk80214F44* fn_80214F44(Unk80214F44* pObj, int freeFlag) {
    if (pObj != NULL) {
        *(void***)pObj = lbl_803C3870;

        RPSndAudioMgr::instance()->changeScene();
        RPUtlGameResourceMgr::destroy();
        fn_80216B20();

        __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the instance of the class implemented by this unit
 */
extern "C" void fn_80214FBC() {
    if (lbl_804BF768 != NULL) {
        ((IRPTnsScene*)lbl_804BF768)->destroyingDtor(1);
    }

    lbl_804BF768 = NULL;
}

/**
 * @brief Creates the instance of the class implemented by this unit
 */
extern "C" void fn_80215000() {
    Unk80214F44* pObj = (Unk80214F44*)::operator new(sizeof(Unk80214F44));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj);
        *(void***)pObj = lbl_803C3870;
        pObj->field_0x10 = 0;
    }

    lbl_804BF768 = pObj;
}

/**
 * @brief Applies the volume of the manager to all of its sound handles
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80215054(Unk80215054* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        s32 i;

        for (i = 0; i < pObj->field_0x40; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->field_0x34);
            }
        }
    }
}

/**
 * @brief Applies the volume of the manager to all of its sound handles
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80215104(Unk80215054* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        s32 i;

        for (i = 0; i < pObj->field_0x40; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->field_0x34);
            }
        }
    }
}
