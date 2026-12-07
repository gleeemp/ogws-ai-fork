#include <Pack/RPSports/RPBsbScene/RPBsbSound.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>

#include <nw4r/snd.h>

// Extern Functions
extern "C" void* fn_80256264(void* pObj, int freeFlag);
extern "C" void* fn_80254D38(void* pObj, int freeFlag);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1784(void* pObj);
extern "C" u16 fn_801C1838(void* pObj, const char* pName,
                           const char* pModelName, int archive, int typeOption,
                           int bufferOption);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);

// Extern Data
extern "C" u8 lbl_804BDE70;
extern "C" u8 lbl_804BDE71;
extern "C" u8 lbl_804BDE72;
extern "C" u8 lbl_804BDE73;
extern "C" u8 lbl_804BF780;
extern "C" u8 lbl_804BF781;
extern "C" u8 lbl_804BF782;
extern "C" u8 lbl_804BF783;
extern "C" u8 lbl_804A649C[];
extern "C" u8 lbl_804A6490[];
extern "C" void __destroy_arr(void* pArray, void* pDtor, int size, int count);
// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);

// Extern Data
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C4038[];
extern "C" u8 lbl_803C404C[];
extern "C" void* spSoundArchivePlayer__12RPSndUtility;
extern "C" const f32 lbl_804C3324;

/**
 * @brief Draw state of a model, as this unit sets it up
 */
struct RPGrpModelDrawState {
    u8 mViewNo;    // at 0x0
    u8 mDrawScene; // at 0x1
    u8 mDrawGroup; // at 0x2
    u8 mUnk3;      // at 0x3
    u8 mUnk4;      // at 0x4
};

/**
 * @brief Finds the first free sound handle of the actor
 *
 * @param p Actor holding the handles
 * @return The free handle, or NULL
 */
