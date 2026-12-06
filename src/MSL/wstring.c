#include <MSL/internal/wstring.h>

size_t wcslen(const wchar_t* s) {
    const wchar_t* p = s - 1;
    size_t n = -1;

    do {
        n++;
    } while (*++p);

    return n;
}

wchar_t* wcscpy(wchar_t* dst, const wchar_t* src) {
    const wchar_t* s = src - 1;
    wchar_t* d = dst - 1;

    while ((*++d = *++s))
        ;

    return dst;
}

wchar_t* wcsncpy(wchar_t* dst, const wchar_t* src, size_t n) {
    const wchar_t* s = src - 1;
    wchar_t* d = dst - 1;

    n++;
    while (--n) {
        if (!(*++d = *++s)) {
            while (--n)
                *++d = 0;
            return dst;
        }
    }

    return dst;
}

wchar_t* wcscat(wchar_t* dst, const wchar_t* src) {
    const wchar_t* s = src - 1;
    wchar_t* d = dst - 1;

    while (*++d)
        ;
    d--;

    while ((*++d = *++s))
        ;

    return dst;
}

int wcscmp(const wchar_t* s1, const wchar_t* s2) {
    wchar_t c1, c2;
    const wchar_t* p1 = s1 - 1;
    const wchar_t* p2 = s2 - 1;

    while ((c1 = *++p1) == (c2 = *++p2)) {
        if (!c1)
            return 0;
    }
    return c1 - c2;
}

wchar_t* wcschr(const wchar_t* s, wchar_t c) {
    const wchar_t* p = s - 1;
    wchar_t ch;

    while ((ch = *++p) != 0) {
        if (ch == c)
            return (wchar_t*)p;
    }

    if (c == 0)
        return (wchar_t*)p;

    return NULL;
}
