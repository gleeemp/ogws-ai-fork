#ifndef MSL_ANSI_FP_H
#define MSL_ANSI_FP_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct decimal {
    char sign;    // at 0x0
    char unk1;    // at 0x1
    short exponent; // at 0x2
    struct {
        unsigned char length; // at 0x4
        unsigned char text[36]; // at 0x5
        unsigned char pad;      // at 0x29
    } sig;
} decimal;

typedef struct decform {
    char style; // at 0x0
    char unk1;  // at 0x1
    short digits; // at 0x2
} decform;

void __num2dec(const decform* form, double num, decimal* dec);
double __dec2num(const decimal* dec);

#ifdef __cplusplus
}
#endif
#endif
