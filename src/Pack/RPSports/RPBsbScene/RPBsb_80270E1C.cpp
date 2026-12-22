#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

// Declarations of data defined in other units

//! Current sports scene (set by RPSportsBaseScene::Configure)
extern "C" void* lbl_804BF730;

extern "C" f32 lbl_804BF80C;
f32 lbl_804BF800;
f32 lbl_804BF804;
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

/**
 * @brief Fills a structure with the board's object pointers
 */
extern "C" void fn_80271204(RPBsbRangeBoard* pObj, s32* pOut) {
    pOut[0] = (s32)pObj->mpUnk11C;
    pOut[1] = (s32)pObj->mpUnk120;
    pOut[2] = (s32)pObj->mpUnk128;
    pOut[8] = -1;
}

/**
 * @brief Sets the text of the specified object from the layout entry
 */
extern "C" int fn_80271178(Unk80265870Judge* pObj, RPBsbField* pField,
                           int visible) {
    Vec vec;
    RPBsbFieldData* pData = pField->mpData;

    fn_80254AD0(&vec, pData);

    Unk80265870Box* pBox = pObj->mpBoxes->mpBox;
    if (pBox != NULL) {
        if (pData->mUnkAB != 0 || visible != 0) {
            return fn_8025733C(pBox, &vec);
        }
        return fn_8025728C(pBox, &vec);
    }
    return 0;
}

/**
 * @brief Plays the sound of the specified id
 */
extern "C" void fn_80271170(RPBsbRangeBoard* pObj, int id) {
    fn_8027383C(pObj->mpUnk134, id);
}

/**
 * @brief Plays the sound of the specified state
 */
extern "C" void fn_80271124(RPBsbRangeBoard* pObj, int state) {
    switch (state) {
    case 1:
        fn_8027383C(pObj->mpUnk134, 0x55);
        break;
    case 2:
        fn_8027383C(pObj->mpUnk134, 0x5B);
        break;
    case 3:
        fn_8027383C(pObj->mpUnk134, 0x5C);
        break;
    }
}

/**
 * @brief Plays the sound of the specified result
 */
extern "C" void fn_802710CC(RPBsbRangeBoard* pObj, int result) {
    if (result == 0) {
        fn_8027383C(pObj->mpUnk134, 0x54);
        RPSndAudioMgr::instance()->startFanfare(0x4A);
    } else {
        fn_8027383C(pObj->mpUnk134, 0x5F);
        RPSndAudioMgr::instance()->startFanfare(0x4B);
    }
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
 * @brief Starts a fanfare
 */
extern "C" bool fn_80271008(void* self, u32 id) {
    return RPSndAudioMgr::instance()->startFanfare(id);
}

/**
 * @brief Stops the current stream sound
 *
 * @param frames Fade out length
 */
extern "C" void fn_80270FE0(void*, int frames) {
    RPSndAudioMgr::instance()->stopStream(frames);
}

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80270F58(void*, u32 id) {
    RPSndAudioMgr::instance()->startSystemSe(id);
}

/**
 * @brief Tests whether the specified point is below the threshold
 *
 * @param pVec Point read as a float height
 */
extern "C" int fn_80270F40(void*, Vec* pVec) {
    return pVec->y < lbl_804BE354;
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270F14() {
    void* pSe = ((RPSportsBaseScene*)lbl_804BF730)->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 6, 0.0f, lbl_804BE314, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EE8() {
    void* pSe = ((RPSportsBaseScene*)lbl_804BF730)->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 7, 0.0f, lbl_804BE318, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EBC() {
    void* pSe = ((RPSportsBaseScene*)lbl_804BF730)->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 4, 0.0f, lbl_804BF800, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270E90() {
    void* pSe = ((RPSportsBaseScene*)lbl_804BF730)->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 5, 0.0f, lbl_804BF804, 0);
}

/**
 * @brief Starts the sound of the specified index
 */
extern "C" void fn_80270E1C(void* pObj, int id, int type, int flag) {
    (void)pObj;
    void* pSe = ((RPSportsBaseScene*)lbl_804BF730)->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    switch (type) {
    case -1:
        fn_801F5014(pSe, id, 1, 0.0f, lbl_804BF80C, flag);
        break;
    case 0:
        fn_801F5014(pSe, id, 2, 0.0f, lbl_804BF80C, flag);
        break;
    case 1:
        fn_801F5014(pSe, id, 0, 0.0f, lbl_804BF80C, flag);
        break;
    }
}
