#include <stddef.h>

void TRK_fill_mem(void* dst, int c, size_t count) {
    unsigned int fill = (unsigned char)c;
    unsigned int fill32;
    size_t head;
    size_t words;
    unsigned int* wp;
    char* p = (char*)dst - 1;

    if (count >= 32) {
        head = ~(unsigned int)p & 3;
        if (head != 0) {
            count -= head;
            do {
                *++p = fill;
            } while (--head);
        }

        fill32 = fill;
        if (fill != 0) {
            fill32 = (fill << 24) | (fill << 16) | (fill << 8) | fill;
        }

        words = count / 32;
        wp = (unsigned int*)(p - 3);
        if (words != 0) {
            do {
                wp[1] = fill32;
                wp[2] = fill32;
                wp[3] = fill32;
                wp[4] = fill32;
                wp[5] = fill32;
                wp[6] = fill32;
                wp[7] = fill32;
                wp[8] = fill32;
                wp += 8;
            } while (--words);
        }

        words = (count / 4) & 7;
        if (words != 0) {
            do {
                wp++;
                *wp = fill32;
            } while (--words);
        }

        p = (char*)(wp + 1) - 1;
        count &= 3;
    }

    if (count != 0) {
        do {
            *++p = fill;
        } while (--count);
    }
}
