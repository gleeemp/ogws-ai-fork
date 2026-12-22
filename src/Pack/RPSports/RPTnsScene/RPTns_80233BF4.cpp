#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801F93FC(void* pArg);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" void fn_80220B9C(void* pObj, s32 index, s32 arg);
extern "C" void fn_80220C80(void* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" BOOL fn_80234128(void* pObj, s32 arg);
extern "C" BOOL fn_802341BC(void* pObj, s32 arg);
extern "C" void fn_80240074(void* pObj);

// Declarations of data defined in other units
extern "C" u8* lbl_804BF740;
extern "C" Unk804BF768* lbl_804BF768;
extern "C" Unk802356E4At770* lbl_804BF770;
extern "C" u8* lbl_804BDDF0;
extern "C" u8* lbl_804BDDF8;
extern "C" u8 lbl_803C4418[];
extern "C" u8 lbl_804A60C0[];

/**
 * @brief Looks for the highest pad channel holding any of the given buttons
 *
 * @param buttons Button mask
 * @param pChannel Channel of the pad that was found
 *
 * @return Whether a pad was found
 */
extern "C" s32 fn_80233EE8(void*, u32 buttons, u32* pChannel) {
    s32 channel = lbl_804BF770->mUnk24;

    while (--channel >= 0) {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(channel);

        if (buttons & pController->getCoreStatus()->getTrigger()) {
            if (pChannel != NULL) {
                *pChannel = channel;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Destructor of Unk803C46D0 (vtable lbl_803C46D0)
 */
Unk803C46D0::~Unk803C46D0() {}

/**
 * @brief Destructor of Unk803C46E0 (vtable lbl_803C46E0)
 */
Unk803C46E0::~Unk803C46E0() {}

/**
 * @brief Destructor of Unk803C46F0 (vtable lbl_803C46F0)
 */
Unk803C46F0::~Unk803C46F0() {}

/**
 * @brief Destructor of Unk803C4700 (vtable lbl_803C4700)
 */
Unk803C4700::~Unk803C4700() {}

/**
 * @brief Destructor of Unk803C4710 (vtable lbl_803C4710)
 */
Unk803C4710::~Unk803C4710() {}

/**
 * @brief Sets up the tennis scene's player animations and depth of field
 */
extern "C" void fn_80233BF4(void) {
    Unk804BF768* pObj = lbl_804BF768;
    Unk802356E4At770* pOther = lbl_804BF770;
    void* pAnim = pObj->mpUnk18;
    s32 count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(lbl_804BF768->mpUnk24, 0x6D)) {
        fn_80231E30(pObj->mpUnk14, 0);

        lbl_804BDDF8 = lbl_804A60C0;
        lbl_804BDDF0 = lbl_803C4418;

        fn_80220C80(pAnim, 0, count + 1, 1, 1);
        fn_80220C80(pAnim, 1, 0x11, 2, 2);

        fn_80220B9C(pAnim, 2, 0);
        fn_80220B9C(pAnim, 3, 0);

        fn_80240074(((Unk80233BF4Sub*)pObj->mpUnk30)->mpUnk0C);
        fn_80220A2C(pAnim, 4);
    }

    if (pOther->mUnk1C != 0) {
        fn_80234128(lbl_804BF768->mpUnk24, 5);
    } else {
        fn_80234128(lbl_804BF768->mpUnk24, 3);
    }
}
