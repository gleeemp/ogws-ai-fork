#include <types.h>
#include <math.h>

static int count_trailing(double x) {
    return __builtin___count_trailing_zero64(*(unsigned long long*)&x | 0x0010000000000000);
}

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

static void __dorounddecup(decimal* d, int digits) {
    u8* b = d->digits;
    u8* i = b + digits - 1;

    while (1) {
        if (*i < 9) {
            (*i)++;
            break;
        }

        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }

        *i-- = 0;
    }
}


void __ull2dec(decimal* d, unsigned long long input) {
    d->sign = 0;
    d->ndigits = 0;

    for (; input != 0; input /= 10) {
        d->digits[d->ndigits++] = (u8)(input % 10);
    }

    {
        u8* start = d->digits;
        u8* end = d->digits + d->ndigits;

        for (; start < --end; ++start) {
            u8 t = *start;
            *start = *end;
            *end = t;
        }
    }

    d->exp = (s16)(d->ndigits - 1);
}

void __timesdec(decimal* result, const decimal* x, const decimal* y) {
    unsigned long accumulator = 0;
    u8 mant[72];
    int i = x->ndigits + y->ndigits - 1;
    u8* ip = mant + i + 1;
    u8* ep = ip;
    result->sign = 0;

    for (; i > 0; --i) {
        int k = y->ndigits - 1;
        int j = i - k - 1;
        int l;
        int t;
        const u8 *jp, *kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->digits + j;
        kp = y->digits + k;
        l = k + 1;
        t = x->ndigits - j;

        if (l > t) {
            l = t;
        }

        for (; l > 0; --l, ++jp, --kp) {
            accumulator += (unsigned long)(*jp) * *kp;
        }

        *--ip = (u8)(accumulator % 10);
        accumulator /= 10;
    }

    result->exp = (s16)(x->exp + y->exp);

    if (accumulator > 0) {
        *--ip = (u8)accumulator;
        result->exp++;
    }

    for (i = 0; i < 36 && ip < ep; ++i, ++ip) {
        result->digits[i] = *ip;
    }

    result->ndigits = i;

    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            u8* jp = ip + 1;
            for (; jp < ep; ++jp) {
                if (*jp != 0) {
                    goto round;
                }
            }

            if ((*(ip - 1) & 1) == 0) {
                return;
            }
        }
    round:
        __dorounddecup(result, result->ndigits);
    }
}

void __str2dec(decimal* d, const char* s, s16 exp) {
    int i;
    u8* p;

    d->sign = 0;
    d->exp = exp;
    i = 0;
    while (i < 36 && *s != 0) {
        d->digits[i++] = *s++ - '0';
    }
    d->ndigits = i;
    if (*s == 0) {
        return;
    }
    if (*s < 5) {
        return;
    }
    if (*s > 5) {
        goto round;
    }
    {
        const char* q = s + 1;

        while (*q != 0) {
            if (*q != '0') {
                goto round;
            }
            q++;
        }
        if ((d->digits[i - 1] & 1) == 0) {
            return;
        }
    }

round: {
    u8* base = d->digits;

    p = base + d->ndigits - 1;
    while (1) {
        if (*p < 9) {
            (*p)++;
            return;
        }
        if (p == base) {
            *p = 1;
            d->exp++;
            return;
        }
        *p-- = 0;
    }
}
}

void __minus_dec(decimal* z, const decimal* x, const decimal* y) {
    int zlen, dexp;
    u8 *ib, *i, *ie;
    const u8 *jb, *j, *jn;
    *z = *x;

    if (y->digits[0] == 0) {
        return;
    }

    zlen = z->ndigits;

    if (zlen < y->ndigits) {
        zlen = y->ndigits;
    }

    dexp = z->exp - y->exp;
    zlen += dexp;

    if (zlen > 36) {
        zlen = 36;
    }

    while (z->ndigits < zlen) {
        z->digits[z->ndigits++] = 0;
    }

    ib = z->digits;
    i = ib + zlen;

    if (y->ndigits + dexp < zlen) {
        i = ib + (y->ndigits + dexp);
    }

    jb = y->digits;
    j = jb + (i - ib - dexp);
    jn = j;

    while (i > ib && j > jb) {
        --i;
        --j;
        if (*i < *j) {
            u8* k = i - 1;
            while (*k == 0) {
                --k;
            }
            while (k != i) {
                --*k;
                *++k += 10;
            }
        }

        *i -= *j;
    }

    if (jn - jb < y->ndigits) {
        BOOL round_down = FALSE;
        if (*jn < 5) {
            round_down = TRUE;
        } else if (*jn == 5) {
            const u8* je = y->digits + y->ndigits;

            for (j = jn + 1; j < je; ++j) {
                if (*j != 0) {
                    goto done;
                }
            }

            i = ib + (jn - jb) + dexp - 1;

            if (*i & 1) {
                round_down = 1;
            }
        }
        if (round_down) {
            if (*i < 1) {
                u8* k = i - 1;

                while (*k == 0) {
                    --k;
                }
                while (k != i) {
                    --*k;
                    *++k += 10;
                }
            }

            *i -= 1;
        }
    }

done:
    for (i = ib; *i == 0; ++i);

    if (i > ib) {
        u8 dl = (u8)(i - ib);
        z->exp -= dl;
        ie = ib + z->ndigits;
        for (; i < ie; ++i, ++ib) {
            *ib = *i;
        }
        z->ndigits -= dl;
    }

    ib = z->digits;

    for (i = ib + z->ndigits; i > ib;) {
        --i;
        if (*i != 0) {
            break;
        }
    }

    z->ndigits = (u8)(i - ib + 1);
}

