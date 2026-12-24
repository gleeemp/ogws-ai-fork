#include <types.h>

#include <egg/core.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <nw4r/snd.h>

#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

/**
 * @brief State machine operated on by this unit
 *
 * TODO(fork): placeholder name; layout evidence: fn_80216810 switches on the
 * word at 0x8 and stores the new state at 0x18, fn_80216D5C fills the four
 * look-up words at 0x28 through the four index words at 0x18.
 */
struct Unk80216810Obj {
    char unk0[0x8];        // at 0x0
    u32 mState;            // at 0x8
    char unkC[0x18 - 0xC]; // at 0xC
    u32 mSlotIndex[4];     // at 0x18
    u32 mLut[4];           // at 0x28
};

/**
 * @brief Empty stub
 */
void Unk803C38D8::unk1C(void*, s32) {}

/**
 * @brief Empty stub
 */
void Unk803C38D8::unk18(void*, s32) {}

/**
 * @brief Empty stub
 */
void Unk803C38D8::unk14() {}

/**
 * @brief Empty stub
 */
void Unk803C38D8::unk10() {}

/**
 * @brief Empty stub
 */
void Unk803C38D8::unk0C() {}

/**
 * @brief Rebuilds the lookup table from the index table
 */
extern "C" void fn_80216D5C(Unk80227C3C* pObj) {
    int i = 3;
    do {
        pObj->field_0x28[pObj->field_0x18[i]] = i;
    } while (--i >= 0);
}

/**
 * @brief Looks up the current entry
 */
extern "C" u32 fn_80216D84(Unk80216810Obj* pObj) DECOMP_DONT_INLINE {
    return pObj->mLut[pObj->mState];
}

/**
 * @brief Tests whether the current entry is the given value
 */
extern "C" bool fn_80216D98(Unk80216810Obj* pObj, u32 value) {
    return pObj->mLut[pObj->mState] == value;
}

/**
 * @brief Looks up the entry paired with the given slot
 */
extern "C" u32 fn_80216BF4(Unk80216810Obj* pObj, u32 index) {
    return pObj->mLut[pObj->mSlotIndex[index] ^ 1];
}

// Declarations of functions and data defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, int freeFlag);
s32 lbl_804A6000[6];
extern "C" s32 fn_801F9410(void* pObj);
extern "C" void fn_80220D34(void* pObj);
extern "C" void fn_8022CD70(void* pObj);
extern "C" Unk803C38C8* lbl_804BF770;
extern "C" void* lbl_804BF740;

/**
 * @brief Minimal polymorphic object
 */
