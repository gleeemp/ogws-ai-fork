#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <egg/core/eggController.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8021462C {
    // total size: 0x38
    u8 pad_00[0x14];   // offset 0x0, size 0x14
    u32 field_0x14;    // offset 0x14, size 0x4
    u8 pad_18[0x18];   // offset 0x18, size 0x18
    u32 field_0x30;    // offset 0x30, size 0x4
};

// Extern Functions
extern "C" void fn_8023F660(void* pObj);
extern "C" void fn_80231C54(void* pObj);
extern "C" void fn_80232E70(void* pObj);
extern "C" void fn_8022CBB0(void* pObj);
extern "C" void fn_80220E44(void* pObj);
extern "C" void fn_8024037C(void* pObj);
extern "C" void fn_80234278(void* pObj);
extern "C" void fn_8022CC68(void* pObj);
extern "C" void fn_80220E98(void* pObj);
extern "C" void fn_80232EF4(void* pObj);

/**
 * @brief Object operated on by the update functions
 */
struct Unk802147DC {
    u8 pad_00[0x8];          // offset 0x0, size 0x8
    s32 field_0x8;           // offset 0x8, size 0x4
    s32 field_0xC;           // offset 0xC, size 0x4
    s32 field_0x10;          // offset 0x10, size 0x4
    void* field_0x14;        // offset 0x14, size 0x4
    void* field_0x18;        // offset 0x18, size 0x4
    void* field_0x1C;        // offset 0x1C, size 0x4
    Unk803C38C8* mpUnk20;    // offset 0x20, size 0x4
    void* field_0x24;        // offset 0x24, size 0x4
    void* field_0x28;        // offset 0x28, size 0x4
    void* field_0x2C;        // offset 0x2C, size 0x4
    void* field_0x30;        // offset 0x30, size 0x4
    RPSysMessage* mpMessage; // offset 0x34, size 0x4
};

extern "C" u32 OSGetTick();
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" void fn_80216810(Unk803C38C8* pState);
extern "C" void fn_802320C0(void* pObj);
extern "C" void fn_802331B4(void* pObj);
extern "C" void fn_8022CECC(void* pObj);
extern "C" void fn_802342C4(void* pObj);
extern "C" void fn_80220F88(void* pObj);
extern "C" void fn_8023F870(void* pObj);
extern "C" void fn_801C8138(void* pObj);

// Declarations of functions and data defined in other units
extern "C" char lbl_8038B1A8[];
extern "C" RPSportsBaseScene* lbl_804BF730;
extern "C" void fn_80232248(void* pObj);
extern "C" void fn_802210D0(void* pObj);
extern "C" void fn_8022D08C(void* pObj);
extern "C" void fn_80233218(void* pObj);
extern "C" void fn_8023F8EC(void* pObj);
extern "C" void fn_80232118(void* pObj);


// Extern Functions
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int index);
extern "C" void fn_80234280(void* pObj);
extern "C" void fn_80232088(void* pObj);
extern "C" void fn_8023F7F4(void* pObj);
extern "C" void fn_80232F78(void* pObj);
extern "C" void fn_8022CCF0(void* pObj);
extern "C" void fn_80220EEC(void* pObj);

extern "C" void fn_8023F778(void* pObj);
extern "C" void fn_80232D68(void* pObj);
extern "C" void fn_8022CB50(void* pObj);
extern "C" void fn_80220DF0(void* pObj);
extern "C" void fn_80232050(void* pObj);
extern "C" void fn_80232DEC(void* pObj);


/**
 * @brief Object holding two listener matrix sources
 */
struct Unk8021463CMtx {
    u8 pad_00[0x8];           // at 0x0
    nw4r::math::MTX34* mpMtx; // at 0x8
};

struct Unk8021463CHolder {
    u8 pad_00[0x18];        // at 0x0
    Unk8021463CMtx* mpMtx0; // at 0x18
    Unk8021463CMtx* mpMtx1; // at 0x1C
};

/**
 * @brief Sets one audio listener matrix if its camera slot is live
 */
static inline void SetListenerMatrix(RPSndAudioMgr* pMgr, s32 camNum,
                                     const nw4r::math::MTX34& rMtx) {
    if (pMgr->mCameraCount > camNum) {
        pMgr->setListenerMatrix(camNum, rMtx);
    }
}

/**
 * @brief Initializes the sound system
 *
 * @param pObj Object
 */
extern "C" void fn_80214AC8(Unk802147DC* pObj) {
    const char* pName;
    switch (pObj->mpUnk20->mUnk20) {
    case 1:
        pName = lbl_8038B1A8 + 0x49;
        break;
    case 0:
        pName = lbl_8038B1A8 + 0x5A;
        break;
    }
    RPUtlGameResourceMgr::instance()->init(pName);
    RPSndAudioMgr::instance()->attachArchive(lbl_8038B1A8 + 0x6B, false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u);
}

/**
 * @brief Loads the effect resources
 *
 * @param pObj Object
 */
