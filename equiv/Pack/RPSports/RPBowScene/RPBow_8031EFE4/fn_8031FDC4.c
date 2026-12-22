// Behaviour-equivalent tier: reset of the NPC lane data holder to its initial state.
// Clean C for one function of RPBow_8031EFE4; not a match, not linked.
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <string.h>

// Functions defined in other units
extern "C" void fn_80320830(Bowling::NpcLaneDataHolder* pObj, int arg1, int arg2);

extern "C" void fn_8031FDC4(Bowling::NpcLaneDataHolder* pObj, int arg0, int arg1) {
    memset(&pObj->subData, 0, sizeof(Bowling::SubNpcLaneData));
    pObj->vec_0x0C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->subData.field_0x14 = 20.0f;
    pObj->subData.field_0x0 = 0;
    pObj->subData.counter_0x4 = -1;
    pObj->field_0xAC = 0;
    pObj->field_0xAE = 0;
    pObj->field_0xB0 = 0.0f;
    pObj->field_0xB4 = 0.0f;
    pObj->field_0xB8 = 0;
    pObj->field_0xBA = 0;
    pObj->field_0xBC = 0.0f;
    pObj->field_0xC0 = 0.0f;
    pObj->field_0xC8 = 0.0f;
    pObj->field_0xC4 = 0.0f;

    int mode = 5;
    if (arg0 != 0) {
        mode = 4;
    }
    fn_80320830(pObj, 3, mode);

    pObj->field_0xC8 = 1.0f;
    pObj->field_0xC4 = 1.0f;
    pObj->vec_0xDC = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->subData.flag_0x55 = arg1;
}
