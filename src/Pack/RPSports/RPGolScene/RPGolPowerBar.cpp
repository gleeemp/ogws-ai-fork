#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>

extern "C" {

extern u8 lbl_804A8DF8[];
extern u8 lbl_803C8108[];
extern RPGolMapObjBase lbl_804A8E08[];
extern const char lbl_8038EE00[];

extern u8* lbl_804BF8D0;
extern RPGolClub* lbl_804BF900;
extern RPSysEffect* lbl_804BF930;
extern RPSysEffect* lbl_804BF934;
extern u8 lbl_804BF938;

extern const f32 lbl_804C4694;
extern const f32 lbl_804C4698;
extern const f32 lbl_804C46C4;
extern const f32 lbl_804C4724;
extern const f32 lbl_804C480C;
extern const f32 lbl_804C47C4;
extern void fn_802B4474(RPGolPowerBar* pPowerBar, void* pStatus);
extern s32 fn_802B3BA0(RPGolPowerBar* pPowerBar, void* pStatus, void* pOut);

extern void fn_80290A48(void* pObj);
extern void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern f32 fn_802A7CD8(void* pObj, u16 arg, f32 value);
extern f32 fn_802A8110(void* pObj, u16 arg, f32 value);
extern void fn_80290AE4();
extern void __construct_array(void* pArray, void* pCtor, void* pDtor,
                              u32 elemSize, u32 count);
extern void __register_global_object(void* pObject, void* pDtor, void* pLink);
extern RPSysCoreController* fn_802A0CA8(u8* pObj);
extern void fn_802B4A14(RPGolPowerBar* pPowerBar);
extern void fn_802B499C(RPGolPowerBar* pPowerBar);
extern void fn_802B4BAC(RPGolPowerBar* pPowerBar);
extern RPGolPowerBarRatios* fn_802B4D90(RPGolPowerBarRatios* pArray, s32 count);

extern void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                          u32 count);
extern void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
// TODO(fork): mangled ctor/dtor kept: this unit passes its address to __construct_array/
// __destroy_arr/__register_global_object, and a constructor's address has no C++ spelling.
extern void __ct__Q33EGG6Screen11TVModeRatioFv(RPGolPowerBarRatio* pRatio);

} // extern "C"

/**
 * @brief Tests whether the power bar is in its swing state
 */
extern "C" u32 fn_802B1A0C(RPGolPowerBar* pPowerBar) {
    u32 result = 0;

    if (pPowerBar->field_0x1A4 == 3 && pPowerBar->field_0x18C > 0x46) {
        result = 1;
    }

    return result;
}

/**
 * @brief Advances the power bar state
 */
extern "C" void fn_802B1A34(RPGolPowerBar* pPowerBar) {
    switch (pPowerBar->field_0x1A4) {
    case 0:
        fn_802B4A14(pPowerBar);
        fn_802B499C(pPowerBar);
        break;
    case 1:
    case 2:
    case 3: {
        f32 value = pPowerBar->field_0x0C;
        pPowerBar->field_0x1A4 = 3;
        pPowerBar->field_0x18C = 0x46;
        pPowerBar->field_0x10 = value;
        break;
    }
    case 4:
        break;
    }
}

/**
 * @brief Releases both power bar panels
 */
extern "C" void fn_802B23C8() {
    lbl_804BF930->create();
    lbl_804BF934->create();
}

/**
 * @brief Flags the power bar resources for release
 */
extern "C" void fn_802B23BC() {
    lbl_804BF938 = 1;
}

/**
 * @brief Resets the power bar to its initial values
 */
extern "C" void fn_802B4988(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x40 = 1;
    pPowerBar->field_0x1B8 = lbl_804C4694;
}

/**
 * @brief Destroys the static array of power bar panels
 */
extern "C" void fn_802B4F10() {
    __destroy_arr(lbl_804A8E08, (void*)fn_80290AE4, 0x50, 8);
}

/**
 * @brief Static initializer of the power bar's global objects
 */
extern "C" void fn_802B4E60() {
    __construct_array(
        lbl_804A8DF8 + 0x10, reinterpret_cast<void*>(fn_80290A48),
        reinterpret_cast<void*>(fn_80290AE4), 0x50, 8);
    __register_global_object(NULL, reinterpret_cast<void*>(fn_802B4F10),
                            &lbl_804A8DF8[0]);

    fn_80290A48(lbl_804A8DF8 + 0x2A0);
    __register_global_object(lbl_804A8DF8 + 0x2A0,
                            reinterpret_cast<void*>(fn_80290AE4),
                            lbl_804A8DF8 + 0x290);

    fn_80290A48(lbl_804A8DF8 + 0x300);
    __register_global_object(lbl_804A8DF8 + 0x300,
                            reinterpret_cast<void*>(fn_80290AE4),
                            lbl_804A8DF8 + 0x2F0);

    fn_80290A48(lbl_804A8DF8 + 0x360);
    __register_global_object(lbl_804A8DF8 + 0x360,
                            reinterpret_cast<void*>(fn_80290AE4),
                            lbl_804A8DF8 + 0x350);
}


