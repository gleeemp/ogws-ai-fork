// Behaviour-equivalent tier: the pixel-engine token (draw-sync) interrupt handler.
#include <revolution/GX.h>
#include <revolution/OS.h>

// The unit's callback, which is private to GXMisc.c in the matching build.
static GXDrawSyncCallback TokenCB;

void GXTokenInterruptHandler(s16 intr, OSContext* context) {
    OSContext exceptionContext;
    u16 token = __peReg[7];

    if (TokenCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        TokenCB(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }

    __peReg[5] |= 4;
}
