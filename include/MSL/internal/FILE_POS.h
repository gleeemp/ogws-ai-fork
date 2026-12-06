#ifndef MSL_FILE_POS_H
#define MSL_FILE_POS_H
#include <types.h>

#include <file_io.h>
#ifdef __cplusplus
extern "C" {
#endif

long int ftell(FILE*);
long int _ftell(FILE*);
int _fseek(FILE*, long int, int);

#ifdef __cplusplus
}
#endif
#endif
