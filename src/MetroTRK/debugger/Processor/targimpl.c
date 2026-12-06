#include <MetroTRK.h>
#include <MetroTRK/debugger/Processor/targimpl.h>
#include <MetroTRK/debugger/Portable/support.h>
#include <string.h>

typedef struct memRange {
    u8* start;
    u8* end;
    BOOL readable;
    BOOL writeable;
} memRange;

const memRange gTRKMemMap[1] = {{(u8*)0, (u8*)-1, TRUE, TRUE}};

typedef struct Default_PPC {
    u32 GPR[32];
    u32 PC;
    u32 LR;
    u32 CR;
    u32 CTR;
    u32 XER;
} Default_PPC;

typedef struct Float_PPC {
    u64 FPR[32];
    u64 FPSCR;
    u64 FPECR;
} Float_PPC;

typedef struct Extended1_PPC_6xx_7xx {
    u32 SR[16];
    u32 TBL;
    u32 TBU;
    u32 HID0;
    u32 HID1;
    u32 MSR;
    u32 PVR;
    u32 IBAT0U;
    u32 IBAT0L;
    u32 IBAT1U;
    u32 IBAT1L;
    u32 IBAT2U;
    u32 IBAT2L;
    u32 IBAT3U;
    u32 IBAT3L;
    u32 DBAT0U;
    u32 DBAT0L;
    u32 DBAT1U;
    u32 DBAT1L;
    u32 DBAT2U;
    u32 DBAT2L;
    u32 DBAT3U;
    u32 DBAT3L;
    u32 DMISS;
    u32 DCMP;
    u32 HASH1;
    u32 HASH2;
    u32 IMISS;
    u32 ICMP;
    u32 RPA;
    u32 SDR1;
    u32 DAR;
    u32 DSISR;
    u32 SPRG0;
    u32 SPRG1;
    u32 SPRG2;
    u32 SPRG3;
    u32 DEC;
    u32 IABR;
    u32 EAR;
    u32 DABR;
    u32 PMC1;
    u32 PMC2;
    u32 PMC3;
    u32 PMC4;
    u32 SIA;
    u32 MMCR0;
    u32 MMCR1;
    u32 THRM1;
    u32 THRM2;
    u32 THRM3;
    u32 ICTC;
    u32 L2CR;
    u32 UMMCR2;
    u32 UBAMR;
    u32 UMMCR0;
    u32 UPMC1;
    u32 UPMC2;
    u32 USIA;
    u32 UMMCR1;
    u32 UPMC3;
    u32 UPMC4;
    u32 USDA;
    u32 MMCR2;
    u32 BAMR;
    u32 SDA;
    u32 MSSCR0;
    u32 MSSCR1;
    u32 PIR;
    u32 exceptionID;
    u32 GQR[8];
    u32 HID_G;
    u32 WPAR;
    u32 DMA_U;
    u32 DMA_L;
} Extended1_PPC_6xx_7xx;

typedef struct Extended2_PPC_6xx_7xx {
    u32 PSR[32][2];
} Extended2_PPC_6xx_7xx;

typedef struct ProcessorState_PPC_6xx_7xx {
    Default_PPC Default;
    Float_PPC Float;
    Extended1_PPC_6xx_7xx Extended1;
    Extended2_PPC_6xx_7xx Extended2;
    u32 transport_handler_saved_ra;
} ProcessorState_PPC;

typedef struct TRKState {
    u32 gpr[32];         // at 0x0
    u32 lr;              // at 0x80
    u32 ctr;             // at 0x84
    u32 xer;             // at 0x88
    u32 msr;             // at 0x8C
    u32 dar;             // at 0x90
    u32 dsisr;           // at 0x94
    BOOL isStopped;      // at 0x98
    BOOL inputActivated; // at 0x9C
    void* inputPendingPtr; // at 0xA0
} TRKState;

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

typedef struct ProcessorRestoreFlags_PPC {
    u8 TBR;       // at 0x0
    u8 DEC;       // at 0x1
    u8 unk2[0x7]; // at 0x2
} ProcessorRestoreFlags_PPC;

ProcessorState_PPC gTRKCPUState;
TRKState gTRKState;
ProcessorRestoreFlags_PPC gTRKRestoreFlags = {FALSE, FALSE};
TRKExceptionStatus gTRKExceptionStatus = {{0, 0, 0}, TRUE, 0};
TRKStepStatus gTRKStepStatus = {FALSE, 0, 0, 0, 0};

u32 TRKTargetTranslate(u32 addr);
void TRK_flush_cache(u32 addr, int len);
u32 __TRK_get_MSR(void);
void __TRK_set_MSR(u32 msr);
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
void WriteFPSCR(f64* p);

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

void ReadFPSCR(register f64* data) {
    register f64 fpscr;

    fpscr = __mffs();
    *data = fpscr;
}

void WriteFPSCR(f64* p) {
    f64 x = *p;
    __mtfsf(255, x);
}

void TRKTargetSetInputPendingPtr(u8* ptr) {
    gTRKState.inputPendingPtr = ptr;
}

int TRKTargetStop(void) {
    gTRKState.isStopped = 1;
    return 0;
}

void TRKTargetSetStopped(BOOL stopped) {
    gTRKState.isStopped = stopped;
}

BOOL TRKTargetStopped(void) {
    return gTRKState.isStopped;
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


typedef struct CommandReply {
    u32 _00;
    u8 commandID;
    u8 pad[3];
    u32 replyError;
    u32 _0C;
    u8 _10[0x30];
} CommandReply;

DSError TRKTargetReadInstruction(void* data, u32 start);

DSError TRKTargetAddStopInfo(TRKMessageBuffer* b) {
    DSError error;
    CommandReply reply;
    int t;

    memset(&reply, 0, 0x40);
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

    memset(&reply, 0, 0x40);

    reply._00 = 0x40;
    reply.commandID = 0x91;
    reply.replyError = gTRKExceptionStatus.exceptionInfo.PC;

    TRKTargetReadInstruction(&local_54, gTRKExceptionStatus.exceptionInfo.PC);

    reply._0C = local_54;
    *(u32*)reply._10 = gTRKExceptionStatus.exceptionInfo.exceptionID;

    TRKAppendBuffer_ui8(b, (u8*)&reply, 0x40);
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

BOOL TRKTargetStepDone(void) {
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
