#include <types.h>

#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>

// Declarations of functions in other units
extern "C" void __ct__18IRPSysHostIOSocketFv(void* p);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void fn_80327858(void* pLane, s32 arg1, s32 arg2, f32 x,
                            void* pLaneData);
extern "C" void fn_80315560();
extern "C" void fn_80315520();
extern "C" void fn_80315504();
extern "C" void fn_803154C4();

// Declarations of data in other units
extern void* lbl_803CA5F0[];
extern f32 gLaneXOffsets__7Bowling[];

/**
 * @brief Object allocated once per lane by fn_80330EBC
 *
 * Bowling::RPBowBase's 0x2080-byte layout. Its constructor is defined in RPBow_80313028.cpp, so
 * this unit cannot inline it and builds the object here instead.
 */
// fabricated: a second spelling of Bowling::RPBowBase, for this unit's build order
struct UnkLaneBase {
    u8 pad_00[0x20];      // at 0x0
    u8 arr_20[0xD98];     // at 0x20
    u8 arr_DB8[0xF78];    // at 0xDB8
    u8 pad_1D30[0x258];   // at 0x1D30
    f32 field_1F88;      // at 0x1F88
    f32 field_1F8C;      // at 0x1F8C
    f32 field_1F90;      // at 0x1F90
    f32 field_1F94;      // at 0x1F94
    u8 pad_1F98[0x68];    // at 0x1F98
    s32 field_2000;      // at 0x2000
    s32 field_2004;      // at 0x2004
    s32 field_2008;      // at 0x2008
    s32 field_200C;      // at 0x200C
    s32 field_2010;      // at 0x2010
};

//! @brief Allocates one lane and runs what its constructor does
static inline UnkLaneBase* NewLane() {
    UnkLaneBase* pLane = (UnkLaneBase*)::operator new(0x2080);

    if (pLane != NULL) {
        __ct__18IRPSysHostIOSocketFv(pLane);
        *(void**)pLane = lbl_803CA5F0;
        __construct_array(pLane->arr_20, (void*)fn_80315560,
                          (void*)fn_80315520, 0xE8, 0xF);
        __construct_array(pLane->arr_DB8, (void*)fn_80315504,
                          (void*)fn_803154C4, 0x108, 0xF);
        pLane->field_1F88 = 1.1920929e-7f;
        pLane->field_1F8C = 1.1920929e-7f;
        pLane->field_1F90 = 0.0f;
        pLane->field_1F94 = 0.0f;
        pLane->field_200C = -1;
        pLane->field_2008 = -1;
        pLane->field_2004 = -1;
        pLane->field_2000 = -1;
        pLane->field_2010 = 10;
    }

    return pLane;
}

/**
 * @brief Builds the seven lanes of a bowling game and hands each its own data
 *
 * @param pThis The game's lane manager; its lane pointers start at 0x4
 * @param pData The scene object the per-lane data is read from
 */
// TODO(fork): the lane pointers are written through an untyped array at pThis + 0x4 because
// Bowling::RPBowGlobalLaneManager::pLanes holds LaneContext*, while the object built here is only
// its Bowling::RPBowBase base.
// 0x80330EBC
extern "C" void fn_80330EBC(void* pThis, Unk803CA2A8* pData) {
    for (s32 i = 0; i < 7; i++) {
        UnkLaneBase* pLane = NewLane();
        ((UnkLaneBase**)pThis)[i + 1] = pLane;
        fn_80327858(pLane, 0, 10, gLaneXOffsets__7Bowling[i], pData->pUnk_0xA4[i]);
    }
}
