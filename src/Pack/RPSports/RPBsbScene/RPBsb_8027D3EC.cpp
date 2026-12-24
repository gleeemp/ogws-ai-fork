#include <Pack/types_pack.h>

#include <decomp/decomp.h>
#include <revolution/MTX/vec.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027D3EC.h>
#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Static vectors of the unit
static RPUtlVec3 sVec8794(0.0f, -1.0f, 0.0f);
static RPUtlVec3 sVec87AC(1.0f, 0.0f, 0.0f);

// Declarations of functions defined in this unit
extern "C" void fn_8027D400(Unk803C6BE8* pObj, f32 value);
extern "C" void fn_8027D6F4(Unk803C6BE8* pObj, Unk803C6BE8Entry* pEntry);
extern "C" void fn_8027D9BC(Unk803C6BE8* pObj) DECOMP_DONT_INLINE;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" RPUtlVec3 fn_801BF32C(const RPUtlVec3& rVec, f32 scale);
extern "C" RPUtlVec3 fn_801BF308(const RPUtlVec3& rA, const RPUtlVec3& rB);
extern "C" RPUtlVec3 fn_801BF1CC(const RPUtlVec3& rA, const RPUtlVec3& rB);
extern "C" void fn_8027C6C8(Unk8027C2F0Obj* pLyt, int idx);
extern "C" void fn_8027C75C(Unk8027C2F0Obj* pLyt, int idx);

/**
 * @brief Constructs the runner object
 */
Unk803C6BE8::Unk803C6BE8()
    : mUnk14(0), mpEntries(NULL), mpLyt(NULL) {
    static f32 sCenterX = 580.0f;
    static f32 sCenterY = 380.0f;

    RPUtlVec3 base(sCenterX, sCenterY, 0.0f);
    f32 scale = 1.0f;

    mUnk1C[0] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale));
    mUnk1C[1] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale));
    mUnk1C[2] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale));
    mUnk1C[3] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale));
    mUnk4C[0] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale), 0.85f));
    mUnk4C[1] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale), 0.85f));
    mUnk4C[2] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale), 0.85f));
    mUnk4C[3] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale), 0.85f));

    mpEntries = new Unk803C6BE8Entry[6];
}

/**
 * @brief Destructor
 */
Unk803C6BE8::~Unk803C6BE8() {}

/**
 * @brief Stub
 */
void Unk803C6BE8::create() {}

/**
 * @brief Stub
 */
void Unk803C6BE8::init() {}

/**
 * @brief Retires every runner slot
 */
void Unk803C6BE8::reset() {
    Unk803C6BE8Entry* pEntry = mpEntries;

    pEntry[0].mState = 0;
    pEntry[1].mState = 0;
    pEntry[2].mState = 0;
    pEntry[3].mState = 0;
    pEntry[4].mState = 0;
    pEntry[5].mState = 0;
}

/**
 * @brief Runs the runner slots and reports no error
 */
int Unk803C6BE8::calc() {
    fn_8027D9BC(this);
    return 0;
}

/**
 * @brief Forwards to the base class virtual
 */
void Unk803C6BE8::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Retires every runner slot
 */
extern "C" void fn_8027DB78(Unk803C6BE8* pObj) {
    Unk803C6BE8Entry* pEntry = pObj->mpEntries;

    pEntry[0].mState = 0;
    pEntry[1].mState = 0;
    pEntry[2].mState = 0;
    pEntry[3].mState = 0;
    pEntry[4].mState = 0;
    pEntry[5].mState = 0;
}

/**
 * @brief Starts a runner in the first free slot and merges the runners that follow it
 *
 * @param pThis Object
 * @param count Count the runner starts with
 * @param flag When nonzero, the runner is handed to fn_8027D6F4 instead
 */
extern "C" void fn_8027DA40(Unk803C6BE8* pThis, s32 count, s32 flag) {
    Unk803C6BE8Entry* pEntry = pThis->mpEntries;

    for (int i = 6; i != 0; i--, pEntry++) {
        if (pEntry->mState != 0) {
            continue;
        }

        pEntry->mState = 1;
        pEntry->mCount = count;
        pEntry->mIndex = 0;
        pEntry->mTimer = 0.0f;
        pEntry->mPos.x = pThis->mUnk4C[0].x;
        pEntry->mPos.y = pThis->mUnk4C[0].y;
        pEntry->mPos.z = pThis->mUnk4C[0].z;

        if (flag != 0) {
            fn_8027D6F4(pThis, pEntry);
            return;
        }

        int j;
        Unk803C6BE8Entry* e = pThis->mpEntries;
        for (j = 0; j < 6; e++, j++) {
            if (e != pEntry && (e->mState == 1 || e->mState == 2)) {
                e->mState = 1;
                e->mCount += pEntry->mCount;

                if (e->mState == 2) {
                    e->mTimer = 0.0f;
                }
            }
        }
        return;
    }
}

/**
 * @brief Advances the runner slots by one frame
 *
 * @param pObj Object
 */
// TODO(fork): the snapshot of mUnk1C is unused by the matched bytes: the copy
// is all that is left of it, kept because the array has a destructor.
extern "C" void fn_8027D9BC(Unk803C6BE8* pObj) {
    f32 step = 1.0f;
    RPUtlVec3 vec[4] = {pObj->mUnk1C[0], pObj->mUnk1C[1], pObj->mUnk1C[2],
                       pObj->mUnk1C[3]};

    fn_8027D400(pObj, step);
}

/**
 * @brief Marks every chain of consecutive runner slots following pEntry as active
 */
