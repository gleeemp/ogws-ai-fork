#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/core.h>

#include <nw4r/snd.h>

#include <revolution/WPAD.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, s32 freeFlag);

extern "C" void fn_801EE518(void* pObj, s32 flag);
extern "C" void fn_8028EED0(void* pObj, u32 arg);
extern "C" void fn_8028EF98(void* pObj);
extern "C" void fn_8028F928(void);
extern "C" void fn_802936A0(void* pObj, u32 arg);
extern "C" void fn_80293764(void* pObj);
extern "C" void fn_802937C8(void* pObj);
extern "C" void fn_80293978(void* pObj);
extern "C" void fn_80293FC4(void);
extern "C" void fn_80295140(void);
extern "C" void fn_802946DC(void* pObj);
extern "C" void fn_8029B7F0(void* pObj);
extern "C" void fn_8029B8BC(void* pObj);
extern "C" void fn_8029BAD4(void);
extern "C" void fn_8029D994(void* pObj);
extern "C" void fn_8029DC7C(void);
extern "C" void fn_802A3178(void* pObj);
extern "C" void fn_802A30F8(void* pObj, u32 arg);
extern "C" void fn_802A3408(void);
extern "C" void fn_802A993C(void* pObj);
extern "C" void fn_802A9FE0(void* pObj);
extern "C" void fn_802AA33C(void);
extern "C" void fn_802AABCC(void);
extern "C" void fn_802AACA4(void);
extern "C" void fn_802AAF00(void);
extern "C" void fn_802AC2B0(void* pObj);
extern "C" void fn_802AD660(void);
extern "C" void fn_802AD6A4(void);
extern "C" void fn_802A344C(void);
extern "C" void fn_802BAED0(void* pObj);
extern "C" void fn_802BAC0C(void* pObj, u8 arg, void* pArg);
extern "C" void fn_802BB390(void);
extern "C" void fn_802BB3D4(void);
extern "C" void fn_802AACE8(void);
extern "C" void fn_802AAC10(void);
extern "C" void fn_802AAF44(void);
extern "C" void fn_802AA380(void);
extern "C" void fn_80294008(void);
extern "C" void fn_80294564(void* pObj);
extern "C" void fn_80295184(void);
extern "C" void fn_8028F96C(void);
extern "C" void fn_8029BB18(void);
extern "C" void fn_8029DCC0(void);

// Extern Data
void* lbl_804BDC0C;
u8 lbl_804BF615;
void* lbl_804BF860;
void* lbl_804BF868;
void* lbl_804BF870;
void* lbl_804BF890;
void* lbl_804BF8D0;
void* lbl_804BF900;
void* lbl_804BF920;
void* lbl_804BF948;

/**
 * @brief Object created and deleted by this unit
 */
class IGolMainObj {
public:
    virtual void vf08(s32 arg); // at 0x8
};

extern "C" IGolMainObj* lbl_804BF850;

/**
 * @brief Object created and deleted by this unit
 */
class UnkGolMainObj : public RP_DEBUG_STUB_1 {
public:
    /**
     * @brief Constructor
     */
    UnkGolMainObj() {}

private:
    u8 pad_0x04[0x10]; // offset 0x4, size 0x10
};

/**
 * @brief Object holding the mode used by the golf main scene
 */
struct UnkGolMainMode {
    // total size: 0x98
    u8 pad_0x00[0x94];  // offset 0x0, size 0x94
    s32 field_0x94;     // offset 0x94, size 0x4
};

extern "C" UnkGolMainMode* lbl_804BF8C4;

/**
 * @brief Parameters of one light of the golf scene
 */
struct UnkGolLight {
    // total size: 0x28
    u32 field_0x0;  // offset 0x0, size 0x4
    u8 pad_0x4[0x24];  // offset 0x4, size 0x24
};

/**
 * @brief Color of one light of the golf scene
 */
struct UnkGolColor {
    // total size: 0x3C
    f32 r;             // offset 0x0, size 0x4
    f32 g;             // offset 0x4, size 0x4
    f32 b;             // offset 0x8, size 0x4
    u8 pad_0xC[0x30];  // offset 0xC, size 0x30
};

/**
 * @brief Value of one light of the golf scene
 */
struct UnkGolLightValue {
    // total size: 0x10
    u32 field_0x0;  // offset 0x0, size 0x4
    f32 field_0x4;  // offset 0x4, size 0x4
    f32 field_0x8;  // offset 0x8, size 0x4
    f32 field_0xC;  // offset 0xC, size 0x4
};

/**
 * @brief Large object owned by the golf main scene
 */
