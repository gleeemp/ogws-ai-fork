#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F9150.h>
#include <Pack/RPSports/RPSportsCommon/Unk801F6EBC.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>
#include <Pack/RPSystem.h>

// Forward declarations
class Unk801F94C8;

// Extern Functions
extern "C" const wchar_t* fn_801F72D4(f32 value);
extern "C" Unk801F6EBC_Entry* fn_801F6F1C(Unk801F6EBC* pObj, s32 idx);
extern "C" Unk801F6EBC_Entry* fn_801F6F2C(Unk801F6EBC* pObj, s32 idx);
extern "C" Unk801F6EBC* fn_801F704C(Unk801F6EBC* pObj);
extern "C" void fn_801F803C(Unk801F6EBC_Entry* pEntry);

// Extern Data
extern "C" u32 lbl_803C2E58[];
extern "C" u32 lbl_80388608[];
extern "C" Unk801F94C8* lbl_804BF740;

/**
 * @brief Holds the player tables and the entry the layouts read from
 * @details 0xC bytes, created by fn_801F94C8 and held by lbl_804BF740; its
 * vtable is lbl_803C2E58.
 * TODO(fork): placeholder name, taken from the constructor; the binary does
 * not name the class.
 */
class Unk801F94C8 {
public:
    //! Destructor
    virtual ~Unk801F94C8(); // at 0x8

public:
    //! Tables the entry getters below read from
    Unk801F6EBC* mpTable04; // at 0x4
    //! Entry the layouts use when nothing selects another one
    u32 mUnk08; // at 0x8
};

// Extern Functions
extern "C" void fn_801F7B80(Unk801F6EBC_Entry* pObj, Unk80206A70* pEntry);
extern "C" void fn_801F7D58(Unk80206A70* pOut, Unk801F6EBC_Entry* pEntry);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void* fn_80206A30(Unk80206A70* pObj, s32 freeFlag);
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut);
extern "C" s32 fn_80206E1C(const Unk80206A70* pObj);
extern "C" u8 fn_801F7FE4(Unk801F6EBC_Entry* pEntry);
extern "C" void fn_801F7FD4(Unk801F6EBC_Entry* pEntry, u8 value);

// Extern Data
extern "C" u32 lbl_803C34D8[];
extern "C" char lbl_80388624[];

/**
 * @brief Tests whether this object is in state 2
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96FC(Unk801F9150Obj* pObj) {
    return pObj->mUnk04 == 2;
}

/**
 * @brief Applies the selected queued scene
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96BC(Unk801F9150Obj* pObj) {
    s32 idx = pObj->mUnkD0;
    // @bug Never true: the index cannot be both negative and at least 7
    if (idx < 0 && idx >= 7) {
        pObj->mUnkD0 = 0;
    }
    RPSysQueuedScene::instance()->setNextSceneID(lbl_80388608[pObj->mUnkD0]);
    return 1;
}

/**
 * @brief Sets the screen this object draws on
 *
 * @param pObj Object
 * @param pScreen Screen
 */
extern "C" void fn_801F96B4(Unk801F9150Obj* pObj, RPGrpScreen* pScreen) {
    pObj->mpUnk5A0 = pScreen;
}

/**
 * @brief Plays the cursor sound of the selected index
 *
 * @param pObj Object
 * @param index Selected index
 * @param pos Cursor position; retail copies it into its frame and never reads
 * it
 */
// TODO(fork): 79.20% frame-only: retail keeps a 0x10 frame holding a dead copy of the by-value
// VEC2 parameter, which also stops the tail call; MWCC drops the copy and tail-calls here
extern "C" void fn_801F95A0(Unk801F9150Obj* pObj, s32 index,
                            nw4r::math::VEC2 pos) {
    (void)pos;

    if (pObj->mUnkD6 == 1) {
        if (index >= 5 || pObj->mUnkD0 >= 5 || pObj->mUnkC4 >= 5) {
            const char* pName = lbl_80388624 + 0x284;
            RPSndAudioMgr::instance()->startSystemSe(pName);
        } else {
            const char* pName = lbl_80388624 + 0x29f;
            RPSndAudioMgr::instance()->startSystemSe(pName);
        }
    } else {
        pObj->mUnkD6 = 1;
    }
}

/**
 * @brief Maps the queued scene's state to a scene index
 */
extern "C" u32 fn_801F9534() {
    switch (RPSysQueuedScene::instance()->getNextSceneID()) {
    case 6:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
    case 14:
        return 3;
    case 7:
        return 4;
    case 10:
        return 5;
    case 11:
    case 12:
    case 13:
        return 6;
    default:
        return 0;
    }
}

/**
 * @brief Creates the player table object
 */