void __two_exp(decimal* d, long exp) {
    switch (exp) {
    case -64:
        __str2dec(d, "542101086242752217003726400434970855712890625", -20);
        return;
    case -53:
        __str2dec(d, "11102230246251565404236316680908203125", -16);
        return;
    case -32:
        __str2dec(d, "23283064365386962890625", -10);
        return;
    case -16:
        __str2dec(d, "152587890625", -5);
        return;
    case -8:
        __str2dec(d, "390625", -3);
        return;
    case -7:
        __str2dec(d, "78125", -3);
        return;
    case -6:
        __str2dec(d, "15625", -2);
        return;
    case -5:
        __str2dec(d, "3125", -2);
        return;
    case -4:
        __str2dec(d, "625", -2);
        return;
    case -3:
        __str2dec(d, "125", -1);
        return;
    case -2:
        __str2dec(d, "25", -1);
        return;
    case -1:
        __str2dec(d, "5", -1);
        return;
    case 0:
        __str2dec(d, "1", 0);
        return;
    case 1:
        __str2dec(d, "2", 0);
        return;
    case 2:
        __str2dec(d, "4", 0);
        return;
    case 3:
        __str2dec(d, "8", 0);
        return;
    case 4:
        __str2dec(d, "16", 1);
        return;
    case 5:
        __str2dec(d, "32", 1);
        return;
    case 6:
        __str2dec(d, "64", 1);
        return;
    case 7:
        __str2dec(d, "128", 2);
        return;
    case 8:
        __str2dec(d, "256", 2);
        return;
    }

    {
        decimal dec, temp;
        __two_exp(&dec, ((long)((0x80000000UL & exp) >> 31) + exp) >> 1);
        __timesdec(d, &dec, &dec);

        if (exp & 0x1) {
            temp = *d;

            if (exp > 0) {
                __str2dec(&dec, "2", 0);
            } else {
                __str2dec(&dec, "5", -1);
            }

            __timesdec(d, &temp, &dec);
        }
    }
}