class VObj {
public:
    virtual void v0(int arg);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

/**
 * @brief Tail-calls the virtual function at 0x18
 */
extern "C" void fn_80216D48(VObj* pObj) {
    pObj->v4();
}

/**
 * @brief Tail-calls the virtual function at 0x10
 */
extern "C" void fn_80216E00(VObj* pObj) {
    pObj->v2();
}

/**
 * @brief Destructor
 */
Unk803C38C8::~Unk803C38C8() {}

/**
 * @brief Constructor
 */
Unk803C38D8::Unk803C38D8() {}

/**
 * @brief Releases the managed object
 */
extern "C" void fn_80216B20() {
    delete lbl_804BF770;

    lbl_804BF770 = NULL;
}

/**
 * @brief Creates the managed object
 */
extern "C" void fn_80216B64() {
    lbl_804BF770 = new Unk803C38C8();
}

/**
 * @brief Object at lbl_804BF730, as this unit sees it
 */
struct Unk804BF730 {
    u8 pad_00[0x44];
    s32 mUnk44; // at 0x44
    s32 mUnk48; // at 0x48
};

extern "C" Unk804BF730* lbl_804BF730;

/**
 * @brief Constructor
 */
Unk803C38C8::Unk803C38C8() {
    mUnk04 = 4;
    mUnk08 = 0;
    mUnk0C = 1;
    mUnk10 = 0;
    mUnk14 = 0;
    mUnk18 = 0;
    mUnk1C = 1;
    mNumPlayers = 4;
    mUnk28 = 0;

    if (lbl_804BF730->mUnk44 == 2) {
        mUnk08 = 0;
    } else {
        switch (lbl_804BF730->mUnk44) {
        case 0:
            mUnk1C = 0;
            break;
        case 1:
            mUnk1C = 1;
            break;
        }

        switch (lbl_804BF730->mUnk48) {
        case 0:
            mUnk08 = 1;
            break;
        case 1:
            mUnk08 = 2;
            break;
        case 2:
            mUnk08 = 3;
            break;
        }
    }

    switch (mUnk08) {
    case 1:
    case 2:
    case 3:
        mUnk20 = 1;
        break;
    case 0: {
        bool connected =
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(0)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(1)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(2)
                ->getCoreStatus()
                ->down(0x100) |
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                ->getNthController(3)
                ->getCoreStatus()
                ->down(0x100);
        if (connected) {
            mUnk20 = 1;
        } else {
            mUnk20 = 0;
        }
        break;
    }
    }

    mNumPlayers = fn_801F9410(lbl_804BF740);

    if (((RPSysScene*)lbl_804BF730)->getCreatorSceneID() != 6) {
        lbl_804A6000[0] = 0;
        lbl_804A6000[1] = 0;
        lbl_804A6000[2] = 0;
        lbl_804A6000[3] = 0;
        lbl_804A6000[4] = 0;
        switch (mNumPlayers) {
        case 1:
            lbl_804A6000[0] = 1;
            lbl_804A6000[2] = 1;
            break;
        case 2:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 1;
            lbl_804A6000[3] = 2;
            break;
        case 3:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 1;
            lbl_804A6000[3] = 3;
            break;
        case 4:
            lbl_804A6000[0] = 1;
            lbl_804A6000[1] = 2;
            lbl_804A6000[2] = 4;
            lbl_804A6000[3] = 3;
            break;
        }
    }

}

/**
 * @brief Updates the dependent managers
 */
// TODO(fork): R13 kept: the receiver's slot at 0x14 is Unk803C38D8::unk14, but the six units that call this
// function (three of them Matching) pass types this tree has not modelled, so the parameter keeps a
// placeholder view of the vtable until those are declared.
extern "C" void fn_80216DB8(VObj* pObj) {
    pObj->v3();
    fn_80220D34(lbl_804BF768->mppSndObject);
    fn_8022CD70(lbl_804BF768->mpUnk1C);
}

extern "C" void fn_801C7E80(void* pObj, int a, int b, int c);

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80216C14(void*, u32 id) {
    RPSndAudioMgr::instance()->startSystemSe(id);
}

/**
 * @brief Minimal polymorphic object with six virtuals
 */
class VObj6 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void* p1, int p2);
};

/**
 * @brief Configures a subsystem for the given mode, then forwards the call
 */
// TODO(fork): R13 kept: the receiver's slot at 0x1C is Unk803C38D8::unk1C, but the units that call this
// function pass types this tree has not modelled, so the parameter keeps a placeholder view of the vtable.
extern "C" void fn_80216C9C(VObj6* pObj, void* p1, int mode) {
    switch (mode) {
    case 7:
        fn_801C7E80(lbl_804BF768->mpUnk2C, 0, 0, 0);
        break;
    case 8:
        fn_801C7E80(lbl_804BF768->mpUnk2C, 0, 0, 0);
        break;
    }
    pObj->v5(p1, mode);
}

/**
 * @brief Advances the state machine
 */
extern "C" void fn_80216810(Unk80216810Obj* pObj) {
    switch (pObj->mState) {
    case 0:
        pObj->mSlotIndex[0] = 0;
        break;
    case 1:
        pObj->mSlotIndex[0] = 2;
        break;
    case 2:
        pObj->mSlotIndex[0] = 3;
        break;
    case 3:
        pObj->mSlotIndex[0] = 4;
        break;
    }
}

// TODO(fork): 99.84% registers: the second label conversion's id lands in
// r29, retail reuses the label's r30 (for fn_80215BCC, the r31 the label
// holds); every other instruction matches. A top-declared manager local, a
// separate id variable, a cast parameter and an assign-in-condition were
// compiled and all leave the same mr.
// TODO(fork): 99.84% registers: the second label conversion's id lands in
// r29, retail reuses the label's r30 (for fn_80215BCC, the r31 the label
// holds); every other instruction matches. A top-declared manager local, a
// separate id variable, a cast parameter and an assign-in-condition were
// compiled and all leave the same mr.
// Extern Functions
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
extern "C" nw4r::math::VEC3* fn_8021BCDC(RPTnsSndObject* pObj);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);

