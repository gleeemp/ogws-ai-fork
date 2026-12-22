#include <MetroTRK/debugger/Os/dolphin/dolphin_trk.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

#include <revolution/OS/OSReset.h>

void EnableEXI2Interrupts(void);
s32 InitMetroTRKCommTable(s32 hardware);
void TRK_main(void);
extern u8 _db_stack_addr[];

u32 lc_base;

// Exception vector offsets, in the order of the enable bits at 0x80000044
u32 TRK_ISR_OFFSETS[15] = {
    0x100, 0x200, 0x300, 0x400,  0x500,  0x600,  0x700, 0x800,
    0x900, 0xC00, 0xD00, 0xF00, 0x1300, 0x1400, 0x1700,
};

DECL_SECTION(".init") void __TRK_reset(void) {
    OSResetSystem(0, 0, 0);
}

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}

u32 TRKTargetTranslate(u32 addr) {
    if (addr >= lc_base && addr < lc_base + 0x4000) {
        if (gTRKCPUState.Extended1.DBAT3U & 3)
            return addr;
    }
    if (addr >= 0x7E000000 && addr <= 0x80000000)
        return addr;
    return (addr & 0x3FFFFFFF) | 0x80000000;
}

extern u8 gTRKInterruptVectorTable[];
void TRK_flush_cache(u32 addr, int len);
void* TRK_memcpy(void* dest, const void* src, size_t count);

void __TRK_copy_vectors(void) {
    int i;
    u32 mask = *(u32*)TRKTargetTranslate(0x44);

    for (i = 0; i <= 0xe; i++) {
        u32 offset;
        u32 dest;

        if (!(mask & (1 << i)) || i == 4)
            continue;

        offset = TRK_ISR_OFFSETS[i];
        dest = TRKTargetTranslate(offset);
        TRK_memcpy((void*)dest, gTRKInterruptVectorTable + offset, 0x100);
        TRK_flush_cache(dest, 0x100);
    }
}

DSError TRKInitializeTarget(void) {
    gTRKState.isStopped = TRUE;
    gTRKState.msr = __TRK_get_MSR();
    lc_base = 0xE0000000;
    return 0;
}

asm void InitMetroTRK(void) {
    // clang-format off
    nofralloc
    addi r1, r1, -4
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, ProcessorState_PPC.Default.GPR(r3) //Save the gprs
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, ProcessorState_PPC.Default.GPR[1](r3)
    stw r4, ProcessorState_PPC.Default.GPR[3](r3)
    mflr r4
    stw r4, ProcessorState_PPC.Default.LR(r3)
    stw r4, ProcessorState_PPC.Default.PC(r3)
    mfcr r4
    stw r4, ProcessorState_PPC.Default.CR(r3)
    //???
    mfmsr r4
    ori r3, r4, (1 << (31 - 16))
    xori r3, r3, (1 << (31 - 16))
    mtmsr r3
    mtsrr1 r4 //Copy msr to srr1
    //Save misc registers to gTRKCPUState
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, ProcessorState_PPC.Default.GPR(r3) //Restore the gprs
    //Reset IABR and DABR
    li r0, 0
    mtspr  0x3f2, r0
    mtspr  0x3f5, r0
    //Restore stack pointer
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable //Initialize comm table
    /*
    If InitMetroTRKCommTable returned 1 (failure), an invalid hardware
    id or the id for GDEV was somehow passed. Since only BBA or NDEV
    are supported, we return early. Otherwise, we proceed with
    starting up TRK.
    */
    cmpwi r3, 1
    bne initCommTableSuccess
    /*
    BUG: The code probably orginally reloaded gTRKCPUState here, but
    as is it will read the returned value of InitMetroTRKCommTable
    as a TRKCPUState struct pointer, causing the CPU to return to
    a garbage code address.
    */
    lwz r4, ProcessorState_PPC.Default.LR(r3)
    mtlr r4
    lmw r0, ProcessorState_PPC.Default.GPR(r3) //Restore the gprs
    blr
initCommTableSuccess:
    b TRK_main //Jump to TRK_main
    blr
    // clang-format on
}

asm void InitMetroTRK_BBA(void) {
    // clang-format off
    nofralloc
    addi r1, r1, -4
    stw r3, 0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, ProcessorState_PPC.Default.GPR(r3) //Save the gprs
    lwz r4, 0(r1)
    addi r1, r1, 4
    stw r1, ProcessorState_PPC.Default.GPR[1](r3)
    stw r4, ProcessorState_PPC.Default.GPR[3](r3)
    mflr r4
    stw r4, ProcessorState_PPC.Default.LR(r3)
    stw r4, ProcessorState_PPC.Default.PC(r3)
    mfcr r4
    stw r4, ProcessorState_PPC.Default.CR(r3)
    //Turn on external interrupts
    mfmsr r4
    ori r3, r4, (1 << (31 - 16))
    mtmsr r3
    mtsrr1 r4 //Copy original msr to srr1
    //Save misc registers to gTRKCPUState
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, ProcessorState_PPC.Default.GPR(r3) //Restore the gprs
    //Reset IABR and DABR
    li r0, 0
    mtspr  0x3f2, r0
    mtspr 0x3f5, r0
    //Restore the stack pointer
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    li r3, 2
    bl InitMetroTRKCommTable //Initialize comm table as BBA hardware
    /*
    If InitMetroTRKCommTable returned 1 (failure), something went wrong
    or whatever reason. If everything goes as expected, we proceed with
    starting up TRK.
    */
    cmpwi r3, 1
    bne initCommTableSuccess
    /*
    BUG: The code probably orginally reloaded gTRKCPUState here, but
    as is it will read the returned value of InitMetroTRKCommTable
    as a TRKCPUState struct pointer, causing the CPU to return to
    a garbage code address.
    */
    lwz r4, ProcessorState_PPC.Default.LR(r3)
    mtlr r4
    lmw r0, ProcessorState_PPC.Default.GPR(r3)
    blr
initCommTableSuccess:
    b TRK_main //Jump to TRK_main
    blr
    // clang-format on
}
