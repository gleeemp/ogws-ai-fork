#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804C3838;
extern "C" f32 lbl_804BF80C;
extern "C" f32 lbl_804BF804;
extern "C" f32 lbl_804BF800;
extern "C" f32 lbl_804BE318;
extern "C" f32 lbl_804BE314;
extern "C" f32 lbl_804BE354;

// Declarations of functions defined in other units
extern "C" void fn_801F5014(void* pObj, u8 id, int handle, f32 volume, f32 pan,
                            int flag);
extern "C" void fn_8027383C(void* pObj, int arg);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" int fn_8025728C(void* pBox, Vec* pVec);
extern "C" int fn_8025733C(void* pBox, Vec* pVec);

//! Virtual interface of the object at 0x924
struct UnkSoundHandle {
    virtual void vFn08();
    virtual void vFn0C();
    virtual void vFn10();
    virtual void vFn14();
    virtual void vFn18();
};

//! Overlay for the sound manager's members past the base class
struct RSndAudioMgrEx {
    u8 pad_00[0x6C];         // at 0x0
    void* mp6C;              // at 0x6C
    u8 pad_70[0x924 - 0x70]; // at 0x70
    void* mp924;             // at 0x924 (mHandleStream's sound)
};

/**
 * @brief Starts the sound of the specified index
 */
extern "C" void fn_80270E1C(void* pObj, int id, int type, int flag) {
    (void)pObj;
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (((RSndAudioMgrEx*)pMgr)->mp6C == NULL) {
        return;
    }

    switch (type) {
    case -1:
        fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, id, 1, lbl_804C3838,
                    lbl_804BF80C, flag);
        break;
    case 0:
        fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, id, 2, lbl_804C3838,
                    lbl_804BF80C, flag);
        break;
    case 1:
        fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, id, 0, lbl_804C3838,
                    lbl_804BF80C, flag);
        break;
    }
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270E90() {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (((RSndAudioMgrEx*)pMgr)->mp6C == NULL) {
        return;
    }

    fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, 4, 5, lbl_804C3838, lbl_804BF804,
                0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EBC() {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (((RSndAudioMgrEx*)pMgr)->mp6C == NULL) {
        return;
    }

    fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, 4, 4, lbl_804C3838, lbl_804BF800,
                0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EE8() {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (((RSndAudioMgrEx*)pMgr)->mp6C == NULL) {
        return;
    }

    fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, 4, 7, lbl_804C3838, lbl_804BE318,
                0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270F14() {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (((RSndAudioMgrEx*)pMgr)->mp6C == NULL) {
        return;
    }

    fn_801F5014(((RSndAudioMgrEx*)pMgr)->mp6C, 4, 6, lbl_804C3838, lbl_804BE314,
                0);
}

/**
 * @brief Tests whether the specified value is below the threshold
 *
 * @param pValue Value read as a float
 */
extern "C" int fn_80270F40(void*, void* pValue) {
    return *(f32*)((u8*)pValue + 0x4) < lbl_804BE354;
}

//! Audio manager overlay with the virtual of fn_80270F58/fn_80271010
class UnkAudioMgrBsb {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v43(void* pHandle, u32 id);

    u8 pad_004[0x100 - 0x4];   // at 0x4
    void* mpArchive;          // at 0x100
    u8 pad_104[0x924 - 0x104]; // at 0x104
    void* mpStream;           // at 0x924
    u8 pad_928[0x940 - 0x928]; // at 0x928
    u32 unk940;               // at 0x940
    u32 mStreamPlayTick;      // at 0x944
    u8 pad_948[0x970 - 0x948]; // at 0x948
    bool mIsDisableFanfare;    // at 0x970
};

extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
    void* pArchive, u32 label);

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80270F58(void*, u32 id) {
    UnkAudioMgrBsb* pMgr = (UnkAudioMgrBsb*)RPSndAudioMgr::instance();

    if (pMgr->mIsDisableFanfare) {
        const char* pName = GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
            pMgr->mpArchive, id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    pMgr->v43((u8*)pMgr + 0x928, id);
}

/**
 * @brief Starts the stream sound of the specified mode
 *
 * @param arg Mode
 */
extern "C" void fn_80271010(void*, int arg) {
    switch (arg) {
    case 0:
        RPSndAudioMgr::instance()->startStream(0x42);
        break;
    case 1:
        break;
    }
}

/**
 * @brief Stops the current stream sound
 */
extern "C" void fn_80270FE0() {
    void* pSound = ((RSndAudioMgrEx*)RPSndAudioMgr::instance())->mp924;

    if (pSound == NULL) {
        return;
    }
    if (pSound == NULL) {
        return;
    }

    ((UnkSoundHandle*)pSound)->vFn18();
}

/**
 * @brief Starts a fanfare
 */
extern "C" bool fn_80271008(void* self, u32 id) {
    return RPSndAudioMgr::instance()->startFanfare(id);
}

/**
 * @brief Calls a virtual function of the object at 0x134
 */
extern "C" void fn_80271170(void* pObj, int arg) {
    fn_8027383C(*(void**)((u8*)pObj + 0x134), arg);
}

/**
 * @brief Plays the sound of the specified result
 */
extern "C" void fn_802710CC(void* pObj, int result) {
    if (result == 0) {
        fn_8027383C(*(void**)((u8*)pObj + 0x134), 0x54);
        RPSndAudioMgr::instance()->startFanfare(0x4A);
    } else {
        fn_8027383C(*(void**)((u8*)pObj + 0x134), 0x5F);
        RPSndAudioMgr::instance()->startFanfare(0x4B);
    }
}

/**
 * @brief Plays the sound of the specified state
 */
extern "C" void fn_80271124(void* pObj, int state) {
    switch (state) {
    case 1:
        fn_8027383C(*(void**)((u8*)pObj + 0x134), 0x55);
        break;
    case 2:
        fn_8027383C(*(void**)((u8*)pObj + 0x134), 0x5B);
        break;
    case 3:
        fn_8027383C(*(void**)((u8*)pObj + 0x134), 0x5C);
        break;
    }
}

/**
 * @brief Sets the text of the specified object from the layout entry
 */
extern "C" int fn_80271178(void* pObj, void* pEntry, int visible) {
    Vec vec;
    void* pData = *(void**)((u8*)pEntry + 0x8);

    fn_80254AD0(&vec, pData);

    void* pBox = *(void**)((u8*)pObj + 0x100);
    pBox = *(void**)pBox;

    if (pBox != NULL) {
        if (*(u8*)((u8*)pData + 0xAB) != 0 || visible != 0) {
            return fn_8025733C(pBox, &vec);
        }
        return fn_8025728C(pBox, &vec);
    }
    return 0;
}

/**
 * @brief Fills a structure with the object's state
 */
extern "C" void fn_80271204(void* pObj, s32* pOut) {
    s32* pIn = (s32*)((u8*)pObj + 0x11C);

    pOut[0] = pIn[0];
    pOut[1] = pIn[1];
    pOut[2] = pIn[3];
    pOut[8] = -1;
}