// Extern Data
extern "C" f32 lbl_804A4770[3];

/**
 * @brief Updates the trail motion of the tracked object
 *
 * @param pObj Object
 */
extern "C" void fn_80217328(Unk803C38F8* pObj) {
    pObj->mUnk44 = 0.0f;

    if (fn_8021C480(pObj->mpSound) == 0) {
        return;
    }
    if (pObj->mUnk30C > 0) {
        return;
    }
    if (pObj->mUnk304 != 0) {
        return;
    }
    pObj->mUnk304 = 1;

    switch (pObj->mpSound->mpUnk14->mUnk8) {
    case 2: {
        nw4r::math::VEC3 v;
        nw4r::math::VEC3 d;
        f32 t;

        fn_8021D26C(pObj->mpSound, &v, fn_8021BCDC(pObj->mpSound));
        d.x = v.x - pObj->mPos.x;
        d.y = v.y - pObj->mPos.y;
        d.z = v.z - pObj->mPos.z;
        if (d.y > 10.0f) {
            t = (d.y - 10.0f) / 20.0f;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            pObj->mUnk2DC.x = 0.0f;
            pObj->mUnk2DC.y = 0.44f * t;
            pObj->mUnk2DC.z = 0.0f;
        }
        pObj->mUnk2F8 = 0x78;
        pObj->mUnk2EC.x = lbl_804A4770[0];
        pObj->mUnk2EC.y = lbl_804A4770[1];
        pObj->mUnk2EC.z = lbl_804A4770[2];
        break;
    }
    case 0:
    case 1: {
        nw4r::math::VEC3 v;
        nw4r::math::VEC3 d;
        f32 t;
        f32 s;
        f32 u;
        f32 len;
        f32 len2;
        f32 vv;
        f32 f5;
        f32 iv;
        RPTnsSndEntry* pEntry;
        s32 n;
        f32 dd;
        s32 ivInt;

        pEntry = fn_8021BD48(pObj->mpSound);
        if (pEntry == NULL) {
            break;
        }
        if (pEntry->mUnk1C4 == 1) {
            break;
        }
        n = pEntry->mUnk1D0;
        dd = pObj->mpTrail->w - (f32)n;
        if (dd > 150.0f) {
            break;
        }
        if (dd < (-150.0f)) {
            break;
        }
        fn_802233D8(pEntry, 0x14, &v, NULL);
        fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&v, (nw4r::math::VEC3*)&v);
        d.x = v.x - pObj->mPos.x;
        d.y = v.y - pObj->mPos.y;
        d.z = v.z - pObj->mPos.z;
        if (pObj->mpSound->mpUnk14->mUnk8 == 0) {
            if (d.x < (-0.5f)) {
                break;
            }
        } else {
            if (d.x > 0.5f) {
                break;
            }
        }
        len = nw4r::math::FSqrt(d.x * d.x + d.z * d.z);
        t = (len - 10.0f) / 20.0f;
        if (t > 0.0f) {
            if (t > 1.0f) {
                t = 1.0f;
            }
            s = 0.25f * t / len;

            pObj->mUnk2DC.x = d.x * s;
            pObj->mUnk2DC.y = 0.2f * t;
            pObj->mUnk2DC.z = d.z * s;
        }
        pObj->mUnk44 = t;
        u = (d.y - 10.0f) / 20.0f;
        if (u > 0.0f) {
            if (u > 1.0f) {
                u = 1.0f;
            }
            if (0.46f * u > pObj->mUnk2DC.y) {
                pObj->mUnk2DC.y = 0.46f * u;
            }
        }
        len2 = nw4r::math::FSqrt(d.x * d.x + d.z * d.z);
        if (0.0f < len2) {
            vv = (len2 - 7.5f) / 32.5f;
            if (vv < 0.0f) {
                vv = 0.0f;
            } else if (vv > 1.0f) {
                vv = 1.0f;
            }
            f5 = (0.0625f * vv + 0.0125f) / len2;
            iv = 112.0f * vv;
            if (iv < 90.0f) {
                iv = 90.0f;
            }
            ivInt = (s32)iv;
            pObj->mUnk2FC = (s32)(10.0f * vv);
            pObj->mUnk2EC.x = d.x * f5;
            pObj->mUnk2F8 = ivInt;
            pObj->mUnk2EC.y = 0.0f;
            pObj->mUnk2EC.z = d.z * f5;
        }
        pObj->mUnk30C = 0x1E;
        break;
    }
    }

    {
        f32 scale = 0.5f * pObj->mUnk48 + 0.5f;
        f32 vol = scale * pObj->mpSound->mUnk8C;
        pObj->mUnk2DC.x *= vol;
        pObj->mUnk2DC.z *= vol;
    }
}

