#include <MetroTRK.h>
#include <MetroTRK/debugger/Portable/msg.h>
#include <MetroTRK/debugger/Portable/support.h>

int TRKTestForPacket(void);
DSError TRKProcessInput(int packetSize);
void OutputData(u8* data, s32 count);
int TRK_strlen(const char* str);

typedef enum {
    kDSMessageReplyACK = 0x80,
} TRKMessageCommandID;

typedef struct CommandReply {
    u32 length;   // at 0x0
    u8 commandID; // at 0x4
    u8 _05[3];    // at 0x5
    union {
        u8 b;
        u32 w;
    } r8;    // at 0x8
    union {
        u16 h;
        u32 w;
    } rC;    // at 0xC
    u8 r10;  // at 0x10
    u8 _11[0x2F];
} CommandReply; // size 0x40

DSError HandlePositionFileSupportRequest(u32 fileID, u32* position, u8 whence,
                                         int* ioResult) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKMessageBuffer* buffer;
    TRKMessageBuffer* replyBuffer;
    CommandReply reply;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = 0xD4;
    reply.length = 0x40;
    reply.r8.w = fileID;
    reply.rC.w = *position;
    reply.r10 = whence;

    error = TRKGetFreeBuffer(&bufferId, &buffer);

    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer, (u8*)&reply, 0x40);
    }

    if (error == kNoError) {
        *ioResult = 0;
        *position = -1;
        error = TRKRequestSend(buffer, &replyBufferId, 3, 3, 0);

        if (error == kNoError) {
            replyBuffer = TRKGetBuffer(replyBufferId);
            if (replyBuffer != NULL) {
                *ioResult = *(u32*)(replyBuffer->data + 0x10);
                *position = *(u32*)(replyBuffer->data + 0x18);
            }
        }

        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError HandleCloseFileSupportRequest(u32 fileID, int* ioResult) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKMessageBuffer* buffer;
    TRKMessageBuffer* replyBuffer;
    CommandReply reply;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = 0xD3;
    reply.length = 0x40;
    reply.r8.w = fileID;

    error = TRKGetFreeBuffer(&bufferId, &buffer);

    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer, (u8*)&reply, 0x40);
    }

    if (error == kNoError) {
        *ioResult = 0;
        error = TRKRequestSend(buffer, &replyBufferId, 3, 3, 0);

        if (error == kNoError) {
            replyBuffer = TRKGetBuffer(replyBufferId);
        }

        if (error == kNoError) {
            *ioResult = *(u32*)(replyBuffer->data + 0x10);
        }

        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError HandleOpenFileSupportRequest(const char* path, u8 mode, u32* handle,
                                     int* ioResult) {
    DSError error;
    int replyBufferId;
    int bufferId;
    TRKMessageBuffer* buffer;
    TRKMessageBuffer* replyBuffer;
    CommandReply reply;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    *handle = 0;
    reply.commandID = 0xD2;
    reply.length = TRK_strlen(path) + 0x41;
    reply.r8.b = mode;
    reply.rC.h = TRK_strlen(path) + 1;

    TRKGetFreeBuffer(&bufferId, &buffer);
    error = TRKAppendBuffer_ui8(buffer, (u8*)&reply, 0x40);

    if (error == kNoError) {
        error = TRKAppendBuffer_ui8(buffer, (u8*)path, TRK_strlen(path) + 1);
    }

    if (error == kNoError) {
        *ioResult = 0;
        error = TRKRequestSend(buffer, &replyBufferId, 7, 3, 0);

        if (error == kNoError) {
            replyBuffer = TRKGetBuffer(replyBufferId);
        }

        *ioResult = *(u32*)(replyBuffer->data + 0x10);
        *handle = *(u32*)(replyBuffer->data + 0x8);
        TRKReleaseBuffer(replyBufferId);
    }

    TRKReleaseBuffer(bufferId);
    return error;
}

DSError TRKRequestSend(TRKMessageBuffer* msgBuf, int* bufferId, u32 p1, u32 p2,
                       int p3) {
    DSError error;
    int bufferId2;
    TRKMessageBuffer* buffer;
    u32 timer;
    int tries;
    int msgCmd;
    int msgError;
    BOOL badReply;

    error = kNoError;
    badReply = TRUE;
    *bufferId = -1;

    for (tries = p2 + 1; tries != 0 && *bufferId == -1 && error == kNoError;
         tries--) {
        error = TRKMessageSend(msgBuf);

        if (error == kNoError) {
            if (p3) {
                timer = 0;
            }

            while (TRUE) {
                do {
                    *bufferId = TRKTestForPacket();
                    if (*bufferId != -1) {
                        break;
                    }
                } while (p3 == 0 || ++timer < 79999980);

                if (*bufferId == -1) {
                    break;
                }

                badReply = FALSE;

                buffer = TRKGetBuffer(*bufferId);
                TRKSetBufferPosition(buffer, 0);
                OutputData(&buffer->data[0], buffer->size);
                msgCmd = buffer->data[4];

                if ((u32)msgCmd >= kDSMessageReplyACK) {
                    break;
                }

                TRKProcessInput(*bufferId);
                *bufferId = -1;
            }

            if (*bufferId != -1) {
                if (buffer->size < 0x40) {
                    badReply = TRUE;
                }

                if (error == kNoError && !badReply) {
                    msgError = buffer->data[8];
                }

                if (error == kNoError && !badReply) {
                    if (msgCmd != kDSMessageReplyACK || msgError != 0) {
                        badReply = TRUE;
                    }
                }

                if (error != kNoError || badReply) {
                    TRKReleaseBuffer(*bufferId);
                    *bufferId = -1;
                }
            }
        }
    }

    if (*bufferId == -1) {
        error = (DSError)0x800;
    }

    return error;
}

DSError TRKSuppAccessFile(u32 fileID, u8* data, size_t* count, int* ioResult,
                          BOOL needReply, int read) {
    DSError error;
    int replyBufferId;
    TRKMessageBuffer* replyBuffer;
    u32 length;
    int bufferId;
    TRKMessageBuffer* buffer;
    u32 done;
    u8 replyIOResult;
    u32 replyLength;
    BOOL exit;
    CommandReply reply;

    if (data == NULL || *count == 0) {
        return (DSError)2;
    }

    exit = FALSE;
    *ioResult = 0;
    done = 0;
    error = kNoError;

    while (!exit && done < *count && error == kNoError && *ioResult == 0) {
        TRK_memset(&reply, 0, sizeof(CommandReply));

        if (*count - done <= 0x800) {
            length = *count - done;
        } else {
            length = 0x800;
        }

        if (read) {
            reply.commandID = 0xD1;
        } else {
            reply.commandID = 0xD0;
        }

        if (read) {
            reply.length = 0x40;
        } else {
            reply.length = length + 0x40;
        }

        reply.r8.w = fileID;
        reply.rC.h = length;

        TRKGetFreeBuffer(&bufferId, &buffer);
        error = TRKAppendBuffer_ui8(buffer, (u8*)&reply, 0x40);

        if (!read && error == kNoError) {
            error = TRKAppendBuffer_ui8(buffer, data + done, length);
        }

        if (error == kNoError) {
            if (needReply) {
                BOOL b = read && fileID == 0;

                error = TRKRequestSend(buffer, &replyBufferId, 5, 3, !b);

                if (error == kNoError) {
                    replyBuffer = TRKGetBuffer(replyBufferId);
                }

                replyIOResult = *(u32*)(replyBuffer->data + 0x10);
                replyLength = *(u16*)(replyBuffer->data + 0x14);

                if (read && error == kNoError && replyLength <= length) {
                    TRKSetBufferPosition(replyBuffer, 0x40);
                    error = TRKReadBuffer_ui8(replyBuffer, data + done,
                                              replyLength);

                    if (error == kMsgReadOverflow) {
                        error = kNoError;
                    }
                }

                if (replyLength != length) {
                    length = replyLength;
                    exit = TRUE;
                }

                *ioResult = replyIOResult;
                TRKReleaseBuffer(replyBufferId);
            } else {
                error = TRKMessageSend(buffer);
            }
        }

        TRKReleaseBuffer(bufferId);
        done += length;
    }

    *count = done;
    return error;
}
