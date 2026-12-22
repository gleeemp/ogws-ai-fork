#include <MetroTRK.h>
#include <MetroTRK/debugger/Processor/targimpl.h>
#include <MetroTRK/debugger/Portable/mem_TRK.h>
#include <MetroTRK/debugger/Portable/support.h>
#include <string.h>

typedef struct memRange {
    u8* start;
    u8* end;
    BOOL readable;
    BOOL writeable;
} memRange;

const memRange gTRKMemMap[1] = {{(u8*)0, (u8*)-1, TRUE, TRUE}};

typedef struct StopInfo_PPC {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
} StopInfo_PPC;

typedef struct TRKExceptionStatus {
    StopInfo_PPC exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;

typedef struct TRKStepStatus {
    BOOL active;      // at 0x0
    int type;         // at 0x4
    u32 count;        // at 0x8
    u32 rangeStart;   // at 0xC
    u32 rangeEnd;     // at 0x10
} TRKStepStatus;

static u16 TRK_saved_exceptionID = 0;
TRKState gTRKState;
ProcessorState_PPC gTRKCPUState;
Default_PPC gTRKSaveState;
ProcessorRestoreFlags_PPC gTRKRestoreFlags = {FALSE, FALSE};
static TRKExceptionStatus gTRKExceptionStatus = {{0, 0, 0}, TRUE, 0};
TRKStepStatus gTRKStepStatus = {FALSE, 0, 0, 0, 0};

u32 TRKTargetTranslate(u32 addr);
void TRK_flush_cache(u32 addr, int len);
void TRK_ppc_memcpy(void* dest, const void* src, int n, u32 destMsr, u32 srcMsr);

#define SPR_GQR0 912
#define SPR_HID2 920
#define SPR_FPECR 1022

// Instruction macros
#define INSTR_NOP 0x60000000
#define INSTR_BLR 0x4E800020
#define INSTR_PSQ_ST(psr, offset, rDest, w, gqr)                                 \
    (0xF0000000 | (psr << 21) | (rDest << 16) | (w << 15) | (gqr << 12) | offset)
#define INSTR_PSQ_L(psr, offset, rSrc, w, gqr)                                   \
    (0xE0000000 | (psr << 21) | (rSrc << 16) | (w << 15) | (gqr << 12) | offset)
#define INSTR_STW(rSrc, offset, rDest)                                           \
    (0x90000000 | (rSrc << 21) | (rDest << 16) | offset)
#define INSTR_LWZ(rDest, offset, rSrc)                                           \
    (0x80000000 | (rDest << 21) | (rSrc << 16) | offset)
#define INSTR_STFD(fprSrc, offset, rDest)                                        \
    (0xD8000000 | (fprSrc << 21) | (rDest << 16) | offset)
#define INSTR_LFD(fprDest, offset, rSrc)                                         \
    (0xC8000000 | (fprDest << 21) | (rSrc << 16) | offset)
#define INSTR_MFSPR(rDest, spr)                                                  \
    (0x7C000000 | (rDest << 21) | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x2A6)
#define INSTR_MTSPR(spr, rSrc)                                                   \
    (0x7C000000 | (rSrc << 21) | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x3A6)

void ReadFPSCR(register f64* data);
void WriteFPSCR(register f64* data);

typedef unsigned char u128[16];
u128 TRKvalue128_temp;

static inline DSError TRKPPCAccessSpecialReg(void* value, u32* access_func, BOOL read) {
    typedef void (*code_access_type)(void*, void*);
    code_access_type code_access;

    access_func[9] = INSTR_BLR;
    code_access = (code_access_type)access_func;
    TRK_flush_cache((u32)access_func, 0x28);
    (*code_access)(value, (void*)&TRKvalue128_temp);
    return 0;
}

static inline DSError TRKPPCAccessSPR(void* value, u32 spr_register_num, BOOL read) {
    u32 access_func[10] = {INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                           INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP};

    if (read) {
        access_func[0] = INSTR_MFSPR(4, spr_register_num);
        access_func[1] = INSTR_STW(4, 0, 3);
    } else {
        access_func[0] = INSTR_LWZ(4, 0, 3);
        access_func[1] = INSTR_MTSPR(spr_register_num, 4);
    }

    return TRKPPCAccessSpecialReg(value, access_func, read);
}

static inline DSError TRKPPCAccessPairedSingleRegister(void* srcDestPtr, u32 psr, BOOL read) {
    u32 access_func[10] = {INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP,
                           INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP};

    if (read) {
        access_func[0] = INSTR_PSQ_ST(psr, 0, 3, 0, 0);
    } else {
        access_func[0] = INSTR_PSQ_L(psr, 0, 3, 0, 0);
    }

    return TRKPPCAccessSpecialReg(srcDestPtr, access_func, read);
}

static inline DSError TRKPPCAccessFPRegister(void* srcDestPtr, u32 fpr, BOOL read) {
    DSError error = kNoError;
    u32 access_func[10] = {INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP, INSTR_NOP};

    if (fpr < 0x20) {
        if (read) {
            access_func[0] = INSTR_STFD(fpr, 0, 3);
        } else {
            access_func[0] = INSTR_LFD(fpr, 0, 3);
        }

        error = TRKPPCAccessSpecialReg(srcDestPtr, access_func, read);
    } else if (fpr == 0x20) {
        if (read) {
            ReadFPSCR(srcDestPtr);
        } else {
            WriteFPSCR(srcDestPtr);
        }

        *(u64*)srcDestPtr &= 0xFFFFFFFF;
    } else if (fpr == 0x21) {
        if (!read) {
            *(u32*)srcDestPtr = ((u32*)srcDestPtr)[1];
        }

        error = TRKPPCAccessSPR(srcDestPtr, SPR_FPECR, read);
        if (read) {
            *(u64*)srcDestPtr = *(u32*)srcDestPtr & 0xffffffffLL;
        }
    }

    return error;
}

typedef struct CommandReply {
    u32 _00;
    u8 commandID;
    u8 pad[3];
    u32 replyError;
    u32 _0C;
    u8 _10[0x30];
} CommandReply;

DSError TRKTargetReadInstruction(void* data, u32 start);
void TRKTargetSetStopped(BOOL stopped);
void TRKInterruptHandlerEnableInterrupts(void);
void TRKExceptionHandler(u16 exceptionID);
void TRKUARTInterruptHandler(void);
void TRKPostInterruptEvent(void);

DSError TRKValidMemory32(const void* addr, size_t length, int readWriteable) {
    DSError err = kInvalidMemory;
    const u8* start;
    const u8* end;
    s32 i;

    start = (const u8*)addr;
    end = ((const u8*)addr + (length - 1));

    if (end < start) {
        return kInvalidMemory;
    }

    for (i = 0; (i < (s32)(sizeof(gTRKMemMap) / sizeof(memRange))); i++) {
        if ((start <= (const u8*)gTRKMemMap[i].end) &&
            (end >= (const u8*)gTRKMemMap[i].start)) {
            if (((readWriteable == 0) && !gTRKMemMap[i].readable) ||
                ((readWriteable == 1) && !gTRKMemMap[i].writeable)) {
                err = kInvalidMemory;
            } else {
                err = kNoError;

                if (start < (const u8*)gTRKMemMap[i].start) {
                    err = TRKValidMemory32(
                        start, (u32)((const u8*)gTRKMemMap[i].start - start),
                        readWriteable);
                }

                if ((err == kNoError) && (end > (const u8*)gTRKMemMap[i].end)) {
                    err = TRKValidMemory32(
                        (const u8*)gTRKMemMap[i].end,
                        (u32)(end - (const u8*)gTRKMemMap[i].end),
                        readWriteable);
                }
            }

            break;
        }
    }

    return err;
}

DSError TRKTargetAccessMemory(void* data, u32 start, size_t* length,
                              int accessOptions, BOOL read) {
    DSError error;
    u32 uVar5;
    void* addr;
    u32 param4;
    TRKExceptionStatus tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    addr = (void*)TRKTargetTranslate(start);
    error = TRKValidMemory32(addr, *length, read == FALSE);

    if (error != kNoError) {
        *length = 0;
    } else {
        uVar5 = __TRK_get_MSR();
        param4 = uVar5 | (gTRKCPUState.Extended1.MSR & 0x10);

        if (read) {
            TRK_ppc_memcpy(data, addr, *length, uVar5, param4);
        } else {
            TRK_ppc_memcpy(addr, data, *length, param4, uVar5);
            TRK_flush_cache((u32)addr, *length);
            if ((void*)start != addr) {
                TRK_flush_cache(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = (DSError)0x702;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError TRKTargetReadInstruction(void* data, u32 start) {
    DSError error;
    size_t registersLength = 4;

    error = TRKTargetAccessMemory(data, start, &registersLength, 0, TRUE);

    if (error == kNoError && registersLength != 4) {
        error = kInvalidMemory;
    }

    return error;
}

DSError TRKTargetAccessDefault(u32 firstRegister, u32 lastRegister, TRKMessageBuffer* b,
                               size_t* registersLengthPtr, BOOL read) {
    DSError error;
    u32 count;
    unsigned int* data;
    TRKExceptionStatus tempExceptionStatus;

    if (lastRegister > 0x24) {
        return kInvalidRegister;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    data = (unsigned int*)gTRKCPUState.Default.GPR + firstRegister;
    count = (lastRegister - firstRegister) + 1;
    *registersLengthPtr = count * sizeof(u32);

    if (read) {
        error = TRKAppendBuffer_ui32(b, data, count);
    } else {
        error = TRKReadBuffer_ui32(b, data, count);
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = kCWDSException;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError TRKTargetAccessFP(u32 firstRegister, u32 lastRegister, TRKMessageBuffer* b, size_t* registersLengthPtr, BOOL read) {
    unsigned long long temp;
    DSError error;
    TRKExceptionStatus tempExceptionStatus;
    u32 current;

    if (lastRegister > 0x21) {
        return kInvalidRegister;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    __TRK_set_MSR(__TRK_get_MSR() | 0x2000);

    *registersLengthPtr = 0;
    error = kNoError;

    for (current = firstRegister; (current <= lastRegister) && (error == kNoError); current++, *registersLengthPtr += sizeof(f64)) {
        if (read) {
            TRKPPCAccessFPRegister(&temp, current, read);
            error = TRKAppendBuffer1_ui64(b, temp);
        } else {
            TRKReadBuffer1_ui64(b, &temp);
            error = TRKPPCAccessFPRegister(&temp, current, read);
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = kCWDSException;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError TRKTargetAccessExtended1(u32 firstRegister, u32 lastRegister, TRKMessageBuffer* b,
                                 size_t* registersLengthPtr, BOOL read) {
    TRKExceptionStatus tempExceptionStatus;
    DSError error;
    u32* data;
    int count;

    if (lastRegister > 0x60) {
        return kInvalidRegister;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    *registersLengthPtr = 0;

    if (firstRegister <= lastRegister) {
        data = (u32*)&gTRKCPUState.Extended1 + firstRegister;
        count = lastRegister - firstRegister + 1;
        *registersLengthPtr += count * sizeof(u32);

        if (read) {
            error = TRKAppendBuffer_ui32(b, (unsigned int*)data, count);
        } else {
            if (data <= &gTRKCPUState.Extended1.TBU &&
                (data + count - 1) >= &gTRKCPUState.Extended1.TBL) {
                gTRKRestoreFlags.TBR = 1;
            }

            if (data <= &gTRKCPUState.Extended1.DEC &&
                (data + count - 1) >= &gTRKCPUState.Extended1.DEC) {
                gTRKRestoreFlags.DEC = 1;
            }

            error = TRKReadBuffer_ui32(b, (unsigned int*)data, count);
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = kCWDSException;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, TRKMessageBuffer* b,
                                 size_t* registersLengthPtr, BOOL read) {
    TRKExceptionStatus tempExceptionStatus;
    u32 value_buf0[1];
    u32 value_buf[2];
    DSError error;
    u32 current;

    if (lastRegister > 0x1F) {
        return kInvalidRegister;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    TRKPPCAccessSPR(value_buf0, SPR_HID2, TRUE);
    value_buf0[0] |= 0xA0000000;
    TRKPPCAccessSPR(value_buf0, SPR_HID2, FALSE);
    value_buf0[0] = 0;
    TRKPPCAccessSPR(value_buf0, SPR_GQR0, FALSE);

    *registersLengthPtr = 0;
    error = kNoError;

    for (current = firstRegister; (current <= lastRegister) && (error == kNoError);
         current++, *registersLengthPtr += sizeof(u64)) {
        if (read) {
            TRKPPCAccessPairedSingleRegister((u64*)value_buf, current, read);
            error = TRKAppendBuffer1_ui64(b, *(u64*)value_buf);
        } else {
            TRKReadBuffer1_ui64(b, (u64*)value_buf);
            error = TRKPPCAccessPairedSingleRegister((u64*)value_buf, current, read);
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = kCWDSException;
    }

    gTRKExceptionStatus = tempExceptionStatus;

    return error;
}

void TRKPostInterruptEvent(void) {
    int eventType;
    int local_14;
    size_t registerSize;
    TRKEvent event;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = FALSE;
    } else {
        switch (gTRKCPUState.Extended1.exceptionID & 0xFFFF) {
        case 0xd00:
        case 0x700:
            registerSize = 4;
            TRKTargetReadInstruction(&local_14, gTRKCPUState.Default.PC);

            if (local_14 == 0xfe00000) {
                eventType = kEventSupportRequest;
            } else {
                eventType = kEventBreakpoint;
            }
            break;
        default:
            eventType = kEventException;
            break;
        }

        TRKConstructEvent(&event, (TRKEventType)eventType);
        TRKPostEvent(&event);
    }
}

static inline void TRKTargetEnableTrace(BOOL val) {
    if (val) {
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR | 0x400;
    } else {
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR & ~0x400;
    }
}

static inline BOOL TRKTargetStepDone(void) {
    BOOL result = TRUE;

    if (gTRKStepStatus.active && ((u16)gTRKCPUState.Extended1.exceptionID) == 0xD00) {
        switch (gTRKStepStatus.type) {
        case 0:
            if (gTRKStepStatus.count > 0) {
                result = FALSE;
            }
            break;
        case 1:
            if (gTRKCPUState.Default.PC >= gTRKStepStatus.rangeStart &&
                gTRKCPUState.Default.PC <= gTRKStepStatus.rangeEnd) {
                result = FALSE;
            }
            break;
        }
    }

    return result;
}

static inline void TRKTargetDoStep(void) {
    gTRKStepStatus.active = TRUE;
    TRKTargetEnableTrace(TRUE);

    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }

    gTRKState.isStopped = FALSE;
}

static inline BOOL TRKTargetCheckStep(void) {
    if (gTRKStepStatus.active) {
        TRKTargetEnableTrace(FALSE);

        if (TRKTargetStepDone()) {
            gTRKStepStatus.active = FALSE;
        } else {
            TRKTargetDoStep();
        }
    }

    return gTRKStepStatus.active;
}

DSError TRKTargetInterrupt(TRKEvent* event) {
    DSError error = kNoError;

    switch (event->type) {
    case kEventBreakpoint:
    case kEventException:
        if (TRKTargetCheckStep() == FALSE) {
            TRKTargetSetStopped(TRUE);
            error = TRKDoNotifyStopped(kDSNotifyStopped);
        }
        break;
    default:
        break;
    }

    return error;
}

DSError TRKTargetAddStopInfo(TRKMessageBuffer* b) {
    DSError error;
    CommandReply reply;
    int t;

    TRK_memset(&reply, 0, 0x40);
    reply._00 = 0x40;
    reply.commandID = 0x90;
    reply.replyError = gTRKCPUState.Default.PC;
    TRKTargetReadInstruction(&t, gTRKCPUState.Default.PC);

    reply._0C = t;
    *(u32*)reply._10 = gTRKCPUState.Extended1.exceptionID & 0xFFFF;
    error = TRKAppendBuffer_ui8(b, (u8*)&reply, 0x40);
    return error;
}

void TRKTargetAddExceptionInfo(TRKMessageBuffer* b) {
    u32 local_54;
    CommandReply reply;

    TRK_memset(&reply, 0, 0x40);

    reply._00 = 0x40;
    reply.commandID = 0x91;
    reply.replyError = gTRKExceptionStatus.exceptionInfo.PC;

    TRKTargetReadInstruction(&local_54, gTRKExceptionStatus.exceptionInfo.PC);

    reply._0C = local_54;
    *(u32*)reply._10 = gTRKExceptionStatus.exceptionInfo.exceptionID;

    TRKAppendBuffer_ui8(b, (u8*)&reply, 0x40);
}

DSError TRKTargetSingleStep(u32 count, BOOL stepOver) {
    if (stepOver) {
        return (DSError)0x703;
    }

    gTRKStepStatus.type = 0;
    gTRKStepStatus.count = count;
    gTRKStepStatus.active = TRUE;
    gTRKCPUState.Extended1.MSR |= 0x400;

    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }

    gTRKState.isStopped = FALSE;
    return kNoError;
}

DSError TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, BOOL stepOver) {
    if (stepOver) {
        return (DSError)0x703;
    }

    gTRKStepStatus.type = 1;
    gTRKStepStatus.rangeStart = rangeStart;
    gTRKStepStatus.rangeEnd = rangeEnd;
    gTRKStepStatus.active = TRUE;
    gTRKCPUState.Extended1.MSR |= 0x400;

    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }

    gTRKState.isStopped = FALSE;
    return kNoError;
}

u32 TRKTargetGetPC(void) {
    return gTRKCPUState.Default.PC;
}

DSError TRKTargetSupportRequest(void) {
    int ioResult;
    size_t* length;
    int commandId;
    DSError error;
    u32 local_28;
    TRKEvent event;

    commandId = gTRKCPUState.Default.GPR[3];
    if (commandId != 0xD1 && commandId != 0xD0 && commandId != 0xD2 &&
        commandId != 0xD3 && commandId != 0xD4) {
        TRKConstructEvent(&event, (TRKEventType)4);
        TRKPostEvent(&event);
        return kNoError;
    } else if (commandId == 0xD2) {
        error = HandleOpenFileSupportRequest((const char*)gTRKCPUState.Default.GPR[4],
                                             (u8)gTRKCPUState.Default.GPR[5],
                                             (u32*)gTRKCPUState.Default.GPR[6], &ioResult);

        if (ioResult == 0 && error != kNoError) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
    } else if (commandId == 0xD3) {
        error = HandleCloseFileSupportRequest(gTRKCPUState.Default.GPR[4], &ioResult);

        if (ioResult == 0 && error != kNoError) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
    } else if (commandId == 0xD4) {
        local_28 = *(u32*)gTRKCPUState.Default.GPR[5];
        error = HandlePositionFileSupportRequest(gTRKCPUState.Default.GPR[4], &local_28,
                                                 (u8)gTRKCPUState.Default.GPR[6], &ioResult);

        if (ioResult == 0 && error != kNoError) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;
        *(u32*)gTRKCPUState.Default.GPR[5] = local_28;
    } else {
        length = (size_t*)gTRKCPUState.Default.GPR[5];
        error = TRKSuppAccessFile(gTRKCPUState.Default.GPR[4],
                                  (u8*)gTRKCPUState.Default.GPR[6], length, &ioResult, TRUE,
                                  commandId == 0xD1);

        if (ioResult == 0 && error != kNoError) {
            ioResult = 1;
        }

        gTRKCPUState.Default.GPR[3] = ioResult;

        if (commandId == 0xD1) {
            TRK_flush_cache(gTRKCPUState.Default.GPR[6], *length);
        }
    }

    gTRKCPUState.Default.PC += 4;
    return error;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

void TRKTargetSetStopped(BOOL stopped) {
    gTRKState.isStopped = stopped;
}

int TRKTargetStop(void) {
    gTRKState.isStopped = 1;
    return 0;
}

void TRKTargetSetInputPendingPtr(u8* ptr) {
    gTRKState.inputPendingPtr = ptr;
}

asm u32 __TRK_get_MSR(void) {
    // clang-format off
    nofralloc
    mfmsr r3
    blr
    // clang-format on
}

asm void __TRK_set_MSR(register u32 msr) {
    // clang-format off
    nofralloc
    mtmsr r3
    blr
    // clang-format on
}

asm void TRK_ppc_memcpy(register void* dest, register const void* src, register int n, register u32 destMsr, register u32 srcMsr) {
    // clang-format off
    #define msr        r8
    #define byte    r9
    #define count    r10
        nofralloc

        mfmsr msr
        li count, 0

    top_loop:
        cmpw count, n
        beq out_loop

        mtmsr srcMsr
        sync

        lbzx byte, count, src

        mtmsr destMsr
        sync

        stbx byte, count, dest

        addi count, count, 1

        b top_loop
    out_loop:
        mtmsr msr
        sync

        blr
    #undef count
    #undef byte
    #undef msr
    // clang-format on
}

asm void TRKInterruptHandler(void) {
    // clang-format off
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.msr(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    sth r3, 0(r2)
    cmpwi r3, 0x500
    bne L_802CF694
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, ProcessorState_PPC.transport_handler_saved_ra(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, ProcessorState_PPC.transport_handler_saved_ra(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.inputPendingPtr(r2)
    lbz r2, TRKState.gpr[0](r2)
    cmpwi r2, 0
    beq L_802CF678
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 1
    beq L_802CF678
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState.inputActivated(r2)
    b L_802CF694
L_802CF678:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, Default_PPC.CR(r2)
    mtcrf 0xff, r3
    lwz r3, Default_PPC.GPR[3](r2)
    lwz r2, Default_PPC.GPR[2](r2)
    rfi
L_802CF694:
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    lhz r3, 0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, TRKExceptionStatus.inTRK(r2)
    cmpwi r2, 0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, ProcessorState_PPC.Default.GPR[0](r2)
    stw r1, ProcessorState_PPC.Default.GPR[1](r2)
    mfsprg r0, 1
    stw r0, ProcessorState_PPC.Default.GPR[2](r2)
    sth r3, ProcessorState_PPC.Extended1.exceptionID(r2)
    sth r3, (ProcessorState_PPC.Extended1.exceptionID + 2)(r2)
    mfsprg r0, 2
    stw r0, ProcessorState_PPC.Default.GPR[3](r2)
    stmw r4, ProcessorState_PPC.Default.GPR[4](r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, ProcessorState_PPC.Default.PC(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, TRKExceptionStatus.inTRK(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, TRKState.msr(r2)
    sync
    mtmsr r0
    sync
    lwz r0, TRKState.lr(r2)
    mtlr r0
    lwz r0, TRKState.ctr(r2)
    mtctr r0
    lwz r0, TRKState.xer(r2)
    mtxer r0
    lwz r0, TRKState.dsisr(r2)
    mtdsisr r0
    lwz r0, TRKState.dar(r2)
    mtdar r0
    lmw r3, TRKState.gpr[3](r2)
    lwz r0, TRKState.gpr[0](r2)
    lwz r1, TRKState.gpr[1](r2)
    lwz r2, TRKState.gpr[2](r2)
    b TRKPostInterruptEvent
    // clang-format on
}

asm void TRKExceptionHandler(u16 exceptionID) {
    // clang-format off
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, TRKExceptionStatus.exceptionInfo.exceptionID(r2)
    mfsrr0 r3
    stw r3, TRKExceptionStatus.exceptionInfo.PC(r2)
    lhz r3, TRKExceptionStatus.exceptionInfo.exceptionID(r2)
    cmpwi r3, 0x200
    beq LAB_00010ba4
    cmpwi r3, 0x300
    beq LAB_00010ba4
    cmpwi r3, 0x400
    beq LAB_00010ba4
    cmpwi r3, 0x600
    beq LAB_00010ba4
    cmpwi r3, 0x700
    beq LAB_00010ba4
    cmpwi r3, 0x800
    beq LAB_00010ba4
    cmpwi r3, 0x1000
    beq LAB_00010ba4
    cmpwi r3, 0x1100
    beq LAB_00010ba4
    cmpwi r3, 0x1200
    beq LAB_00010ba4
    cmpwi r3, 0x1300
    beq LAB_00010ba4
    b LAB_00010bb0
LAB_00010ba4:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
LAB_00010bb0:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x1
    stb r3, TRKExceptionStatus.exceptionDetected(r2)
    mfsprg r3, 3
    mtcrf 0xff, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
    // clang-format on
}

asm void TRKSwapAndGo(void) {
    // clang-format off
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, TRKState.gpr[0](r3)
    mfmsr r0
    stw r0, TRKState.msr(r3)
    mflr r0
    stw r0, TRKState.lr(r3)
    mfctr r0
    stw r0, TRKState.ctr(r3)
    mfxer r0
    stw r0, TRKState.xer(r3)
    mfdsisr r0
    stw r0, TRKState.dsisr(r3)
    mfdar r0
    stw r0, TRKState.dar(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, TRKState.inputPendingPtr(r2)
    lbz r2, TRKState.gpr[0](r2)
    cmpwi r2, 0
    beq L_802CF930
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, TRKState.inputActivated(r2)
    b TRKInterruptHandlerEnableInterrupts
L_802CF930:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0
    stb r3, TRKExceptionStatus.inTRK(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, ProcessorState_PPC.Default.PC(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 0xff, r29
    mtctr r30
    mtxer r31
    lmw r3, ProcessorState_PPC.Default.GPR[3](r2)
    lwz r0, ProcessorState_PPC.Default.GPR[0](r2)
    lwz r1, ProcessorState_PPC.Default.GPR[1](r2)
    lwz r2, ProcessorState_PPC.Default.GPR[2](r2)
    rfi
    // clang-format on
}

asm void TRKInterruptHandlerEnableInterrupts(void) {
    // clang-format off
    nofralloc;
    lis       r2, gTRKState@h
    ori       r2, r2, gTRKState@l
    lwz       r0, TRKState.msr(r2)
    sync
    mtmsr     r0
    sync
    lwz       r0, TRKState.lr(r2)
    mtlr      r0
    lwz       r0, TRKState.ctr(r2)
    mtctr     r0
    lwz       r0, TRKState.xer(r2)
    mtxer     r0
    lwz       r0, TRKState.dsisr(r2)
    mtdsisr   r0
    lwz       r0, TRKState.dar(r2)
    mtdar     r0
    lmw       r3, TRKState.gpr[3](r2)
    lwz       r0, TRKState.gpr[0](r2)
    lwz       r1, TRKState.gpr[1](r2)
    lwz       r2, TRKState.gpr[2](r2)
    b         TRKPostInterruptEvent
    // clang-format on
}

asm void ReadFPSCR(register f64* data) {
    // clang-format off
    nofralloc
    stwu    r1, -0x40(r1)
    stfd    f31, 0x10(r1)
    psq_st    f31, 0x20(r1),0,0
    mffs    f31
    stfd    f31, 0x0(r3)
    psq_l    f31, 0x20(r1),0,0
    lfd        f31, 0x10(r1)
    addi    r1, r1, 0x40
    blr
    // clang-format on
}

asm void WriteFPSCR(register f64* data) {
    // clang-format off
    nofralloc
    stwu    r1, -0x40(r1)
    stfd    f31, 0x10(r1)
    psq_st    f31, 0x20(r1), 0, 0
    lfd        f31, 0(r3)
    mtfsf    0xff, f31
    psq_l    f31, 0x20(r1), 0, 0
    lfd        f31, 0x10(r1)
    addi    r1,    r1, 0x40
    blr
    // clang-format on
}