extern "C" void fn_8027D6F4(Unk803C6BE8* pObj, Unk803C6BE8Entry* pEntry) {
    Unk803C6BE8Entry* e0 = pObj->mpEntries;
    for (int i0 = 0; i0 < 6; i0++, e0++) {
        if (e0->mState != 2 || e0->mIndex != pEntry->mIndex + 1) {
            continue;
        }
        e0->mState = 1;
        e0->mTimer = 0.0f;
        int i1 = 0;
        Unk803C6BE8Entry* e1 = pObj->mpEntries;
        for (; i1 < 6; i1++, e1++) {
            if (e1->mState != 2 || e1->mIndex != e0->mIndex + 1) {
                continue;
            }
            e1->mState = 1;
            e1->mTimer = 0.0f;
            int i2 = 0;
            Unk803C6BE8Entry* e2 = pObj->mpEntries;
            for (; i2 < 6; i2++, e2++) {
                if (e2->mState != 2 || e2->mIndex != e1->mIndex + 1) {
                    continue;
                }
                e2->mState = 1;
                e2->mTimer = 0.0f;
                int i3 = 0;
                Unk803C6BE8Entry* e3 = pObj->mpEntries;
                for (; i3 < 6; i3++, e3++) {
                    if (e3->mState != 2 || e3->mIndex != e2->mIndex + 1) {
                        continue;
                    }
                    e3->mState = 1;
                    e3->mTimer = 0.0f;
                    int i4 = 0;
                    Unk803C6BE8Entry* e4 = pObj->mpEntries;
                    for (; i4 < 6; i4++, e4++) {
                        if (e4->mState != 2 || e4->mIndex != e3->mIndex + 1) {
                            continue;
                        }
                        e4->mState = 1;
                        e4->mTimer = 0.0f;
                        int i5 = 0;
                        Unk803C6BE8Entry* e5 = pObj->mpEntries;
                        for (; i5 < 6; i5++, e5++) {
                            if (e5->mState != 2 || e5->mIndex != e4->mIndex + 1) {
                                continue;
                            }
                            e5->mState = 1;
                            e5->mTimer = 0.0f;
                            int i6 = 0;
                            Unk803C6BE8Entry* e6 = pObj->mpEntries;
                            for (; i6 < 6; i6++, e6++) {
                                if (e6->mState != 2 || e6->mIndex != e5->mIndex + 1) {
                                    continue;
                                }
                                e6->mState = 1;
                                e6->mTimer = 0.0f;
                                int i7 = 0;
                                Unk803C6BE8Entry* e7 = pObj->mpEntries;
                                for (; i7 < 6; i7++, e7++) {
                                    if (e7->mState != 2 || e7->mIndex != e6->mIndex + 1) {
                                        continue;
                                    }
                                    e7->mState = 1;
                                    e7->mTimer = 0.0f;
                                    int i8 = 0;
                                    Unk803C6BE8Entry* e8 = pObj->mpEntries;
                                    for (; i8 < 6; i8++, e8++) {
                                        if (e8->mState != 2 || e8->mIndex != e7->mIndex + 1) {
                                            continue;
                                        }
                                        e8->mState = 1;
                                        e8->mTimer = 0.0f;
                                        fn_8027D6F4(pObj, e8);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/**
 * @brief Advances the six runner slots and the three runner entries of the layout
 */
extern "C" void fn_8027D400(Unk803C6BE8* pObj, f32 value) {
    static f32 sFrames = 10.0f;

    RPUtlVec3 offsets[4] = {
        RPUtlVec3(1.0f, -1.0f, 0.0f), RPUtlVec3(-1.0f, -1.0f, 0.0f),
        RPUtlVec3(-1.0f, 1.0f, 0.0f), RPUtlVec3(1.0f, 1.0f, 0.0f)};

    Unk803C6BE8Entry* pEntry = pObj->mpEntries;

    for (int i = 0; i < 6; i++, pEntry++) {
        switch (pEntry->mState) {
        case 0:
            break;
        case 1: {
            RPUtlVec3 v =
                fn_801BF32C(offsets[pEntry->mIndex],
                            0.85f * (35.0f * value) / sFrames);

            pEntry->mPos.x += v.x;
            pEntry->mPos.y += v.y;
            pEntry->mPos.z += v.z;

            pEntry->mTimer += 1.0f;

            if (pEntry->mTimer >= sFrames) {
                s32 index = pEntry->mIndex + 1;
                pEntry->mIndex = index;
                pEntry->mCount = pEntry->mCount - 1;
                pEntry->mTimer = 0.0f;

                if (index >= 4) {
                    pEntry->mState = 3;
                } else if (pEntry->mCount <= 0) {
                    pEntry->mState = 2;
                }
            }
            break;
        }
        case 2: {
            nw4r::math::VEC3* pTarget = &pObj->mUnk4C[pEntry->mIndex];
            pEntry->mPos.x = pTarget->x;
            pEntry->mPos.y = pTarget->y;
            pEntry->mPos.z = pTarget->z;
            break;
        }
        case 3:
            pEntry->mState = 0;
            break;
        }
    }

    for (int i = 0; i < 3; i++) {
        Unk803C6BE8Entry* pEntry = pObj->mpEntries;
        bool found = false;

        for (int j = 0; j < 6; j++, pEntry++) {
            if (pEntry->mState == 2 && pEntry->mIndex == i + 1) {
                found = true;
                break;
            }
        }

        if (found) {
            fn_8027C75C(pObj->mpLyt, i);
        } else {
            fn_8027C6C8(pObj->mpLyt, i);
        }
    }
}

/**
 * @brief Constructor
 */
Unk803C6BE8Entry::Unk803C6BE8Entry() : mState(0), mTimer(0.0f) {}
