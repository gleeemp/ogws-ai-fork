#include <internal/ansi_files.h>
#include <internal/file_io.h>
#include <stdlib.h>

void __close_all(void) {
    FILE* file = &__files;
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
    FILE* file = &__files;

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
