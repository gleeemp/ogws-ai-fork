#include <types.h>

#include <revolution/MTX/vec.h>

/**
 * @brief Entry of the six-slot state array
 */
struct RPBsbEntry {
    f32 mX;       // at 0x0
    f32 mY;       // at 0x4
    f32 mZ;       // at 0x8
    s32 mState;   // at 0xC
    s32 mIndex;   // at 0x10
    s32 mCount;   // at 0x14
    f32 mTimer;   // at 0x18
};

/**
 * @brief State holder referenced by the scene object
 */
struct RPBsbState {
    RPBsbEntry mEntries[6]; // at 0x0
};

/**
 * @brief Scene object owning the state above
 */
struct RPBsbSceneObject {
    u8 mPad00[0x18];    // at 0x0
    RPBsbState* mState; // at 0x18
    u8 mPad1C[0x30];    // at 0x1C
    Vec mTargets[4];    // at 0x4C
    void* mUnk7C;       // at 0x7C
};

// Extern Functions
extern "C" void fn_801BFD20();
extern "C" void fn_8027D9BC(RPBsbSceneObject* pThis);

/**
 * @brief Resets the animation state
 */
extern "C" void fn_8027D3EC(RPBsbSceneObject* pThis) {
    u8* pBytes = (u8*)pThis;

    *(u32*)(pBytes + 0xC) = 0;
    *(f32*)(pBytes + 0x18) = 0.0f;
}

/**
 * @brief Clears the state of every entry
 */
extern "C" void fn_8027DB78(RPBsbSceneObject* pThis) {
    RPBsbState* pState = pThis->mState;

    pState->mEntries[0].mState = 0;
    pState->mEntries[1].mState = 0;
    pState->mEntries[2].mState = 0;
    pState->mEntries[3].mState = 0;
    pState->mEntries[4].mState = 0;
    pState->mEntries[5].mState = 0;
}

/**
 * @brief Forwards to the base class virtual
 */
extern "C" void fn_8027DB9C() {
    fn_801BFD20();
}

/**
 * @brief Runs the update and reports no error
 */
extern "C" int fn_8027DBA0(RPBsbSceneObject* pThis) {
    fn_8027D9BC(pThis);
    return 0;
}

/**
 * @brief Clears the state of every entry
 */
extern "C" void fn_8027DBC4(RPBsbSceneObject* pThis) {
    RPBsbState* pState = pThis->mState;

    pState->mEntries[0].mState = 0;
    pState->mEntries[1].mState = 0;
    pState->mEntries[2].mState = 0;
    pState->mEntries[3].mState = 0;
    pState->mEntries[4].mState = 0;
    pState->mEntries[5].mState = 0;
}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBE8() {}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBEC() {}

// Extern Data
extern u8 lbl_803C6BB8[];
extern u8 lbl_804A8758[];

// Extern Functions
extern "C" void fn_801C46AC(void* pObj);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pChain);
extern "C" void __destroy_arr(void* pObj, void* pDtor, int size, int count);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);

/**
 * @brief Constructor
 */
extern "C" u8* fn_8027D300(u8* pThis) {
    fn_801C46AC(pThis);

    *(f32*)(pThis + 0x2C) = 0.0f;
    *(void**)(pThis + 0x0) = lbl_803C6BB8;
    *(u32*)(pThis + 0x34) = 0;
    *(u32*)(pThis + 0x38) = 0;
    *(u32*)(pThis + 0x3C) = 0;
    *(u32*)(pThis + 0x40) = 0;
    *(u32*)(pThis + 0x48) = 0;
    *(u32*)(pThis + 0x44) = 0;
    *(u32*)(pThis + 0x4C) = 0;

    return pThis;
}

/**
 * @brief Destroys this object and optionally frees it
 */
extern "C" void* fn_8027DBF0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0x4C, (void*)fn_801BEA7C, 0xC, 4);
        __destroy_arr((u8*)pObj + 0x1C, (void*)fn_801BEA7C, 0xC, 4);
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// ---- retry T2338 ----
extern f32 lbl_804C3CC4;
extern f32 lbl_804C3CC8;
extern f32 lbl_804BE568;
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pA, f32 scale);
extern "C" void fn_8027C75C(void* pMgr, int index);
extern "C" void fn_8027C6C8(void* pMgr, int index);

/**
 * @brief Advances the six state entries and updates the three slot objects
 */