extern "C" void fn_80214A08(Unk802147DC* pObj) {
    RPUtlGameResourceMgr* pMgr = RPUtlGameResourceMgr::instance();
    void* pRes1 = pMgr->getFile(lbl_8038B1A8 + 0x13, 0);
    void* pRes2 = pMgr->getFile(lbl_8038B1A8 + 0x2E, 0);
    lbl_804BF730->getEffectCreator()->setEffectResource(pRes1, pRes2);
    pObj->mpMessage = lbl_804BF730->mpMessage;
    fn_80232248(pObj->field_0x14);
    fn_802210D0(pObj->field_0x18);
    fn_8022D08C(pObj->field_0x1C);
    fn_80233218(pObj->field_0x28);
    fn_8023F8EC(pObj->field_0x30);
    fn_80232118(pObj->field_0x14);
}

/**
 * @brief Initializes the random seed and all sub objects
 *
 * @param pObj Object
 */
extern "C" void fn_80214978(Unk802147DC* pObj) {
    u32 tick;
    do {
        tick = OSGetTick();
        lbl_804BF678 = tick;
    } while (tick == 0);
    do {
        tick = OSGetTick();
        lbl_804BF67C = tick;
    } while (tick == 0);
    pObj->field_0x10 = 0;
    fn_80216810(pObj->mpUnk20);
    fn_802320C0(pObj->field_0x14);
    fn_802331B4(pObj->field_0x28);
    fn_8022CECC(pObj->field_0x1C);
    fn_802342C4(pObj->field_0x24);
    fn_80220F88(pObj->field_0x18);
    fn_8023F870(pObj->field_0x30);
    fn_801C8138(pObj->field_0x2C);
}

// TODO(fork): 82.44% registers: the loop, both timer blocks and every call match;
// retail builds the LCG multiplier with its high half hoisted and the 0x4E6D add per
// iteration, where every spelling tried here folds the constant once outside the loop,
// and the loop's two live words sit in r3/r4 instead of r4/r0.
/**
 * @brief Feeds the generator from the held buttons and steps this object's timers and sub objects
 *
 * @param pObj Object
 */
extern "C" void fn_80214884(Unk802147DC* pObj) {
    int i = 3;

    do {
        u32 hold = EGG::CoreControllerMgr::instance()
                       ->getNthController(i)
                       ->getCoreStatus()
                       ->getHold();
        if ((hold & 0xF0F) != 0) {
            lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;

            u32 r = lbl_804BF67C;
            if (r & 1) {
                r ^= 0x11020;
            }
            lbl_804BF67C = r >> 1;
        }
    } while (--i >= 0);

    fn_80234280(pObj->field_0x24);
    fn_80232088(pObj->field_0x14);

    if (pObj->field_0xC > 0) {
        pObj->field_0x8 = pObj->field_0xC + 1;
        pObj->field_0xC = 0;
    }

    if (--pObj->field_0x8 <= 0) {
        pObj->field_0x8 = 0;
        fn_8023F7F4(pObj->field_0x30);
        fn_80232F78(pObj->field_0x28);
        fn_8022CCF0(pObj->field_0x1C);
        fn_80220EEC(pObj->field_0x18);
    }
}

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_80214838(Unk802147DC* pObj) {
    if (pObj->field_0x8 <= 0) {
        fn_8022CC68(pObj->field_0x1C);
        fn_80220E98(pObj->field_0x18);
        fn_80232EF4(pObj->field_0x28);
    }
}

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_802147DC(Unk802147DC* pObj) {
    if (pObj->field_0x8 <= 0) {
        fn_80232E70(pObj->field_0x28);
        fn_8022CBB0(pObj->field_0x1C);
        fn_80220E44(pObj->field_0x18);
        fn_8024037C(pObj->field_0x2C);
        fn_80234278(pObj->field_0x24);
    }
}

extern "C" void fn_8021463C(Unk802147DC* pObj) {
    fn_8023F778(pObj->field_0x30);
    fn_80232D68(pObj->field_0x28);
    fn_8022CB50(pObj->field_0x1C);
    fn_80220DF0(pObj->field_0x18);
    fn_80232050(pObj->field_0x14);
    fn_80232DEC(pObj->field_0x28);

    SetListenerMatrix(RPSndAudioMgr::instance(), 0,
                      *((Unk8021463CHolder*)pObj->field_0x14)->mpMtx0->mpMtx);
    SetListenerMatrix(RPSndAudioMgr::instance(), 1,
                      *((Unk8021463CHolder*)pObj->field_0x14)->mpMtx1->mpMtx);
}

/**
 * @brief Forwards the object at offset 0x14 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_80214634(Unk8021462C* pObj) {
    fn_80231C54((void*)pObj->field_0x14);
}

/**
 * @brief Forwards the object at offset 0x30 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_8021462C(Unk8021462C* pObj) {
    fn_8023F660((void*)pObj->field_0x30);
}
