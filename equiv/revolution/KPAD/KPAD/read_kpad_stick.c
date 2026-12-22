// Behaviour-equivalent tier (plan 96, pilot 2): the stick of one sample, as the extension's
// device type and format say, clamped into the play area by the configured curve.
#include <revolution/KPAD.h>

extern s32 kp_stick_clamp_cross;
extern s32 kp_fs_fstick_min;
extern s32 kp_fs_fstick_max;
extern s32 kp_cl_stick_min;
extern s32 kp_cl_stick_max;
extern s32 kp_cl_trigger_min;
extern s32 kp_cl_trigger_max;
extern Vec2 Vec2_0;

void clamp_stick_circle(Vec2* pOut, s32 x, s32 y, s32 min, s32 max);
void clamp_stick_cross(Vec2* pOut, s32 x, s32 y, s32 min, s32 max);

void read_kpad_stick(KPADInsideStatus* kp, KPADUnifiedWpadStatus* pStatus) {
    void (*clamp)(Vec2*, s32, s32, s32, s32) =
        kp_stick_clamp_cross ? clamp_stick_circle : clamp_stick_cross;

    if (pStatus->u.core.dev == WPAD_DEV_FREESTYLE) {
        WPADFSStatus* fs = (WPADFSStatus*)&pStatus->u.core;

        if (pStatus->fmt == WPAD_FMT_FS_BTN || pStatus->fmt == WPAD_FMT_FS_BTN_ACC ||
            pStatus->fmt == WPAD_FMT_FS_BTN_ACC_DPD) {
            if (kp->f_0x51E) {
                kp->f_0x51E = 0;
                kp->status.ex_status.fs.stick = Vec2_0;
                kp->status.ex_status.fs.acc.x = 0.0f;
                kp->status.ex_status.fs.acc.y = -1.0f;
                kp->status.ex_status.fs.acc.z = 0.0f;
                kp->status.ex_status.fs.acc_value = 1.0f;
                kp->status.ex_status.fs.acc_speed = 0.0f;
            }

            clamp(&kp->status.ex_status.fs.stick, fs->fsStickX, fs->fsStickY,
                  kp_fs_fstick_min, kp_fs_fstick_max);
        }
    } else if (pStatus->u.core.dev == WPAD_DEV_CLASSIC) {
        WPADCLStatus* cl = (WPADCLStatus*)&pStatus->u.core;

        if (pStatus->fmt == WPAD_FMT_CLASSIC_BTN || pStatus->fmt == WPAD_FMT_CLASSIC_BTN_ACC ||
            pStatus->fmt == WPAD_FMT_CLASSIC_BTN_ACC_DPD) {
            if (kp->f_0x51E) {
                kp->f_0x51E = 0;
                kp->status.ex_status.cl.release = 0;
                kp->status.ex_status.cl.trig = 0;
                kp->status.ex_status.cl.hold = 0;
                kp->status.ex_status.cl.lstick = Vec2_0;
                kp->status.ex_status.cl.rstick = Vec2_0;
                kp->status.ex_status.cl.ltrigger = 0.0f;
                kp->status.ex_status.cl.rtrigger = 0.0f;
                kp->btn_cl_repeat_time = 0;
                kp->btn_cl_repeat_next = kp->btn_repeat_delay;
            }

            clamp(&kp->status.ex_status.cl.lstick, cl->clLStickX, cl->clLStickY,
                  kp_cl_stick_min, kp_cl_stick_max);
            clamp(&kp->status.ex_status.cl.rstick, cl->clRStickX, cl->clRStickY,
                  kp_cl_stick_min, kp_cl_stick_max);

            if (cl->clTriggerL <= kp_cl_trigger_min) {
                kp->status.ex_status.cl.ltrigger = 0.0f;
            } else if (cl->clTriggerL >= kp_cl_trigger_max) {
                kp->status.ex_status.cl.ltrigger = 1.0f;
            } else {
                kp->status.ex_status.cl.ltrigger =
                    (f32)(cl->clTriggerL - kp_cl_trigger_min) / (f32)(kp_cl_trigger_max - kp_cl_trigger_min);
            }

            if (cl->clTriggerR <= kp_cl_trigger_min) {
                kp->status.ex_status.cl.rtrigger = 0.0f;
            } else if (cl->clTriggerR >= kp_cl_trigger_max) {
                kp->status.ex_status.cl.rtrigger = 1.0f;
            } else {
                kp->status.ex_status.cl.rtrigger =
                    (f32)(cl->clTriggerR - kp_cl_trigger_min) / (f32)(kp_cl_trigger_max - kp_cl_trigger_min);
            }
        }
    }
}
