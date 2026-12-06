#include <MetroTRK/debugger/Os/dolphin/dolphin_trk.h>

#include <revolution/OS/OSReset.h>

void EnableEXI2Interrupts(void);
u32 __TRK_get_MSR(void);

typedef struct TRKState {
    u8 unk0[0x8c];
    u32 msr;    // at 0x8c
    u8 unk90[0x8];
    u32 unk98;  // at 0x98
} TRKState;

typedef struct TRKCPUState {
    u8 unk0[0x238];
    u32 msr; // at 0x238
} TRKCPUState;

extern TRKState gTRKState;
extern TRKCPUState gTRKCPUState;
extern u32 lc_base;

void gap_03_800C5A6C_text(void) {}

DECL_SECTION(".init") void __TRK_reset(void) {
    OSResetSystem(0, 0, 0);
}

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}

DSError TRKInitializeTarget(void) {
    gTRKState.unk98 = 1;
    gTRKState.msr = __TRK_get_MSR();
    lc_base = 0xE0000000;
    return 0;
}

u32 TRKTargetTranslate(u32 addr) {
    if (addr >= lc_base && addr < lc_base + 0x4000) {
        if (gTRKCPUState.msr & 3)
            return addr;
    }
    if (addr >= 0x7E000000 && addr <= 0x80000000)
        return addr;
    return (addr & 0x3FFFFFFF) | 0x80000000;
}

extern u32 TRK_ISR_OFFSETS[0x10];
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
