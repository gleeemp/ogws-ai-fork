#include <string.h>
#include <MetroTRK/gamedev/MWCriticalSection_gc.h>

typedef struct CircleBuffer {
    u8* readPtr;        // at 0x0
    u8* writePtr;       // at 0x4
    u8* buffer;         // at 0x8
    u32 length;         // at 0xC
    u32 readAvailable;  // at 0x10
    u32 writeAvailable; // at 0x14
    MWCriticalSection criticalSection; // at 0x18
} CircleBuffer;

u32 CBGetBytesAvailableForRead(CircleBuffer* buffer) {
    return buffer->readAvailable;
}

void CircleBufferInitialize(CircleBuffer* buffer, u8* data, u32 length) {
    buffer->buffer = data;
    buffer->length = length;
    buffer->readPtr = buffer->buffer;
    buffer->writePtr = buffer->buffer;
    buffer->readAvailable = 0;
    buffer->writeAvailable = buffer->length;
    MWInitializeCriticalSection(&buffer->criticalSection);
}

int CircleBufferWriteBytes(CircleBuffer* buffer, u8* src, u32 count) {
    u32 bytesToEnd;

    if (count > buffer->writeAvailable) {
        return -1;
    }

    MWEnterCriticalSection(&buffer->criticalSection);

    bytesToEnd = buffer->length - (buffer->writePtr - buffer->buffer);
    if (bytesToEnd >= count) {
        memcpy(buffer->writePtr, src, count);
        buffer->writePtr += count;
    } else {
        memcpy(buffer->writePtr, src, bytesToEnd);
        memcpy(buffer->buffer, src + bytesToEnd, count - bytesToEnd);
        buffer->writePtr = buffer->buffer + count - bytesToEnd;
    }

    if (buffer->length == (u32)(buffer->writePtr - buffer->buffer)) {
        buffer->writePtr = buffer->buffer;
    }

    buffer->writeAvailable -= count;
    buffer->readAvailable += count;
    MWExitCriticalSection(&buffer->criticalSection);
    return 0;
}

int CircleBufferReadBytes(CircleBuffer* buffer, u8* dst, u32 count) {
    u32 bytesToEnd;

    if (count > buffer->readAvailable) {
        return -1;
    }

    MWEnterCriticalSection(&buffer->criticalSection);

    bytesToEnd = buffer->length - (buffer->readPtr - buffer->buffer);
    if (count < bytesToEnd) {
        memcpy(dst, buffer->readPtr, count);
        buffer->readPtr += count;
    } else {
        memcpy(dst, buffer->readPtr, bytesToEnd);
        memcpy(dst + bytesToEnd, buffer->buffer, count - bytesToEnd);
        buffer->readPtr = buffer->buffer + count - bytesToEnd;
    }

    if (buffer->length == (u32)(buffer->readPtr - buffer->buffer)) {
        buffer->readPtr = buffer->buffer;
    }

    buffer->writeAvailable += count;
    buffer->readAvailable -= count;
    MWExitCriticalSection(&buffer->criticalSection);
    return 0;
}