extern "C" nw4r::math::VEC3* fn_8021CB54(RPTnsSndObject* pObj);

/**
 * @brief Moves the trail ring and refills it from the sound position
 *
 * @param pObj Object
 * @param mode Update mode (0 resets the trail height, 1 refills the ring)
 */
extern "C" void fn_80216F3C(Unk803C38F8* pObj, s32 mode) {
    switch (mode) {
    case 0:
        pObj->mUnk48 = 1.0f;
        break;
    case 1: {
        nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);
        TrailEntry* pEntry = &pObj->mTrail[31];
        TrailEntry* pOld = pObj->mpTrail;
        nw4r::math::VEC3 v = *pPos;

        v.x = 0.3f * (pOld->x - v.x) + v.x;
        v.y = 0.0f;
        v.z = 0.3f * (pOld->z - v.z) + v.z;

        do {
            pEntry->x = v.x;
            pEntry->y = v.y;
            pEntry->z = v.z;
            pEntry->w = 0.0f;
            pEntry->state = 3;
            pEntry--;
        } while ((u32)pEntry >= (u32)pObj->mTrail);
        pObj->mpTrail = pObj->mTrail;
        break;
    }
    }
}

extern "C" Vec lbl_804A4788;
extern "C" Vec lbl_804A477C;
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

/**
 * @brief Updates the trail orientation of the tracked object
 */
extern "C" void fn_8021701C(Unk803C38F8* pObj) {
    if (pObj->mUnk2F8 < pObj->mUnk2FC && pObj->mUnk304 == 0) {
        pObj->mRow2C.x = 0.1f * -pObj->mRow2C.x + pObj->mRow2C.x;
        pObj->mRow2C.y =
            (1.0f - pObj->mRow2C.y) * 0.1f + pObj->mRow2C.y;
        pObj->mRow2C.z = 0.1f * -pObj->mRow2C.z + pObj->mRow2C.z;
    } else {
        pObj->mRow2C.x += pObj->mUnk2EC.x;
        pObj->mRow2C.y += pObj->mUnk2EC.y;
        pObj->mRow2C.z += pObj->mUnk2EC.z;
    }

    if (fn_801BE1A8(&pObj->mRow2C, &pObj->mRow2C) == 0) {
        pObj->mRow2C.x = lbl_804A4788.x;
        pObj->mRow2C.y = lbl_804A4788.y;
        pObj->mRow2C.z = lbl_804A4788.z;
    }

    Vec d;
    Vec v;
    if (lbl_804BF768->mpInfoHolder->mpInfo->mUnk04 == 1) {
        RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
        if (pEntry != NULL) {
            v.x = pEntry->mVec08.x;
            v.y = pEntry->mVec08.y;
            v.z = pEntry->mVec08.z;
        } else {
            s32 index = fn_80216D84(
                (Unk80216810Obj*)lbl_804BF768->mpInfoHolder->mpInfo);
            RPTnsSndObject* pSnd = lbl_804BF768->mppSndObject[index + 1];
            v.x = pSnd->mVecs[0].x;
            v.y = pSnd->mVecs[0].y;
            v.z = pSnd->mVecs[0].z;
        }
        fn_8021D26C(pObj->mpSound, (nw4r::math::VEC3*)&v, (nw4r::math::VEC3*)&v);

        d.x = v.x - pObj->mPos.x;
        d.y = 0.0f;
        d.z = v.z - pObj->mPos.z;
        if (fn_801BE1A8(&d, &d) == 0) {
            d.y = 0.0f;
            d.x = 0.0f;
            d.z = -1.0f;
        }

        if (d.z > 1.0f) {
            d.z = 1.0f;
        } else if (d.z < (-1.0f)) {
            d.z = -1.0f;
        }
    } else {
        d.y = 0.0f;
        d.x = 0.0f;
        d.z = -1.0f;
    }

    f32 angle = 57.29578f * (f32)acos(-d.z);
    if (d.x < 0.0f) {
        angle = -angle;
    }
    if (angle > 30.0f) {
        angle = 30.0f;
    } else if (angle < (-30.0f)) {
        angle = -30.0f;
    }

    d.z = -nw4r::math::CosFIdx(0.7111111f * angle);
    d.x = nw4r::math::SinFIdx(0.7111111f * angle);

    pObj->mRow38.x += 0.05f * d.x;
    pObj->mRow38.z += 0.05f * d.z;

    PSVECNormalize((Vec*)&pObj->mRow38, (Vec*)&pObj->mRow38);
    PSVECCrossProduct((Vec*)&pObj->mRow2C, (Vec*)&pObj->mRow38,
                      (Vec*)&pObj->mRow20);
    if (fn_801BE1A8(&pObj->mRow20, &pObj->mRow20) == 0) {
        pObj->mRow20.x = lbl_804A477C.x;
        pObj->mRow20.y = lbl_804A477C.y;
        pObj->mRow20.z = lbl_804A477C.z;
    }
    PSVECCrossProduct((Vec*)&pObj->mRow20, (Vec*)&pObj->mRow2C,
                      (Vec*)&pObj->mRow38);
}

