#include <revolution/KPAD.h>
#include <revolution/OS.h>
#include <math.h>

KPADInsideStatus inside_kpads[4];

extern f32 kp_err_near_pos;
extern f32 kp_err_first_inpr;
extern f32 kp_err_dist_max;
extern f32 kp_err_next_inpr;
extern f32 kp_err_outside_frame;
extern f32 kp_err_dist_speed;
extern f32 kp_ah_circle_radius;
extern f32 kp_acc_horizon_pw;
extern f32 kp_ah_circle_pw;
extern f32 kp_rm_acc_max;
extern f32 kp_fs_acc_max;
extern f32 kp_err_dist_min;
extern f32 kp_dist_vv1;
extern u16 kp_ah_circle_ct;
extern Vec2 Vec2_0;
extern f32 lbl_804BEDBC;
extern f32 idist_org;
extern f32 iaccXY_nrm_hori;
extern f32 lbl_804BD56C;
extern f32 isec_nrm_hori;
extern f32 lbl_804BD574;
extern f32 icenter_org;
extern f32 lbl_804BEDAC;
extern f32 kp_obj_interval;
extern f32 lbl_804C0FC8;
extern f32 lbl_804C0FD4;
extern f32 lbl_804C0FDC;
extern f32 lbl_804C0FE4;
extern f32 lbl_804C0FE8;
extern f32 lbl_804C0FEC;
extern f32 lbl_804C0FCC;

static const char* __KPADVersion = "<< RVL_SDK - KPAD >>";

void KPADiSamplingCallback(s32 chan);
void reset_kpad(KPADInsideStatus* kp);
void read_kpad_stick(KPADInsideStatus* kp, KPADUnifiedWpadStatus* pStatus);
void read_kpad_acc(KPADInsideStatus* kp, KPADUnifiedWpadStatus* pStatus);
void read_kpad_dpd(KPADInsideStatus* kp, KPADUnifiedWpadStatus* pStatus);

void KPADSetBtnRepeat(s32 chan, f32 delay_sec, f32 pulse_sec) {
    KPADInsideStatus* kp = &inside_kpads[chan];

    if (pulse_sec) {
        kp->btn_repeat_delay = (u16)(s32)(delay_sec * 200.0f + 0.5f);
        kp->btn_repeat_pulse = (u16)(s32)(pulse_sec * 200.0f + 0.5f);
    } else {
        kp->btn_repeat_delay = KPAD_BTN_NO_RPT_DELAY;
        kp->btn_repeat_pulse = 0;
    }

    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;
    kp->btn_cl_repeat_time = 0;
    kp->btn_cl_repeat_next = kp->btn_repeat_delay;
}

void KPADSetPosParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].pos_play_radius = play_radius;
    inside_kpads[chan].pos_sensitivity = sensitivity;
}

void KPADSetHoriParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].hori_play_radius = play_radius;
    inside_kpads[chan].hori_sensitivity = sensitivity;
}

void KPADSetDistParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].dist_play_radius = play_radius;
    inside_kpads[chan].dist_sensitivity = sensitivity;
}

void KPADSetAccParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].acc_play_radius = play_radius;
    inside_kpads[chan].acc_sensitivity = sensitivity;
}

s32 KPADRead(s32 chan, KPADStatus* pSamples, s32 numSamples) {
    KPADInsideStatus* kp = &inside_kpads[chan];
    KPADUnifiedWpadStatus* pRing;
    KPADStatus* pOut;
    BOOL enabled;
    s32 result;
    s32 i;
    s32 count;
    s32 j;
    s32 k;

    enabled = OSDisableInterrupts();
    if (kp->UNK_0x51C) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    kp->UNK_0x51C = 1;
    result = WPADProbe(chan, NULL);

    if (result == WPAD_ERR_NO_CONTROLLER && kp->dpd_ctrl_callback != NULL) {
        if (kp->dpdPreCallbackDone && !kp->dpdPostCallbackDone) {
            kp->dpdPostCallbackDone = 1;
            kp->dpd_ctrl_callback(chan, 1);
            kp->dpdPreCallbackDone = 0;
        }
        kp->dpdIssued = 0;
    }
    OSRestoreInterrupts(enabled);

    if (kp->f_0x51D) {
        kp->status.wpad_err = result;
        reset_kpad(kp);
    }

    WPADSetSamplingCallback(chan, KPADiSamplingCallback);

    if (kp->f_0x10F == 0 || pSamples == NULL || numSamples == 0) {
        kp->UNK_0x51C = 0;
        return 0;
    }

    enabled = OSDisableInterrupts();
    count = kp->f_0x10F;
    if (count > numSamples) {
        count = numSamples;
    }
    kp->f_0x10F = 0;

    i = kp->f_0x10E - count;
    if (i < 0) {
        i += 16;
    }

    pOut = pSamples;
    for (j = 0; j < count; j++) {
        pRing = &kp->uniRingBuf[i];
        i = (i + 1) & 15;

        for (k = 0; k < 0x38 / 2; k++) {
            ((u16*)pOut)[k] = ((u16*)pRing)[k];
        }
        memcpy(pOut, kp, 0x84);
        pOut++;
    }
    OSRestoreInterrupts(enabled);

    {
        WPADAccGravityUnit gravity;

        WPADGetAccGravityUnit(chan, 0, &gravity);
        WPADGetAccGravityUnit(chan, 1, &gravity);
    }

    pOut = pSamples;
    for (j = 0; j < count; j++, pOut++) {
        pRing = &kp->uniRingBuf[(kp->f_0x10E - count + j) & 15];

        kp->status.hold = kp->status.trig = kp->status.release = 0;

        if (pRing->u.core.dev != kp->status.dev_type) {
            u8 err = pRing->u.core.err + 2;

            if (err <= 2) {
                kp->status.dev_type = pRing->u.core.dev;
                kp->f_0x51E = 1;
            }
        }
        kp->status.data_format = pRing->fmt;

        switch (pRing->u.core.err) {
        case WPAD_ERR_OK:
            read_kpad_stick(kp, pRing);
            /* fallthrough */
        case WPAD_ERR_CORRUPTED:
            read_kpad_acc(kp, pRing);
            read_kpad_dpd(kp, pRing);
            break;
        default:
            kp->status.dpd_valid_fg = 0;
            break;
        }
    }

    kp->UNK_0x51C = 0;
    return count;
}

