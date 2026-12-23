#include <types.h>

#include <decomp/decomp.h>
#include <revolution/MTX/vec.h>

#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027DC80.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Declarations of data defined in other units
extern u8 lbl_803C6BB8[];
extern f32 lbl_804C3CC4;
extern f32 lbl_804C3CC8;
extern f32 lbl_804BE568;

// Declarations of functions defined in other units
extern "C" void fn_801C46AC(Unk8027C2F0Obj* pObj);
extern "C" void fn_801BFD20();
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pIn, f32 scale);
extern "C" void fn_8027C6C8(Unk8027C2F0Obj* pLyt, int idx);
extern "C" void fn_8027C75C(Unk8027C2F0Obj* pLyt, int idx);
extern "C" void fn_8027D9BC(Unk803C6BE8* pObj) DECOMP_DONT_INLINE;
extern "C" void __destroy_arr(void* pObj, void* pDtor, int size, int count);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pChain);

/**
 * @brief Stores the vtable of Unk8027C2F0Obj and clears its state
 *
 * TODO(fork): the vtable store is the one Unk8027C2F0Obj's own constructor
 * emits, and it is written out because the constructor cannot be written as
 * one yet: its base is Unk803C19A8, whose constructor is still fn_801C46AC, a
 * plain function in RPUtlLyt.cpp.
 */
extern "C" Unk8027C2F0Obj* fn_8027D300(Unk8027C2F0Obj* pObj) {
    fn_801C46AC(pObj);

    pObj->mUnk2C = 0.0f;
    *(void**)pObj = lbl_803C6BB8;

    pObj->unk34 = 0;
    pObj->unk38 = 0;
    pObj->unk3C = 0;
    pObj->unk40[0] = 0;
    pObj->unk48[0] = 0;
    pObj->unk40[1] = 0;
    pObj->unk48[1] = 0;

    return pObj;
}

/**
 * @brief Retires one runner slot
 */
extern "C" void fn_8027D3EC(Unk803C6BE8Entry* pEntry) {
    pEntry->mState = 0;
    pEntry->mTimer = 0.0f;
}

/**
 * @brief Advances the six runner slots and the three runner entries of the layout
 */
// TODO(fork): 96.11% registers: the two loops compile to the same instructions, but mwcc puts
// the literal temps in f30/f31 and speed/ratio in f28/f29 (retail the other way round) and keeps
// loop 2's next in r3 and the loaded entry fields in r0 (retail r0 and r3).
extern "C" void fn_8027D400(Unk803C6BE8* pObj, f32 value) {
    Vec offsets[4];
    Vec v;

    offsets[0].x = 1.0f;
    offsets[0].y = -1.0f;
    offsets[0].z = 0.0f;
    offsets[1].x = -1.0f;
    offsets[1].y = -1.0f;
    offsets[1].z = 0.0f;
    offsets[2].x = -1.0f;
    offsets[2].y = 1.0f;
    offsets[2].z = 0.0f;
    offsets[3].x = 1.0f;
    offsets[3].y = 1.0f;
    offsets[3].z = 0.0f;

    f32 speed = lbl_804C3CC8;
    f32 ratio = lbl_804C3CC4;

    Unk803C6BE8Entry* pEntry = pObj->mpEntries;

    for (int i = 0; i < 6; i++, pEntry++) {
        switch (pEntry->mState) {
        case 0:
            break;
        case 1: {
            fn_801BF32C(&v, &offsets[pEntry->mIndex],
                        ratio * (speed * value) / lbl_804BE568);

            pEntry->mPos.x += v.x;
            pEntry->mPos.y += v.y;
            pEntry->mPos.z += v.z;

            f32 timer = pEntry->mTimer + 1.0f;
            pEntry->mTimer = timer;

            if (timer >= lbl_804BE568) {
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
        int next = i + 1;
        Unk803C6BE8Entry* pEntries = pObj->mpEntries;

        int found = 0;

        if (pEntries[0].mState == 2 && pEntries[0].mIndex == next) {
            found = 1;
        } else if (pEntries[1].mState == 2 && pEntries[1].mIndex == next) {
            found = 1;
        } else if (pEntries[2].mState == 2 && pEntries[2].mIndex == next) {
            found = 1;
        } else if (pEntries[3].mState == 2 && pEntries[3].mIndex == next) {
            found = 1;
        } else if (pEntries[4].mState == 2 && pEntries[4].mIndex == next) {
            found = 1;
        } else if (pEntries[5].mState == 2 && pEntries[5].mIndex == next) {
            found = 1;
        }

        if (found) {
            fn_8027C75C(pObj->mpLyt, i);
        } else {
            fn_8027C6C8(pObj->mpLyt, i);
        }
    }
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
 * @brief Forwards to the base class virtual
 */
extern "C" void fn_8027DB9C() {
    fn_801BFD20();
}

/**
 * @brief Runs the runner slots and reports no error
 */
extern "C" int fn_8027DBA0(Unk803C6BE8* pObj) {
    fn_8027D9BC(pObj);
    return 0;
}

/**
 * @brief Retires every runner slot
 */
extern "C" void fn_8027DBC4(Unk803C6BE8* pObj) {
    Unk803C6BE8Entry* pEntry = pObj->mpEntries;

    pEntry[0].mState = 0;
    pEntry[1].mState = 0;
    pEntry[2].mState = 0;
    pEntry[3].mState = 0;
    pEntry[4].mState = 0;
    pEntry[5].mState = 0;
}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBE8() {}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBEC() {}

/**
 * @brief Unk803C6BE8 as the class that destroys its two arrays
 *
 * TODO(fork): placeholder name; merge with Unk803C6BE8 when that is a class.
 */
class Unk803C6BE8Obj : public Unk803C17F8 {
public:
    char unk14[0x1C - 0x14]; // at 0x14
    RPUtlVec3 mUnk1C[4];     // at 0x1C
    RPUtlVec3 mUnk4C[4];     // at 0x4C

    virtual ~Unk803C6BE8Obj(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk803C6BE8Obj::~Unk803C6BE8Obj() {}

// Static vectors of the unit
static RPUtlVec3 sVec8764(-290.0f, 150.0f, 0.0f);
static RPUtlVec3 sVec877C(130.0f, 147.0f, 0.0f);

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