// TODO(fork): 96.11% registers: the two loops compile to the same instructions, but mwcc puts
// the literal temps in f30/f31 and speed/ratio in f28/f29 (retail the other way round) and keeps
// loop 2's next in r3 and the loaded mState fields in r0 (retail r0 and r3).
extern "C" void fn_8027D400(RPBsbSceneObject* pThis, f32 value) {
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

    RPBsbEntry* pEntry = pThis->mState->mEntries;

    for (int i = 0; i < 6; i++, pEntry++) {
        switch (pEntry->mState) {
        case 0:
            break;
        case 1: {
            fn_801BF32C(&v, &offsets[pEntry->mIndex],
                        ratio * (speed * value) / lbl_804BE568);

            pEntry->mX += v.x;
            pEntry->mY += v.y;
            pEntry->mZ += v.z;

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
            Vec* pTarget = &pThis->mTargets[pEntry->mIndex];
            pEntry->mX = pTarget->x;
            pEntry->mY = pTarget->y;
            pEntry->mZ = pTarget->z;
            break;
        }
        case 3:
            pEntry->mState = 0;
            break;
        }
    }

    for (int i = 0; i < 3; i++) {
        int next = i + 1;
        RPBsbEntry* pEntries = pThis->mState->mEntries;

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
            fn_8027C75C(pThis->mUnk7C, i);
        } else {
            fn_8027C6C8(pThis->mUnk7C, i);
        }
    }
}

// ---- retry T2360 ----
/**
 * @brief Marks every chain of consecutive state entries following pEntry as active
 */
extern "C" void fn_8027D6F4(RPBsbSceneObject* pThis, RPBsbEntry* pEntry) {
    RPBsbEntry* e0 = pThis->mState->mEntries;
    for (int i0 = 0; i0 < 6; i0++, e0++) {
        if (e0->mState != 2 || e0->mIndex != pEntry->mIndex + 1) {
            continue;
        }
        e0->mState = 1;
        e0->mTimer = 0.0f;
        int i1 = 0;
        RPBsbEntry* e1 = pThis->mState->mEntries;
        for (; i1 < 6; i1++, e1++) {
            if (e1->mState != 2 || e1->mIndex != e0->mIndex + 1) {
                continue;
            }
            e1->mState = 1;
            e1->mTimer = 0.0f;
            int i2 = 0;
            RPBsbEntry* e2 = pThis->mState->mEntries;
            for (; i2 < 6; i2++, e2++) {
                if (e2->mState != 2 || e2->mIndex != e1->mIndex + 1) {
                    continue;
                }
                e2->mState = 1;
                e2->mTimer = 0.0f;
                int i3 = 0;
                RPBsbEntry* e3 = pThis->mState->mEntries;
                for (; i3 < 6; i3++, e3++) {
                    if (e3->mState != 2 || e3->mIndex != e2->mIndex + 1) {
                        continue;
                    }
                    e3->mState = 1;
                    e3->mTimer = 0.0f;
                    int i4 = 0;
                    RPBsbEntry* e4 = pThis->mState->mEntries;
                    for (; i4 < 6; i4++, e4++) {
                        if (e4->mState != 2 || e4->mIndex != e3->mIndex + 1) {
                            continue;
                        }
                        e4->mState = 1;
                        e4->mTimer = 0.0f;
                        int i5 = 0;
                        RPBsbEntry* e5 = pThis->mState->mEntries;
                        for (; i5 < 6; i5++, e5++) {
                            if (e5->mState != 2 || e5->mIndex != e4->mIndex + 1) {
                                continue;
                            }
                            e5->mState = 1;
                            e5->mTimer = 0.0f;
                            int i6 = 0;
                            RPBsbEntry* e6 = pThis->mState->mEntries;
                            for (; i6 < 6; i6++, e6++) {
                                if (e6->mState != 2 || e6->mIndex != e5->mIndex + 1) {
                                    continue;
                                }
                                e6->mState = 1;
                                e6->mTimer = 0.0f;
                                int i7 = 0;
                                RPBsbEntry* e7 = pThis->mState->mEntries;
                                for (; i7 < 6; i7++, e7++) {
                                    if (e7->mState != 2 || e7->mIndex != e6->mIndex + 1) {
                                        continue;
                                    }
                                    e7->mState = 1;
                                    e7->mTimer = 0.0f;
                                    int i8 = 0;
                                    RPBsbEntry* e8 = pThis->mState->mEntries;
                                    for (; i8 < 6; i8++, e8++) {
                                        if (e8->mState != 2 || e8->mIndex != e7->mIndex + 1) {
                                            continue;
                                        }
                                        e8->mState = 1;
                                        e8->mTimer = 0.0f;
                                        fn_8027D6F4(pThis, e8);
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
