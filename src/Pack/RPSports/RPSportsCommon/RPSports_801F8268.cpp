#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void* __nw__FUl(u32 size);

// Extern Data
extern const f32 lbl_804C20A8;
extern const f32 lbl_804C20AC;
extern const f32 lbl_804C20B0;
extern const f64 lbl_804C20B8;
extern u8* lbl_804BF730;
extern char lbl_804BF738[8];
extern u8 lbl_803C2E40[];
extern u8* lbl_804BF708;

/**
 * @brief Object handled by this unit
 */
struct Unk801F8268 {
    u8 pad_00[0x4];    // at 0x0
    s32 sport;         // at 0x4
    u8* pPlayer;       // at 0x8
    u8* pObj_0x0C;     // at 0xC
    u8 pad_10[0xC];    // at 0x10
    u8* pDefaultData;  // at 0x1C
    u8* pCtrlData;     // at 0x20
};

/**
 * @brief Object with a virtual function table at offset 0xC
 */
class Obj0C {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(int arg); // at 0xC
};

/**
 * @brief Gets the player data for the object's sport
 *
 * @param pObj Object
 */
static RPSportsPlayerData* GetPlayerData(Unk801F8268* pObj) {
    if (pObj->pPlayer != NULL) {
        return *(RPSportsPlayerData**)(pObj->pPlayer + 0x10);
    }

    return (RPSportsPlayerData*)pObj->pDefaultData;
}

/**
 * @brief Updates the skill graph of the player data to a new skill level
 *
 * @param pObj Object
 * @param skill New skill level
 */
extern "C" void fn_801F8268(Unk801F8268* pObj, f32 skill) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);
    f32 level = pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->sport);
    s16 delta = (s16)((s32)(lbl_804C20AC * level) -
                      (s32)(lbl_804C20AC * skill));

    for (u32 i = 0; i < 0x30; i++) {
        s16 point =
            pData->getSkillGraphPoint((RPSportsPlayerData::ESport)pObj->sport,
                                      0x2F - i);
        pData->setSkillGraphPoint((s16)(point + delta),
                                  (RPSportsPlayerData::ESport)pObj->sport,
                                  0x30 - i);
    }

    pData->setSkillGraphPoint(delta,
                              (RPSportsPlayerData::ESport)pObj->sport, 0);
    pData->setSkillLevel((RPSportsPlayerData::ESport)pObj->sport, skill);
}

/**
 * @brief Gets the skill level of the player, with the pending graph bonus
 *
 * @param pObj Object
 * @param count Number of pending graph points
 */
extern "C" f32 fn_801F8360(Unk801F8268* pObj, s32 count) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);
    f32 level = pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->sport);

    if (count > 0) {
        s16 point =
            pData->getSkillGraphPoint((RPSportsPlayerData::ESport)pObj->sport,
                                      count - 1);
        f32 scaled = lbl_804C20B0 * (f32)point;
        level = level + scaled;
    }

    return level;
}

/**
 * @brief Tests whether the player's skill level reached the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_801F841C(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->sport) >=
           lbl_804C20A8;
}

/**
 * @brief Gets the player's secondary hand
 *
 * @param pObj Object
 */
extern "C" RPSportsPlayerData::EHand fn_801F8470(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getHandSecondary(
        (RPSportsPlayerData::ESport)pObj->sport);
}

/**
 * @brief Gets the player's primary hand
 *
 * @param pObj Object
 */
extern "C" RPSportsPlayerData::EHand fn_801F8494(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getHandPrimary((RPSportsPlayerData::ESport)pObj->sport);
}

/**
 * @brief Gets the icon object
 *
 * @param pObj Object
 */
extern "C" u8* fn_801F84B8(Unk801F8268* pObj) {
    return pObj->pObj_0x0C;
}

/**
 * @brief Gets the message about the player's skill level
 *
 * @param pObj Object
 */
