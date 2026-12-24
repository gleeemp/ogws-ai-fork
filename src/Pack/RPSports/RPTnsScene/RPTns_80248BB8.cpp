#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLytPicture.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <egg/math.h>

#include <nw4r/math.h>

#include <revolution/MTX.h>

#include <math.h>

extern "C" {

extern "C" void* fn_801F9390(void* pMgr, s32 id);
extern "C" void fn_801F7EFC(void* pRes, f32 value);
extern "C" void fn_801F7EC4(void* pRes, f32 value);
extern "C" void* lbl_804BF740;

// Declarations of functions defined in other units
extern "C" void* fn_801F8F5C(void* pObj, s32 idx);
extern "C" s32 fn_801F8D9C(void* pEntry);
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" void* fn_801F8EEC(void* pMgr, s32 index);
extern "C" s32 fn_801F8DEC(void* pEntry);
extern "C" const wchar_t* fn_801F8D70(void* pEntry);
extern "C" s32 fn_801F8DE0(void* pEntry);
extern "C" const wchar_t* fn_801F938C(void* pMgr, f32 skill);

// Declarations of data defined in other units
extern "C" void* lbl_804BF740;

// Declarations of functions defined in other units
extern "C" void* fn_801F9390(void* pMgr, s32 playerNo);
extern "C" const wchar_t* fn_801F84C0(void* pPlayer);
extern "C" s32 fn_801F8494(void* pPlayer);
extern "C" f32 fn_801F7EE0(void* pPlayer);
extern "C" f32 fn_801F7F18(void* pPlayer);
extern "C" f32 fn_801EFA00(void* pObj, s32 index);
extern "C" s32 fn_801F93C4(void* pMgr, s32 playerNo);

// Declarations of data defined in other units
extern "C" Unk803C38C8* lbl_804BF770;

Unk803C4E38::~Unk803C4E38() {}

/**
 * @brief Constructor
 */
Unk803C4E38::Unk803C4E38()
    : mUnk04(0),
      mp0C(L"\x306A\x306A\x3057"),
      mp10(L""),
      mUnk14(0),
      mUnk18(0.0f),
      mUnk1C(0.0f),
      mUnk20(0.0f),
      mUnk24(0.0f),
      mUnk30(0),
      mUnk34(0) {
    mUnk08 = -1;
    mUnk28 = 0;
    mUnk2C = 0;
}

/**
 * @brief Fills a player's record from the player data, or with a random
 * progress while the player number is past the last player of the match
 *
 * @param pObj Player record
 * @param playerNo Player number, 0-based
 * @param pIcon Icon of the player, whose Mii name the record keeps
 */
// TODO(fork): 98.88% registers: left are the register homes of the LCG update (retail
// keeps the random state's first word in r3 and the seed's product in r4).
extern "C" void fn_80249068(Unk803C4E38* pObj, s32 playerNo,
                            RPSysKokeshiIcon* pIcon) {
    pObj->mUnk04 = playerNo;

    void* pPlayer = fn_801F9390(lbl_804BF740, playerNo);

    pObj->mp0C = pIcon->GetAdditionalInfo()->name;
    pObj->mp10 = fn_801F84C0(pPlayer);
    pObj->mUnk14 = fn_801F8494(pPlayer);

    if (pObj->mUnk04 < lbl_804BF770->mNumPlayers) {
        if (lbl_804BF730->mpUnk68 != NULL) {
            pObj->mUnk18 =
                fn_801EFA00(lbl_804BF730->mpUnk68, pObj->mUnk04);
        }

        pObj->mUnk20 = fn_801F7EE0(pPlayer);

        pObj->mUnk1C = fn_801F7F18(pPlayer);
        pObj->mUnk24 = pObj->mUnk1C;

        pObj->mUnk08 = fn_801F93C4(lbl_804BF740, pObj->mUnk04);
    } else {
        f32 progress = 2400.0f * RPTnsRandom::getF32();
        pObj->mUnk18 = progress;
        pObj->mUnk20 = progress;
        pObj->mUnk1C = progress;
        pObj->mUnk24 = progress;
        pObj->mUnk08 = -1;
    }
}

extern "C" void fn_80248D00(Unk803C4E38* pObj, s32 arg);

/**
 * @brief Updates the global with a new value
 */
void fn_80249024(s32 arg0, s32 arg1) {
    Unk804BF730* pObj = lbl_804BF730;
    fn_80248D00((Unk803C4E38*)arg0,
                fn_801F8D9C(fn_801F8F5C(pObj->mpUnk90, arg1)));
}

/**
 * @brief Sets the object's progress from a normalized value
 */
void fn_80248EBC(Unk803C4E38* pObj, f32 value) {
    s32 count = fn_801F8E04((void*)lbl_804BF730->mpUnk90);
    s32 index = (s32)(value * (f32)count);
    if (index > count - 1) {
        index = count - 1;
    }
    fn_80248D00(pObj, (count - 1) - index);

    f32 root;
    if (!(value * value * value <= 0.0f)) {
        root = value * value * value * nw4r::math::FrSqrt(value * value * value);
    } else {
        root = 0.0f;
    }

    s32 rounded = (s32)(2000.0f * root + 0.5f);
    if (rounded >= 1000) {
        rounded += 50;
        rounded -= rounded % 100;
    } else if (rounded >= 100) {
        rounded += 5;
        rounded -= rounded % 10;
    }

    pObj->mUnk18 = rounded;
    pObj->mp10 = fn_801F938C(lbl_804BF740, pObj->mUnk18);
}

/**
 * @brief Sets the object's card state from an index into the player's records
 */
extern "C" void fn_80248D00(Unk803C4E38* pObj, s32 arg) {
    void* pBase = (void*)lbl_804BF730->mpUnk90;
    s32 count = fn_801F8E04(pBase);
    pObj->mUnk28 = arg;
    void* pEntry = fn_801F8EEC(pBase, arg);
    pObj->mUnk2C = fn_801F8DEC(pEntry);
    pObj->mp0C = fn_801F8D70(pEntry);

    s32 denom = count - 1;
    f32 ratio = (f32)arg / (f32)denom;
    f32 inv = 1.0f - ratio;
    f32 root = nw4r::math::FSqrt(inv * inv * inv);

    s32 value = (s32)(2000.0f * root + 0.5f);
    if (value >= 1000) {
        value += 50;
        value -= value % 100;
    } else if (value >= 100) {
        value += 5;
        value -= value % 10;
    }

    pObj->mUnk18 = value;
    pObj->mp10 = fn_801F938C(lbl_804BF740, pObj->mUnk18);
    pObj->mUnk14 = fn_801F8DE0(pEntry) == 1;
}

/**
 * @brief Converts a float to an integer
 */
s32 fn_80248CE8(f32 value) {
    return (s32)value;
}

/**
 * @brief Returns the value at offset 0x10
 */
const wchar_t* fn_80248CE0(Unk803C4E38* pObj) {
    return pObj->mp10;
}

/**
 * @brief Sets the flags at 0x30 and 0x34
 */
void fn_80248CD0(Unk803C4E38* pObj) {
    pObj->mUnk30 = 1;
    pObj->mUnk34 = 1;
}

/**
 * @brief Moves the object's timing towards the requested one
 */
void fn_80248C0C(Unk803C4E38* pObj, f32 value) {
    if (pObj->mUnk30 != 0) {
        pObj->mUnk30 = 0;

        pObj->mUnk20 = 0.1f * value + pObj->mUnk20;
        if (pObj->mUnk20 > 1.1f) {
            pObj->mUnk20 = 1.1f;
        } else if (pObj->mUnk20 < 0.0f) {
            pObj->mUnk20 = 0.0f;
        }

        pObj->mUnk1C = (pObj->mUnk20 - pObj->mUnk1C) * 0.2f + pObj->mUnk1C;
        if (pObj->mUnk1C > 1.0f) {
            pObj->mUnk1C = 1.0f;
        }

        void* pRes = fn_801F9390(lbl_804BF740, pObj->mUnk04);
        fn_801F7EFC(pRes, pObj->mUnk1C);
        fn_801F7EC4(pRes, pObj->mUnk20);
    }
}

/**
 * @brief Resets the value at offset 0x34 and scales 0x18
 */
void fn_80248BE4(Unk803C4E38* pObj) {
    if (pObj->mUnk34 != 0) {
        f32 factor;
        f32 value = pObj->mUnk18;
        pObj->mUnk34 = 0;
        factor = 0.95f;
        pObj->mUnk18 = value * factor;
    }
}

/**
 * @brief Adds to the value at offset 0x18
 */
void fn_80248BD4(Unk803C4E38* pObj, f32 value) {
    pObj->mUnk18 += value;
}
/**
 * @brief Returns a mask from the value at offset 0x8
 */
s32 fn_80248BB8(Unk803C4E38* pObj) {
    u32 value = pObj->mUnk08;
    return (value >> 31) == 0 ? (1 << value) : 0;
}

} // extern "C"
