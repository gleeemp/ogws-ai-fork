// Behaviour-equivalent tier: constructor of the three-track frame buffer. It records the frame
// count, allocates an array of 0x30-byte frames with an 0x10-byte array header through
// __construct_new_array, zeroes the frames, clears the current frame and the three track
// indices, and stores the default smoothing parameters. Not linked to the build.
#include <Pack/types_pack.h>

#include <string.h>

//! One 0x30-byte frame: input point, three per-track scalars and two difference vectors
struct Unk801C67B8Frame {
    f32 mInput[3];  // at 0x00
    f32 mScalar[3]; // at 0x0C
    f32 mDelta[3];  // at 0x18
    f32 mDelta2[3]; // at 0x24
};

//! State object owning the frame array and the three track cursors
struct Unk801C67B8 {
    u8 pad0[0x18C];                 // at 0x18C
    s32 mCurrent;                   // at 0x18C
    s32 mFrameCount;                // at 0x190
    Unk801C67B8Frame* mpFrames;     // at 0x194
    s32 mLayerIdx[3];               // at 0x198
    f32 m1A4;                       // at 0x1A4
    f32 m1A8;                       // at 0x1A8
    f32 m1AC;                       // at 0x1AC
    f32 m1B0;                       // at 0x1B0
    f32 m1B4;                       // at 0x1B4
};

// Committed constants of the unit
extern "C" const f32 lbl_804C1BC0;
extern "C" const f32 lbl_804C1BC4;
extern "C" const f32 lbl_804C1BC8;

// Trivial element constructor used by the array builder
extern "C" void fn_801C729C() {}

typedef void (*ConstructorDestructor)(void*, int);

extern "C" void* __construct_new_array(void* block, ConstructorDestructor ctor,
                                       ConstructorDestructor dtor, size_t size,
                                       size_t count);

extern "C" Unk801C67B8* fn_801C71F4(Unk801C67B8* pObj, s32 count) {
    pObj->mFrameCount = count;

    void* pBlock = ::operator new[](count * sizeof(Unk801C67B8Frame) + 0x10);
    pObj->mpFrames = (Unk801C67B8Frame*)__construct_new_array(
        pBlock, (ConstructorDestructor)fn_801C729C, NULL,
        sizeof(Unk801C67B8Frame), count);

    memset(pObj->mpFrames, 0, count * sizeof(Unk801C67B8Frame));

    pObj->mCurrent = 0;
    pObj->mLayerIdx[2] = -1;
    pObj->mLayerIdx[1] = -1;
    pObj->mLayerIdx[0] = -1;
    pObj->m1A4 = lbl_804C1BC0;
    pObj->m1A8 = lbl_804C1BC0;
    pObj->m1AC = lbl_804C1BC4;
    pObj->m1B0 = lbl_804C1BC4;
    pObj->m1B4 = lbl_804C1BC8;

    return pObj;
}