extern "C" const char* fn_801F84C0(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    if (pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->sport) >=
        lbl_804C20A8) {
        RPSysMessage* pMsg = *(RPSysMessage**)((u8*)lbl_804BF730 + 0x60);
        if (pMsg != NULL) {
            return (const char*)pMsg->GetMsg(0x74E0, 0);
        }
    }

    return lbl_804BF738;
}

/**
 * @brief Gets the layout object of the icon
 *
 * @param pObj Object
 */
extern "C" u8* fn_801F8534(Unk801F8268* pObj) {
    return pObj->pObj_0x0C + 0x68;
}

/**
 * @brief Updates the icon object
 *
 * @param pObj Object
 */
extern "C" void fn_801F8540(Unk801F8268* pObj) {
    ((Obj0C*)pObj->pObj_0x0C)->vf0C(0);
}

/**
 * @brief Creates the icon of the player
 *
 * @param pObj Object
 */
extern "C" void fn_801F8558(Unk801F8268* pObj) {
    u8* pMgr = lbl_804BF708;
    RPSysKokeshiGenInfo info;
    GXColor bgColor = EGG::DrawGX::BLACK;
    GXColor edgeColor = EGG::DrawGX::BLACK;

    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetIconMipMap(true);
    info.SetIconBGType((RFLIconBGType)1);
    info.SetIconBGColor(bgColor);
    info.SetIconEdgeColor(edgeColor);
    info.SetIconEdgeWidth(3);

    if (*(s32*)(pMgr + 8) == 2) {
        info.SetIconEdge(true);
        info.SetIconView((RPSysKokeshiManager::IconView)0);
    } else {
        info.SetIconView((RPSysKokeshiManager::IconView)2);
        info.SetIconEdge(false);
    }

    info.SetGenType((RPSysKokeshiManager::GenType)0);
    info.SetPlayerNo(*(u32*)((u8*)pObj + 0x10));
    pObj->pObj_0x0C = (u8*)new RPSysKokeshiIcon(&info);
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" void* fn_801F8684(void* pObj, int deleteFlag) {
    if (pObj != NULL && deleteFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" void fn_801F86C4(u8* pObj) {
    *(u32*)(pObj + 0x4) = 0;
    *(void**)pObj = lbl_803C2E40;
    *(u32*)(pObj + 0x8) = 0;
    *(u32*)(pObj + 0xC) = 0;
    *(u32*)(pObj + 0x10) = 0;
    *(u32*)(pObj + 0x14) = 0;
    *(u32*)(pObj + 0x18) = 0;
    *(u32*)(pObj + 0x1C) = 0;
    *(u8*)(pObj + 0x28) = 0;
    *(u8*)(pObj + 0x29) = 0;
    *(u8*)(pObj + 0x39) = 0;
    *(u8*)(pObj + 0x3A) = 0;
    *(u32*)(pObj + 0x20) = 0;
    *(u32*)(pObj + 0x24) = 0;
    *(u8*)(pObj + 0x2A) = 0;
    *(u8*)(pObj + 0x2B) = 0;
    *(u8*)(pObj + 0x2C) = 0;
    *(u8*)(pObj + 0x2D) = 0;
    *(u8*)(pObj + 0x2E) = 0;
    *(u8*)(pObj + 0x2F) = 0;
    *(u8*)(pObj + 0x30) = 0;
    *(u8*)(pObj + 0x31) = 0;
    *(u8*)(pObj + 0x32) = 0;
    *(u8*)(pObj + 0x33) = 0;
    *(u8*)(pObj + 0x34) = 0;
    *(u8*)(pObj + 0x35) = 0;
    *(u8*)(pObj + 0x36) = 0;
    *(u8*)(pObj + 0x37) = 0;
    *(u8*)(pObj + 0x38) = 0;
}

/**
 * @brief Gets the controller player data
 *
 * @param pObj Object
 */
extern "C" u8* fn_801F8748(Unk801F8268* pObj) {
    return pObj->pCtrlData;
}
