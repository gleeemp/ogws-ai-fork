#ifndef MSL_STDIO_API_H
#define MSL_STDIO_API_H
#include <types.h>

#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

enum __ReadProcActions {
    __GetAChar,
    __UngetAChar,
    __TestForError
};

typedef struct {
    char* NextChar;
    int NullCharDetected;
} __InStrCtrl;

typedef struct {
    wchar_t* wCharStr;
    size_t MaxCharCount;
    size_t CharsWritten;
} __wOutStrCtrl;

typedef struct {
    wchar_t* wNextChar;
    int wNullCharDetected;
} __wInStrCtrl;

int __StringRead(void*, int, int);

#ifdef __cplusplus
}
#endif
#endif