static inline nw4r::snd::SoundHandle* RPBsbFindFree(RPBsbSoundActor* p) {
    for (s32 i = 0; i < p->mHandleCount; i++) {
        if (!p->mSoundHandles[i].IsAttachedSound()) {
            return &p->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the handle of the actor that plays the given sound id
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @return The handle, or NULL
 */
static inline nw4r::snd::SoundHandle* RPBsbFindById(RPBsbSoundActor* p, u32 id) {
    for (s32 i = 0; i < p->mHandleCount; i++) {
        if (p->mSoundHandles[i].detail_GetAttachedSound() != NULL &&
            (p->mSoundHandles[i].detail_GetAttachedSound()
                 ? p->mSoundHandles[i].detail_GetAttachedSound()->GetId()
                 : (u32)-1) == id) {
            return &p->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Holds a sound by id in the handle of the actor that plays it
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @return The sound handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80255930(RPBsbSoundActor* p, u32 id) {
    RPSndAudioMgr* pMgr;

    nw4r::snd::SoundHandle* pHandle = RPBsbFindById(p, id);

    if (pHandle == NULL) {
        if (p->isSilenced()) {
            return NULL;
        }
        pHandle = RPBsbFindFree(p);
    }

    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, p->mRemoteFlag,
                                                       fA, fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Holds a sound by id in the handle of the actor that plays it
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @return The sound handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80255AE8(RPBsbSoundActor* p, u32 id) {
    RPSndAudioMgr* pMgr;

    nw4r::snd::SoundHandle* pHandle = RPBsbFindById(p, id);

    if (pHandle == NULL) {
        if (p->isSilenced()) {
            return NULL;
        }
        pHandle = RPBsbFindFree(p);
    }

    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->HoldSound(pHandle, id);

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, p->mRemoteFlag,
                                                       fA, fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Stops the sound at an index and starts a new one
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @param index Sound handle index
 * @return The sound handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80255CA0(RPBsbSoundActor* p, u32 id,
                                               s32 index) {
    RPSndAudioMgr* pMgr;

    if (p->isSilenced()) {
        return NULL;
    }
    if (index >= p->mHandleCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }

    nw4r::snd::SoundHandle* pHandle;
    if (index < p->mHandleCount) {
        pHandle = &p->mSoundHandles[index];
        nw4r::snd::detail::BasicSound* pSound =
            pHandle->detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(0);
            }
        }
    } else {
        pHandle = NULL;
    }

    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);

        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, p->mRemoteFlag,
                                                       fA, fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @param playerFlag Player output line flags
 * @return The sound handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80255EA8(RPBsbSoundActor* p, u32 id,
                                               u32 playerFlag) {
    RPSndAudioMgr* pMgr;

    if (p->isSilenced()) {
        return NULL;
    }

    nw4r::snd::SoundHandle* pHandle = RPBsbFindFree(p);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);

        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, playerFlag, fA,
                                                       fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param p Actor holding the handles
 * @param id Sound id
 * @return The sound handle, or NULL
 */
extern "C" nw4r::snd::SoundHandle* fn_80256088(RPBsbSoundActor* p, u32 id) {
    RPSndAudioMgr* pMgr;

    if (p->isSilenced()) {
        return NULL;
    }

    nw4r::snd::SoundHandle* pHandle = RPBsbFindFree(p);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->StartSound(pHandle, id);

        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, p->mRemoteFlag,
                                                       fA, fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Actor to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed sound actor
 */
// TODO(fork): R4 and R13 kept here: the typed form (the actor's own
// destructor, `pObj->RPBsbSoundActor::~RPBsbSoundActor()`, which inlines the
// handle set's destructor and then RPSndAudioActorBase's) lands at 97.78%
// because retail keeps one more null test of the object before it destroys
// the handle set, and no honest body reproduces that third test.
extern "C" void* fn_80256374(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if ((u8*)pObj + 0x3C != NULL) {
                    *(u32*)((u8*)pObj + 0x40) = 0;
                    *(u32*)((u8*)pObj + 0x44) = 0;
                    __destroy_arr((u8*)pObj + 0x48,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv(pObj, 0);
                }
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80256464(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Thunk to the function at a negative offset
 */
extern "C" void* fn_802564A4(void* pObj, int freeFlag) {
    return fn_80256264((u8*)pObj - 0x10, freeFlag);
}

/**
 * @brief Thunk to the function at a negative offset
 */
extern "C" void* fn_802564AC(void* pObj, int freeFlag) {
    return fn_80254D38((u8*)pObj - 0x3C, freeFlag);
}

/**
 * @brief Releases the resources of this object
 */
extern "C" u8 lbl_803C3E14[];
extern "C" void*
GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(void* pPlayer, u32 idx);
extern "C" void StopAllSound__Q34nw4r3snd11SoundPlayerFi(void* pPlayer,
                                                        int arg);

/**
 * @brief Destroys and optionally frees the specified sound object
 *
 * @param pArg Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
// Sound handle array embedded in the sound actor (vtable at actor offset 0x3C)
struct RPBsb80256264Handles {
    void* mVtbl;       // at 0x0
    u32 mCount;        // at 0x4
    u32 mUnkC;         // at 0x8
    u8 mHandles[0x20]; // at 0xC
};

// Sound actor embedded at 0x10 of the destroyed object
struct RPBsb80256264Actor {
    void* mVtbl;                // at 0x0
    u8 pad_04[0x38];            // at 0x4
    RPBsb80256264Handles mHandles; // at 0x3C
};

// Object destroyed by fn_80256264 (its own vtable sits after the actor)
struct RPBsb80256264 {
    u8 pad_00[0x10];             // at 0x0
    RPBsb80256264Actor mActor;   // at 0x10
    void* mVtbl;                 // at 0x78
};

extern "C" void* fn_80256264(void* pArg, int freeFlag) {
    u32 i;
    RPBsb80256264* pObj = (RPBsb80256264*)pArg;

    if (pObj != NULL) {
        if (pObj != NULL) {
            pObj->mVtbl = lbl_803C3E14;
            pObj->mActor.mVtbl = lbl_803C3E14 + 8;
            pObj->mActor.mHandles.mVtbl = lbl_803C3E14 + 0x2C;

            for (i = 0; i < *(u32*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0x30);
                 i++) {
                StopAllSound__Q34nw4r3snd11SoundPlayerFi(
                    GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
                        spSoundArchivePlayer__12RPSndUtility, i),
                    0);
            }

            if (pObj != NULL) {
                if (&pObj->mActor != NULL) {
                    if (&pObj->mActor.mHandles != NULL) {
                        pObj->mActor.mHandles.mCount = 0;
                        pObj->mActor.mHandles.mUnkC = 0;
                        __destroy_arr(pObj->mActor.mHandles.mHandles,
                                      (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
                    }

                    if (&pObj->mActor != NULL) {
                        pObj->mActor.mVtbl = __vt__19RPSndAudioActorBase;
                        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                            sActorList__19RPSndAudioActorBase, &pObj->mActor);
                        __dt__Q23EGG8DisposerFv(&pObj->mActor, 0);
                    }
                }
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Updates the frame of the model and enters it into the draw list
 *
 * @param pObj Object holding the model
 */
extern "C" void fn_802564B4(RPUtlModelDebugObj* pObj) {
    if (pObj->mUnk8) {
        fn_801C178C(pObj);
        fn_801C177C(pObj);
    }
}

/**
 * @brief Tail call to the function that calculates the model
 */
extern "C" void fn_802564F4(RPUtlModelDebugObj* pObj) {
    fn_801C1784(pObj);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_802564F8() {}

/**
 * @brief Creates the model and sets up its draw state
 *
 * @param pObj Object that owns the model
 * @param pName Name of the model resource
 * @param pModelName Name of the model inside the resource
 */
extern "C" void fn_802564FC(RPUtlModelDebugObj* pObj, const char* pName,
                            const char* pModelName) {
    fn_801C1838(pObj, pName, pModelName, 2, 0, 0);

    RPGrpModelDrawState* pModel = (RPGrpModelDrawState*)pObj->mpModel;
    pModel->mDrawGroup = 2;
    pModel->mUnk3 = 4;
    pModel->mUnk4 = 4;
}

/**
 * @brief Static initializer for a global object
 */
extern "C" void fn_80256428() {
    lbl_804BF780 = lbl_804BDE70;
    lbl_804BF781 = lbl_804BDE71;
    lbl_804BF782 = lbl_804BDE72;
    lbl_804BF783 = lbl_804BDE73;
    __register_global_object(lbl_804A649C, (void*)fn_80256464, lbl_804A6490);
}
