#include <internal/ansi_files.h>
#include <internal/file_io.h>
#include <stdlib.h>

extern u8 lbl_8040BB98[0x100];
extern u8 lbl_8040BA98[0x100];
extern u8 lbl_8040B998[0x100];

FILE __files[4] = {
    {
        0,
        {0, 1, 1, 2, 0, 0},
        {0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        {0, 0},
        0,
        lbl_8040BB98,
        0x100,
        lbl_8040BB98,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
        &__files[1],
    },
    {
        1,
        {0, 2, 1, 2, 0, 0},
        {0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        {0, 0},
        0,
        lbl_8040BA98,
        0x100,
        lbl_8040BA98,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
        &__files[2],
    },
    {
        2,
        {0, 2, 0, 2, 0, 0},
        {0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        {0, 0},
        0,
        lbl_8040B998,
        0x100,
        lbl_8040B998,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
        &__files[3],
    },
    {0},
};

void __close_all(void) {
    FILE* file = &__files[0];
    FILE* lastFile;

    while (file != NULL) {
        if (file->mode.file_kind != __closed_file) {
            fclose(file);
        }

        lastFile = file;
        file = file->next_file_struct;

        if (lastFile->is_dynamically_allocated) {
            free(lastFile);
        } else {
            lastFile->mode.file_kind = __unavailable_file;

            if (file != NULL && file->is_dynamically_allocated) {
                lastFile->next_file_struct = NULL;
            }
        }
    }
}

int __flush_all(void) {
    int result = 0;
    FILE* file = &__files[0];

    while (file != NULL) {
        if (file->mode.file_kind != __closed_file) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }

        file = file->next_file_struct;
    }

    return result;
}
