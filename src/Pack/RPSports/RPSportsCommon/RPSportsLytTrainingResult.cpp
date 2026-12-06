#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_801F1CF0(void* pObj);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void* __ct__11RPSysEffectFPCcUlUl(void* pMem, const char* pName,
                                             u32 arg1, u32 arg2);

// Declarations of data defined in other units
extern "C" u8 lbl_803C3188[];
extern "C" const char lbl_8038969C[];

/**
 * @brief Effect owned by fn_80201194, as seen by this unit
 */
struct Unk80201194Effect {
    // total size: 0x264
    u8 pad_00[0x34];            // offset 0x0, size 0x34
    void* pEffect;              // offset 0x34, size 0x4
    void* pOwner;               // offset 0x38, size 0x4
    s32 index;                  // offset 0x3C, size 0x4
    u8 pad_40[0x264 - 0x40];    // offset 0x40, size 0x224
};

/**
 * @brief Object constructed by fn_80201194
 */
struct Unk80201194 {
    // total size: 0x80
    u8* pVtbl;                         // offset 0x0, size 0x4
    u8 pad_04[0x6C - 0x4];             // offset 0x4, size 0x68
    s32 field_0x6C;                    // offset 0x6C, size 0x4
    Unk80201194Effect* effects[4];     // offset 0x70, size 0x10
};

/**
 * @brief Creates the effects of this training result layout
 *
 * @param pObj Object to initialize
 * @return Initialized object
 */
extern "C" Unk80201194* fn_80201194(Unk80201194* pObj) {
    fn_801F1CF0(pObj);

    pObj->pVtbl = lbl_803C3188;
    pObj->field_0x6C = 0;

    for (s32 i = 3; i >= 0; i--) {
        Unk80201194Effect* pEffect =
            static_cast<Unk80201194Effect*>(__nw__FUl(0x264));

        if (pEffect != NULL) {
            fn_80206AE8(reinterpret_cast<u8*>(pEffect) + 0x40);
            pEffect->pOwner = pObj;
            pEffect->index = i;

            void* pRPSysEffect = __nw__FUl(0x80);
            if (pRPSysEffect != NULL) {
                pRPSysEffect = __ct__11RPSysEffectFPCcUlUl(
                    pRPSysEffect, &lbl_8038969C[0x27D], 0, 0);
            }

            pEffect->pEffect = pRPSysEffect;
        }

        pObj->effects[i] = pEffect;
    }

    return pObj;
}