/**
 * @brief Kills and flushes both power bar effects
 */
extern "C" void fn_802B2350() {
    lbl_804BF930->forceKill();
    lbl_804BF934->forceKill();
    lbl_804BF930->update();
    lbl_804BF934->update();
}

/**
 * @brief Creates both power bar effects
 */
extern "C" void fn_802B25D0() {
    lbl_804BF930 = new RPSysEffect(lbl_8038EE00 + 0x8A, 2, 0);
    lbl_804BF934 = new RPSysEffect(lbl_8038EE00 + 0x9B, 2, 0);
}


/**
 * @brief Clears the power bar's transient state
 */
// TODO(fork): 99.21% registers: retail keeps the loop counter in r4 and the row
// pointer it builds in r5; every plain spelling of the reset loop (offset
// accumulator, index multiply, while, declarations before the ratio) compiles
// to the same instructions with the counter in r5 and the row pointer in r4.
extern "C" void fn_802B4A14(RPGolPowerBar* pPowerBar) {
    RPGolPowerBarRatio ratio;
    s32 i;
    s32 offset;

    ratio.width = lbl_804C4694;
    ratio.height = lbl_804C4694;

    for (i = 0, offset = 0; i < pPowerBar->mRatios.mCount; i++) {
        RPGolPowerBarRatio* pPairs = pPowerBar->mRatios.mpData;
        *(f32*)((u8*)pPairs + offset) = ratio.width;
        *(f32*)((u8*)pPairs + offset + 4) = ratio.height;
        offset += 8;
    }
    pPowerBar->mRatios.mIndex = 0;
    pPowerBar->field_0x08 = lbl_804C4694;
    pPowerBar->field_0x0C = lbl_804C4694;
    pPowerBar->field_0x18 = lbl_804C4694;
    pPowerBar->field_0x1C = lbl_804C4694;
    pPowerBar->field_0x20 = lbl_804C4694;
    pPowerBar->field_0x24 = lbl_804C4694;
    pPowerBar->field_0x28 = lbl_804C4694;
    pPowerBar->field_0x2C = lbl_804C4694;
    pPowerBar->field_0x30 = lbl_804C4694;
    pPowerBar->field_0x34 = lbl_804C4694;
    pPowerBar->field_0x3C = lbl_804C4694;
    pPowerBar->field_0x38 = lbl_804C4694;
    pPowerBar->field_0x8C = 0;
    pPowerBar->field_0x90 = 0;
    pPowerBar->field_0x94 = 0;
    pPowerBar->field_0x98 = lbl_804C4694;
}

/**
 * @brief Resets the power bar's gauge values
 */
extern "C" void fn_802B499C(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x190 = 0;
    pPowerBar->field_0x1A0 = lbl_804C4694;
    pPowerBar->field_0x19C = lbl_804C4694;
    pPowerBar->field_0x1A8 = lbl_804C4694;
    pPowerBar->field_0x1BC = 0;
    pPowerBar->field_0x1AC = lbl_804C4694;
    pPowerBar->field_0x1B0 = lbl_804C4694;
    pPowerBar->field_0x1B4 = lbl_804C4694;
    pPowerBar->field_0x1B8 = lbl_804C4694;
    pPowerBar->field_0xEC = lbl_804C4694;
    pPowerBar->field_0xF0 = lbl_804C4694;
    pPowerBar->field_0xF4 = lbl_804C4694;
    pPowerBar->field_0x104 = lbl_804C4694;
    pPowerBar->field_0x188 = 0;
    pPowerBar->field_0x18C = 0;
    pPowerBar->field_0xFC = lbl_804C4694;
    pPowerBar->field_0x100 = lbl_804C4694;
    pPowerBar->field_0x14 = lbl_804C4698;
    pPowerBar->field_0xF8 = lbl_804C4694;
    pPowerBar->field_0x10 = lbl_804C4694;

    if (lbl_804BF900->mIndex != 3) {
        return;
    }

    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;
}

/**
 * @brief Sets the extended accelerometer parameters of every controller
 */
extern "C" void fn_802B4CB0() {
    for (int i = 0; i < 4; i++) {
        RPSysCoreController* pController =
            fn_802A0CA8(lbl_804BF8D0 + i * 0xCC + 4);

        pController->setExAccParam(1, lbl_804C46C4, lbl_804C480C);
        pController->setExAccParam(2, lbl_804C46C4, lbl_804C4724);
        pController->setExAccParam(3, lbl_804C46C4, lbl_804C4698);
    }
}

