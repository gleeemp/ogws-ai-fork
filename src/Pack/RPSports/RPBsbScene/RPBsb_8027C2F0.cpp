#include <types.h>

/**
 * @brief Does nothing
 */
extern "C" void fn_8027C6C4() {}

// Extern Data
extern u8 lbl_8038D458[];

// Extern Functions
extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pPane);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);

/**
 * @brief Binds the panes of this scene's layout
 */
extern "C" void fn_8027C2F0(u8* pThis) {
    fn_801C43D0(pThis, 7, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x190));
    fn_801C43D0(pThis, 8, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x19E));
    fn_801C43D0(pThis, 9, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x1AC));
    fn_801C43D0(pThis, 0, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x10A));
    fn_801C43D0(pThis, 1, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x116));
    fn_801C43D0(pThis, 2, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x122));
    fn_801C43D0(pThis, 3, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x12E));
    fn_801C43D0(pThis, 4, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x13A));
    fn_801C43D0(pThis, 5, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x146));
    fn_801C43D0(pThis, 6, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x152));
    fn_801C43D0(pThis, 0x10, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x1EC));
    fn_801C43D0(pThis, 0x11, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x1F7));
    fn_801C43D0(pThis, 0xA, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x202));
    fn_801C43D0(pThis, 0xB, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x20B));
    fn_801C43D0(pThis, 0xC, findTextBox__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x214));
    fn_801C43D0(pThis, 0xD, findTextBox__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x21B));
    fn_801C43D0(pThis, 0xE, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)&lbl_8038D458[0x202]));
    fn_801C43D0(pThis, 0xF, findPane__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)&lbl_8038D458[0x20B]));
    fn_801C43D0(pThis, 0x12, findTextBox__11RPSysLayoutFPCc(*(void**)(pThis + 0x18), (const char*)lbl_8038D458 + 0x222));
}
