// Behaviour-equivalent tier: plays the two system sound effects of the sports
// demo, each one routed to a set of remote players.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Extern Functions
extern "C" s32 fn_801F93C4(void* pObj, int index);
extern "C" s32 fn_801F93FC(void* pObj);

// Extern Data
extern "C" void* lbl_804BF740;
extern "C" const char lbl_80387978[];

/**
 * @brief Plays the first demo sound on the player's remote, then the second one
 * on every remote
 */
extern "C" void fn_801EE3C8() {
    s32 player = fn_801F93C4(lbl_804BF740, fn_801F93FC(lbl_804BF740));

    const char* pName = lbl_80387978 + 0x2D;
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 id = pMgr->changeNameToIdRP(pName);
    if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
        pMgr->setRemote(1u << player);
    }

    pName = lbl_80387978 + 0x42;
    pMgr = RPSndAudioMgr::instance();
    id = pMgr->changeNameToIdRP(pName);
    if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
        pMgr->setRemote(0xF);
    }
}