void KPADInit(void) {
    s32 i;
    s32 idx;
    KPADInsideStatus* kp;
    f32 x;
    f32 y;
    f32 z;

    WPADInit();
    while (WPADGetStatus() != WPAD_LIB_STATUS_3) {
    }

    memset(inside_kpads, 0, sizeof(inside_kpads));
    kp_err_dist_max = 1.0f + (f32)(u8)WPADGetDpdSensitivity();

    for (i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        kp = &inside_kpads[i];

        kp->dpdEnabled = TRUE;
        kp->dpdCmd = 0;
        kp->status.dev_type = WPAD_DEV_NOT_FOUND;
        kp->status.data_format = 0;
        kp->f_0xA4 = idist_org;
        kp->f_0xA8 = iaccXY_nrm_hori;
        kp->f_0xAC = lbl_804BD56C;
        kp->rot_sin = isec_nrm_hori;
        kp->rot_cos = lbl_804BD574;
        kp->sensor_height = icenter_org;
        kp->sensor_level = lbl_804BEDAC;

        x = 1.0f;
        y = 0.75f;
        z = sqrt(x * x + y * y);
        if (kp->sensor_height < 0.0f) {
            x += kp->sensor_height;
        } else {
            x -= kp->sensor_height;
        }
        if (kp->sensor_level < 0.0f) {
            y += kp->sensor_level;
        } else {
            y -= kp->sensor_level;
        }
        if (x >= y) {
            x = y;
        }
        kp->sensor_factor = z / x;

        kp->pos_play_radius = kp->hori_play_radius = kp->dist_play_radius = kp->acc_play_radius = 0.0f;
        kp->pos_sensitivity = kp->hori_sensitivity = kp->dist_sensitivity = kp->acc_sensitivity = 1.0f;

        kp->btn_repeat_delay = KPAD_BTN_NO_RPT_DELAY;
        kp->btn_repeat_pulse = 0;
        kp->btn_repeat_time = 0;
        kp->btn_repeat_next = kp->btn_repeat_delay;
        kp->btn_cl_repeat_time = 0;
        kp->btn_cl_repeat_next = kp->btn_repeat_delay;

        if (WPADGetSensorBarPosition() == WPAD_SENSOR_BAR_TOP) {
            kp->sensor_height = 0.0f;
            kp->sensor_level = lbl_804C0FE8;
        } else {
            kp->sensor_height = 0.0f;
            kp->sensor_level = lbl_804C0FEC;
        }

        x = 1.0f;
        y = 0.75f;
        z = sqrt(x * x + y * y);
        if (kp->sensor_height < 0.0f) {
            x += kp->sensor_height;
        } else {
            x -= kp->sensor_height;
        }
        if (kp->sensor_level < 0.0f) {
            y += kp->sensor_level;
        } else {
            y -= kp->sensor_level;
        }
        if (x >= y) {
            x = y;
        }
        kp->sensor_factor = z / x;

        idx = 0;
        do {
            kp->uniRingBuf[idx].u.core.err = WPAD_ERR_NO_CONTROLLER;
        } while (++idx < 16);
    }

    x = kp_obj_interval;
    {
        BOOL enabled = OSDisableInterrupts();

        kp_obj_interval = x;
        x = x / lbl_804C0FD4;
        kp_err_dist_min = x;
        kp_dist_vv1 = x;
        OSRestoreInterrupts(enabled);
    }

    for (i = WPAD_MAX_CONTROLLERS - 1; i >= 0; i--) {
        WPADControlMotor(i, 0);
        inside_kpads[i].f_0x51D = 1;
    }

    OSRegisterVersion(__KPADVersion);
}

void KPADDisableDPD(s32 chan) {
    inside_kpads[chan].dpdEnabled = FALSE;
}

void KPADEnableDPD(s32 chan) {
    inside_kpads[chan].dpdEnabled = TRUE;
}

