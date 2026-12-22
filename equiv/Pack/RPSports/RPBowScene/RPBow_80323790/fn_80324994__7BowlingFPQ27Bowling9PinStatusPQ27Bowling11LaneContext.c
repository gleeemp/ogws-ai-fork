// Behaviour-equivalent tier: the lane's pin status is rebuilt from its pin bodies. Every
// pin is marked standing, then each pin whose active flag is set and whose unk flag is clear
// is marked down-to-standing in the status bitmask, after the status is cleared and sized
// to the lane's pin count. Nothing is done when the lane's 0x1FFC word is nonzero.
#include <types.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

// Helpers of this unit (see RPBow_80323790.cpp)
extern "C" u8* fn_80324AC0(u8* p);
extern "C" void fn_80324AA8(Bowling::PinStatus* pStatus);
extern "C" void fn_80324AA0(Bowling::PinStatus* pStatus, u32 value);
extern "C" void fn_80324A54(s32* p, s32 i);
extern "C" s32 fn_803248F0(u8* p);
extern "C" s32 fn_8032498C(u8* p);

extern "C" void fn_80324994__7BowlingFPQ27Bowling9PinStatusPQ27Bowling11LaneContext(
    Bowling::PinStatus* pStatus, Bowling::LaneContext* pLane) {
    fn_80324AC0((u8*)pStatus);
    fn_80324AA8(pStatus);
    fn_80324AA0(pStatus, pLane->pinCount);

    if (*(u32*)((u8*)pLane + 0x1FFC) != 0) {
        return;
    }

    for (s32 i = 0; i < pLane->pinCount; i++) {
        Bowling::PinPhysicsBody* pBody = pLane->pPinManager->pPinBodies[i];
        if (fn_803248F0((u8*)pBody) != 0 && fn_8032498C((u8*)pBody) == 0) {
            fn_80324A54((s32*)pStatus, i);
        }
    }
}
