#ifndef RVL_SDK_VI_H
#define RVL_SDK_VI_H
#include <types.h>

#include <revolution/GX.h>
#ifdef __cplusplus
extern "C" {
#endif

// Merge format/scanmode to one value for TV mode (see GXRenderModeObj)
#define VI_TVMODE(format, scanMode) (((format) << 2) + (scanMode))

// Get TV format from TV mode
#define VI_TVMODE_FORMAT(mode) ((mode) >> 2)
// Get TV scan mode from TV mode
#define VI_TVMODE_SCANMODE(mode) ((mode) & 0b00000011)

typedef enum {
    VI_TVFORMAT_NTSC,
    VI_TVFORMAT_PAL,
    VI_TVFORMAT_MPAL,
    VI_TVFORMAT_DEBUG,
    VI_TVFORMAT_DEBUG_PAL,
    VI_TVFORMAT_EURGB60
} VITVFormat;

typedef enum VIScanMode {
    VI_SCANMODE_INT,
    VI_SCANMODE_DS,
    VI_SCANMODE_PROG
} VIScanMode;

typedef enum VIXFBMode {
    VI_XFBMODE_SF,
    VI_XFBMODE_DF,
} VIXFBMode;

// Display mode numbers, one extra mode for 3D and the non-standard formats
#define VI_3D 3
#define VI_ENABLE 1
#define VI_DISABLE 0
#define VI_GCA 6
#define VI_EXTRA 7
#define VI_HD720 8

// Non-interlaced display modes
#define VI_INTERLACE 0
#define VI_NON_INTERLACE 1
#define VI_PROGRESSIVE 2

// TV format numbers
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_DEBUG 3
#define VI_DEBUG_PAL 4
#define VI_EURGB60 5

typedef enum VITVMode {
    VI_TVMODE_NTSC_INT = VI_TVMODE(VI_TVFORMAT_NTSC, VI_SCANMODE_INT),
    VI_TVMODE_NTSC_DS = VI_TVMODE(VI_TVFORMAT_NTSC, VI_SCANMODE_DS),
    VI_TVMODE_NTSC_PROG = VI_TVMODE(VI_TVFORMAT_NTSC, VI_SCANMODE_PROG),

    VI_TVMODE_PAL_INT = VI_TVMODE(VI_TVFORMAT_PAL, VI_SCANMODE_INT),
    VI_TVMODE_PAL_DS = VI_TVMODE(VI_TVFORMAT_PAL, VI_SCANMODE_DS),
    VI_TVMODE_PAL_PROG = VI_TVMODE(VI_TVFORMAT_PAL, VI_SCANMODE_PROG),

    VI_TVMODE_EURGB60_INT = VI_TVMODE(VI_TVFORMAT_EURGB60, VI_SCANMODE_INT),
    VI_TVMODE_EURGB60_DS = VI_TVMODE(VI_TVFORMAT_EURGB60, VI_SCANMODE_DS),
    VI_TVMODE_EURGB60_PROG = VI_TVMODE(VI_TVFORMAT_EURGB60, VI_SCANMODE_PROG),

    VI_TVMODE_MPAL_INT = VI_TVMODE(VI_TVFORMAT_MPAL, VI_SCANMODE_INT),
    VI_TVMODE_MPAL_DS = VI_TVMODE(VI_TVFORMAT_MPAL, VI_SCANMODE_DS),
    VI_TVMODE_MPAL_PROG = VI_TVMODE(VI_TVFORMAT_MPAL, VI_SCANMODE_PROG),

    VI_TVMODE_DEBUG_INT = VI_TVMODE(VI_TVFORMAT_DEBUG, VI_SCANMODE_INT),

    VI_TVMODE_DEBUG_PAL_INT = VI_TVMODE(VI_TVFORMAT_DEBUG_PAL, VI_SCANMODE_INT),
    VI_TVMODE_DEBUG_PAL_DS = VI_TVMODE(VI_TVFORMAT_DEBUG_PAL, VI_SCANMODE_DS),

    VI_TVMODE_NTSC_3D = VI_TVMODE(VI_TVFORMAT_NTSC, VI_3D),
    VI_TVMODE_GCA_INT = VI_TVMODE(VI_GCA, VI_SCANMODE_INT),
    VI_TVMODE_GCA_PROG = VI_TVMODE(VI_GCA, VI_SCANMODE_PROG),
    VI_TVMODE_EXTRA_INT = VI_TVMODE(VI_EXTRA, VI_SCANMODE_INT),
    VI_TVMODE_EXTRA_DS = VI_TVMODE(VI_EXTRA, VI_SCANMODE_DS),
    VI_TVMODE_EXTRA_PROG = VI_TVMODE(VI_EXTRA, VI_SCANMODE_PROG),
    VI_TVMODE_HD720_PROG = VI_TVMODE(VI_HD720, VI_SCANMODE_PROG),
} VITVMode;

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 displayX, s16 displayY);

typedef enum { VI_VMODE_NTSC, VI_VMODE_MPAL, VI_VMODE_PAL, VI_VMODE_RGB } VIVideo;
typedef enum { VI_DM_DEFAULT, VI_DM_10M, VI_DM_15M } VITimeToDIM;

/**
 * Display timing parameters, one per TV mode
 */
typedef struct Timing {
    u8 equ;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
    u8 bs1;
    u8 bs2;
    u8 bs3;
    u8 bs4;
    u16 be1;
    u16 be2;
    u16 be3;
    u16 be4;
    u16 nhlines;
    u16 hlw;
    u8 hsy;
    u8 hcs;
    u8 hce;
    u8 hbe640;
    u16 hbs640;
    u8 hbeCCIR656;
    u16 hbsCCIR656;
} timing_s;

/**
 * Display configuration used to build the next register flush
 */
typedef struct HorVer {
    u16 dispPosX;
    u16 dispPosY;
    u16 dispSizeX;
    u16 dispSizeY;
    u16 adjustedDispPosX;
    u16 adjustedDispPosY;
    u16 adjustedDispSizeY;
    u16 adjustedPanPosY;
    u16 adjustedPanSizeY;
    u16 fbSizeX;
    u16 fbSizeY;
    u16 panPosX;
    u16 panPosY;
    u16 panSizeX;
    u16 panSizeY;
    VIXFBMode fbMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    BOOL black;
    BOOL threeD;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    timing_s* timing;
} HorVer_s;

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);

void VIInit(void);
void VIWaitForRetrace(void);

void VIConfigure(const GXRenderModeObj* rmo);
void VIConfigurePan(u16 x, u16 y, u16 w, u16 h);
void VIFlush(void);

void VISetNextFrameBuffer(void* fb);
void* VIGetCurrentFrameBuffer(void);

void VISetBlack(BOOL black);
s32 VIGetRetraceCount(void);
u32 VIGetCurrentLine(void);

VITVFormat VIGetTvFormat(void);
VIScanMode VIGetScanMode(void);
u32 VIGetDTVStatus(void);

BOOL VIEnableDimming(BOOL enable);
VITimeToDIM VISetTimeToDimming(VITimeToDIM time);
BOOL __VIResetRFIdle(void);

void __VIDisplayPositionToXY(u32 hct, u32 vct, s16* x, s16* y);

#ifdef __cplusplus
}
#endif
#endif