void KPADiControlDpdCallback(s32 chan, s32 result) {
    KPADInsideStatus* kp = &inside_kpads[chan];

    if (result == WPAD_ERR_OK) {
        if (kp->dpd_ctrl_callback && !kp->dpdPostCallbackDone) {
            kp->dpdPostCallbackDone = TRUE;
            kp->dpd_ctrl_callback(chan, 1);
            kp->dpdPreCallbackDone = FALSE;
        }
    }
    kp->dpdIssued = FALSE;
}

void KPADSetControlDpdCallback(s32 chan, KPADControlDpdCallback callback) {
    BOOL enabled = OSDisableInterrupts();

    inside_kpads[chan].dpd_ctrl_callback = callback;
    OSRestoreInterrupts(enabled);
}

void KPADiControlDpdCallback(s32 chan, s32 result);

void KPADiSamplingCallback(s32 chan) {
    static struct {
        u8 dpd;
        u8 fmt;
    } table[] = {{0, WPAD_FMT_CORE_BTN_ACC},    {3, WPAD_FMT_CORE_BTN_ACC_DPD},
                 {0, WPAD_FMT_FS_BTN_ACC},      {1, WPAD_FMT_FS_BTN_ACC_DPD},
                 {0, WPAD_FMT_CLASSIC_BTN_ACC}, {1, WPAD_FMT_CLASSIC_BTN_ACC_DPD}};
    KPADInsideStatus* kp = &inside_kpads[chan];
    KPADUnifiedWpadStatus* uwp;
    s32 result;
    s32 type;
    u32 idx;
    u32 curDpd;
    u32 entry;

    result = WPADProbe(chan, &type);
    if (result == WPAD_ERR_NO_CONTROLLER) {
        goto finish;
    }

    idx = kp->f_0x10E;
    if (idx >= 16) {
        idx = 0;
    }
    uwp = &kp->uniRingBuf[idx];
    WPADRead(chan, (WPADStatus*)uwp);
    uwp->fmt = WPADGetDataFormat(chan);
    kp->f_0x10E = idx + 1;
    if (kp->f_0x10F < 16) {
        kp->f_0x10F++;
    }

    switch (type) {
    case 0:
    case 0xFB:
    case 0xFC:
    case 0xFF:
        entry = 0;
        break;
    case 1:
        entry = 2;
        break;
    case 2:
        entry = 4;
        break;
    default:
        goto finish;
    }

    if (kp->dpdEnabled) {
        entry++;
    }
    curDpd = WPADIsDpdEnabled(chan) ? kp->dpdCmd : 0;

    if (curDpd != table[entry].dpd) {
        if (kp->dpd_ctrl_callback && !kp->dpdPreCallbackDone) {
            kp->dpdPreCallbackDone = TRUE;
            kp->dpd_ctrl_callback(chan, 0);
            kp->dpdPostCallbackDone = FALSE;
        }
        if (!kp->dpdIssued) {
            kp->dpdIssued = TRUE;
            if (WPADControlDpd(chan, table[entry].dpd, KPADiControlDpdCallback) == WPAD_ERR_OK) {
                kp->dpdCmd = table[entry].dpd;
            }
        }
    } else if (uwp->fmt != table[entry].fmt) {
        WPADSetDataFormat(chan, table[entry].fmt);
    }

finish:
    if (kp->f_0x518) {
        kp->f_0x518(chan);
    }
}

void clamp_stick_circle(Vec2* pOut, s32 x, s32 y, s32 min, s32 max) {
    f32 fx = (f32)x;
    f32 fy = (f32)y;
    f32 fmin = (f32)min;
    f32 fmax = (f32)max;
    f32 len = (f32)sqrt(fx * fx + fy * fy);

    if (len <= fmin) {
        pOut->x = pOut->y = 0.0f;
    } else if (len >= fmax) {
        pOut->x = fx / len;
        pOut->y = fy / len;
    } else {
        f32 scale = (len - fmin) / (fmax - fmin) / len;
        pOut->x = fx * scale;
        pOut->y = fy * scale;
    }
}

void clamp_stick_cross(Vec2* pOut, s32 x, s32 y, s32 min, s32 max) {
    if (x < 0) {
        if (-x <= min) {
            pOut->x = 0.0f;
        } else if (-x >= max) {
            pOut->x = 1.0f;
        } else {
            pOut->x = (f32) - (x + min) / (f32)(max - min);
        }
        pOut->x = -pOut->x;
    } else {
        if (x <= min) {
            pOut->x = 0.0f;
        } else if (x >= max) {
            pOut->x = 1.0f;
        } else {
            pOut->x = (f32)(x - min) / (f32)(max - min);
        }
    }

    if (y < 0) {
        if (-y <= min) {
            pOut->y = 0.0f;
        } else if (-y >= max) {
            pOut->y = 1.0f;
        } else {
            pOut->y = (f32) - (y + min) / (f32)(max - min);
        }
        pOut->y = -pOut->y;
    } else {
        if (y <= min) {
            pOut->y = 0.0f;
        } else if (y >= max) {
            pOut->y = 1.0f;
        } else {
            pOut->y = (f32)(y - min) / (f32)(max - min);
        }
    }

    {
        f32 len = pOut->x * pOut->x + pOut->y * pOut->y;

        if (len > 1.0f) {
            len = (f32)sqrt(len);
            pOut->x /= len;
            pOut->y /= len;
        }
    }
}

