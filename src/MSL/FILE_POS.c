#include <errno.h>
#include <internal/ansi_files.h>
#include <internal/FILE_POS.h>
#include <internal/file_io.h>
#include <stdio.h>

long int _ftell(FILE* file) {
    u32 state;
    int adjustment;
    int position;
    u8* ptr;
    int count;

    adjustment = 0;
    // Only an open disk or console file has a position: (file_kind - 1) > 1
    if ((u8)(file->mode.file_kind + 0xFF) > 1 || file->state.error) {
        errno = EFPOS;
        return -1;
    }

    state = file->state.io_state;
    if (state == __neutral) {
        return file->position;
    }

    ptr = file->buffer;
    count = file->buffer_ptr - ptr;
    position = file->buffer_pos + count;
    if (state >= __rereading) {
        adjustment = state - __reading;
        position -= adjustment;
    }

    if (!file->mode.binary_io) {
        for (count -= adjustment; count != 0; count--) {
            if (*ptr++ == '\n') {
                position++;
            }
        }
    }

    return position;
}

long int ftell(FILE* file) {
    return _ftell(file);
}

int _fseek(FILE* file, long int offset, int whence) {
    if (file->mode.file_kind != __disk_file || file->state.error) {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == __writing && __flush_buffer(file, NULL) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        errno = EFPOS;
        return -1;
    }

    if (whence == SEEK_CUR) {
        whence = SEEK_SET;
        offset += _ftell(file);
    }

    if (whence != SEEK_END && file->mode.io_mode != __rereading &&
        (u32)(file->state.io_state - __reading) <= 1) {
        if (offset >= file->position || offset < file->buffer_pos) {
            file->state.io_state = __neutral;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_pos);
            file->buffer_len = file->position - offset;
            file->state.io_state = __reading;
        }
    } else {
        file->state.io_state = __neutral;
    }

    if (file->state.io_state == __neutral) {
        if (file->position_proc != NULL &&
            file->position_proc(file->handle, &offset, whence, file->ref_con) != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
            errno = EFPOS;
            return -1;
        }

        file->state.eof = 0;
        file->position = offset;
        file->buffer_len = 0;
    }

    return 0;
}
