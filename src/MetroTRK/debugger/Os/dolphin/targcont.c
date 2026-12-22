#include <MetroTRK.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

int TRKTargetContinue(void) {
    TRKTargetSetStopped(FALSE);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
