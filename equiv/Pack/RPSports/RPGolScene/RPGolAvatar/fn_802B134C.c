// Behaviour-equivalent tier: starts the two system sound effects 0x1B and 0x1C and, when each starts,
// sends it to the player's remote (bit of the sound's player index); written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <nw4r/snd.h>

//! Sound object, as seen by this unit
struct Unk802B1290Sound {
    void** pVtbl;    // at 0x0
    u8 pad_04[0x80]; // at 0x4
    s32 unk84;       // at 0x84 (player index, selects the remote bit)
};

//! Global sound data, as seen by this unit
struct Unk802B1290Data {
    u8 pad_000[0x334];        // at 0x0
    Unk802B1290Sound* pSound; // at 0x334
};

extern Unk802B1290Data* lbl_804BF8D0;

/**
 * @brief Attempts to start a system sound effect and send it to the remote
 *
 * @param id Sound id
 */
static void StartSystemSeWithRemote(u32 id) {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    Unk802B1290Sound* pSound = lbl_804BF8D0->pSound;
    // the system sound handle is private in RPSndAudioMgr; it is at 0x928
    u8* pHandle = (u8*)pMgr + 0x928;

    if (((RPSndAudioMgrVt*)pMgr)->V44(pHandle, id)) {
        pMgr->setRemote(1 << pSound->unk84);
    }
}

/**
 * @brief Starts the two system sound effects of this unit on the remote
 */
extern "C" void fn_802B134C() {
    StartSystemSeWithRemote(0x1B);
    StartSystemSeWithRemote(0x1C);
}