void calc_button_repeat(KPADInsideStatus* kp, u32 format, u16 time) {
    if (kp->status.trig || kp->status.release) {
        kp->btn_repeat_time = 0;
        kp->btn_repeat_next = kp->btn_repeat_delay;
        if (kp->status.trig) {
            if (kp->btn_repeat_pulse) {
                kp->status.hold |= 0x80000000;
            }
        }
    } else if (kp->status.hold) {
        kp->btn_repeat_time += time;
        if (kp->btn_repeat_time >= KPAD_BTN_NO_RPT_DELAY) {
            kp->btn_repeat_time -= KPAD_BTN_NO_RPT_DELAY;
        }
        if (kp->btn_repeat_time >= kp->btn_repeat_next) {
            kp->status.hold |= 0x80000000;
            kp->btn_repeat_next += kp->btn_repeat_pulse;
            if (kp->btn_repeat_time >= KPAD_BTN_NO_RPT_DELAY / 2) {
                kp->btn_repeat_time -= KPAD_BTN_NO_RPT_DELAY / 2;
                kp->btn_repeat_next -= KPAD_BTN_NO_RPT_DELAY / 2;
            }
        }
    }

    if (format != 2) {
        return;
    }

    if (kp->status.ex_status.cl.trig || kp->status.ex_status.cl.release) {
        kp->btn_cl_repeat_time = 0;
        kp->btn_cl_repeat_next = kp->btn_repeat_delay;
        if (kp->status.ex_status.cl.trig) {
            if (kp->btn_repeat_pulse) {
                kp->status.ex_status.cl.hold |= 0x80000000;
            }
        }
    } else if (kp->status.ex_status.cl.hold) {
        kp->btn_cl_repeat_time += time;
        if (kp->btn_cl_repeat_time >= KPAD_BTN_NO_RPT_DELAY) {
            kp->btn_cl_repeat_time -= KPAD_BTN_NO_RPT_DELAY;
        }
        if (kp->btn_cl_repeat_time >= kp->btn_cl_repeat_next) {
            kp->status.ex_status.cl.hold |= 0x80000000;
            kp->btn_cl_repeat_next += kp->btn_repeat_pulse;
            if (kp->btn_cl_repeat_time >= KPAD_BTN_NO_RPT_DELAY / 2) {
                kp->btn_cl_repeat_time -= KPAD_BTN_NO_RPT_DELAY / 2;
                kp->btn_cl_repeat_next -= KPAD_BTN_NO_RPT_DELAY / 2;
            }
        }
    }
}

void calc_acc_horizon(KPADInsideStatus* kp) {
    f32 mag = (f32)sqrt(kp->f_0x4A4 * kp->f_0x4A4 + kp->f_0x4A8 * kp->f_0x4A8);
    f32 nx;
    f32 ny;
    f32 x;
    f32 y;
    f32 len;
    f32 dx;
    f32 dy;

    if (mag == 0.0f || mag >= 2.0f) {
        return;
    }

    nx = kp->f_0x4A4 / mag;
    ny = kp->f_0x4A8 / mag;
    if (mag > 1.0f) {
        mag = 2.0f - mag;
    }

    mag *= mag * kp_acc_horizon_pw;

    x = kp->screen_w + mag * (kp->f_0xA8 * nx + kp->f_0xAC * ny - kp->screen_w);
    y = kp->screen_h + mag * (kp->f_0xAC * nx - kp->f_0xA8 * ny - kp->screen_h);

    len = (f32)sqrt(x * x + y * y);
    if (len == 0.0f) {
        return;
    }

    kp->screen_w = x / len;
    kp->screen_h = y / len;
    kp->f_0x4C0 += kp_ah_circle_pw * (kp->screen_w - kp->f_0x4C0);
    kp->f_0x4C4 += kp_ah_circle_pw * (kp->screen_h - kp->f_0x4C4);

    dx = kp->screen_w - kp->f_0x4C0;
    dy = kp->screen_h - kp->f_0x4C4;
    if (dx * dx + dy * dy <= kp->ah_circle_radius_sq) {
        if (kp->f_0x4C8 > 0) {
            kp->f_0x4C8--;
        }
    } else {
        kp->f_0x4C8 = kp_ah_circle_ct;
    }
}

void calc_acc_vertical(KPADInsideStatus* kp) {
    f32 sum;
    f32 mag;
    f32 az;
    f32 mag2;
    f32 nx;
    f32 len;

    sum = kp->f_0x4A4 * kp->f_0x4A4 + kp->f_0x4A8 * kp->f_0x4A8;
    mag = (f32)sqrt(sum);
    az = -kp->f_0x4AC;
    mag2 = (f32)sqrt(sum + az * az);

    if (mag2 == 0.0f || mag2 >= 2.0f) {
        return;
    }

    nx = mag / mag2;
    az /= mag2;
    if (mag2 > 1.0f) {
        mag2 = 2.0f - mag2;
    }

    mag2 *= mag2 * kp_acc_horizon_pw;

    sum = kp->status.acc_vertical.x + mag2 * (nx - kp->status.acc_vertical.x);
    mag = kp->status.acc_vertical.y + mag2 * (az - kp->status.acc_vertical.y);

    len = (f32)sqrt(sum * sum + mag * mag);
    if (len == 0.0f) {
        return;
    }

    kp->status.acc_vertical.x = sum / len;
    kp->status.acc_vertical.y = mag / len;
}

