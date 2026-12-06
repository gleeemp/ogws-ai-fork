#include <MetroTRK.h>
#include <MetroTRK/debugger/Portable/msghndlr.h>

void OSReport();

BOOL usr_puts_serial(const char* msg) {
    BOOL connected_ = FALSE;
    char c;
    char buf[2];

    while (!connected_ && (c = *msg++) != 0) {
        BOOL connected = GetTRKConnected();

        buf[0] = c;
        buf[1] = 0;

        SetTRKConnected(FALSE);
        OSReport(buf);
        SetTRKConnected(connected);

        connected_ = FALSE;
    }

    return connected_;
}

void usr_put_initialize(void) {}
