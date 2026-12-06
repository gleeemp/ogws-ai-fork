#include <Pack/RPAudio.h>
#include <Pack/types_pack.h>

// Extern Functions

/**
 * @brief Object handled by this unit
 */
struct Unk802EEB1C {
    u8 pad_00[0x40]; // at 0x0
};

/**
 * @brief Adds two values
 *
 * @param pObj Object
 * @param a First value
 * @param b Second value
 * @return Sum of both values
 */
extern "C" u32 fn_802F0894(void* /* pObj */, u32 a, u32 b) {
    return a + b;
}

/**
 * @brief Gets a float member of the object
 *
 * @param pObj Object
 * @return Member value
 */
extern "C" f32 fn_802F089C(void* pObj) {
    return *(f32*)((u8*)pObj + 0x34);
}

// Extern Data
extern u8* spSoundArchivePlayer__12RPSndUtility;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" f32 lbl_804C51E0;
extern "C" f32 lbl_804C5208;
extern "C" f64 lbl_804C5210;

// Extern Functions
extern "C" void*
GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" void IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(void* pPlayer);
extern "C" u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
    void* pArchive, const char* pLabel);
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
    void* pArchive, u32 label);

/**
 * @brief Resolves a sound label with an offset
 *
 * @param pLabel Label string
 * @param offset Label offset
 * @return Sound label string, or NULL when the label is unknown
 */
extern "C" const char* fn_802F0828(void* /* pObj */, const char* pLabel,
                                  u32 offset) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id == (u32)-1) {
        return NULL;
    }
    return GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id + offset);
}

/**
 * @brief Handle with a virtual table
 */
class Unk802EEB1CHandle {
public:
    virtual void mUnk08();          // at 0x8
    virtual void mUnk0C();          // at 0xC
    virtual void mUnk10();          // at 0x10
    virtual void mUnk14();          // at 0x14
    virtual void mUnk18(void* pArg); // at 0x18

    u8 pad_04[0x74]; // at 0x4
    u32 mId;        // at 0x78
};

/**
 * @brief Object holding an array of handles
 */
struct Unk802F08AC {
    u8 pad_00[0x40];                  // at 0x0
    s32 mCount;                       // at 0x40
    u8 pad_44[0x4];                    // at 0x44
    Unk802EEB1CHandle* mpItems[1];     // at 0x48
};

