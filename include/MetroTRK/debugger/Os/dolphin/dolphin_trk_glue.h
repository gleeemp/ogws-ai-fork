#ifndef METROTRK_DEBUGGER_OS_DOLPHIN_DOLPHIN_TRK_GLUE_H
#define METROTRK_DEBUGGER_OS_DOLPHIN_DOLPHIN_TRK_GLUE_H
#include <types.h>

#include <MetroTRK/debugger/Portable/UART.h>
#include <MetroTRK/debugger/Portable/dserror.h>
#ifdef __cplusplus
extern "C" {
#endif

UARTError TRKWriteUARTN(const void* src, size_t n);

DSError TRKInitializeIntDrivenUART(u32 baud, u8 chan, u8 flags, u8** pending);

void InitializeProgramEndTrap(void);
void TRK_board_display(const char* msg);

BOOL ReserveEXI2Port(void);
BOOL UnreserveEXI2Port(void);

#ifdef __cplusplus
}
#endif
#endif