struct UnkGolMainContext {
    // total size: 0x988
    u8 pad_0x00[0x6C8];     // offset 0x0, size 0x6C8
    UnkGolLight lights[4];  // offset 0x6C8, size 0xA0
    u8 pad_0x768[0x20];     // offset 0x768, size 0x20
    UnkGolColor colors[4];  // offset 0x788, size 0xF0
};

/**
 * @brief Object operated on by this unit
 */
struct UnkGolMain {
    // total size: 0x18
    u8 pad_0x00[0x4];           // offset 0x0, size 0x4
    void* pField_0x04;          // offset 0x4, size 0x4
    void* pField_0x08;          // offset 0x8, size 0x4
    void* pField_0x0C;          // offset 0xC, size 0x4
    u8 field_0x10;              // offset 0x10, size 0x1
    u8 field_0x11;              // offset 0x11, size 0x1
    u8 pad_0x12[0x2];           // offset 0x12, size 0x2
    UnkGolMainContext* pField_0x14;  // offset 0x14, size 0x4
};

/**
 * @brief Clears the flag of the object at offset 0x4
 *
 * @param pObj Object
 */
extern "C" void fn_8028E098(UnkGolMain* pObj) {
    fn_801EE518(pObj->pField_0x04, 0);
}

/**
 * @brief Sets the flag of the object at offset 0x4
 *
 * @param pObj Object
 */
extern "C" void fn_8028E0A4(UnkGolMain* pObj) {
    fn_801EE518(pObj->pField_0x04, 1);
}

/**
 * @brief Prepares the scene and the camera
 */
extern "C" void fn_8028E0B0(void) {
    fn_802BAC0C(lbl_804BF948, lbl_804BF615, lbl_804BDC0C);
    fn_802946DC(lbl_804BF870);
}

/**
 * @brief Shuts the golf systems down
 */
extern "C" void fn_8028E0E4(void) {
    fn_802AACA4();
    fn_8029DC7C();
    fn_802AD660();
    fn_802AAF00();
    RPGolResourceManager::DestroyInstance();
    fn_802AABCC();
    fn_80293FC4();
    fn_8029BAD4();
    fn_802AA33C();
    fn_802A3408();
    fn_8028F928();
    fn_80295140();
    fn_802BB390();

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        WPADControlMotor(i, WPAD_MOTOR_STOP);
    }
}

// Declarations of functions defined in other units
extern "C" void fn_802BAD34(void* pObj);
extern "C" void fn_80292FA4(void* pObj);
extern "C" int fn_8028ED30(void* pObj);
extern "C" void fn_802A28DC(void* pObj);
extern "C" void fn_802AC238(void* pObj);
extern "C" void fn_8028F424(void* pObj);
extern "C" void fn_8029B554(void* pObj, int arg);
extern "C" void fn_8029B43C(void* pObj);
extern "C" void fn_8028F0E8(void* pObj);
extern "C" void fn_80292F18(void* pObj);
extern "C" void fn_80292C7C(void* pObj);
extern "C" void fn_802A2F14(void* pObj);
extern "C" void fn_802922F8(void* pObj);
extern "C" void fn_8029B57C(void* pObj);
extern "C" void fn_802A2CB4(void* pObj);
extern "C" void fn_80294A24(void* pObj);

extern u32 lbl_804BF918;

//! Block of data copied into the sound manager
struct UnkGolSndBlock {
    u32 unk[12];  // offset 0x0, size 0x30
};

/**
 * @brief Resets the golf systems for the current scene mode
 *
 * @param pObj Object
 */
extern "C" void fn_8028E158(UnkGolMain* pObj) {
    fn_802BAD34(lbl_804BF948);
    *(u32*)((u8*)lbl_804BF918 + 0x604) = 0;
    fn_80292FA4(lbl_804BF868);

    if (pObj->field_0x10 == 0) {
        if (fn_8028ED30(lbl_804BF860) == 0) {
            fn_802A28DC(lbl_804BF8D0);
        }

        fn_802AC238(lbl_804BF920);
        fn_8028F424(lbl_804BF860);

        for (s32 i = 0; i < 4; i++) {
            fn_8029B554(lbl_804BF890, i == 3);
        }

        fn_8029B43C(lbl_804BF890);
        fn_8028F0E8(lbl_804BF860);

        u8* pMgr = (u8*)RPSndAudioMgr::instance();
        u8* p = *(u8**)((u8*)lbl_804BF860 + 0xC);
        s32 count = *(s32*)(pMgr + 0x850);
        u8* pSrc = *(u8**)(p + 0x44);

        // TODO(fork): retail has a dead system_halt block between the two
        // branches (a range assert on count); the rest matches.
        if (count > 0) {
            *(UnkGolSndBlock*)(pMgr + 0x758) = *(UnkGolSndBlock*)pSrc;
        }

        fn_80292F18(lbl_804BF868);
        fn_80292C7C(lbl_804BF868);
        fn_802A2F14(lbl_804BF8D0);
    } else {
        fn_802AC238(lbl_804BF920);
    }

    fn_802922F8(lbl_804BF868);
    fn_8029B57C(lbl_804BF890);
    fn_802A2CB4(lbl_804BF8D0);
    fn_80294A24(lbl_804BF870);
}

