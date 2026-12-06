#include <internal/mem.h>

void* __copy_longs_aligned(void* dst, const void* src, size_t n);
void* __copy_longs_rev_aligned(void* dst, const void* src, size_t n);
void* __copy_longs_unaligned(void* dst, const void* src, size_t n);
void* __copy_longs_rev_unaligned(void* dst, const void* src, size_t n);

void* memmove(void* dst, const void* src, size_t n) {
    const char* csrc = (const char*)src;
    char* cdst = (char*)dst;
    int reverse = cdst > csrc;

    if (n >= 32) {
        if (((unsigned int)cdst ^ (unsigned int)csrc) & 3) {
            if (!reverse) {
                __copy_longs_unaligned(cdst, csrc, n);
            } else {
                __copy_longs_rev_unaligned(cdst, csrc, n);
            }
        } else {
            if (!reverse) {
                __copy_longs_aligned(cdst, csrc, n);
            } else {
                __copy_longs_rev_aligned(cdst, csrc, n);
            }
        }
        return dst;
    } else if (!reverse) {
        csrc--;
        cdst--;
        n++;
        while (--n) {
            *++cdst = *++csrc;
        }
    } else {
        csrc += n;
        cdst += n;
        n++;
        while (--n) {
            *--cdst = *--csrc;
        }
    }

    return dst;
}

void* memchr(const void* ptr, int ch, size_t count) {
    unsigned char c = (unsigned char)ch;
    const unsigned char* p = (const unsigned char*)ptr - 1;

    count++;
    while (--count) {
        if (*++p == c) {
            return (void*)p;
        }
    }

    return NULL;
}

void* __memrchr(const void* ptr, int ch, size_t count) {
    const unsigned char* p = (const unsigned char*)ptr + count;
    unsigned char c = (unsigned char)ch;

    count++;
    while (--count) {
        if (*--p == c) {
            return (void*)p;
        }
    }

    return NULL;
}

int memcmp(const void* p1, const void* p2, size_t count) {
    const unsigned char* s1 = (const unsigned char*)p1 - 1;
    const unsigned char* s2 = (const unsigned char*)p2 - 1;

    count++;
    while (--count) {
        if (*++s1 != *++s2) {
            if (*s1 < *s2) return -1;
            return 1;
        }
    }

    return 0;
}
