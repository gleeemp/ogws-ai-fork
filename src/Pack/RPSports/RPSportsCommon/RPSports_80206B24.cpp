#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPKernel/RPSysController.h>

#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>

#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

#include <Pack/RPSports/RPSportsCommon/Unk80206B6C.h>

#include <Pack/RPSports/RPSportsCommon/Unk80206CA8Src.h>

#include <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <Pack/RPSystem/RPSysProjectLocal.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <Pack/RPKernel/RPSysMessage.h>

#include <Pack/RPKernel/RPSysStringUtility.h>

// Extern Data
extern "C" u32 lbl_803C34D8[];

extern "C" void fn_80206A10(Unk80206A70* pObj, int index, u32 value);

extern "C" void* fn_80206A30(void* pBlock, int freeFlag);

/**
 * @brief Builds one key-frame entry, with a special case for the final entry
 *
 * @param[out] pOut Entry to write
 * @param pSrc Owner of the entry table
 * @param index Entry index
 */
extern "C" void fn_80206CA8(Unk80206A70* pOut, Unk80206CA8Src* pSrc,
                           s32 index) {
    RPSysProjectLocal* pLocal;

    if (pSrc->field_0x0 == 0 && pSrc->field_0x4 == 0 && index == 4 &&
        (pLocal = RPSysProjectLocal::instance()) != NULL &&
        pLocal->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
        Unk80206A70 key;
        key.mpVtbl = lbl_803C34D8;
        key.mKey = pSrc->entries[index].mKey;
        fn_80206A10(&key, 1, 0x1612);
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = key.mKey;
        fn_80206A30(&key, -1);
    } else {
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = pSrc->entries[index].mKey;
    }
}

/**
 * @brief Clears the first word of an object
 */
extern "C" void fn_80206C9C(u8* pObj) {
    *(u32*)pObj = 0;
}

/**
 * @brief Creates this object's layout and text box
 */
extern "C" void fn_80206BEC(Unk80206B6C* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "replay.arc", NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor,
                                        "replay_00.brlyt");
    pObj->mpAnmObj = pObj->mpLayout->createAnmObj(
        NULL, pAccessor, "replay_00_blink_00.brlan");
    RPSysLytTextBox* pTextBox =
        pObj->mpLayout->findTextBox("T_replay_00");
    pTextBox->setMessage(pMessage, 0x65CC, 0, 0);
}

/**
 * @brief Binds this object's animation to the layout
 */
extern "C" void fn_80206B6C(Unk80206B6C* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mpLayout->bindAnmObj(pObj->mpAnmObj);
    RPSysLytAnmObj* pAnmObj = pObj->mpAnmObj;
    pAnmObj->restart();
    pObj->mUnk08 = 0;
}

/**
 * @brief Calculates the layout when the flag is set
 */
extern "C" void fn_80206B54(Unk80206B6C* pObj) {
    if (pObj->mUnk08) {
        pObj->mpLayout->calc();
    }
}

/**
 * @brief Draws the layout when the flag is set
 */
extern "C" void fn_80206B3C(Unk80206B6C* pObj) {
    if (pObj->mUnk08) {
        pObj->mpLayout->draw();
    }
}

/**
 * @brief Sets a flag
 */
extern "C" void fn_80206B30(Unk80206B6C* pObj) {
    pObj->mUnk08 = 1;
}

/**
 * @brief Clears a flag
 */
extern "C" void fn_80206B24(Unk80206B6C* pObj) {
    pObj->mUnk08 = 0;
}
