#include <MetroTRK.h>

int TRK_strlen(const char* str) {
    const char* p = str - 1;
    int count = -1;
    u8 c;

    do {
        c = *++p;
        count++;
    } while (c != 0);

    return count;
}
