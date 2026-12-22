#include <MSL/internal/mbstring.h>
#include <MSL/ctype.h>
#include <MSL/string.h>

typedef struct __MBConv {
    char UNK_0x0[0x20];
    int (*mbtowc)(wchar_t*, const char*, size_t); // at 0x20
    int (*wctomb)(char*, wchar_t);               // at 0x24
} __MBConv;

#define MB_CONV ((__MBConv*)(&_current_locale)->cmap)

int mbtowc(wchar_t* pwc, const char* s, size_t n) {
    return MB_CONV->mbtowc(pwc, s, n);
}

int __mbtowc_noconv(wchar_t* pwc, const char* s, size_t n) {
    if (s == NULL) {
        return 0;
    }
    if (n == 0) {
        return -1;
    }
    if (pwc != NULL) {
        *pwc = (unsigned char)*s;
    }
    if (*s == 0) {
        return 0;
    }
    return 1;
}

int __wctomb_noconv(char* s, wchar_t wc) {
    if (s == NULL) {
        return 0;
    }
    *s = wc;
    return 1;
}

size_t mbstowcs(wchar_t* dst, const char* src, size_t n) {
    int res;
    char* s;
    int count;
    size_t len;

    len = strlen(src);

    if (dst != 0) {
        s = (char*)src;

        for (count = 0; count < n; count++) {
            if (*s) {
                res = MB_CONV->mbtowc(dst++, s, len);

                if (res > 0) {
                    s += res;
                    len -= res;
                } else {
                    return -1;
                }
            } else {
                *dst = 0;
                break;
            }
        }
    } else {
        count = 0;
    }

    return count;
}

size_t wcstombs(char* dst, const wchar_t* src, size_t n) {
    char buf[8];
    int r;
    size_t count = 0;
    const wchar_t* p;

    if (dst == NULL || src == NULL) {
        return 0;
    }
    p = src;
    while (count <= n) {
        wchar_t wc;

        wc = *p;

        if (wc == 0) {
            dst[count] = 0;
            break;
        }
        r = MB_CONV->wctomb(buf, *p++);
        if (count + r > n) {
            break;
        }
        strncpy(dst + count, buf, r);
        count += r;
    }

    return count;
}
