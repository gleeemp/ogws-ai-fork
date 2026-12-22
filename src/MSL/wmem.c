#include <internal/mem.h>
#include <internal/wmem.h>

wchar_t* wmemcpy(wchar_t* dest, const wchar_t* src, size_t count) {
    return memcpy(dest, src, count * sizeof(wchar_t));
}

wchar_t* wmemchr(const wchar_t* ptr, wchar_t ch, size_t count) {
    while (count != 0) {
        if (*ptr == ch) {
            return (wchar_t*)ptr;
        }
        ptr++;
        count--;
    }
    return NULL;
}
