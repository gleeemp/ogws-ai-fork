#include <types.h>
#include <MetroTRK/gamedev/MWCriticalSection_gc.h>

//! Debugger driver interface (gamedev build)
void DBInitComm(void);
void DBInitInterrupts(void);
u32 DBQueryData(void);
BOOL DBRead(void* dst, u32 size);
BOOL DBWrite(const void* src, u32 size);
void DBOpen(void);
void DBClose(void);

typedef struct CircleBuffer {
    u8* readPtr;        // at 0x0
    u8* writePtr;       // at 0x4
    u8* buffer;         // at 0x8
    u32 length;         // at 0xC
    u32 readAvailable;  // at 0x10
    u32 writeAvailable; // at 0x14
    MWCriticalSection criticalSection; // at 0x18
} CircleBuffer;

void CircleBufferInitialize(CircleBuffer* buffer, u8* data, u32 length);
int CircleBufferWriteBytes(CircleBuffer* buffer, u8* src, u32 count);
int CircleBufferReadBytes(CircleBuffer* buffer, u8* dst, u32 count);
u32 CBGetBytesAvailableForRead(CircleBuffer* buffer);

static u8 gRecvBuf[0x500];
static CircleBuffer gRecvCB;
static s32 gIsInitialized;

s32 gdev_cc_initinterrupts(void) {
    DBInitInterrupts();
    return 0;
}

s32 gdev_cc_peek(void) {
    u8 buf[0x500];
    s32 size;

    size = DBQueryData();
    if (size <= 0) {
        return 0;
    }
    if (DBRead(buf, size) == 0) {
        CircleBufferWriteBytes(&gRecvCB, buf, size);
    } else {
        return -0x2719;
    }
    return size;
}

s32 gdev_cc_post_stop(void) {
    DBOpen();
    return 0;
}

s32 gdev_cc_pre_continue(void) {
    DBClose();
    return 0;
}

s32 gdev_cc_write(const u8* src, s32 count) {
    s32 written;

    if (!gIsInitialized) {
        return -0x2711;
    }
    while (count > 0) {
        written = DBWrite(src, count);
        if (written == 0) {
            break;
        }
        src += written;
        count -= written;
    }
    return 0;
}

s32 gdev_cc_read(u8* dst, s32 count) {
    u8 buf[0x500];
    u32 result = 0;
    s32 size;

    if (!gIsInitialized) {
        return -0x2711;
    }
    while (CBGetBytesAvailableForRead(&gRecvCB) < (u32)count) {
        result = 0;
        size = DBQueryData();
        if (size != 0) {
            result = DBRead(buf, count);
            if (result == 0) {
                CircleBufferWriteBytes(&gRecvCB, buf, size);
            }
        }
    }
    if (result == 0) {
        CircleBufferReadBytes(&gRecvCB, dst, count);
    }
    return result;
}

s32 gdev_cc_close(void) {
    return 0;
}

s32 gdev_cc_open(void) {
    if (gIsInitialized) {
        return -0x2715;
    }
    gIsInitialized = 1;
    return 0;
}

s32 gdev_cc_shutdown(void) {
    return 0;
}

s32 gdev_cc_initialize(void) {
    DBInitComm();
    CircleBufferInitialize(&gRecvCB, gRecvBuf, 0x500);
    return 0;
}

void OutputData(u8* data, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
    }
}
