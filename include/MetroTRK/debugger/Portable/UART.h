#ifndef METROTRK_DEBUGGER_PORTABLE_UART_H
#define METROTRK_DEBUGGER_PORTABLE_UART_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    kUARTNoError = 0x0000,
} UARTError;

int TRKPollUART(void);
UARTError TRKReadUARTN(void* buf, unsigned long n);

#ifdef __cplusplus
}
#endif
#endif