extern "C" s32 fn_8021CAD4(RPTnsSndObject* pObj);

/**
 * @brief Updates which trail point the tracked object follows
 *
 * @param pObj Object
 */
extern "C" void fn_80217748(Unk803C38F8* pObj) {
    TrailEntry* pEnd;
    s32 n;
    f32 d;
    nw4r::math::VEC3 v;
    f32 dlen;

    bool inactive = fn_8021CAD4(pObj->mpSound) == 0;
    if (inactive) {
        return;
    }

    if (pObj->mUnk300 == 0) {
        RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
        n = pEntry != NULL ? pEntry->mUnk1D0 : 0;

        pEnd = &pObj->mTrail[21];
        pObj->mpTrail = &pObj->mTrail[31];
        do {
            d = pObj->mpTrail->w - (f32)n;
            if (d <= 0.0f) {
                goto nextTrail;
            }
            v.x = pObj->mpTrail->x - pObj->mPos.x;
            v.z = pObj->mpTrail->z - pObj->mPos.z;
            dlen = nw4r::math::FSqrt(v.x * v.x + v.z * v.z);
            if (0.25f * d > dlen) {
                break;
            }
        nextTrail:
            pObj->mpTrail--;
        } while (pObj->mpTrail >= pEnd);

        if (pObj->mpTrail < pEnd) {
            pObj->mpTrail = pEnd;
        }
    } else {
        pObj->mpTrail = &pObj->mTrail[31];
    }
}

/**
 * @brief Resets the scene state and rebuilds its inverse index mapping
 *
 * @param pObj Scene state object
 */
extern "C" void fn_80216E14(Unk80227C3C* pObj) {
    pObj->state = 0;
    pObj->field_0x8 = 0;
    pObj->field_0xC = 0;
    pObj->field_0x10 = 0;
    pObj->field_0x14 = 0;
    pObj->field_0x18[0] = 0;
    pObj->field_0x18[1] = 1;
    pObj->field_0x18[2] = 2;
    pObj->field_0x18[3] = 3;
    pObj->unk0C();
    fn_80216D5C(pObj);
}

// Argument block whose position is lowered by the context's height and passed on
struct Unk80216B98Arg {
    char unk00[0x8];           // at 0x0
    nw4r::math::VEC3 mVec;     // at 0x8
};

extern "C" void fn_80241FD4(void* pObj, nw4r::math::VEC3* pVec, s32 index,
                            u32 value);

/**
 * @brief Passes the argument position, lowered by the context's height, on
 *
 * @param pArg Argument block
 * @param index Index passed on
 * @param value Value passed on
 */
extern "C" void fn_80216B98(void*, Unk80216B98Arg* pArg, s32 index, s32 value) {
    nw4r::math::VEC3 v = pArg->mVec;
    v.y = v.y - lbl_804BF768->mpUnk1C->mUnkC;
    fn_80241FD4(lbl_804BF768->mpUnk30->mUnkC, &v, index, value);
}
