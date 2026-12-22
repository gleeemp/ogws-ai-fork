// Behaviour-equivalent tier: returns the Kokeshi menu of a sports menu to its initial state. The
// fade flags, the alpha and the menu offsets are zeroed, the camera is put back behind the menu,
// every model of the six sources gets its head reset, its two materials' flags cleared and its
// attached values cleared, and the material types are applied to the whole table.
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <nw4r/math.h>

/**
 * @brief Material of a Kokeshi avatar model
 */
struct KokeshiMaterial {
    u8 pad_0x0[0x8];  // at 0x0
    u16 mFlags;       // at 0x8
};

/**
 * @brief Kokeshi avatar model
 */
struct KokeshiModel {
    u8 pad_0x0[0x10];          // at 0x0
    u16 mID;                   // at 0x10
    u8 pad_0x12[0x8A];         // at 0x12
    u32 mFlags9C;              // at 0x9C
    u8 pad_0xA0[0x4];          // at 0xA0
    KokeshiMaterial* mpMatA4;  // at 0xA4
    KokeshiMaterial* mpMatA8;  // at 0xA8
};

/**
 * @brief Sports menu Kokeshi avatar manager
 */
struct RPSysMenuKokeshiMgr {
    u8 pad_0x0[0x48];   // at 0x0
    u8 mField48;        // at 0x48
    u8 pad_0x49[3];     // at 0x49
    u32 mAlpha;         // at 0x4C
    u8 pad_0x50[3];     // at 0x50
    u8 mCount[6];       // at 0x53
    u8 pad_0x59[7];     // at 0x59
    f32 mField60;       // at 0x60
    f32 mField64;       // at 0x64
    RPGrpCamera* mpCamera;  // at 0x68
    struct {
        u32* mpFirst;  // at 0x0
        u32* mpSecond; // at 0x4
    } mArrays[6];      // at 0x6C
    u8** mModels[6];   // at 0x9C
};

extern "C" void fn_801D8F84(void* pHead);
extern "C" void fn_801D95E0(RPSysMenuKokeshiMgr* pThis, int entryCount);

/**
 * @brief Resets every model and the camera of this menu
 *
 * @param pThis Menu
 */
extern "C" void fn_801D9D44(RPSysMenuKokeshiMgr* pThis) {
    pThis->mField48 = 0;
    pThis->mAlpha = 0;
    pThis->mField60 = -2.0f;
    pThis->mField64 = 14.0f;

    nw4r::math::VEC3 pos(0.0f, 0.0f, 50.0f);
    pThis->mpCamera->mPosition = pos;

    for (int source = 0; source < 6; source++) {
        for (int i = 0; i < pThis->mCount[source]; i++) {
            KokeshiModel* pModel = (KokeshiModel*)pThis->mModels[source][i];

            fn_801D8F84(pModel);
            pModel->mpMatA4->mFlags &= ~1;
            pModel->mpMatA8->mFlags &= ~1;
            pThis->mArrays[source].mpFirst[i] = 0;
            pThis->mArrays[source].mpSecond[i] = 0;
        }
    }

    fn_801D95E0(pThis, 0);
}
