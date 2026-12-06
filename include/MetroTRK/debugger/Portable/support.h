#ifndef METROTRK_DEBUGGER_PORTABLE_SUPPORT_H
#define METROTRK_DEBUGGER_PORTABLE_SUPPORT_H
#include <types.h>

#include <MetroTRK/debugger/Portable/dserror.h>
#include <MetroTRK/debugger/Portable/msgbuf.h>
#ifdef __cplusplus
extern "C" {
#endif

DSError TRKRequestSend(TRKMessageBuffer* msgBuf, int* bufferId, u32 p1, u32 p2, int p3);

DSError HandleOpenFileSupportRequest(const char* path, u8 mode, u32* handle, int* ioResult);
DSError HandleCloseFileSupportRequest(u32 fileID, int* ioResult);
DSError HandlePositionFileSupportRequest(u32 fileID, u32* position, u8 whence, int* ioResult);
DSError TRKSuppAccessFile(u32 fileID, u8* data, size_t* count, int* ioResult, BOOL read, int write);

#ifdef __cplusplus
}
#endif
#endif