extern "C" void fn_801F94C8() {
    Unk801F94C8* pObj = (Unk801F94C8*)::operator new(sizeof(Unk801F94C8));

    if (pObj != NULL) {
        // TODO(fork): the constructor is not recovered yet, so its vtable is
        // stored by hand.
        *(void**)pObj = lbl_803C2E58;
        pObj->mpTable04 = NULL;
        pObj->mUnk08 = 0;

        Unk801F6EBC* pTable =
            (Unk801F6EBC*)::operator new(sizeof(Unk801F6EBC));
        if (pTable != NULL) {
            pTable = fn_801F704C(pTable);
        }
        pObj->mpTable04 = pTable;
    }
    lbl_804BF740 = pObj;
}

/**
 * @brief Releases the player table object
 */
extern "C" void fn_801F9484() {
    delete lbl_804BF740;
    lbl_804BF740 = NULL;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Free flag
 */
extern "C" void* fn_801F9444(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Clears every entry of this object's tables
 *
 * @param pObj Object
 */
extern "C" void fn_801F9430(Unk801F94C8* pObj) {
    pObj->mpTable04->VF_0x0C();
}

/**
 * @brief Updates every entry of this object's tables
 *
 * @param pObj Object
 */
extern "C" void fn_801F941C(Unk801F94C8* pObj) {
    pObj->mpTable04->VF_0x10();
}

/**
 * @brief Gets the number of active players
 */
extern "C" s32 fn_801F9410() {
    return RPSysPlayerMgr::instance()->getPlayerNum();
}

/**
 * @brief Gets the number of connected controllers
 */
extern "C" s32 fn_801F9404() {
    return RPSysPlayerMgr::instance()->getRemoteNum();
}

/**
 * @brief Gets the entry this object currently holds
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F93FC(Unk801F94C8* pObj) {
    return pObj->mUnk08;
}

/**
 * @brief Gets the controller channel of the specified player
 *
 * @param player Player index
 */
extern "C" u32 fn_801F93C4(void*, int player) {
    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();

    if (pMgr->getPlayerNum() <= player) {
        player = 0;
    }
    return pMgr->getChannel(player);
}

/**
 * @brief Gets the entry at the specified index, clamped
 *
 * @param pObj Object
 * @param index Entry index
 */
extern "C" void* fn_801F9390(Unk801F94C8* pObj, int index) {
    if (index < 0) {
        return fn_801F6F2C(pObj->mpTable04, pObj->mUnk08);
    }
    if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
        index = 0;
    }
    return fn_801F6F2C(pObj->mpTable04, index);
}

/**
 * @brief Formats a value as a message
 *
 * @param value Value to test
 */
extern "C" const wchar_t* fn_801F938C(f32 value) {
    return fn_801F72D4(value);
}

/**
 * @brief Hands the current entry to fn_801F803C
 *
 * @param pObj Object
 */
extern "C" void fn_801F935C(Unk801F94C8* pObj) {
    fn_801F803C(fn_801F6F2C(pObj->mpTable04, pObj->mUnk08));
}

/**
 * @brief Updates a player entry against a sort key
 *
 * @param pObj Object holding the entry arrays
 * @param pEntry Entry key to compare against
 * @param index Player index, or a negative value for the current player
 */
// TODO(fork): 90.76% registers: the 0x20-byte key copy interleaves loads and stores where retail
// loads all eight words first; the first index clamp updates the call argument where retail
// updates the variable
extern "C" void fn_801F9150(Unk801F94C8* pObj, const Unk80206A70* pEntry,
                            s32 index) {
    Unk801F6EBC_Entry* pEntry1;
    Unk801F6EBC_Entry* pEntry2;
    Unk80206A70 tmp74;
    Unk80206A70 tmp50;
    Unk80206A70 tmp2C;
    Unk80206A70 tmp08;

    if (index < 0) {
        pEntry1 = fn_801F6F1C(pObj->mpTable04, pObj->mUnk08);
    } else {
        if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
            index = 0;
        }
        pEntry1 = fn_801F6F1C(pObj->mpTable04, index);
    }

    if (index < 0) {
        pEntry2 = fn_801F6F2C(pObj->mpTable04, pObj->mUnk08);
    } else {
        if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
            index = 0;
        }
        pEntry2 = fn_801F6F2C(pObj->mpTable04, index);
    }

    tmp74.mKey = pEntry->mKey;
    tmp74.mpVtbl = lbl_803C34D8;
    fn_801F7B80(pEntry1, &tmp74);

    fn_80206AE8(&tmp50);

    fn_801F7D58(&tmp08, pEntry2);
    tmp50.mKey = tmp08.mKey;
    fn_80206A30(&tmp08, -1);

    fn_80206AE8(&tmp2C);

    pEntry2->mUnk29 = (u8)fn_80206670(&tmp50, &tmp74, &tmp2C);
    fn_801F7B80(pEntry2, &tmp2C);

    s32 count = fn_80206E1C(&tmp2C);
    u8 medal = fn_801F7FE4(pEntry2);
    if (count > medal) {
        pEntry2->mUnk28 = 1;
        fn_801F7FD4(pEntry2, count & 0xFF);
    } else {
        pEntry2->mUnk28 = 0;
    }

    fn_80206A30(&tmp2C, -1);
    fn_80206A30(&tmp50, -1);
    fn_80206A30(&tmp74, -1);
}
