#ifndef RVL_SDK_KPAD_H
#define RVL_SDK_KPAD_H
#include <types.h>

#include <revolution/MTX.h>
#include <revolution/WPAD.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KPAD_MAX_SAMPLES 16

typedef WPADCallback KPADCallback;

typedef enum {
    KPAD_CHAN0 = WPAD_CHAN0,
    KPAD_CHAN1 = WPAD_CHAN1,
    KPAD_CHAN2 = WPAD_CHAN2,
    KPAD_CHAN3 = WPAD_CHAN3,

    KPAD_MAX_CONTROLLERS = WPAD_MAX_CONTROLLERS,
    KPAD_CHAN_INVALID = WPAD_CHAN_INVALID
} KPADChannel;

typedef union KPADEXStatus {
    struct {
        Vec2 stick;    // at 0x0
        Vec acc;       // at 0x8
        f32 acc_value; // at 0x14
        f32 acc_speed; // at 0x18
    } fs;              // at 0x0

    struct {
        u32 hold;     // at 0x0
        u32 trig;     // at 0x4
        u32 release;  // at 0x8
        Vec2 lstick;  // at 0xC
        Vec2 rstick;  // at 0x14
        f32 ltrigger; // at 0x1C
        f32 rtrigger; // at 0x20
    } cl;             // at 0x0
} KPADEXStatus;

typedef struct KPADStatus {
    u32 hold;               // at 0x0
    u32 trig;               // at 0x4
    u32 release;            // at 0x8
    Vec acc;                // at 0xC
    f32 acc_value;          // at 0x18
    f32 acc_speed;          // at 0x1C
    Vec2 pos;               // at 0x20
    Vec2 vec;               // at 0x28
    f32 speed;              // at 0x30
    Vec2 horizon;           // at 0x34
    Vec2 hori_vec;          // at 0x3C
    f32 hori_speed;         // at 0x44
    f32 dist;               // at 0x48
    f32 dist_vec;           // at 0x4C
    f32 dist_speed;         // at 0x50
    Vec2 acc_vertical;      // at 0x54
    u8 dev_type;            // at 0x5C
    s8 wpad_err;            // at 0x5D
    s8 dpd_valid_fg;        // at 0x5E
    u8 data_format;         // at 0x5F
    KPADEXStatus ex_status; // at 0x60
} KPADStatus;

typedef void (*KPADControlDpdCallback)(s32 chan, s32 reason);

//! One raw WPAD sample kept by the library
typedef struct KPADUnifiedWpadStatus {
    union {
        WPADStatus core; // at 0x0
    } u;
    u8 UNK_0x2A[0xC]; // at 0x2A
    u8 fmt;           // at 0x36
    u8 padding;       // at 0x37
} KPADUnifiedWpadStatus;

typedef enum {
    KPAD_PLAY_MODE_LOOSE = 0,
    KPAD_PLAY_MODE_TIGHT
} KPADPlayMode;

//! A DPD point kept by the library
typedef struct KPADPoint {
    Vec2 pos;  // at 0x0
    s8 valid;  // at 0x8
    s8 link;   // at 0x9
} KPADPoint;