static f32 clamp_acc(f32 value, f32 mag) {
    if (value < 0.0f) {
        if (value < -mag) {
            return -mag;
        }
    } else if (value > mag) {
        return mag;
    }

    return value;
}

static void calc_acc(KPADInsideStatus* kp, f32* pAcc, f32 acc) {
    f32 f1;
    f32 f2 = acc - *pAcc;

    if (f2 < 0.0f) {
        f1 = -f2;
    } else {
        f1 = f2;
    }

    if (f1 >= kp->acc_play_radius) {
        f1 = 1.0f;
    } else {
        f1 /= kp->acc_play_radius;
        f1 *= f1;
        f1 *= f1;
    }
    f1 *= kp->acc_sensitivity;
    *pAcc += f1 * f2;
}

void read_kpad_acc(KPADInsideStatus* kp, KPADUnifiedWpadStatus* uwp) {
    KPADStatus* sp = &kp->status;
    WPADFSStatus* fs = (WPADFSStatus*)uwp;
    Vec vec;

    switch (uwp->fmt) {
    case WPAD_FMT_CORE_BTN_ACC:
    case WPAD_FMT_CORE_BTN_ACC_DPD:
    case WPAD_FMT_FS_BTN_ACC:
    case WPAD_FMT_FS_BTN_ACC_DPD:
    case WPAD_FMT_CLASSIC_BTN_ACC:
    case WPAD_FMT_CLASSIC_BTN_ACC_DPD:
        break;
    default:
        return;
    }

    kp->f_0x4A4 = clamp_acc((f32)-uwp->u.core.accX * kp->acc_scale_x, kp_rm_acc_max);
    kp->f_0x4A8 = clamp_acc((f32)-uwp->u.core.accZ * kp->acc_scale_z, kp_rm_acc_max);
    kp->f_0x4AC = clamp_acc((f32)uwp->u.core.accY * kp->acc_scale_y, kp_rm_acc_max);

    vec = sp->acc;

    calc_acc(kp, &sp->acc.x, kp->f_0x4A4);
    calc_acc(kp, &sp->acc.y, kp->f_0x4A8);
    calc_acc(kp, &sp->acc.z, kp->f_0x4AC);
    sp->acc_value = (f32)sqrt(sp->acc.x * sp->acc.x + sp->acc.y * sp->acc.y + sp->acc.z * sp->acc.z);

    vec.x -= sp->acc.x;
    vec.y -= sp->acc.y;
    vec.z -= sp->acc.z;
    sp->acc_speed = (f32)sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);

    calc_acc_horizon(kp);
    calc_acc_vertical(kp);

    if (uwp->u.core.err != WPAD_ERR_OK || uwp->u.core.dev != WPAD_DEV_FREESTYLE ||
        (uwp->fmt != WPAD_FMT_FS_BTN_ACC && uwp->fmt != WPAD_FMT_FS_BTN_ACC_DPD)) {
        return;
    }

    vec = sp->ex_status.fs.acc;

    calc_acc(kp, &sp->ex_status.fs.acc.x, clamp_acc((f32)-fs->fsAccX * kp->fs_acc_scale_x, kp_fs_acc_max));
    calc_acc(kp, &sp->ex_status.fs.acc.y, clamp_acc((f32)-fs->fsAccZ * kp->fs_acc_scale_z, kp_fs_acc_max));
    calc_acc(kp, &sp->ex_status.fs.acc.z, clamp_acc((f32)fs->fsAccY * kp->fs_acc_scale_y, kp_fs_acc_max));
    sp->ex_status.fs.acc_value = (f32)sqrt(sp->ex_status.fs.acc.x * sp->ex_status.fs.acc.x +
                                           sp->ex_status.fs.acc.y * sp->ex_status.fs.acc.y +
                                           sp->ex_status.fs.acc.z * sp->ex_status.fs.acc.z);

    vec.x -= sp->ex_status.fs.acc.x;
    vec.y -= sp->ex_status.fs.acc.y;
    vec.z -= sp->ex_status.fs.acc.z;
    sp->ex_status.fs.acc_speed = (f32)sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
}

