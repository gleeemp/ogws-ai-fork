#include <internal/ansi_files.h>

void __prep_buffer(FILE* file) {
    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size;
    file->buffer_len -= file->position & file->buffer_alignment;
    file->buffer_pos = file->position;
}

int __flush_buffer(FILE* file, u32* bytes_flushed) {
    u32 len;
    int res;

    len = file->buffer_ptr - file->buffer;

    if (len != 0) {
        file->buffer_len = len;

        res = file->write_proc(file->handle, file->buffer, &file->buffer_len, file->ref_con);

        if (bytes_flushed != NULL) {
            *bytes_flushed = file->buffer_len;
        }

        if (res != 0) {
            return res;
        }

        file->position += file->buffer_len;
    }

    __prep_buffer(file);
    return 0;
}
