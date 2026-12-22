// Behaviour-equivalent tier: the title background's scaled stat for a physical event, as the unit's own C writes it.
#include <types.h>

#include <Pack/RPKernel.h>

// Declarations of data defined in this unit
extern "C" void* lbl_804BF708;

// Declarations of data defined in other units
extern "C" f32 lbl_8038A490[5][3];

// Declarations of functions defined in this unit
extern "C" s32 fn_80208744(s32 arg0, s32 arg1);

// Declarations of functions defined in other units
extern "C" void fn_801E73BC(void* pObj, u32* pValueA, u32* pValueB, u32 slot);
extern "C" u16 fn_801E73D8(void* pObj, u32 index);

/**
 * @brief Gets the first player's scaled stat for a physical event
 *
 * @param arg Physical event index
 */
extern "C" s32 fn_802091B0(s32 arg) {
    u32 valueA;
    u32 valueB;
    void* pObj = lbl_804BF708;

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        if (arg == fn_80208744(valueA, valueB)) {
            u32 a = valueA;
            u32 b = valueB;
            u16 stat = fn_801E73D8(pObj, i);
            s32 value = (s32)((f32)stat * lbl_8038A490[a][b]);

            if ((u16)value > 1000) {
                return 1000;
            }
            return value;
        }
    }
    return 0;
}
