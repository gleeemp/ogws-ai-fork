// Behaviour-equivalent tier: decode the interleaved accelerometer and full IR
// camera data of a report 0x3E/0x3F into the controller's rx buffer.
#include <revolution/OS.h>
#include <revolution/WPAD.h>
#include <revolution/WPAD/WPADInternal.h>

extern u8 _recv_3e[WPAD_MAX_CONTROLLERS];
extern u8 _recv_3f[WPAD_MAX_CONTROLLERS];

const f32 PI = 3.141592f;

void __a1_3f_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    WPADStatusEx* p_status;
    u8* p_clear;
    int old, i;
    p = _wpdcb[chan];
    p_status = (WPADStatusEx*)&p->rxBufs[p->rxBufIndex];

    if (_recv_3e[chan] == 0 && _recv_3f[chan] == 0) {
        p_clear = (u8*)(p_status);
        for (i = 0; i < RX_BUFFER_SIZE; i++) {
            p_clear[i] = 0;
        }
    }

    p_status->button =
        (u16)((u16)(((u16)((u16)(p_rpt[1]) & 0xFF) | (u16)((u16)(p_rpt[2] << 8) & 0xFF00))) &
                             0x9F1F);

    if (p->dataFormat == 0 || p->dataFormat == 1 || p->dataFormat == 9) {
        p_status->err = 0;
    } else {
        p_status->err = -4;
    }
    p_status->dev = p->devType;
    p->wpInfo.nearempty = 0;
    p_status->accY = (s16)((s16)((s16)((s16)((s16)p_rpt[3] << 2) & (s16)0xFFFC) |
                                 (s16)((s16)(u16)(p_rpt[1] >> 6) & (s16)0x0002)) -
                           p->devConfig.accY0g);
    p_status->accZ |= (s16)((s16)((s16)((s16)p_rpt[2] >> 1) & (s16)0x0030) |
                            (s16)((s16)(u16)(p_rpt[1] >> 3) & (s16)0x000C));

    p_status->obj[2].x = (s16)((s16)((u16)p_rpt[4] & 0xFF) |
                               (u16)((u16)(p_rpt[6] & 0x30) << 4));
    p_status->obj[2].y =
        (s16)(WPAD_MAX_DPD_Y - (s16)((s16)(((u16)(p_rpt[5])) & 0xFF) | (u16)(((u16)(p_rpt[6] & 0xC0)) << 2)));
    p_status->exp[2].pixel = (u16)(((s16)((s16)(((u16)(p_rpt[11]) << 8) & 0xFF00) | (u16)(p_rpt[12] & 0xFF))) * 64);
    p_status->exp[2].radius = (s8)((p_rpt[6] & 0x0f));
    p_status->exp[2].range_x1 = (s16)(((s8)(p_rpt[7]) == -1) ? 0 : p_rpt[7]);
    p_status->exp[2].range_y1 = (s16)(((s8)(p_rpt[8]) == -1) ? 0 : p_rpt[8]);
    p_status->exp[2].range_x2 = (s16)(((s8)(p_rpt[9]) == -1) ? 0 : p_rpt[9]);
    p_status->exp[2].range_y2 = (s16)(((s8)(p_rpt[10]) == -1) ? 0 : p_rpt[10]);
    p_status->exp[2].range_x1 = (s16)(p_status->exp[2].range_x1 * 8);
    p_status->exp[2].range_y1 = (s16)((s16)(WPAD_MAX_DPD_Y) - (s16)(p_status->exp[2].range_y1 * 8));
    p_status->exp[2].range_x2 = (s16)(p_status->exp[2].range_x2 * 8);
    p_status->exp[2].range_y2 = (s16)((s16)(WPAD_MAX_DPD_Y) - (s16)(p_status->exp[2].range_y2 * 8));
    p_status->obj[2].size = (u16)((f32)p_status->exp[2].radius * (f32)p_status->exp[2].radius * PI);
    if (p_status->obj[2].size == 0 || p_status->obj[2].x == (s16)(WPAD_MAX_DPD_X) ||
        p_status->obj[2].y == (s16)(WPAD_MAX_DPD_Y) || p_status->exp[2].radius == 0xf) {
        p_status->obj[2].x = (s16)0;
        p_status->obj[2].y = (s16)(WPAD_MAX_DPD_Y);
        p_status->obj[2].size = 0;
        p_status->exp[2].pixel = 0;
        p_status->exp[2].radius = 0;
    }
    p_status->obj[2].traceId = 2;

    p_status->obj[3].x = (s16)((s16)((u16)p_rpt[13] & 0xFF) |
                                    (u16)((u16)(p_rpt[15] & 0x30) << 4));
    p_status->obj[3].y =
        (s16)(WPAD_MAX_DPD_Y - (s16)((s16)(((u16)(p_rpt[14])) & 0xFF) | (u16)(((u16)(p_rpt[15] & 0xC0)) << 2)));
    p_status->exp[3].pixel = (u16)(((s16)((s16)(((u16)(p_rpt[20]) << 8) & 0xFF00) | (u16)(p_rpt[21] & 0xFF))) * 64);
    p_status->exp[3].radius = (s8)((p_rpt[15] & 0x0f));
    p_status->exp[3].range_x1 = (s16)(((s8)(p_rpt[16]) == -1) ? 0 : p_rpt[16]);
    p_status->exp[3].range_y1 = (s16)(((s8)(p_rpt[17]) == -1) ? 0 : p_rpt[17]);
    p_status->exp[3].range_x2 = (s16)(((s8)(p_rpt[18]) == -1) ? 0 : p_rpt[18]);
    p_status->exp[3].range_y2 = (s16)(((s8)(p_rpt[19]) == -1) ? 0 : p_rpt[19]);
    p_status->exp[3].range_x1 = (s16)(p_status->exp[3].range_x1 * 8);
    p_status->exp[3].range_y1 = (s16)((s16)(WPAD_MAX_DPD_Y) - (s16)(p_status->exp[3].range_y1 * 8));
    p_status->exp[3].range_x2 = (s16)(p_status->exp[3].range_x2 * 8);
    p_status->exp[3].range_y2 = (s16)((s16)(WPAD_MAX_DPD_Y) - (s16)(p_status->exp[3].range_y2 * 8));
    p_status->obj[3].size = (u16)((f32)p_status->exp[3].radius * (f32)p_status->exp[3].radius * PI);
    if (p_status->obj[3].size == 0 || p_status->obj[3].x == (s16)(WPAD_MAX_DPD_X) ||
        p_status->obj[3].y == (s16)(WPAD_MAX_DPD_Y) || p_status->exp[3].radius == 0xf) {
        p_status->obj[3].x = (s16)0;
        p_status->obj[3].y = (s16)(WPAD_MAX_DPD_Y);
        p_status->obj[3].size = 0;
        p_status->exp[3].pixel = 0;
        p_status->exp[3].radius = 0;
    }

    p_status->obj[3].traceId = 3;
    old = OSDisableInterrupts();
    _recv_3f[chan] = 1;
    if (_recv_3e[chan] && _recv_3f[chan]) {
        p_status->accZ -= p->devConfig.accZ0g;
        p->rxBufIndex = (u8)((p->rxBufIndex) ? 0 : 1);
        _recv_3e[chan] = _recv_3f[chan] = 0;
    }
    OSRestoreInterrupts(old);
}
