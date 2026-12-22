#include <internal/FILE_POS.h>
#include <internal/ansi_files.h>
#include <internal/file_io.h>
#include <internal/mem.h>
#include <internal/wchar_io.h>

size_t __fwrite(const void* pPtr, size_t memb_size, size_t num_memb, FILE* pFile) {
    u8* cur_ptr;
    size_t num_bytes, rem_bytes, bytes_written;
    int res, buff;

    if (fwide(pFile, 0) == 0) {
        fwide(pFile, -1);
    }

    rem_bytes = memb_size * num_memb;

    if (rem_bytes == 0 || pFile->state.error || pFile->mode.file_kind == __closed_file) {
        return 0;
    }

    if (pFile->mode.file_kind == __console_file) {
        __stdio_atexit();
    }

    buff = (pFile->mode.binary_io == 0) || pFile->mode.buffer_mode == 2 ||
           pFile->mode.buffer_mode == 1;

    if (pFile->state.io_state == __neutral && (pFile->mode.io_mode & 2)) {
        if (pFile->mode.io_mode & 4) {
            if (_fseek(pFile, 0, 2) != 0) {
                return 0;
            }
        }

        pFile->state.io_state = __writing;
        __prep_buffer(pFile);
    }

    if (pFile->state.io_state != __writing) {
        pFile->state.error = 1;
        pFile->buffer_len = 0;
        return 0;
    }

    cur_ptr = (u8*)pPtr;
    bytes_written = 0;

    if (rem_bytes != 0 && (pFile->buffer_ptr != pFile->buffer || buff)) {
        pFile->buffer_len = pFile->buffer_size - (pFile->buffer_ptr - pFile->buffer);

        do {
            u8* nw = NULL;
            num_bytes = pFile->buffer_len;

            if (num_bytes > rem_bytes) {
                num_bytes = rem_bytes;
            }

            if (pFile->mode.buffer_mode == 1 && num_bytes != 0) {
                nw = __memrchr(cur_ptr, '\n', num_bytes);
                if (nw != NULL) {
                    num_bytes = nw + 1 - cur_ptr;
                }
            }

            if (num_bytes != 0) {
                memcpy(pFile->buffer_ptr, cur_ptr, num_bytes);
                cur_ptr += num_bytes;
                rem_bytes -= num_bytes;
                pFile->buffer_ptr += num_bytes;
                pFile->buffer_len -= num_bytes;
            }

            if (pFile->buffer_len == 0 || nw != NULL || pFile->mode.buffer_mode == 0) {
                res = __flush_buffer(pFile, NULL);

                if (res != 0) {
                    pFile->state.error = 1;
                    pFile->buffer_len = 0;
                    rem_bytes = 0;
                    break;
                }
            }

            bytes_written += num_bytes;
        } while (rem_bytes != 0 && buff);
    }

    if (rem_bytes != 0 && buff == 0) {
        u8* save_buf = pFile->buffer;
        size_t save_size = pFile->buffer_size;

        pFile->buffer = cur_ptr;
        pFile->buffer_size = rem_bytes;
        pFile->buffer_ptr = cur_ptr + rem_bytes;

        if (__flush_buffer(pFile, &num_bytes) != 0) {
            pFile->state.error = 1;
            pFile->buffer_len = 0;
        } else {
            bytes_written += num_bytes;
        }

        pFile->buffer = save_buf;
        pFile->buffer_size = save_size;
        __prep_buffer(pFile);
        pFile->buffer_len = 0;
    }

    if (pFile->mode.buffer_mode != 2) {
        pFile->buffer_len = 0;
    }

    return bytes_written / memb_size;
}