int __equals_dec(decimal* a, decimal* b) {
    int i;
    int n;

    if (a->digits[0] == 0) {
        return b->digits[0] == 0;
    }
    if (b->digits[0] == 0) {
        return a->digits[0] == 0;
    }
    if (a->exp == b->exp) {
        n = a->ndigits;
        if (n > b->ndigits) {
            n = b->ndigits;
        }
        for (i = 0; i < n; i++) {
            if (a->digits[i] != b->digits[i]) {
                return 0;
            }
        }
        if (n == a->ndigits) {
            a = b;
        }
        for (; i < a->ndigits; i++) {
            if (a->digits[i] != 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

int __less_dec(decimal* a, decimal* b) {
    if (a->digits[0] == 0) {
        if (b->digits[0] != 0) {
            return 1;
        }
        return 0;
    }
    if (b->digits[0] == 0) {
        return 0;
    }
    if (a->exp == b->exp) {
        int i;
        int n = a->ndigits;
        decimal* c = b;

        if (n > b->ndigits) {
            n = b->ndigits;
        }
        for (i = 0; i < n; i++) {
            c = b;
            if (a->digits[i] < b->digits[i]) {
                return 1;
            }
            if (c->digits[i] < a->digits[i]) {
                return 0;
            }
        }
        if (n == a->ndigits) {
            for (; i < c->ndigits; i++) {
                if (c->digits[i] != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return a->exp < b->exp;
}

void __num2dec_internal(decimal* d, double x) {
    char sign = (char)(__signbitd(x) != 0);
    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->ndigits = 1;
        d->digits[0] = 0;
        return;
    }

    if (!(__fpclassifyd(x) > 2)) {
        d->sign = sign;
        d->exp = 0;
        d->ndigits = 1;
        d->digits[0] = (u8)(__fpclassifyd(x) == 1 ? 'N' : 'I');
        return;
    }

    if (sign) {
        x = -x;
    }

    {
        int exp;
        double frac = frexp(x, &exp);
        long num_bits_extract = 53 - count_trailing(frac);
        decimal int_d, pow2_d;
        __two_exp(&pow2_d, exp - num_bits_extract);
        __ull2dec(&int_d, (unsigned long long)ldexp(frac, (int)num_bits_extract));
        __timesdec(d, &int_d, &pow2_d);
        d->sign = sign;
    }
}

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

// TODO(fork): 99.80% registers: retail materialises the digits base (addi r4, r30, 0x5)
// before the inlined __must_round load; mwcc 2.7 folds the +5 into the load's displacement.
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

double __dec2num(const decimal* d) {
    if (d->ndigits <= 0) {
        return copysign(0.0, d->sign == 0 ? 1.0 : -1.0);
    }

    switch (d->digits[0]) {
    case '0':
        return copysign(0.0, d->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return copysign((double)(*(float*)&__float_huge), d->sign == 0 ? 1.0 : -1.0);
    case 'N': {
        double result;
        long long* ll = (long long*)&result;
        *ll = 0x7FF0000000000000ULL;
        if (d->sign) {
            *ll |= 0x8000000000000000ULL;
        }
        *ll |= 0x0008000000000000ULL;

        return result;
    }
    }
    {
        static double pow_10[8] = {1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8};
        decimal dec = *d;
        u8* i = dec.digits;
        u8* e = i + dec.ndigits;
        double first_guess;
        int exponent;

        for (; i < e; ++i) {
            *i -= '0';
        }

        dec.exp += dec.ndigits - 1;
        exponent = dec.exp;
        {
            decimal max;
            __str2dec(&max, "179769313486231580793728714053034151", 308);
            if (__less_dec(&max, &dec)) {
                return copysign((double)(*(float*)&__float_huge), d->sign == 0 ? 1.0 : -1.0);
            }
        }

        i = dec.digits;
        first_guess = *i++;

        while (i < e) {
            unsigned long ival = 0;
            int j;
            double temp1, temp2;
            int ndig = (int)(e - i) % 8;

            if (ndig == 0) {
                ndig = 8;
            }

            for (j = 0; j < ndig; ++j, ++i) {
                ival = ival * 10 + *i;
            }

            temp1 = first_guess * pow_10[ndig - 1];
            temp2 = temp1 + ival;

            if (ival != 0 && temp1 == temp2) {
                break;
            }

            first_guess = temp2;
            exponent -= ndig;
        }
        if (exponent < 0) {
            first_guess /= pow(5.0, -exponent);
        } else {
            first_guess *= pow(5.0, exponent);
        }

        first_guess = ldexp(first_guess, exponent);

        if (__fpclassifyd(first_guess) == 2) {
            first_guess = 1.7976931348623157e308;
        }

        {
            decimal feedback1, feedback2, difflow, diffhigh;
            double next_guess;
            long long* ull = (long long*)&next_guess;
            int guessed_low = 0;
            __num2dec_internal(&feedback1, first_guess);

            if (__equals_dec(&feedback1, &dec)) {
                goto done;
            }

            if (__less_dec(&feedback1, &dec)) {
                guessed_low = 1;
            }

            next_guess = first_guess;
            while (1) {
                if (guessed_low) {
                    ++*ull;
                    /* a guess one step past the largest double is infinity */
                    switch (__fpclassifyd(next_guess)) {
                    case FP_INFINITE:
                        goto done;
                    }
                } else {
                    --*ull;
                }

                __num2dec_internal(&feedback2, next_guess);
                if (guessed_low && !__less_dec(&feedback2, &dec)) {
                    break;
                } else if (!guessed_low && !__less_dec(&dec, &feedback2)) {
                    difflow = feedback1;
                    feedback1 = feedback2;
                    feedback2 = difflow;
                    {
                        double temp = first_guess;
                        first_guess = next_guess;
                        next_guess = temp;
                    }
                    break;
                }
                feedback1 = feedback2;
                first_guess = next_guess;
            }

            __minus_dec(&difflow, &dec, &feedback1);
            __minus_dec(&diffhigh, &feedback2, &dec);
            if (__equals_dec(&difflow, &diffhigh)) {
                if (*(long long*)&first_guess & 1) {
                    first_guess = next_guess;
                }
            } else if (!__less_dec(&difflow, &diffhigh)) {
                first_guess = next_guess;
            }
        }
    done:
        if (dec.sign) {
            first_guess = -first_guess;
        }
        return first_guess;
    }
}
