// Behaviour-equivalent tier: restarts the system fanfare cue when the object's step (in thirds) changes.
// Clean C for one function of RPSports_801FD328; not a match, not linked.
#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <nw4r/math.h>

// Extern Data
extern "C" const char lbl_80389028[];

/**
 * @brief Object operated on by this function (only the fields it touches)
 */
struct Unk801FD328 {
    u8 unk00[0x88];             // at 0x0
    s32 field88;                // at 0x88
    u8 unk8C[0x9A - 0x8C];      // at 0x8C
    u8 field9A;                 // at 0x9A
};

/**
 * @brief Plays the fanfare cue, unless fanfare is disabled and the cue is "BGM"
 *
 * @param pObj Object
 * @param arg1 Step of the caller
 * @param pos Position the caller passes; retail copies it and never reads it
 */
extern "C" void fn_801FDBC0(Unk801FD328* pObj, s32 arg1, nw4r::math::VEC2 pos) {
    (void)pos;

    // The two branches differ only in which cue name they pick
    const char* pName = lbl_80389028 +
                        ((pObj->field88 / 3 != arg1 / 3) ? 0x3D3 : 0x3EE);
    RPSndAudioMgr* pMgr = RP_GET_INSTANCE(RPSndAudioMgr);

    if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
          pName[9] == 'M')) {
        ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928, pName);
    }

    pObj->field9A = 1;
}