/**
 * @brief Returns the power bar's current gauge value
 *
 * @param flag Whether the gauge is being dragged
 */
extern "C" f32 fn_802B2A40(RPGolPowerBar* pPowerBar, s32 flag) {
    f32 value;

    switch (pPowerBar->field_0x1A4) {
    case 1:
        value = lbl_804C4694;
        break;
    case 2:
        value = pPowerBar->field_0x0C;
        break;
    case 3:
        value = pPowerBar->field_0x10;
        break;
    default:
        value = pPowerBar->field_0x10;
        break;
    }

    u16 arg = *reinterpret_cast<u16*>(
        *reinterpret_cast<u8**>(lbl_804BF8D0 + 0x334) + 0x6C);

    if (flag != 0 || pPowerBar->field_0x40 != 0) {
        return fn_802A7CD8(lbl_804BF900, arg, value);
    }

    return fn_802A8110(lbl_804BF900, arg, value);
}

/**
 * @brief Destroys the power bar object
 *
 * @param size Size passed to the deleting destructor
 */
// TODO(fork): R13 kept, this is the deleting destructor the compiler generates
// for RPGolPowerBar: retail destroys the base with flag 0, which an explicit
// `pThis->~RPGolPowerBar()` (flag -1) and `delete` (flag 1) do not reproduce.
extern "C" RPGolPowerBar* fn_802B4E04(RPGolPowerBar* pThis,
                                           s32 size) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
        }

        if (size > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Constructs the power bar object
 */
// TODO(fork): R13 kept, retail leaves this constructor unnamed (no __ct__
// symbol at 0x802B4D48), so no class's own constructor can emit the base call;
// the table call keeps its function-pointer spelling, since a plain call of
// fn_802B4D90 there scores 28.50%.
extern "C" RPGolPowerBar* fn_802B4D48(RPGolPowerBar* pThis) {
    __ct__15RP_DEBUG_STUB_1Fv(pThis);
    pThis->mpVtable = lbl_803C8108;

    (*(RPGolPowerBarRatios* (*)(RPGolPowerBarRatios*, s32))fn_802B4D90)(
        &pThis->mRatios, 0x20);

    return pThis;
}
/**
 * @brief Constructs an array of TV mode ratios
 *
 * @param pArray Array to construct
 * @param count Number of elements
 * @return The array
 */
extern "C" RPGolPowerBarRatios* fn_802B4D90(RPGolPowerBarRatios* pArray,
                                           s32 count) {
    if (count > 0) {
        pArray->mpData = reinterpret_cast<RPGolPowerBarRatio*>(
            __construct_new_array(
                ::operator new[](count * sizeof(RPGolPowerBarRatio) + 0x10),
                reinterpret_cast<void*>(__ct__Q33EGG6Screen11TVModeRatioFv),
                NULL, sizeof(RPGolPowerBarRatio), count));
    }

    pArray->mCount = count;
    pArray->mIndex = 0;

    return pArray;
}

/**
 * @brief Resets the power bar for a new shot
 */
extern "C" void fn_802B2644(RPGolPowerBar* pPowerBar) {
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->field_0xBC = lbl_804C4694;
    pPowerBar->field_0xB8 = lbl_804C4694;
    pPowerBar->field_0xB4 = lbl_804C4694;
    pPowerBar->field_0xB0 = lbl_804C4694;
    pPowerBar->field_0xAC = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->field_0xC8 = lbl_804C4694;
    pPowerBar->field_0xCC = lbl_804C4694;
    pPowerBar->field_0xD0 = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->field_0xE0 = lbl_804C4694;
    pPowerBar->field_0xE4 = lbl_804C4694;
    pPowerBar->field_0xE8 = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        lbl_804A8E08[i].mpModel->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexPat, 0, lbl_804C4694);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Resets the power bar and its panels
 */
extern "C" void fn_802B4AAC(RPGolPowerBar* pPowerBar, u8 arg) {
    pPowerBar->field_0xA8 = arg;
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->field_0xBC = lbl_804C4694;
    pPowerBar->field_0xB8 = lbl_804C4694;
    pPowerBar->field_0xB4 = lbl_804C4694;
    pPowerBar->field_0xB0 = lbl_804C4694;
    pPowerBar->field_0xAC = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->field_0xC8 = lbl_804C4694;
    pPowerBar->field_0xCC = lbl_804C4694;
    pPowerBar->field_0xD0 = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->field_0xE0 = lbl_804C4694;
    pPowerBar->field_0xE4 = lbl_804C4694;
    pPowerBar->field_0xE8 = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        lbl_804A8E08[i].mpModel->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexPat, 0, lbl_804C4694);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Sets the power bar's gauge geometry for the current TV mode
 */
extern "C" void fn_802B4BAC(RPGolPowerBar* pPowerBar) {
    if (lbl_804BF900->mIndex == 3) {
        pPowerBar->field_0x48 = -0.17453292f;
        pPowerBar->field_0x4C = 0.7853982f;
        pPowerBar->field_0x58 = 0.1f;
        pPowerBar->field_0x60 = 0.1f;
        pPowerBar->field_0x5C = 0.8f;
        pPowerBar->field_0x54 = 1.5707964f;
        pPowerBar->field_0x68 = 0.5f;
        pPowerBar->field_0x6C = 0.0f;
        pPowerBar->field_0x70 = 0.001f;
        pPowerBar->field_0x74 = 0.0016f;
        pPowerBar->field_0x78 = 0.0007f;
        pPowerBar->field_0x7C = 0.5f;
        pPowerBar->field_0x80 = -0.013f;
        pPowerBar->field_0x84 = 0.388889f;
        pPowerBar->field_0x88 = 0.46f;
    } else {
        pPowerBar->field_0x48 = -0.34906584f;
        pPowerBar->field_0x4C = 4.712389f;
        pPowerBar->field_0x58 = 0.08f;
        pPowerBar->field_0x60 = 0.3f;
        pPowerBar->field_0x5C = 0.4f;
        pPowerBar->field_0x54 = 4.712389f;
        pPowerBar->field_0x68 = 0.7f;
        pPowerBar->field_0x6C = 0.5235988f;
        pPowerBar->field_0x70 = 0.005f;
        pPowerBar->field_0x74 = 0.0008f;
        pPowerBar->field_0x78 = 0.01f;
        pPowerBar->field_0x7C = 0.3f;
        pPowerBar->field_0x80 = -0.003f;
        pPowerBar->field_0x84 = 0.5f;
        pPowerBar->field_0x88 = 0.5f;
    }

    pPowerBar->field_0x50 = 0.5f * pPowerBar->field_0x4C;
}

/**
 * @brief Updates the power bar gauge from every controller sample
 *
 * @param pPowerBar Power bar
 * @param pCtrl Controller
 * @param pOut Output passed to the gauge update
 * @return Whether the gauge update hit on any sample
 */
extern "C" s32 fn_802B4794(RPGolPowerBar* pPowerBar,
                             RPSysCoreController* pCtrl, void* pOut) {
    s32 sample = pCtrl->getReadLength();
    s32 result = 0;
    s32 hit;

    while (--sample >= 0) {
        EGG::CoreStatus* pStatus1 = pCtrl->getExCoreStatus(1, sample);
        EGG::CoreStatus* pStatus2 = pCtrl->getExCoreStatus(2, sample);
        EGG::CoreStatus* pStatus3 = pCtrl->getExCoreStatus(3, sample);

        fn_802B4474(pPowerBar, pStatus1);

        if (pStatus2->acc_value > pPowerBar->field_0x18) {
            pPowerBar->field_0x18 = pStatus2->acc_value;
        }
        if (pStatus2->acc_value > pPowerBar->field_0x1C) {
            pPowerBar->field_0x1C = pStatus2->acc_value;
        }

        pPowerBar->field_0x20 *= lbl_804C47C4;
        pPowerBar->field_0x24 *= lbl_804C47C4;
        pPowerBar->field_0x20 += pStatus2->acc_speed;
        pPowerBar->field_0x24 += pStatus2->acc_speed;
        if (pPowerBar->field_0x20 > pPowerBar->field_0x28) {
            pPowerBar->field_0x28 = pPowerBar->field_0x20;
        }
        f32 current = pPowerBar->field_0x24;
        if (current > pPowerBar->field_0x2C) {
            pPowerBar->field_0x2C = current;
        }

        f32 scale =
            pPowerBar->field_0x18 *
            lbl_804BF900->mItems[lbl_804BF900->mIndex]->V12();

        f32 prop = pPowerBar->field_0x28 * scale;
        f32 value =
            pPowerBar->field_0x1C *
            lbl_804BF900->mItems[lbl_804BF900->mIndex]->V12();
        f32 top = pPowerBar->field_0x2C * value;
        pPowerBar->field_0x98 = prop - pPowerBar->field_0x08;
        if (prop > pPowerBar->field_0x08) {
            pPowerBar->field_0x08 = prop;
        }
        if (top > pPowerBar->field_0x0C) {
            pPowerBar->field_0x0C = top;
        }

        hit = 0;
        if (fn_802B3BA0(pPowerBar, pStatus3, pOut) != 0 || result != 0) {
            hit = 1;
        }
        result = hit;
    }

    return result;
}