void calc_dpd_variable(KPADInsideStatus* kp, s8 valid_fg_next) {
    KPADStatus* sp = &kp->status;
    f32 f1;
    f32 f2;
    f32 f4;
    f32 dist;
    Vec2 pos;
    Vec2 vec;

    if (valid_fg_next == 0) {
        sp->dpd_valid_fg = 0;
        return;
    }

    pos.x = kp->rot_sin * kp->rot_x + kp->rot_cos * kp->rot_y;
    pos.y = kp->rot_cos * kp->rot_x - kp->rot_sin * kp->rot_y;

    if (sp->dpd_valid_fg == 0) {
        sp->horizon = pos;
        sp->hori_vec = Vec2_0;
        sp->hori_speed = 0.0f;
    } else {
        vec.x = pos.x - sp->horizon.x;
        vec.y = pos.y - sp->horizon.y;
        f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);

        if (f1 >= kp->hori_play_radius) {
            f4 = 1.0f;
        } else {
            f4 = f1 / kp->hori_play_radius;
            f4 *= f4;
            f4 *= f4;
        }
        f4 *= kp->hori_sensitivity;

        vec.x = f4 * vec.x + sp->horizon.x;
        vec.y = f4 * vec.y + sp->horizon.y;
        f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);
        vec.x /= f1;
        vec.y /= f1;

        sp->hori_vec.x = vec.x - sp->horizon.x;
        sp->hori_vec.y = vec.y - sp->horizon.y;
        sp->hori_speed = (f32)sqrt(sp->hori_vec.x * sp->hori_vec.x + sp->hori_vec.y * sp->hori_vec.y);

        sp->horizon = vec;
    }

    dist = kp->dist_scale / kp->scale;

    if (sp->dpd_valid_fg == 0) {
        sp->dist = dist;
        sp->dist_vec = 0.0f;
        sp->dist_speed = 0.0f;
    } else {
        f2 = dist - sp->dist;
        if (f2 < 0.0f) {
            f1 = -f2;
        } else {
            f1 = f2;
        }

        if (f1 >= kp->dist_play_radius) {
            f1 = 1.0f;
        } else {
            f1 /= kp->dist_play_radius;
            f1 *= f1;
            f1 *= f1;
        }
        f1 *= kp->dist_sensitivity;

        sp->dist_vec = f1 * f2;
        if (sp->dist_vec < 0.0f) {
            sp->dist_speed = -sp->dist_vec;
        } else {
            sp->dist_speed = sp->dist_vec;
        }
        sp->dist += sp->dist_vec;
    }

    pos.x = (kp->selected[0].pos.x + kp->selected[1].pos.x) * lbl_804C0FCC;
    pos.y = (kp->selected[0].pos.y + kp->selected[1].pos.y) * lbl_804C0FCC;

    f1 = kp->rot_x * kp->rot_sin + kp->rot_y * kp->rot_cos;
    f2 = -kp->rot_y * kp->rot_sin + kp->rot_x * kp->rot_cos;
    vec.x = f1 * pos.x - f2 * pos.y;
    vec.y = f2 * pos.x + f1 * pos.y;

    vec.x = (kp->sensor_height - vec.x) * kp->sensor_factor;
    vec.y = (kp->sensor_level - vec.y) * kp->sensor_factor;

    pos.x = -kp->f_0xAC * vec.x + kp->f_0xA8 * vec.y;
    pos.y = -kp->f_0xA8 * vec.x - kp->f_0xAC * vec.y;

    if (sp->dpd_valid_fg == 0) {
        sp->pos = pos;
        sp->vec = Vec2_0;
        sp->speed = 0.0f;
    } else {
        vec.x = pos.x - sp->pos.x;
        vec.y = pos.y - sp->pos.y;
        f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);

        if (f1 >= kp->pos_play_radius) {
            f2 = 1.0f;
        } else {
            f2 = f1 / kp->pos_play_radius;
            f2 *= f2;
            f2 *= f2;
        }
        f2 *= kp->pos_sensitivity;

        sp->vec.x = f2 * vec.x;
        sp->vec.y = f2 * vec.y;
        sp->speed = (f32)sqrt(sp->vec.x * sp->vec.x + sp->vec.y * sp->vec.y);

        sp->pos.x += sp->vec.x;
        sp->pos.y += sp->vec.y;
    }

    sp->dpd_valid_fg = valid_fg_next;
}

s32 select_1obj_continue(KPADInsideStatus* kp) {
    f32 best = kp_err_near_pos * kp_err_near_pos;
    KPADPoint* pObj;
    KPADPoint* pPoint;
    KPADPoint* pBestObj;
    KPADPoint* pBestPoint;

    pObj = kp->selected;
    do {
        if (pObj->valid == 0 && pObj->link == 0) {
        pPoint = kp->points;
        do {
            if (pPoint->valid == 0) {
                f32 dx = pObj->pos.x - pPoint->pos.x;
                f32 dy = pObj->pos.y - pPoint->pos.y;
                f32 dist = dx * dx + dy * dy;

                if (dist < best) {
                    best = dist;
                    pBestObj = pObj;
                    pBestPoint = pPoint;
                }
            }
            pPoint++;
        } while (pPoint < kp->selected);
        }
        pObj++;
    } while (pObj < kp->selected + 2);

    if (best == kp_err_near_pos * kp_err_near_pos) {
        return 0;
    }

    *pBestObj = *pBestPoint;

    {
        f32 rx = kp->rot_sin * kp->screen_w + kp->rot_cos * kp->screen_h;
        f32 ry = kp->rot_cos * kp->screen_w - kp->rot_sin * kp->screen_h;
        f32 ox;
        f32 oy;

        kp->rot_x = rx;
        kp->rot_y = ry;
        ox = kp->scale * rx;
        oy = kp->scale * ry;

        if (pBestObj == &kp->selected[0]) {
            kp->selected[1].pos.x = pBestObj->pos.x + ox;
            kp->selected[1].pos.y = pBestObj->pos.y + oy;
            kp->selected[1].valid = 0;
            kp->selected[1].link = -1;
        } else {
            kp->selected[0].pos.x = pBestObj->pos.x - ox;
            kp->selected[0].pos.y = pBestObj->pos.y - oy;
            kp->selected[0].valid = 0;
            kp->selected[0].link = -1;
        }
    }

    if (kp->status.dpd_valid_fg < 0) {
        return -1;
    }
    return 1;
}


