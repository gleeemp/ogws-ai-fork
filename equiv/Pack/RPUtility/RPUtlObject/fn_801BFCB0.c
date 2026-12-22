// Behaviour-equivalent tier: a default object state copied field by field into
// the global object state (retail's 20-instruction load-everything, store-
// everything body is a plain struct assignment source).
#include <Pack/RPUtility.h>

//! Default object state
struct RPUtlObjectDefault {
    u32 mWord0; // at 0x0
    u32 mWord1; // at 0x4
    u32 mWord2; // at 0x8
    u32 mWord3; // at 0xC
    u8 mByte10; // at 0x10
    u8 mByte11; // at 0x11
    u8 mByte12; // at 0x12
    u8 mByte13; // at 0x13
    u8 mByte14; // at 0x14
};

//! Global object state
extern RPUtlObjectDefault lbl_804A4830;

extern "C" void fn_801BFCB0(RPUtlObjectDefault* pDefault) {
    RPUtlObjectDefault* pState = &lbl_804A4830;

    pState->mWord0 = pDefault->mWord0;
    pState->mWord1 = pDefault->mWord1;
    pState->mWord2 = pDefault->mWord2;
    pState->mWord3 = pDefault->mWord3;
    pState->mByte10 = pDefault->mByte10;
    pState->mByte11 = pDefault->mByte11;
    pState->mByte12 = pDefault->mByte12;
    pState->mByte13 = pDefault->mByte13;
    pState->mByte14 = pDefault->mByte14;
}
