#include <MetroTRK/gamedev/MWCriticalSection_gc.h>
#include <revolution/OS/OSInterrupt.h>

void MWInitializeCriticalSection(MWCriticalSection* section) {}

void MWEnterCriticalSection(MWCriticalSection* section) {
    section->interrupt = OSDisableInterrupts();
}

void MWExitCriticalSection(MWCriticalSection* section) {
    OSRestoreInterrupts(section->interrupt);
}