s32 select_1obj_first(KPADInsideStatus* kp) {
    f32 rx = kp->rot_sin * kp->screen_w + kp->rot_cos * kp->screen_h;
    f32 ry = kp->rot_cos * kp->screen_w - kp->rot_sin * kp->screen_h;
    KPADPoint* pPoint;
    rx *= kp->scale_0x4A0;
    ry *= kp->scale_0x4A0;

    pPoint = kp->points;
    do {
        if (pPoint->valid == 0) {
            Vec2 v1;
            Vec2 v2;

            v1.x = pPoint->pos.x - rx;
            v1.y = pPoint->pos.y - ry;
            v2.x = pPoint->pos.x + rx;
            v2.y = pPoint->pos.y + ry;

            if (v1.x <= kp->bound_left || v1.x >= kp->bound_right || v1.y <= kp->bound_bottom ||
                v1.y >= kp->bound_top) {
                if (v2.x > kp->bound_left && v2.x < kp->bound_right && v2.y > kp->bound_bottom &&
                    v2.y < kp->bound_top) {
                    kp->selected[1] = *pPoint;
                    kp->selected[0].pos = v1;
                    kp->selected[0].valid = 0;
                    kp->selected[0].link = -1;
                    return -1;
                }
            } else {
                if (v2.x <= kp->bound_left || v2.x >= kp->bound_right || v2.y <= kp->bound_bottom ||
                    v2.y >= kp->bound_top) {
                    kp->selected[0] = *pPoint;
                    kp->selected[1].pos = v2;
                    kp->selected[1].valid = 0;
                    kp->selected[1].link = -1;
                    return -1;
                }
            }
        }
        pPoint++;
    } while (pPoint < kp->points + 4);
    return 0;
}

// TODO(fork): 99.10% registers: dx/dy land in f28/f27 and the normalised products in f7/f4, where retail keeps
// them in f27/f28 and multiplies in place.
s32 select_2obj_first(KPADInsideStatus* kp) {
    f32 max = kp_err_first_inpr;
    KPADPoint* pA;
    KPADPoint* pB;
    KPADPoint* pFirst;
    KPADPoint* pSecond;
    f32 dx;
    f32 dy;
    f32 len;
    f32 inv;
    Vec2 v;
    f32 dist;
    f32 proj;

    pA = kp->points;
    do {
        if (pA->valid == 0) {
            pB = pA + 1;
            do {
                if (pB->valid != 0) {
                    continue;
                }
                dx = pB->pos.x - pA->pos.x;
                dy = pB->pos.y - pA->pos.y;
                len = (f32)sqrt(dx * dx + dy * dy);
                inv = 1.0f / len;
                v.x = kp->rot_sin * (dx * inv) + kp->rot_cos * (dy * inv);
                v.y = kp->rot_cos * (dx * inv) - kp->rot_sin * (dy * inv);
                dist = kp->dist_scale * inv;
                if (dist <= kp->dist_min || dist >= kp_err_dist_max) {
                    continue;
                }
                proj = kp->screen_w * v.x + kp->screen_h * v.y;
                if (proj < 0.0f) {
                    proj = -proj;
                    if (proj > max) {
                        max = proj;
                        pFirst = pB;
                        pSecond = pA;
                    }
                } else if (proj > max) {
                    max = proj;
                    pFirst = pA;
                    pSecond = pB;
                }
            } while (++pB <= kp->points + 3);
        }
    } while (++pA < kp->points + 3);

    if (max == kp_err_first_inpr) {
        return 0;
    }

    kp->selected[0] = *pFirst;
    kp->selected[1] = *pSecond;
    return 2;
}

