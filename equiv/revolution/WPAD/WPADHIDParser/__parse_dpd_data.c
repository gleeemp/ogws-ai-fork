// Behaviour-equivalent tier: decode the IR camera (DPD) objects of a status report,
// from the standard (command 3) or interleaved (command 1) packet layout.
#include <revolution/WPAD.h>
#include <revolution/WPAD/WPADInternal.h>

const f32 PI = 3.141592f;

void __parse_dpd_data(WPADStatusEx** ppStatus, u32 dpdCommand, u8* pData, s32 length) {
    u8 i;
    u8 x;
    u8 y;
    u8 xy;

    if (dpdCommand == 3) {
        for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
            if (i * 3 + 2 < length) {
                x = pData[i * 3];
                y = pData[i * 3 + 1];
                xy = pData[i * 3 + 2];

                (*ppStatus)->obj[i].x = (s16)((x & 0xFF) | ((xy & 0x30) << 4));
                (*ppStatus)->obj[i].y =
                    (s16)(WPAD_MAX_DPD_Y - ((y & 0xFF) | ((xy & 0xC0) << 2)));
                (*ppStatus)->obj[i].size = (u16)(xy & 0xF);
                (*ppStatus)->obj[i].size =
                    (u8)((f32)(*ppStatus)->obj[i].size * (f32)(*ppStatus)->obj[i].size * PI);
                if ((*ppStatus)->obj[i].size == 0 || (*ppStatus)->obj[i].x == WPAD_MAX_DPD_X ||
                    (*ppStatus)->obj[i].y == WPAD_MAX_DPD_Y) {
                    (*ppStatus)->obj[i].x = 0;
                    (*ppStatus)->obj[i].y = WPAD_MAX_DPD_Y;
                    (*ppStatus)->obj[i].size = 0;
                }
                (*ppStatus)->obj[i].traceId = i;
            } else {
                (*ppStatus)->obj[i].x = 0;
                (*ppStatus)->obj[i].y = WPAD_MAX_DPD_Y;
                (*ppStatus)->obj[i].size = 0;
                (*ppStatus)->obj[i].traceId = i;
            }
        }
    } else if (dpdCommand == 1) {
        for (i = 0; i < WPAD_MAX_DPD_OBJECTS; i++) {
            x = pData[i * 3 - (i / 2)];
            y = pData[i * 3 - (i / 2) + 1];
            xy = pData[(i / 2) * 5 + 2];

            if ((i % 2) == 0) {
                (*ppStatus)->obj[i].x = (s16)((x & 0xFF) | ((xy & 0x30) << 4));
                (*ppStatus)->obj[i].y =
                    (s16)(WPAD_MAX_DPD_Y - ((y & 0xFF) | ((xy & 0xC0) << 2)));
            } else {
                (*ppStatus)->obj[i].x = (s16)((x & 0xFF) | ((xy & 0x03) << 8));
                (*ppStatus)->obj[i].y =
                    (s16)(WPAD_MAX_DPD_Y - ((y & 0xFF) | ((xy & 0x0C) << 6)));
            }
            if ((*ppStatus)->obj[i].x == WPAD_MAX_DPD_X || (*ppStatus)->obj[i].y == WPAD_MAX_DPD_Y) {
                (*ppStatus)->obj[i].x = 0;
                (*ppStatus)->obj[i].y = WPAD_MAX_DPD_Y;
                (*ppStatus)->obj[i].size = 0;
            } else {
                (*ppStatus)->obj[i].size = 12;
            }
            (*ppStatus)->obj[i].traceId = i;
        }
    }
}
