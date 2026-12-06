#include <types.h>

void TRK_flush_cache(u32 addr, int len) {
    u32 start = addr & 0xFFFFFFF1;
    int count = len + (addr - start);
    u32 p = start;

    do {
        __dcbst((void*)p, 0);
        __dcbf((void*)p, 0);
        __sync();
        __icbi((void*)p, 0);
        p += 8;
        count -= 8;
    } while (count >= 0);

    __isync();
}