// TODO(fork): 98.04% registers: retail holds inv/dist in f4 (multiplying in place) and orders the two n muls before
// the dist mul; ours keeps inv in f3, which moves dist and the final score into other registers.
s32 select_2obj_continue(KPADInsideStatus* kp) {
    f32 best = 2.0f;
    KPADPoint* pA;
    KPADPoint* pB;
    KPADPoint* pFirst;
    KPADPoint* pSecond;
    f32 dx;
    f32 dy;
    f32 len;
    f32 inv;
    Vec2 n;
    f32 dist;
    f32 proj;
    BOOL neg;
    f32 score;

    pA = kp->points;
    do {
        if (pA->valid == 0) {
            pB = pA + 1;
            do {
                if (pB->valid != 0) {
                    continue;
                }
                dx = pB->pos.x - pA->pos.x;
                dy = pB->pos.y - pA->pos.y;
                len = (f32)sqrt(dx * dx + dy * dy);
                inv = 1.0f / len;
                n.x = dx * inv;
                n.y = dy * inv;
                dist = inv * kp->dist_scale;
                if (dist <= kp->dist_min || dist >= kp_err_dist_max) {
                    continue;
                }
                dist -= kp->f_0x49C;
                if (dist < 0.0f) {
                    dist *= kp->dist_speed_neg;
                } else {
                    dist *= kp->dist_speed_pos;
                }
                if (dist >= 1.0f) {
                    continue;
                }
                proj = kp->rot_x * n.x + kp->rot_y * n.y;
                if (proj < 0.0f) {
                    proj = -proj;
                    neg = TRUE;
                } else {
                    neg = FALSE;
                }
                if (proj <= kp_err_next_inpr) {
                    continue;
                }
                score = dist + (1.0f - proj) / (1.0f - kp_err_next_inpr);
                if (score < best) {
                    best = score;
                    if (neg) {
                        pFirst = pB;
                        pSecond = pA;
                    } else {
                        pFirst = pA;
                        pSecond = pB;
                    }
                }
            } while (++pB <= kp->points + 3);
        }
    } while (++pA < kp->points + 3);

    if (best == 2.0f) {
        return 0;
    }
    kp->selected[0] = *pFirst;
    kp->selected[1] = *pSecond;
    return 2;
}

void reset_kpad(KPADInsideStatus* kp) {
    f32 one = 1.0f;
    f32 negOne = -1.0f;
    f32 tmp;
    f32 dist = kp->f_0xA4;
    KPADPoint* pPoint;

    kp->f_0x51D = 0;
    kp->bound_left = negOne + kp_err_outside_frame;
    kp->bound_right = one - kp_err_outside_frame;
    kp->bound_bottom = -0.75f + kp_err_outside_frame;
    kp->bound_top = 0.75f - kp_err_outside_frame;
    kp->dist_speed_pos = one / kp_err_dist_speed;
    kp->dist_speed_neg = negOne / kp_err_dist_speed;
    kp->ah_circle_radius_sq = kp_ah_circle_radius * kp_ah_circle_radius;
    kp->dist_min = kp_err_dist_min;
    kp->dist_scale = kp_dist_vv1;
    tmp = kp_dist_vv1 / dist;

    kp->status.release = 0;
    kp->status.trig = 0;
    kp->status.hold = 0;
    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;
    kp->status.dpd_valid_fg = 0;
    kp->f_0x4CA = 0;

    kp->screen_w = one;
    kp->screen_h = 0.0f;
    kp->status.vec = Vec2_0;
    kp->status.pos = Vec2_0;
    kp->status.speed = 0.0f;
    kp->f_0x4B0 = one;
    kp->status.horizon.x = one;
    kp->f_0x4B4 = 0.0f;
    kp->status.horizon.y = 0.0f;

    kp->status.acc.z = 0.0f;
    kp->status.acc.x = 0.0f;
    kp->status.acc.y = negOne;
    kp->status.hori_vec = Vec2_0;
    kp->status.hori_speed = 0.0f;
    kp->status.acc_vertical.x = one;
    kp->status.acc_vertical.y = 0.0f;
    kp->status.dist = dist;
    kp->status.dist_speed = 0.0f;
    kp->status.dist_vec = 0.0f;
    kp->f_0x49C = dist;
    kp->scale_0x4A0 = tmp;
    kp->scale = tmp;
    kp->rot_x = kp->rot_sin;
    kp->rot_y = kp->rot_cos;
    kp->status.acc_value = one;
    kp->status.acc_speed = 0.0f;
    kp->f_0x4A4 = kp->status.acc.x;
    kp->f_0x4A8 = kp->status.acc.y;
    kp->f_0x4AC = kp->status.acc.z;
    kp->f_0x4C0 = kp->screen_w;
    kp->f_0x4C4 = kp->screen_h;
    kp->f_0x4C8 = kp_ah_circle_ct;
    kp->f_0x10C = 0;

    pPoint = &kp->points[3];
    do {
        pPoint->valid = -1;
    } while (--pPoint >= kp->points);
    pPoint = &kp->selected[1];
    do {
        pPoint->valid = -1;
    } while (--pPoint >= kp->selected);

    kp->f_0x10F = 0;
    kp->f_0x51E = 1;
}

void KPADSetSensorHeight(s32 chan, f32 level) {
    KPADInsideStatus* kp = &inside_kpads[chan];
    f32 y = 0.75f;
    f32 x = 1.0f;
    f32 z;

    kp->sensor_height = 0.0f;
    kp->sensor_level = -level;

    z = sqrt(x * x + y * y);

    if (kp->sensor_height < 0.0f) {
        x += kp->sensor_height;
    } else {
        x -= kp->sensor_height;
    }

    if (kp->sensor_level < 0.0f) {
        y += kp->sensor_level;
    } else {
        y -= kp->sensor_level;
    }

    if (x >= y) {
        x = y;
    }

    kp->sensor_factor = z / x;
}
