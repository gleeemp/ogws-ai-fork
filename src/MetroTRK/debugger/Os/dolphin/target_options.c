#include <MetroTRK/debugger/Os/dolphin/target_options.h>

u8 bUseSerialIO;

void SetUseSerialIO(u8 use) {
    bUseSerialIO = use;
}

u8 GetUseSerialIO(void) {
    return bUseSerialIO;
}
