// Behaviour-equivalent tier: RPSysPlayerMgr::resetOldData, one of the functions the
// matching rounds left open. It puts every stored old-data entry back to its default
// (RPSysPlayerMgr.cpp):
//
//     for (int i = 0; i < OLD_DATA_LEN; i++) {
//         mpOldData[i].dataSource = -1;
//         mpOldData[i].index = -1;
//         for (int j = 0; j < RFL_CREATEID_LEN; j++) {
//             mpOldData[i].createID.data[j] = 0;
//         }
//         mpOldData[i].address.reset();
//     }
//
// Retail walks the ten 0x12-byte rows by a byte offset into the manager's mpOldData
// array (0x18) and clears the Mii create ID byte by byte, then resets the controller
// address at 0xC of each row through RPSysCoreAddress::reset.
#include <Pack/RPSystem/RPSysPlayerMgr.h>

#include <RVLFaceLib.h>

//! The controller address in each row (RPSysController.h).
extern "C" void reset__16RPSysCoreAddressFv(RPSysCoreAddress* pAddress);

namespace {

//! The manager's declared layout up to the old-data array (RPSysPlayerMgr.h).
struct RPSysPlayerMgrLayout {
    u32 unk0; // at 0x0, the vtable
    u32 unk4; // at 0x4
    s32 mPlayerNum; // at 0x8
    s32 mRemoteNum; // at 0xC
    u32 mFlags; // at 0x10
    RPSysPlayer* mpPlayers; // at 0x14
    RPSysPlayerOldData* mpOldData; // at 0x18
};

} // namespace

extern "C" void resetOldData__14RPSysPlayerMgrFv(RPSysPlayerMgr* pMgr);

void resetOldData__14RPSysPlayerMgrFv(RPSysPlayerMgr* pMgr) {
    RPSysPlayerOldData* pOldData =
        reinterpret_cast<RPSysPlayerMgrLayout*>(pMgr)->mpOldData;

    for (int i = 0; i < RPSysPlayerMgr::OLD_DATA_LEN; i++) {
        RPSysPlayerOldData* pEntry = &pOldData[i];

        pEntry->dataSource = -1;
        pEntry->index = -1;

        for (int j = 0; j < RFL_CREATEID_LEN; j++) {
            pEntry->createID.data[j] = 0;
        }

        reset__16RPSysCoreAddressFv(&pEntry->address);
    }
}
