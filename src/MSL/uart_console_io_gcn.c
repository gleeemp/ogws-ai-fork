#include <internal/ansi_files.h>
#include <revolution/OS/OS.h>

int InitializeUART(u32 baud);
int WriteUARTN(const u8* data, u32 length);

int __TRK_write_console(__file_handle file, u8* buffer, u32* count, void* ref_con);

int __write_console(__file_handle file, u8* buffer, u32* count, void* ref_con) {
    int err;
    static BOOL initialized;

    if (!(OSGetConsoleType() & OS_CONSOLE_MASK_TDEV)) {
        err = 0;
        if (!initialized) {
            err = InitializeUART(57600);
            if (err == 0) {
                initialized = TRUE;
            }
        }

        if (err != 0) {
            return 1;
        }

        if (WriteUARTN(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }

    __TRK_write_console(file, buffer, count, ref_con);
    return 0;
}

int __close_console(__file_handle file) {
    return 0;
}
