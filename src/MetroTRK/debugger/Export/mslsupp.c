#include <internal/ansi_files.h>
#include <MetroTRK.h>
#include <MetroTRK/debugger/Os/dolphin/target_options.h>
#include <MetroTRK/debugger/Portable/msghndlr.h>
#include <MetroTRK/debugger/Processor/targsupp.h>

int __read_console(__file_handle file, u8* buffer, u32* count, void* ref_con) {
    u32 length;
    u8 err;

    if (!GetUseSerialIO()) {
        return 1;
    }

    if (!GetTRKConnected()) {
        return 1;
    }

    length = *count;
    err = TRKAccessFile(kFileIORead, 0, &length, buffer);
    *count = length;

    switch (err) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

int __TRK_write_console(__file_handle file, u8* buffer, u32* count, void* ref_con) {
    u32 length;
    u8 err;

    if (!GetUseSerialIO()) {
        return 1;
    }

    if (!GetTRKConnected()) {
        return 1;
    }

    length = *count;
    err = TRKAccessFile(kFileIOWrite, 1, &length, buffer);
    *count = length;

    switch (err) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}
