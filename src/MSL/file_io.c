#include <internal/ansi_files.h>
#include <internal/file_io.h>
#include <stdlib.h>

int fclose(FILE* file) {
    int flushResult;
    int closeResult;

    if (file == NULL) {
        return -1;
    }

    if (file->mode.file_kind == __closed_file) {
        return 0;
    }

    flushResult = fflush(file);
    closeResult = file->close_proc(file->handle);

    file->handle = 0;
    file->mode.file_kind = __closed_file;

    if (file->state.free_buffer) {
        free(file->buffer);
    }

    return (flushResult != 0 || closeResult != 0) ? -1 : 0;
}

int fflush(FILE* file) {
    long pos;

    if (file == NULL) {
        return __flush_all();
    }

    if (file->state.error || file->mode.file_kind == __closed_file) {
        return -1;
    }

    if (file->mode.io_mode == 1) {
        return 0;
    }

    if (file->state.io_state >= __rereading) {
        file->state.io_state = __reading;
    }

    if (file->state.io_state == __reading) {
        file->buffer_len = 0;
    }

    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return 0;
    }

    if (file->mode.file_kind != __disk_file) {
        pos = 0;
    } else {
        pos = ftell(file);
    }

    if (__flush_buffer(file, NULL) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        return -1;
    }

    file->state.io_state = __neutral;
    file->position = pos;
    file->buffer_len = 0;
    return 0;
}
