#ifndef MSL_FILE_IO_H
#define MSL_FILE_IO_H
#include <types.h>

#include <internal/ansi_files.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

int fclose(FILE*);
int fflush(FILE*);

size_t __fwrite(const void*, size_t, size_t, FILE*);
size_t __fread(void*, size_t, size_t, FILE*);
void __stdio_atexit(void);

#ifdef __cplusplus
}
#endif
#endif
