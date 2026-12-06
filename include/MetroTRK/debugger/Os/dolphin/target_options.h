#ifndef METROTRK_DEBUGGER_OS_DOLPHIN_TARGET_OPTIONS_H
#define METROTRK_DEBUGGER_OS_DOLPHIN_TARGET_OPTIONS_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

extern u8 bUseSerialIO;

u8 GetUseSerialIO(void);
void SetUseSerialIO(u8 use);

#ifdef __cplusplus
}
#endif
#endif
