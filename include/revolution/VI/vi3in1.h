#ifndef RVL_SDK_VI_VI3IN1_H
#define RVL_SDK_VI_VI3IN1_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct VIGammaObj {
    u16 a[6];
    u8 yin[7];
    u16 yout[7];
} VIGammaObj;

typedef struct VIMacroVisionObj {
    u8 m[26];
    u8 pad[2];
} VIMacroVisionObj;

extern s32 Vdac_Flag_Region;
extern volatile u32 Vdac_Flag_Changed;
extern s32 __level;
extern u32 __gamma;
extern u8 __wd0;
extern u8 __wd1;
extern u8 __wd2;
extern u8 __gp1;
extern u8 __gp2;
extern u8 __gp3;
extern u8 __gp4;
extern u8 __cc1;
extern u8 __cc2;
extern u8 __cc3;
extern u8 __cc4;
extern u8 __filter[8];
extern u8 gammaSet[0x420];
extern u8 VIZeroACPType[];
extern VIMacroVisionObj VINtscACPType1;
extern VIMacroVisionObj VINtscACPType2;
extern VIMacroVisionObj VINtscACPType3;
extern VIMacroVisionObj VIPalACPType1;
extern VIMacroVisionObj VIPalACPType2;
extern VIMacroVisionObj VIPalACPType3;
extern VIMacroVisionObj VIEurgb60ACPType1;
extern VIMacroVisionObj VIEurgb60ACPType2;
extern VIMacroVisionObj VIEurgb60ACPType3;
extern VIMacroVisionObj VIMpalACPType1;
extern VIMacroVisionObj VIMpalACPType2;
extern VIMacroVisionObj VIMpalACPType3;
extern VIMacroVisionObj VIProgressiveACPType;
extern s32 __type;
extern s32 __tvType;

s32 __VISendI2CData(u8 addr, u8* pData, s32 len);
void WaitMicroTime(s32 us);

void __VISetYUVSEL(u8 value) __attribute__((never_inline));
void __VISetFilter4EURGB60(u8 value);
void __VISetCGMS(void);
void __VISetWSS(void);
void __VISetClosedCaption(void);
void __VISetGamma(void);
void __VISetGammaImm(VIGammaObj* pGamma);
void __VISetMacrovision(void);
void __VISetTrapFilter(void);
void VISetTrapFilter(u8 filter);
void __VISetRGBOverDrive(void);
void VISetRGBModeImm(void);
void __VISetRGBModeImm(void);

void __VISetRevolutionModeSimple(void);

#ifdef __cplusplus
}
#endif
#endif
