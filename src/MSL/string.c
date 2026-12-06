#include <MSL/string.h>

#define K1 0x80808080
#define K2 0xfefefeff

char* strcpy(char* dst, const char* src) {
    register unsigned char* destb, *fromb;
    register unsigned int w, t, align;
    register unsigned int k1;
    register unsigned int k2;

    fromb = (unsigned char*)src;
    destb = (unsigned char*)dst;

    if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
        goto bytecopy;
    }

    if (align) {
        if ((*destb = *fromb) == 0) {
            return dst;
        }

        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) {
                return dst;
            }
        }

        ++destb;
        ++fromb;
    }

    k1 = K1;
    k2 = K2;

    w = *((int*)(fromb));
    t = w + k2;
    t &= ~w;
    t &= k1;
    if (t) {
        goto bytecopy;
    }

    --((int*)(destb));

    do {
        *(++((int*)(destb))) = w;
        w = *(++((int*)(fromb)));
        t = w + k2;
        t &= ~w;
        t &= k1;

        if (t) {
            goto adjust;
        }
    } while (1);

adjust:
    ++((int*)(destb));
bytecopy:
    if ((*destb = *fromb) == 0) {
        return dst;
    }
    do {
        if ((*(++destb) = *(++fromb)) == 0) {
            return dst;
        }

    } while (1);

    return dst;
}

char* strncpy(char* dst, const char* src, size_t n) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;

    n++;
    while (--n) {
        if (!(unsigned char)(*++d = *++s)) {
            while (--n)
                *++d = 0;
            return dst;
        }
    }

    return dst;
}

char* strcat(char* dst, const char* src) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;

    while (*++d)
        ;
    d--;

    while ((unsigned char)(*++d = *++s))
        ;

    return dst;
}

char* strncat(char* dst, const char* src, size_t n) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;

    while (*++d)
        ;
    d--;

    n++;
    while (--n) {
        if (!(unsigned char)(*++d = *++s)) {
            d--;
            break;
        }
    }
    *++d = 0;

    return dst;
}

int strcmp(const char* s1, const char* s2) {
    register unsigned char* left = (unsigned char*)s1;
    register unsigned char* right = (unsigned char*)s2;
    int k1, k2, align, x, dist;
    unsigned int l1, r1;

    l1 = *left;
    r1 = *right;
    dist = l1 - r1;

    if (dist) {
        return dist;
    }

    if ((align = ((unsigned int)left & 3)) != ((unsigned int)right & 3)) {
        goto bytecopy;
    }
    if (align) {
        if (l1 == 0) {
            return (0);
        }
        for (align = 3 - align; align; align--) {
            l1 = *(++left);
            r1 = *(++right);
            if (l1 - r1) {
                return (l1 - r1);
            }
            if (l1 == 0) {
                return (0);
            }
        }
        left++;
        right++;
    }

    k1 = K1;
    k2 = K2;
    l1 = *(int*)left;
    r1 = *(int*)right;
    x = l1 + k2;
    x &= ~l1;
    if (x & k1) {
        goto adjust;
    }
    while (l1 == r1) {
        l1 = *(++((int*)(left)));
        r1 = *(++((int*)(right)));
        x = l1 + k2;
        if (x & k1) {
            goto adjust;
        }
    }

adjust:
    l1 = *left;
    r1 = *right;
    dist = l1 - r1;
    if (dist) {
        return (dist);
    }
bytecopy:
    if (l1 == 0) {
        return (0);
    }
    do {
        l1 = *(++left);
        r1 = *(++right);
        if (l1 - r1) {
            return (l1 - r1);
        }
        if (l1 == 0) {
            return (0);
        }
    } while (1);
}

int strncmp(const char* s1, const char* s2, size_t n) {
    const char* p1 = s1 - 1;
    const char* p2 = s2 - 1;
    unsigned char c1;
    unsigned char c2;

    n++;
    while (--n) {
        c1 = *++p1;
        c2 = *++p2;
        if (c1 != c2)
            return c1 - c2;
        if (c1 == 0)
            break;
    }

    return 0;
}

char* strchr(const char* s, int c) {
    const unsigned char* p = (const unsigned char*)s - 1;
    unsigned long ch2 = (c & 0xFF);
    unsigned long ch;

    while ((ch = *++p)) {
        if (ch == ch2) {
            return (char*)p;
        }
    }

    return (ch2 ? 0 : (char*)p);
}

char* strstr(const char* s1, const char* s2) {
    unsigned char* p = (unsigned char*)s1 - 1;
    unsigned char* pat = (unsigned char*)s2 - 1;
    unsigned long firstc, c1, c2;

    if ((s2 == 0) || (!(firstc = *++pat))) {
        return (char*)s1;
    }

    while ((c1 = *++p)) {
        if (c1 == firstc) {
            const unsigned char* q = p - 1;
            const unsigned char* r = pat - 1;

            while ((c1 = *++q) == (c2 = *++r) && c1) {
            }

            if (!c2) {
                return (char*)p;
            }
        }
    }

    return 0;
}
