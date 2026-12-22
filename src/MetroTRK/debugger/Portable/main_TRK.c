#include <MetroTRK.h>
#include <MetroTRK/debugger/Portable/mainloop.h>

static DSError TRK_mainError;

void TRK_main(void) {
    TRK_mainError = TRKInitializeNub();

    if (TRK_mainError == kNoError) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }

    TRK_mainError = TRKTerminateNub();
}
