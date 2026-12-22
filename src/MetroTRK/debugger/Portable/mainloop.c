#include <MetroTRK.h>
#include <MetroTRK/debugger/Portable/mainloop.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

void TRKNubMainLoop(void) {
    TRKEvent event;
    BOOL done = FALSE;
    BOOL inputPending = FALSE;

    while (!done) {
        if (TRKGetNextEvent(&event) != 0) {
            inputPending = FALSE;

            switch (event.type) {
            case kEventNone:
                break;
            case kEventMessage:
                TRKDispatchMessage(TRKGetBuffer(event.buffer));
                break;
            case kEventWait:
                done = TRUE;
                break;
            case kEventException:
            case kEventBreakpoint:
                TRKTargetInterrupt(&event);
                break;
            case kEventSupportRequest:
                TRKTargetSupportRequest();
                break;
            }

            TRKDestructEvent(&event);
        } else if (!inputPending || *gTRKInputPendingPtr != 0) {
            inputPending = TRUE;
            TRKGetInput();
        } else {
            if (!TRKTargetStopped()) {
                TRKTargetContinue();
            }

            inputPending = FALSE;
        }
    }
}
