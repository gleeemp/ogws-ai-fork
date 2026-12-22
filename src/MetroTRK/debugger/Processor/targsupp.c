#include <MetroTRK/debugger/Processor/targsupp.h>

// File I/O requests trap into the debugger.

// Nothing in the program calls these
#pragma force_active on

// The unit starts on a 16-byte boundary, unlike the functions in it
#pragma function_align 16
asm u8 TRKAccessFile(TRKFileIOCmd cmd, u8 mode, u32* count, u8* buffer) {
    // clang-format off
    nofralloc
    twi 31, r0, 0x0
    blr
    // clang-format on
}
#pragma function_align reset

asm u32 TRKOpenFile(u32, u32, u32*, u8*) {
    // clang-format off
    nofralloc
    twi 31, r0, 0x0
    blr
    // clang-format on
}

asm u32 TRKCloseFile(u32, u32) {
    // clang-format off
    nofralloc
    twi 31, r0, 0x0
    blr
    // clang-format on
}

asm u32 TRKPositionFile(u32, u32, u32*, u8*) {
    // clang-format off
    nofralloc
    twi 31, r0, 0x0
    blr
    // clang-format on
}

#pragma force_active reset
