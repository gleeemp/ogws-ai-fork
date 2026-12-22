// Behaviour-equivalent C for fn_802F57CC (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// Starts the message @p id from the per-message table lbl_80390D00: the table's
// f32 is the target value, the three u16 hold the frame counts.
//
// The harness compares the order of the writes as well as their values, and MWCC
// reorders plain stores, so the store order here is the one retail's stores take
// and every value is read into a local before the first store.

typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;

struct Msg {
    f32 mValue;  // at 0x0
    f32 mStart;  // at 0x4
    f32 mTarget; // at 0x8
    u32 mState;  // at 0xC
    u16 mFrame;  // at 0x10
    u16 mLength; // at 0x12
    u16 mUnk14;  // at 0x14
    u16 mUnk16;  // at 0x16
};

struct MsgEntry {
    f32 mTarget; // at 0x0
    u16 mLength; // at 0x4
    u16 mUnk6;   // at 0x6
    u16 mUnk8;   // at 0x8
    u16 mUnkA;   // at 0xA
};

extern struct MsgEntry lbl_80390D00[];

extern "C" void fn_802F57CC(struct Msg* pMsg, int id) {
    u16 length = lbl_80390D00[id].mLength;
    u16 unk6 = lbl_80390D00[id].mUnk6;
    u16 unk8 = lbl_80390D00[id].mUnk8;
    f32 target = lbl_80390D00[id].mTarget;
    u16 frame = 0;
    u32 state = 2;
    f32 start = pMsg->mValue;

    pMsg->mState = state;
    pMsg->mFrame = frame;
    pMsg->mStart = start;
    pMsg->mTarget = target;
    pMsg->mLength = length;
    pMsg->mUnk14 = unk6;
    pMsg->mUnk16 = unk8;
}