//! Per-channel state kept by the library
typedef struct KPADInsideStatus {
    KPADStatus status;                             // at 0x0
    f32 pos_play_radius;                           // at 0x84
    f32 pos_sensitivity;                           // at 0x88
    f32 hori_play_radius;                          // at 0x8C
    f32 hori_sensitivity;                          // at 0x90
    f32 dist_play_radius;                          // at 0x94
    f32 dist_sensitivity;                          // at 0x98
    f32 acc_play_radius;                           // at 0x9C
    f32 acc_sensitivity;                           // at 0xA0
    f32 f_0xA4;                                    // at 0xA4
    f32 f_0xA8;                                    // at 0xA8
    f32 f_0xAC;                                    // at 0xAC
    f32 rot_sin;                                   // at 0xB0
    f32 rot_cos;                                   // at 0xB4
    f32 sensor_height;                             // at 0xB8
    f32 sensor_level;                              // at 0xBC
    f32 sensor_factor;                             // at 0xC0
    KPADPoint points[4];                           // at 0xC4
    KPADPoint selected[2];                         // at 0xF4
    u16 f_0x10C;                                   // at 0x10C
    u8 f_0x10E;                                    // at 0x10E
    u8 f_0x10F;                                    // at 0x10F
    KPADUnifiedWpadStatus uniRingBuf[16];           // at 0x110
    f32 scale;                                     // at 0x490
    f32 rot_x;                                     // at 0x494
    f32 rot_y;                                     // at 0x498
    f32 f_0x49C;                                   // at 0x49C
    f32 scale_0x4A0;                               // at 0x4A0
    f32 f_0x4A4;                                   // at 0x4A4
    f32 f_0x4A8;                                   // at 0x4A8
    f32 f_0x4AC;                                   // at 0x4AC
    f32 f_0x4B0;                                   // at 0x4B0
    f32 f_0x4B4;                                   // at 0x4B4
    f32 screen_w;                                  // at 0x4B8
    f32 screen_h;                                  // at 0x4BC
    f32 f_0x4C0;                                   // at 0x4C0
    f32 f_0x4C4;                                   // at 0x4C4
    u16 f_0x4C8;                                   // at 0x4C8
    u8 f_0x4CA;                                    // at 0x4CA
    u16 btn_repeat_time;                           // at 0x4CC
    u16 btn_repeat_next;                           // at 0x4CE
    u16 btn_repeat_delay;                          // at 0x4D0
    u16 btn_repeat_pulse;                          // at 0x4D2
    u16 btn_cl_repeat_time;                        // at 0x4D4
    u16 btn_cl_repeat_next;                        // at 0x4D6
    KPADControlDpdCallback dpd_ctrl_callback;      // at 0x4D8
    f32 acc_scale_x;                               // at 0x4DC
    f32 acc_scale_y;                               // at 0x4E0
    f32 acc_scale_z;                               // at 0x4E4
    f32 fs_acc_scale_x;                            // at 0x4E8
    f32 fs_acc_scale_y;                            // at 0x4EC
    f32 fs_acc_scale_z;                            // at 0x4F0
    f32 bound_left;                                // at 0x4F4
    f32 bound_bottom;                              // at 0x4F8
    f32 bound_right;                               // at 0x4FC
    f32 bound_top;                                 // at 0x500
    f32 dist_speed_pos;                            // at 0x504
    f32 dist_speed_neg;                            // at 0x508
    f32 ah_circle_radius_sq;                       // at 0x50C
    f32 dist_scale;                                // at 0x510
    f32 dist_min;                                  // at 0x514
    void (*f_0x518)(s32 chan);                     // at 0x518
    u8 UNK_0x51C;                                  // at 0x51C
    u8 f_0x51D;                                    // at 0x51D
    u8 f_0x51E;                                    // at 0x51E
    u8 dpdIssued;                                  // at 0x51F
    u8 dpdEnabled;                                 // at 0x520
    u8 dpdCmd;                                     // at 0x521
    u8 dpdPreCallbackDone;                         // at 0x522
    u8 dpdPostCallbackDone;                        // at 0x523
} KPADInsideStatus;

#define KPAD_BTN_NO_RPT_DELAY 40000

extern KPADInsideStatus inside_kpads[4];

void KPADSetBtnRepeat(s32 chan, f32 delay_sec, f32 pulse_sec);

void KPADSetPosParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetHoriParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetDistParam(s32 chan, f32 playRadius, f32 sensitivity);
void KPADSetAccParam(s32 chan, f32 playRadius, f32 sensitivity);

void KPADSetSensorHeight(s32 chan, f32 level);

s32 KPADRead(s32 chan, KPADStatus* pSamples, s32 numSamples);

void KPADInit(void);

void KPADSetControlDpdCallback(s32 chan, KPADCallback cb);

void KPADDisableDPD(s32 chan);
void KPADEnableDPD(s32 chan);

#ifdef __cplusplus
}
#endif
#endif
