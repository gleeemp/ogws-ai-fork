#ifndef METROTRK_DEBUGGER_PROCESSOR_TARGIMPL_H
#define METROTRK_DEBUGGER_PROCESSOR_TARGIMPL_H
#include <types.h>

#include <MetroTRK/debugger/Portable/dserror.h>
#include <MetroTRK/debugger/Portable/msgbuf.h>
#include <MetroTRK/debugger/Portable/nubevent.h>
#ifdef __cplusplus
extern "C" {
#endif

void TRKSwapAndGo(void);
void TRKTargetSetStopped(BOOL stopped);
BOOL TRKTargetStopped(void);
DSError TRKTargetInterrupt(TRKEvent* event);
int TRKTargetContinue(void);
DSError TRKTargetSupportRequest(void);
DSError TRKTargetAddStopInfo(TRKMessageBuffer* buffer);
void TRKTargetAddExceptionInfo(TRKMessageBuffer* buffer);
void TRKTargetSetInputPendingPtr(u8* ptr);

#ifdef __cplusplus
}
#endif
#endif
