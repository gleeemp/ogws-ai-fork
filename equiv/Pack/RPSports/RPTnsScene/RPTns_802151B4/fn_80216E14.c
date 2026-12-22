// Behaviour-equivalent tier: initializes a four-state table's index list and
// its inverse lookup, after notifying the object's second virtual method.
#include <Pack/types_pack.h>

//! Four-state table object
class Unk80216E14Obj {
public:
    virtual void v0();
    virtual void v1();

    u32 mUnk04;        // at 0x4
    u32 mUnk08;        // at 0x8
    u32 mUnk0C;        // at 0xC
    u32 mUnk10;        // at 0x10
    u32 mUnk14;        // at 0x14
    u32 mSlotIndex[4]; // at 0x18
    u32 mLut[4];       // at 0x28
};

extern "C" void fn_80216E14(Unk80216E14Obj* pObj) {
    pObj->mUnk04 = 0;
    pObj->mUnk08 = 0;
    pObj->mUnk0C = 0;
    pObj->mUnk10 = 0;
    pObj->mUnk14 = 0;
    pObj->mSlotIndex[0] = 0;
    pObj->mSlotIndex[1] = 1;
    pObj->mSlotIndex[2] = 2;
    pObj->mSlotIndex[3] = 3;

    pObj->v1();

    int i = 3;
    do {
        pObj->mLut[pObj->mSlotIndex[i]] = i;
    } while (--i >= 0);
}
