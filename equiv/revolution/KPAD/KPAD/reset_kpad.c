// Behaviour-equivalent tier (plan 96, pilot 2): a channel's inside status back to the state
// KPADInit leaves it in - bounds, scale factors, an empty stick and no DPD points.
#include <revolution/KPAD.h>

extern f32 kp_err_outside_frame;
extern f32 kp_err_dist_speed;
extern f32 kp_ah_circle_radius;
extern f32 kp_err_dist_min;
extern f32 kp_dist_vv1;
extern u16 kp_ah_circle_ct;
extern Vec2 Vec2_0;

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
