#include <types.h>

/*
 * The two functions below are pure privileged SPR save/restore sequences in the
 * retail binary. This compiler has no C form for mfsr/mtsr/mfspr/mtspr/mftb/rfi,
 * so the best C re-expresses them as field stores/loads of gTRKCPUState plus
 * helper calls. It documents the layout but cannot reach a full match.
 */

typedef struct Extended1Mirror {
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
    u32 GQR[8];
    u32 HID_G;
    u32 WPAR;
    u32 DMA_U;
    u32 DMA_L;
} Extended1Mirror;

typedef struct CPUStateMirror {
    u8 pad[0x1A8];
    Extended1Mirror Extended1;
} CPUStateMirror;

typedef struct RestoreFlagsMirror {
    u8 TBR;
    u8 DEC;
    u8 pad[0x6];
} RestoreFlagsMirror;

extern CPUStateMirror gTRKCPUState;
extern RestoreFlagsMirror gTRKRestoreFlags;

u32 __TRK_get_SR(int index);
u32 __TRK_get_TBL(void);
u32 __TRK_get_TBU(void);
u32 __TRK_get_MSR(void);
u32 __TRK_get_SDR1(void);
u32 __TRK_get_DAR(void);
u32 __TRK_get_DSISR(void);
u32 __TRK_get_DEC(void);
u32 __TRK_get_IABR(void);
u32 __TRK_get_EAR(void);
u32 __TRK_get_DABR(void);
void __TRK_save_bats(void);
void __TRK_save_gqr(void);
void __TRK_restore_gqr(void);
void __TRK_set_TBL(u32 value);
void __TRK_set_TBU(u32 value);
void __TRK_set_DEC(u32 value);
void __TRK_restore_bats(void);
void __TRK_restore_sprs(void);

void TRKSaveExtended1Block(void) {
    gTRKCPUState.Extended1.SR[0] = __TRK_get_SR(0);
    gTRKCPUState.Extended1.SR[1] = __TRK_get_SR(1);
    gTRKCPUState.Extended1.SR[2] = __TRK_get_SR(2);
    gTRKCPUState.Extended1.SR[3] = __TRK_get_SR(3);
    gTRKCPUState.Extended1.SR[4] = __TRK_get_SR(4);
    gTRKCPUState.Extended1.SR[5] = __TRK_get_SR(5);
    gTRKCPUState.Extended1.SR[6] = __TRK_get_SR(6);
    gTRKCPUState.Extended1.SR[7] = __TRK_get_SR(7);
    gTRKCPUState.Extended1.SR[8] = __TRK_get_SR(8);
    gTRKCPUState.Extended1.SR[9] = __TRK_get_SR(9);
    gTRKCPUState.Extended1.SR[10] = __TRK_get_SR(10);
    gTRKCPUState.Extended1.SR[11] = __TRK_get_SR(11);
    gTRKCPUState.Extended1.SR[12] = __TRK_get_SR(12);
    gTRKCPUState.Extended1.SR[13] = __TRK_get_SR(13);
    gTRKCPUState.Extended1.SR[14] = __TRK_get_SR(14);
    gTRKCPUState.Extended1.SR[15] = __TRK_get_SR(15);
    gTRKCPUState.Extended1.TBL = __TRK_get_TBL();
    gTRKCPUState.Extended1.TBU = __TRK_get_TBU();
    gTRKCPUState.Extended1.MSR = __TRK_get_MSR();
    gTRKCPUState.Extended1.SDR1 = __TRK_get_SDR1();
    gTRKCPUState.Extended1.DAR = __TRK_get_DAR();
    gTRKCPUState.Extended1.DSISR = __TRK_get_DSISR();
    gTRKCPUState.Extended1.DEC = __TRK_get_DEC();
    gTRKCPUState.Extended1.IABR = __TRK_get_IABR();
    gTRKCPUState.Extended1.EAR = __TRK_get_EAR();
    gTRKCPUState.Extended1.DABR = __TRK_get_DABR();
    __TRK_save_bats();
    __TRK_save_gqr();
}

void TRKRestoreExtended1Block(void) {
    u8 tbr = gTRKRestoreFlags.TBR;
    u8 dec = gTRKRestoreFlags.DEC;

    gTRKRestoreFlags.TBR = 0;
    gTRKRestoreFlags.DEC = 0;

    __TRK_restore_gqr();
    __TRK_restore_bats();

    if (tbr != 0) {
        __TRK_set_TBL(gTRKCPUState.Extended1.TBL);
        __TRK_set_TBU(gTRKCPUState.Extended1.TBU);
    }

    if (dec != 0) {
        __TRK_set_DEC(gTRKCPUState.Extended1.DEC);
    }

    __TRK_restore_sprs();
}