/**
 * @brief Updates the mode of the golf main scene
 *
 */
extern "C" void fn_8028E2EC(void*, u32 mode) {
    bool isAiming = true;

    if (lbl_804BF8C4->field_0x94 != 4 && lbl_804BF8C4->field_0x94 != 7) {
        isAiming = false;
    }

    if (!isAiming) {
        isAiming = (lbl_804BF8C4->field_0x94 == 3) ||
                   (lbl_804BF8C4->field_0x94 == 6);
    }

    if (isAiming) {
        fn_802937C8(lbl_804BF868);
    }

    fn_802A30F8(lbl_804BF8D0, mode);
    fn_8029B7F0(lbl_804BF890);
    fn_8028EED0(lbl_804BF860, mode);
    fn_802936A0(lbl_804BF868, mode);
    fn_802A993C(lbl_804BF900);
}

/**
 * @brief Puts the camera into its placing mode
 */
extern "C" void fn_8028E39C(void) {
    fn_80293764(lbl_804BF868);
}

/**
 * @brief Resets the state of the golf main scene
 *
 * @param pObj Object
 */
extern "C" void fn_8028E3A4(UnkGolMain* pObj) {
    pObj->field_0x10 = 0;
    pObj->field_0x11 = 0;

    fn_802BAED0(lbl_804BF948);
    fn_8029D994(lbl_804BF8C4);
    fn_802AC2B0(lbl_804BF920);
    fn_80293978(lbl_804BF868);
    fn_8029B8BC(lbl_804BF890);
    fn_802A9FE0(lbl_804BF900);
    fn_802A3178(lbl_804BF8D0);
    fn_8028EF98(lbl_804BF860);
}

// Declarations of functions and data used by fn_8028E40C
extern "C" char* fn_8029D978(void);
extern "C" char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...);
extern "C" void fn_8029507C(void* pObj);
extern "C" void fn_802AAC44(void* pObj);
extern "C" void fn_80293B90(void* pObj);
extern "C" void fn_8029B91C(void* pObj);
extern "C" void fn_802AA044(void* pObj);
extern "C" void fn_802A3254(void* pObj);
extern "C" void fn_8028EECC(void* pObj);
extern "C" void fn_802AC2AC(void* pObj);
extern "C" void fn_8029CAA8(void* pObj);
extern "C" void fn_80295038(void* pObj);
extern "C" void fn_802BAF54(u8* pThis, u32 arg1, u32 arg2, s32 arg3);
extern "C" u8 lbl_8038E250[];
extern "C" u8* lbl_804BF730;
extern void* lbl_804BF910;

/**
 * @brief Loads the resources of the golf main scene
 *
 * @param pObj Object
 */
extern "C" void fn_8028E40C(UnkGolMain* pObj) {
    u8* pMgr = (u8*)lbl_804BF918;

    RPGolResourceManager::getGameArchive(
        fn_802AAD34(pMgr, 0, (const char*)lbl_8038E250 + 0x24, fn_8029D978()));

    RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

    pSnd->attachArchive((const char*)lbl_8038E250 + 0x37, false, NULL);
    pSnd->loadGroup(0u, NULL, 0);

    u8* pArchiveMgr = (u8*)lbl_804BF948;

    void* pData =
        RPSysResourceManager::GetMessageResource((const char*)lbl_8038E250 + 0x4A);

    pObj->pField_0x0C = new RPSysMessage(pData, NULL);

    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    RPSysResourceManager* pResMgr = RPSysResourceManager::instance();

    fn_802BAF54(pArchiveMgr, (u32)pArchive, *(u32*)((u8*)pResMgr + 0x30),
                (s32)pObj->pField_0x0C);

    fn_8029507C(lbl_804BF870);
    fn_802AAC44(lbl_804BF910);
    fn_80293B90(lbl_804BF868);
    fn_8029B91C(lbl_804BF890);
    fn_802AA044(lbl_804BF900);
    fn_802A3254(lbl_804BF8D0);
    fn_8028EECC(lbl_804BF860);
    fn_802AC2AC(lbl_804BF920);
    fn_8029CAA8(lbl_804BF8C4);

    void* pFile1 = RPGolResourceManager::hasFile(
        (const char*)lbl_8038E250, RPGolResourceManager::EArchive_GameCommon);
    void* pFile2 = RPGolResourceManager::hasFile(
        (const char*)lbl_8038E250 + 0x12, RPGolResourceManager::EArchive_GameCommon);

    RPSysEffectCreator* pCreator = (RPSysEffectCreator*)*(u32*)(lbl_804BF730 + 0x34);
    pCreator->setEffectResource(pFile1, pFile2);

    fn_80295038(lbl_804BF870);
}

