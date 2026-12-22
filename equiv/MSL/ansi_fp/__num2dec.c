// Behaviour-equivalent tier (plan 96, milestone 2): a double as a decimal record,
// rounded to the form's digit count and returned as ASCII digits.
#include <types.h>

typedef struct decimal {
    char sign;     // at 0x0
    u8 unk1;       // at 0x1
    s16 exp;       // at 0x2
    u8 ndigits;    // at 0x4
    u8 digits[36]; // at 0x5
} decimal;

typedef struct decform {
    char style;  // at 0x0
    u8 unk1;     // at 0x1
    s16 digits;  // at 0x2
} decform;

void __num2dec_internal(decimal* d, double x);

static int __must_round(const decimal* d, int digits) {
    const u8* b = d->digits;
    const u8* p = b + digits;

    if (*p > 5) {
        return 1;
    }
    if (*p < 5) {
        return -1;
    }
    for (p++; p < b + d->ndigits; p++) {
        if (*p != 0) {
            return 1;
        }
    }
    return b[digits - 1] & 1 ? 1 : -1;
}

void __num2dec(const decform* form, double x, decimal* d) {
    short digits = form->digits;
    int i;

    __num2dec_internal(d, x);

    if (d->digits[0] > 9) {
        return;
    }

    if (digits > 36) {
        digits = 36;
    }

    if (digits > 0 && digits < d->ndigits) {
        int r = __must_round(d, digits);

        d->ndigits = digits;

        if (r >= 0) {
            u8* b = d->digits;
            u8* p = b + digits - 1;

            while (1) {
                if (*p < 9) {
                    (*p)++;
                    break;
                }
                if (p == b) {
                    *p = 1;
                    d->exp++;
                    break;
                }
                *p-- = 0;
            }
        }
    }

    while (d->ndigits < digits) {
        d->digits[d->ndigits++] = 0;
    }

    d->exp -= d->ndigits - 1;

    for (i = 0; i < d->ndigits; ++i) {
        d->digits[i] += '0';
    }
}
