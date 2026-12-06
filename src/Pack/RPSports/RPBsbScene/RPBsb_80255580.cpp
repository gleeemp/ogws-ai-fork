#include <types.h>

// Extern Functions
extern "C" void* fn_80256264(void* pObj, int freeFlag);
extern "C" void* fn_80254D38(void* pObj, int freeFlag);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3, s32 arg4,
                           s32 arg5);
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
extern "C" void __destroy_arr(void* pArray, void* pDtor, int count, int size);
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

// Sound handle interface with the virtuals used by the sound actor functions
class RPBsbSoundHandle {
public:
    virtual void v08();                  // at 0x8
    virtual void v0C();                  // at 0xC
    virtual void v10();                  // at 0x10
    virtual void v14();                  // at 0x14
    virtual void v18(void* pArg);         // at 0x18
    virtual void v1C();                  // at 0x1C
    virtual void v20();                  // at 0x20
    virtual void v24();                  // at 0x24
    virtual void v28();                  // at 0x28
    virtual void v2C();                  // at 0x2C
    virtual void v30();                  // at 0x30
    virtual void v34();                  // at 0x34
    virtual void v38(u32 arg, f32 value); // at 0x38
    virtual void v3C(f32 value);         // at 0x3C

    u8 pad_04[0x74]; // at 0x4
    u32 mId;         // at 0x78
};

// Startable interface embedded in the sound list object
class RPBsbStartable {
public:
    virtual f32 v00(); // at 0x8
    virtual f32 v01(); // at 0xC
};

// Sound list object
struct RPBsbSoundList {
    u8 pad_00[0x10];              // at 0x0
    u8 mFlag;                     // at 0x10
    u8 pad_11[0x2B];              // at 0x11
    RPBsbStartable mStartable;    // at 0x3C
    s32 mCount;                   // at 0x40
    u8 pad_44[0x4];               // at 0x44
    RPBsbSoundHandle* mpItems[1]; // at 0x48
    u8 pad_4C[0x1C];              // at 0x4C
    u32 mField68;                 // at 0x68
};

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C4038[];
extern "C" u8 lbl_803C404C[];
extern "C" void* spSoundArchivePlayer__12RPSndUtility;
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" const f32 lbl_804C3324;
extern "C" const f32 lbl_804C3354;
extern "C" void*
detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void*
detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void*
GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 playerFlag, f32 a, f32 b, f32 c);

/**
 * @brief Finds the first free sound list slot
 *
 * @param p Object holding the item list
 * @return The free slot, or NULL
 */
static inline RPBsbSoundHandle** RPBsbFindFree(RPBsbSoundList* p) {
    for (s32 i = 0; i < p->mCount; i++) {
        if (p->mpItems[i] == NULL) {
            return &p->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds a sound list entry by id
 *
 * @param p Object holding the item list
 * @param id Sound id
 * @return The found entry, or NULL
 */
static inline RPBsbSoundHandle** RPBsbFindById(RPBsbSoundList* p, u32 id) {
    for (s32 i = 0; i < p->mCount; i++) {
        if (p->mpItems[i] != NULL &&
            (p->mpItems[i] ? p->mpItems[i]->mId : (u32)-1) == id) {
            return &p->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Holds or starts a sound by id and sends its remote parameters
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbSoundHandle** fn_80255AE8(RPBsbSoundList* p, u32 id) {
    void* pMgr;
    RPBsbSoundHandle** ppHandle = RPBsbFindById(p, id);

    if (ppHandle == NULL) {
        if (p->mFlag != 0) {
            return NULL;
        }
        ppHandle = RPBsbFindFree(p);
    }

    if (ppHandle != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, p->mField68, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Stops the sound at an index and starts a new one
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @param index Sound handle index
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbSoundHandle** fn_80255CA0(RPBsbSoundList* p, u32 id,
                                          s32 index) {
    void* pMgr;

    if (p->mFlag != 0) {
        return NULL;
    }
    if (index >= p->mCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }

    RPBsbSoundHandle** ppHandle;
    if (index < p->mCount) {
        ppHandle = &p->mpItems[index];
        RPBsbSoundHandle* pHandle = *ppHandle;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->v18(NULL);
            }
        }
    } else {
        ppHandle = NULL;
    }

    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v00();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v01();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v3C(value);
            }
        }

        pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, p->mField68, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @param playerFlag Player flag for the remote send
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbSoundHandle** fn_80255EA8(RPBsbSoundList* p, u32 id,
                                          u32 playerFlag) {
    if (p->mFlag != 0) {
        return NULL;
    }

    RPBsbSoundHandle** ppHandle = RPBsbFindFree(p);
    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v00();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v01();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v3C(value);
            }
        }

        void* pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, playerFlag, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbSoundHandle** fn_80256088(RPBsbSoundList* p, u32 id) {
    if (p->mFlag != 0) {
        return NULL;
    }

    RPBsbSoundHandle** ppHandle = RPBsbFindFree(p);
    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v00();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v01();
            RPBsbSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v3C(value);
            }
        }

        void* pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, p->mField68, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80256374(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if ((u8*)pObj + 0x3C != NULL) {
                    *(u32*)((u8*)pObj + 0x40) = 0;
                    *(u32*)((u8*)pObj + 0x44) = 0;
                    __destroy_arr((u8*)pObj + 0x48, (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  8);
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
struct RPBsbSoundHandles {
    void* mVtbl;       // at 0x0
    u32 mCount;        // at 0x4
    u32 mUnkC;         // at 0x8
    u8 mHandles[0x20]; // at 0xC
};

// Sound actor embedded at 0x10 of the destroyed object
struct RPBsbSoundActor {
    void* mVtbl;                // at 0x0
    u8 pad_04[0x38];            // at 0x4
    RPBsbSoundHandles mHandles; // at 0x3C
};

// Object destroyed by fn_80256264 (its own vtable sits after the actor)
struct RPBsb80256264 {
    u8 pad_00[0x10];        // at 0x0
    RPBsbSoundActor mActor; // at 0x10
    void* mVtbl;            // at 0x78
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

extern "C" void fn_802564B4(void* pObj) {
    if (*(u8*)((u8*)pObj + 0x8) != 0) {
        fn_801C178C(pObj);
        fn_801C177C(pObj);
    }
}

/**
 * @brief Tail call to the function that releases this object
 */
extern "C" void fn_802564F4(void* pObj) {
    fn_801C1784(pObj);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_802564F8() {}

/**
 * @brief Configures the object at offset 0x4
 */
extern "C" void fn_802564FC(void* pObj, u32 arg1, u32 arg2) {
    fn_801C1838(pObj, arg1, arg2, 2, 0, 0);

    u8* pUnk = *(u8**)((u8*)pObj + 0x4);
    pUnk[0x2] = 2;
    pUnk[0x3] = 4;
    pUnk[0x4] = 4;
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
