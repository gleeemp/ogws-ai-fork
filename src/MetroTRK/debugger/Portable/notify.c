#include <MetroTRK.h>
#include <MetroTRK/debugger/Portable/support.h>

DSError TRKDoNotifyStopped(TRKMessageCommand cmd) {
    int reqIdx;
    int bufIdx;
    TRKMessageBuffer* msg;
    DSError err;
    DSError bufError;

    bufError = TRKGetFreeBuffer(&bufIdx, &msg);
    if ((err = bufError) == kNoError) {
        if (err == kNoError) {
            if (cmd == kDSNotifyStopped) {
                TRKTargetAddStopInfo(msg);
            } else {
                TRKTargetAddExceptionInfo(msg);
            }
        }
        bufError = TRKRequestSend(msg, &reqIdx, 2, 3, 1);
        err = bufError;
        if (err == kNoError) {
            TRKReleaseBuffer(reqIdx);
        }
        TRKReleaseBuffer(bufIdx);
    }
    return err;
}
