#include <math.h>
#include <errno.h>

struct __InStrCtrl {
    char* NextChar;
    int NullCharDetected;
};

int __StringRead(void*, int, int);
double __strtold(int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* overflow);

double atof(const char* str) {
    struct __InStrCtrl isc;
    int overflow, count;
    double value, magnitude;

    isc.NextChar = (char*)str;
    isc.NullCharDetected = 0;

    value = __strtold(0x7FFFFFFF, &__StringRead, (void*)&isc, &count, &overflow);
    magnitude = fabs(value);

    if (overflow || (value != 0.0 && (magnitude < 2.2250738585072014e-308 || magnitude > 1.7976931348623157e308))) {
        errno = 0x22;
    }

    return value;
}
