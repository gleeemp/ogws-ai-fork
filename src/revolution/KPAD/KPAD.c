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
extern f32 kp_err_dist_min;
extern f32 kp_dist_vv1;
extern u16 kp_ah_circle_ct;
extern Vec2 Vec2_0;
extern f32 lbl_804BEDBC;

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
        pB = pA + 1;
        do {
            if (pA->valid != 0 || pB->valid != 0) {
                continue;
            }
            dx = pB->pos.x - pA->pos.x;
            dy = pB->pos.y - pA->pos.y;
            len = (f32)sqrt(dx * dx + dy * dy);
            inv = 1.0f / len;
            v.x = kp->rot_sin * (dy * inv) + kp->rot_cos * (dx * inv);
            v.y = kp->rot_cos * (dy * inv) - kp->rot_sin * (dx * inv);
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
    } while (++pA < kp->points + 3);

    if (max == kp_err_first_inpr) {
        return 0;
    }

    kp->selected[0] = *pFirst;
    kp->selected[1] = *pSecond;
    return 2;
}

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
        pB = pA + 1;
        do {
            if (pA->valid != 0 || pB->valid != 0) {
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
            if (score >= best) {
                continue;
            }
            best = score;
            if (neg) {
                pFirst = pB;
                pSecond = pA;
            } else {
                pFirst = pA;
                pSecond = pB;
            }
        } while (++pB <= kp->points + 3);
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
