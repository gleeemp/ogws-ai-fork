#ifndef METROTRK_DEBUGGER_PROCESSOR_TARGSUPP_H
#define METROTRK_DEBUGGER_PROCESSOR_TARGSUPP_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    kFileIOWrite = 0xD0,
    kFileIORead = 0xD1,
} TRKFileIOCmd;

u8 TRKAccessFile(TRKFileIOCmd cmd, u8 mode, u32* count, u8* buffer);
u32 TRKOpenFile(u32, u32, u32*, u8*);
u32 TRKCloseFile(u32, u32);
u32 TRKPositionFile(u32, u32, u32*, u8*);

#ifdef __cplusplus
}
#endif
#endif