/**
 * @brief Forwards an argument to every handle
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_802F08AC(Unk802F08AC* pObj, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EEB1CHandle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Stops the handles matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 */
extern "C" void fn_802F0934(Unk802F08AC* pObj, const char* pLabel, void* pArg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EEB1CHandle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL &&
            (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Stops the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_802F09E4(Unk802F08AC* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EEB1CHandle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL &&
            (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Stops the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_802F0A74(Unk802F08AC* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk802EEB1CHandle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL &&
            (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Virtual table of the sound object
 */
struct Unk802EEB1CObj;
struct Unk802EEB1CHandle;

typedef void (*Unk802EEB1CFnC4)(Unk802EEB1CObj*, Unk802EEB1CHandle**, u32,
                               void*);
typedef void* (*Unk802EEB1CFnCC)(Unk802EEB1CObj*, Unk802EEB1CHandle**, u32,
                                u32);

struct Unk802EEB1CVtbl {
    u8 pad_00[0xC0];         // at 0x0
    void* mpFnC0;            // at 0xC0
    Unk802EEB1CFnC4 mpFnC4;  // at 0xC4
    u8 pad_C8[0x4];          // at 0xC8
    Unk802EEB1CFnCC mpFnCC;  // at 0xCC
};

/**
 * @brief Base of the sound object, up to its vtable pointer
 */
struct Unk802EEB1CBase {
    u8 pad_00[0x88]; // at 0x0
};

/**
 * @brief Polymorphic part of the sound object, whose vtable pointer sits at 0x88
 */
struct Unk802EEB1CObjVt : public Unk802EEB1CBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(Unk802EEB1CHandle** ppHandle, u32 id, void* pArg);
    virtual void v46(Unk802EEB1CHandle** ppHandle, u32 id, void* pArg);
    virtual void v47(Unk802EEB1CHandle** ppHandle, u32 id, void* pArg);
    virtual void v48(Unk802EEB1CHandle** ppHandle, u32 id, void* a, void* b);
    virtual void v49(Unk802EEB1CHandle** ppHandle, u32 id, u32 a, u32 b);
};

/**
 * @brief Sound object with a handle array and a flag
 */
struct Unk802EEB1CObj {
    u8 pad_00[0x20];               // at 0x0
    u8 mFlag;                     // at 0x20
    u8 pad_21[0x2F];              // at 0x21
    s32 mCount;                   // at 0x50
    u8 pad_54[0x4];                // at 0x54
    Unk802EEB1CHandle* mpItems[1]; // at 0x58
    u8 pad_5C[0x2C];               // at 0x5C
    Unk802EEB1CVtbl* mpVtbl;       // at 0x88
    u8 mFlag8C;                   // at 0x8C
};

/**
 * @brief Finds the handle slot holding a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline Unk802EEB1CHandle** Unk802EEB1CFindById(Unk802EEB1CObj* pObj,
                                                     u32 id) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] != NULL &&
            (pObj->mpItems[i] ? pObj->mpItems[i]->mId : (u32)-1) == id) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free handle slot
 *
 * @param pObj Object
 * @return Handle slot, or NULL
 */
static inline Unk802EEB1CHandle** Unk802EEB1CFindFree(Unk802EEB1CObj* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] == NULL) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

// Extern Data
extern "C" char lbl_803C967C[];
extern "C" char lbl_803C9690[];
extern "C" char lbl_803C96A0[];
extern "C" char lbl_803C96B4[];
extern "C" char lbl_803C96C4[];
extern "C" char lbl_803C96D8[];

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF338(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, void* pArg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mCount) {
            system_halt(lbl_803C96D8, 0xac, lbl_803C96C4);
        }
        Unk802EEB1CHandle** ppHandle;
        if (index < pObj->mCount) {
            ppHandle = &pObj->mpItems[index];
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->v46(ppHandle, id, pArg);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF420(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            void* pArg) {
    if (index >= pObj->mCount) {
        system_halt(lbl_803C96D8, 0xac, lbl_803C96C4);
    }
    Unk802EEB1CHandle** ppHandle;
    if (index < pObj->mCount) {
        ppHandle = &pObj->mpItems[index];
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v46(ppHandle, id, pArg);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF4E8(Unk802EEB1CObj* pObj, const char* pLabel,
                            void* pArg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        Unk802EEB1CHandle** ppHandle = Unk802EEB1CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mFlag) {
                return NULL;
            }
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->v46(ppHandle, id, pArg);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF630(Unk802EEB1CObj* pObj, u32 id, void* pArg) {
    Unk802EEB1CHandle** ppHandle = Unk802EEB1CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mFlag) {
            return NULL;
        }
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v46(ppHandle, id, pArg);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF740(Unk802EEB1CObj* pObj, const char* pLabel, u32 a,
                            u32 b) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        Unk802EEB1CHandle** ppHandle = Unk802EEB1CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mFlag) {
                return NULL;
            }
            ppHandle = Unk802EEB1CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->v49(ppHandle, id, a, b);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EEB1C(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            void* pArg) {
    if (pObj->mFlag) {
        return NULL;
    }
    if (index >= pObj->mCount) {
        system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
    }
    Unk802EEB1CHandle** ppHandle;
    if (index < pObj->mCount) {
        ppHandle = &pObj->mpItems[index];
        Unk802EEB1CHandle* pHandle = *ppHandle;
        if (pHandle != NULL && pHandle != NULL) {
            pHandle->mUnk18(NULL);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v47(ppHandle, id, pArg);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EEC1C(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, void* pArg) {
    if (pObj->mFlag) {
        return NULL;
    }
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mCount) {
            system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
        }
        Unk802EEB1CHandle** ppHandle;
        if (index < pObj->mCount) {
            ppHandle = &pObj->mpItems[index];
            Unk802EEB1CHandle* pHandle = *ppHandle;
            if (pHandle != NULL && pHandle != NULL) {
                pHandle->mUnk18(NULL);
            }
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->v47(ppHandle, id, pArg);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF898(Unk802EEB1CObj* pObj, u32 id, u32 a, u32 b) {
    s32 i;
    Unk802EEB1CHandle* pHandle;
    Unk802EEB1CHandle** ppHandle = NULL;
    for (i = 0; i < pObj->mCount; i++) {
        pHandle = pObj->mpItems[i];
        if (pHandle != NULL && (pHandle ? pHandle->mId : (u32)-1) == id) {
            ppHandle = &pObj->mpItems[i];
            break;
        }
    }
    if (ppHandle == NULL) {
        if (pObj->mFlag) {
            return NULL;
        }
        for (s32 i = 0; i < pObj->mCount; i++) {
            if (pObj->mpItems[i] == NULL) {
                ppHandle = &pObj->mpItems[i];
                break;
            }
        }
    }
    if (ppHandle != NULL) {
        ((void (*)(Unk802EEB1CObj*, Unk802EEB1CHandle**, u32, u32))pObj->mpVtbl
             ->mpFnCC)(pObj, ppHandle, a, b);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EF9B0(Unk802EEB1CObj* pObj, u32 id, u32 a, u32 b) {
    s32 i;
    Unk802EEB1CHandle* pHandle;
    Unk802EEB1CHandle** ppHandle = NULL;
    for (i = 0; i < pObj->mCount; i++) {
        pHandle = pObj->mpItems[i];
        if (pHandle != NULL && (pHandle ? pHandle->mId : (u32)-1) == id) {
            ppHandle = &pObj->mpItems[i];
            break;
        }
    }
    if (ppHandle == NULL) {
        if (pObj->mFlag) {
            return NULL;
        }
        for (i = 0; i < pObj->mCount; i++) {
            if (pObj->mpItems[i] == NULL) {
                ppHandle = &pObj->mpItems[i];
                break;
            }
        }
    }
    if (ppHandle != NULL) {
        ((void (*)(Unk802EEB1CObj*, Unk802EEB1CHandle**, u32, u32))pObj->mpVtbl
             ->mpFnCC)(pObj, ppHandle, a, b);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFAC8(Unk802EEB1CObj* pObj, const char* pLabel,
                            s32 index, void* pArg) {
    if (pObj->mFlag) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)(spInstance__13RPSndAudioMgr + 0x69C));
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        if (index >= pObj->mCount) {
            system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
        }
        Unk802EEB1CHandle** ppHandle;
        if (index < pObj->mCount) {
            ppHandle = &pObj->mpItems[index];
            Unk802EEB1CHandle* pHandle = *ppHandle;
            if (pHandle != NULL && pHandle != NULL) {
                pHandle->mUnk18(NULL);
            }
        } else {
            ppHandle = NULL;
        }
        if (ppHandle != NULL) {
            ((Unk802EEB1CObjVt*)pObj)->v45(ppHandle, id, pArg);
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Calls a virtual function of the handle at an index
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFBF4(Unk802EEB1CObj* pObj, u32 id, s32 index,
                            void* pArg) {
    if (pObj->mFlag) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)(spInstance__13RPSndAudioMgr + 0x69C));
    if (index >= pObj->mCount) {
        system_halt(lbl_803C96B4, 0x9f, lbl_803C96A0);
    }
    Unk802EEB1CHandle** ppHandle;
    if (index < pObj->mCount) {
        ppHandle = &pObj->mpItems[index];
        Unk802EEB1CHandle* pHandle = *ppHandle;
        if (pHandle != NULL && pHandle != NULL) {
            pHandle->mUnk18(NULL);
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v45(ppHandle, id, pArg);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds the handle with the lowest player priority
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline Unk802EEB1CHandle** Unk802EEB1CFindLowestPriority(
    Unk802EEB1CObj* pObj, u32 id) {
    nw4r::snd::SoundArchive::SoundInfo info;
    s32 minPriority;
    s32 minIndex;
    s32 i;
    nw4r::snd::SoundArchive* pArchive;
    pArchive = (nw4r::snd::SoundArchive*)
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
    pArchive->ReadSoundInfo(
        pObj->mpItems[0] != NULL ? pObj->mpItems[0]->mId : (u32)-1, &info);
    minPriority = info.playerPriority;
    minIndex = 0;
    for (i = 1; i < pObj->mCount; i++) {
        pArchive->ReadSoundInfo(
            pObj->mpItems[i] != NULL ? pObj->mpItems[i]->mId : (u32)-1, &info);
        if (minPriority > info.playerPriority) {
            minPriority = info.playerPriority;
            minIndex = i;
        }
    }
    pArchive->ReadSoundInfo(id, &info);
    if (minPriority > info.playerPriority) {
        return &pObj->mpItems[minIndex];
    }
    return NULL;
}

/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802EFF20(Unk802EEB1CObj* pObj, u32 id, void* pArg) {
    if (pObj->mFlag) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)(spInstance__13RPSndAudioMgr + 0x69C));
    Unk802EEB1CHandle** ppHandle = NULL;
    if (pObj->mFlag8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v45(ppHandle, id, pArg);
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Sound object with a handle array
 */

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */

/**
 * @brief Finds or allocates a handle for a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */

/**
 * @brief Moves a sound value
 *
 * @param pObj Object
 * @param value Target value
 * @param frame Interpolation duration
 */
extern "C" void fn_802F08A4(void* pObj, f32 value, u32 frame) {
    ((RPSndMoveValueF32*)((u8*)pObj + 0x20))->moveValue(value, frame);
}

/**
 * @brief Gets a pointer member of an array entry
 *
 * @param pArray Array
 * @param index Entry index
 * @return Entry pointer plus an offset
 */
extern "C" u8* fn_802F0808(void* pArray, s32 index) {
    return (u8*)((void**)pArray)[index] + 0xB8;
}

/**
 * @brief Base of the sound object, up to its virtual table pointer
 */
struct Unk802F0818Base {
    u8 pad_00[0x88]; // at 0x0
};

/**
 * @brief Sound object whose start entry sits at vtable offset 0xD0
 */
struct Unk802F0818Obj : public Unk802F0818Base {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50(void* pArg);
};

/**
 * @brief Forwards to a virtual function of a member
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_802F0818(Unk802F0818Obj* pObj, void* arg) {
    pObj->v50(arg);
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" void* fn_802F1A34(void* pObj, s32 deleteFlag) {
    if (pObj != NULL && deleteFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

// BEGIN fn_802F0758
struct Unk802F0758List {
    u8 pad_00[0x44];
    f32 mVolume;    // at 0x44
    u8 pad_48[0x8];
    s32 mCount;     // at 0x50
    u8 pad_54[0x4];
    u8* mpItems[1]; // at 0x58
};
class Unk802F0758Startable {
public:
    virtual int mUnk08();
};
extern "C" void __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(void* pHandle, void* pSoundHandle);
extern "C" void SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(void* pSound, u32 arg, float volume);
extern "C" void DetachSound__Q34nw4r3snd14SeqSoundHandleFv(void* pHandle);
extern "C" void fn_802F0758(u8* pObj) {
    if (((Unk802F0758Startable*)(pObj + 0x30))->mUnk08() != 0) {
        Unk802F0758List* pList = (Unk802F0758List*)pObj;
        for (s32 i = 0; i < pList->mCount; i++) {
            if (pList->mpItems[i] != NULL) {
                u8 handle[8];
                __ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle(handle, &pList->mpItems[i]);
                f32 volume = pList->mVolume;
                if (*(void**)handle != NULL) {
                    SetTrackVolume__Q44nw4r3snd6detail8SeqSoundFUlf(*(void**)handle, 0xFFFF, volume);
                }
                DetachSound__Q34nw4r3snd14SeqSoundHandleFv(handle);
            }
        }
    }
}
// END fn_802F0758


// Extern Functions
extern "C" void detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbientArg, void* pPlayer,
    void* pStartInfo);
extern "C" void detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbientArg, void* pPlayer,
    void* pStartInfo);
extern "C" void detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbientArg, void* pPlayer,
    void* pStartInfo);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void
setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 arg, f32 a, f32 b, f32 c);

/**
 * @brief Start parameter source whose virtual table starts at 0x3C
 */
class Unk802F0D0CStartable {
public:
    virtual f32 v00();
    virtual f32 v01();
};

/**
 * @brief Sound whose setters sit at vtable offsets 0x38 and 0x3C
 */
class Unk802F0D0CSound {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v38(u32 arg, f32 value);
    virtual void v3C(f32 value);
};

/**
 * @brief Sound object started by this unit
 */
struct Unk802F0D0CObj {
    u8 pad_00[0x10];                  // at 0x0
    u8 mFlag;                         // at 0x10
    u8 pad_11[0x2B];                  // at 0x11
    Unk802F0D0CStartable mStartable;  // at 0x3C
    s32 mCount;                       // at 0x40
    u8 pad_44[0x4];                    // at 0x44
    Unk802EEB1CHandle* mpItems[1];     // at 0x48
};

/**
 * @brief Finds the first free handle slot
 *
 * @param pObj Object
 * @return Handle slot, or NULL
 */
static inline Unk802EEB1CHandle** Unk802F0D0CFindFree(
    Unk802F0D0CObj* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] == NULL) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0D0C(Unk802F0D0CObj* pObj, u32 id) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    Unk802EEB1CHandle** pHandle = Unk802F0D0CFindFree(pObj);
    if (pHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL, NULL,
            NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v00();
            if (*(void**)pHandle != NULL) {
                ((Unk802F0D0CSound*)*(void**)pHandle)->v38(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v01();
            if (*(void**)pHandle != NULL) {
                ((Unk802F0D0CSound*)*(void**)pHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle,
                *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Finds the handle slot holding a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
static inline Unk802EEB1CHandle** Unk802F0D0CFindById(Unk802F0D0CObj* pObj,
                                                      u32 id) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] != NULL &&
            (pObj->mpItems[i] ? pObj->mpItems[i]->mId : (u32)-1) == id) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound by label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0EE8(void* pVoid, const char* pLabel, u32 arg) {
    Unk802F0D0CObj* pObj = (Unk802F0D0CObj*)pVoid;
    Unk802EEB1CHandle** ppHandle = NULL;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        ppHandle = Unk802F0D0CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mFlag) {
                return NULL;
            }
            ppHandle = Unk802F0D0CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL,
                NULL, NULL);
            id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility),
                pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                void* pMgr = spInstance__13RPSndAudioMgr;
                void* pArchive =
                    GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                        spSoundArchivePlayer__12RPSndUtility);
                param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
                    pMgr, pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
                f32 fC = (f32)(param >> 24) / lbl_804C5208;
                setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                    spInstance__15RPSndSpeakerMgr, ppHandle, arg, fA, fC, fB);
            }
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound by id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F10E4(void* pVoid, u32 id, u32 arg) {
    Unk802F0D0CObj* pObj = (Unk802F0D0CObj*)pVoid;
    void* pMgr;
    Unk802EEB1CHandle** ppHandle = NULL;
    ppHandle = Unk802F0D0CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mFlag) {
            return NULL;
        }
        ppHandle = Unk802F0D0CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, arg, fA, fC, fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound by label and sends its remote parameters
 *
 * @param pObj Object
 * @param pLabel Label string
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F129C(Unk802F0D0CObj* pObj, const char* pLabel) {
    void* pMgr;
    Unk802EEB1CHandle** ppHandle = NULL;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id != (u32)-1) {
        ppHandle = Unk802F0D0CFindById(pObj, id);
        if (ppHandle == NULL) {
            if (pObj->mFlag) {
                return NULL;
            }
            ppHandle = Unk802F0D0CFindFree(pObj);
        }
        if (ppHandle != NULL) {
            detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL,
                NULL, NULL);
            id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
                GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                    spSoundArchivePlayer__12RPSndUtility),
                pLabel);
            u32 param = 0;
            if (id != (u32)-1) {
                pMgr = spInstance__13RPSndAudioMgr;
                void* pArchive =
                    GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                        spSoundArchivePlayer__12RPSndUtility);
                param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
                    pMgr, pArchive, id);
            }
            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
                f32 fC = (f32)(param >> 24) / lbl_804C5208;
                setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                    spInstance__15RPSndSpeakerMgr, ppHandle,
                    *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
            }
            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Starts a sound by id and sends its remote parameters
 *
 * @param pObj Object
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F1494(Unk802F0D0CObj* pObj, u32 id) {
    void* pMgr;
    Unk802EEB1CHandle** ppHandle = NULL;
    ppHandle = Unk802F0D0CFindById(pObj, id);
    if (ppHandle == NULL) {
        if (pObj->mFlag) {
            return NULL;
        }
        ppHandle = Unk802F0D0CFindFree(pObj);
    }
    if (ppHandle != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle,
                *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in a handle by index and sets its remotes
 *
 * @param pObj Object
 * @param id Sound id
 * @param index Handle index
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F164C(Unk802F0D0CObj* pObj, u32 id, s32 index) {
    void* pMgr;
    if (pObj->mFlag != 0) {
        return NULL;
    }
    if (index >= pObj->mCount) {
        system_halt(lbl_803C9690, 0x9F, lbl_803C967C);
    }
    Unk802EEB1CHandle** ppHandle;
    if (index < pObj->mCount) {
        ppHandle = &pObj->mpItems[index];
        if (*ppHandle != NULL) {
            if (*ppHandle != NULL) {
                (*ppHandle)->mUnk18(NULL);
            }
        }
    } else {
        ppHandle = NULL;
    }
    if (ppHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, ppHandle, id, NULL, NULL,
            NULL);
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v00();
            if (*ppHandle != NULL) {
                ((Unk802F0D0CSound*)*ppHandle)->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v01();
            if (*ppHandle != NULL) {
                ((Unk802F0D0CSound*)*ppHandle)->v3C(value);
            }
        }
        pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle,
                *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
        }
        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Starts the given sound in the first free handle and sets its remotes
 *
 * @param pObj Object
 * @param id Sound id
 * @param arg Remote send argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F1854(Unk802F0D0CObj* pObj, u32 id, u32 arg) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    Unk802EEB1CHandle** pHandle = Unk802F0D0CFindFree(pObj);
    if (pHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            spSoundArchivePlayer__12RPSndUtility + 0xC, pHandle, id, NULL, NULL,
            NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v00();
            if (*(void**)pHandle != NULL) {
                ((Unk802F0D0CSound*)*(void**)pHandle)->v38(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C51E0 * pObj->mStartable.v01();
            if (*(void**)pHandle != NULL) {
                ((Unk802F0D0CSound*)*(void**)pHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C5208;
            f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C5208;
            f32 fC = (f32)(param >> 24) / lbl_804C5208;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle, arg, fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

// BEGIN fn_802F0550
/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0550(Unk802EEB1CObj* pObj, u32 id, void* a, void* b) {
    if (pObj->mFlag) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)(spInstance__13RPSndAudioMgr + 0x69C));
    Unk802EEB1CHandle** ppHandle = NULL;
    if (pObj->mFlag8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v48(ppHandle, id, a, b);
        return ppHandle;
    }
    return NULL;
}
// END fn_802F0550

// BEGIN fn_802F0348
/**
 * @brief Finds or allocates a handle for a sound id, preferring the
 * lowest-priority existing handle
 *
 * @param pObj Object
 * @param id Sound id
 * @param a Argument
 * @param b Argument
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802F0348(Unk802EEB1CObj* pObj, u32 id, void* a, void* b) {
    if (pObj->mFlag) {
        return NULL;
    }
    IsAvailable__Q34nw4r3snd18SoundArchivePlayerCFv(
        *(void**)(spInstance__13RPSndAudioMgr + 0x69C));
    Unk802EEB1CHandle** ppHandle = NULL;
    if (pObj->mFlag8C == 0) {
        ppHandle = Unk802EEB1CFindById(pObj, id);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindFree(pObj);
    }
    if (ppHandle == NULL) {
        ppHandle = Unk802EEB1CFindLowestPriority(pObj, id);
    }
    if (ppHandle != NULL) {
        ((Unk802EEB1CObjVt*)pObj)->v48(ppHandle, id, a, b);
        return ppHandle;
    }
    return NULL;
}
// END fn_802F0348