/**
 * @brief Destructor of the object owned by this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8028E760(RP_DEBUG_STUB_1* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor of the object owned by this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8028E7BC(RP_DEBUG_STUB_1* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Deletes the object owned by this unit
 */
extern "C" void fn_8028E814(void) {
    if (lbl_804BF850 != NULL) {
        lbl_804BF850->vf08(1);
    }

    lbl_804BF850 = NULL;
}

/**
 * @brief Creates the object owned by this unit
 */
extern "C" void fn_8028E858(void) {
    lbl_804BF850 = (IGolMainObj*)new UnkGolMainObj();
}

/**
 * @brief Destructor of the object owned by this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" EGG::Disposer* fn_8028E8A4(EGG::Disposer* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG8DisposerFv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Reverb setup of the golf scene
 */
struct UnkGolReverbArgs {
    // total size: 0x28
    UnkGolLightValue value;                      // offset 0x0, size 0x10
    nw4r::snd::FxReverbHi::ReverbHiParam param;  // offset 0x10, size 0x18
};

/**
 * @brief Configures the reverb used by the golf sound effects
 *
 * @param pObj Object
 * @param flag Whether the reverb is already configured
 */
extern "C" void fn_8028E664(UnkGolMain* pObj, s32 flag) {
    switch (flag) {
    case 0:
        UnkGolMainContext* pCtx = pObj->pField_0x14;

        pCtx->lights[0].field_0x0 = 0x20;
        pCtx->colors[0].r = 1000.0f;
        pCtx->colors[0].g = 100.0f;
        pCtx->colors[0].b = 400.0f;

        pCtx->lights[1].field_0x0 = 0x20;
        pCtx->colors[1].r = 1000.0f;
        pCtx->colors[1].g = 100.0f;
        pCtx->colors[1].b = 400.0f;

        pCtx->lights[2].field_0x0 = 0x20;
        pCtx->colors[2].r = 1000.0f;
        pCtx->colors[2].g = 100.0f;
        pCtx->colors[2].b = 400.0f;

        pCtx->lights[3].field_0x0 = 0x20;
        pCtx->colors[3].r = 1000.0f;
        pCtx->colors[3].g = 100.0f;
        pCtx->colors[3].b = 400.0f;

        UnkGolReverbArgs args;

        args.value.field_0x0 = 0x20;
        args.value.field_0x4 = 1000.0f;
        args.value.field_0x8 = 100.0f;
        args.value.field_0xC = 400.0f;

        args.param.preDelayTime = 0.02f;
        args.param.fusedTime = 1.2f;
        args.param.coloration = 0.6f;
        args.param.damping = 0.4f;
        args.param.crossTalk = 0.1f;
        args.param.outGain = 0.7f;

        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

        if (nw4r::snd::SoundSystem::GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pMgr->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)&args.param);
        } else {
            pMgr->setFxReverbHi(nw4r::snd::AUX_A, &args.param);
        }
        break;
    }
}

/**
 * @brief Object holding the sound hook of the golf scene
 */
class UnkGolMainFxHook : public EGG::Disposer {
public:
    /**
     * @brief Constructor
     */
    UnkGolMainFxHook() {
        mpSoundMgr = RPSndAudioMgr::instance();
        field_0x10 = -1;
    }

    /**
     * @brief Destructor
     */
    virtual ~UnkGolMainFxHook(); // at 0x8

    /**
     * @brief Configures the reverb of the golf sound effects
     *
     * @param flag Whether the reverb is already configured
     */
    virtual void vf0C(s32 flag); // at 0xC

private:
    s32 field_0x10;             // offset 0x10, size 0x4
    RPSndAudioMgr* mpSoundMgr;  // offset 0x14, size 0x4
};

/**
 * @brief Starts the golf main scene
 *
 * @param pObj Object
 */
extern "C" void fn_8028E584(UnkGolMain* pObj) {
    RPSndAudioMgr::instance()->configureMiniGame(1);

    UnkGolMainFxHook* pFx = new UnkGolMainFxHook();
    pObj->pField_0x08 = pFx;
    pFx->vf0C(0);

    fn_802BB3D4();
    fn_80294564(lbl_804BF870);
    fn_802AACE8();
    fn_8029DCC0();
    fn_802AD6A4();
    fn_802AAF44();
    RPGolResourceManager::CreateInstance();
    fn_802AAC10();
    fn_80294008();
    fn_8029BB18();
    fn_802AA380();
    fn_802A344C();
    fn_8028F96C();
    fn_80295184();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);
}
