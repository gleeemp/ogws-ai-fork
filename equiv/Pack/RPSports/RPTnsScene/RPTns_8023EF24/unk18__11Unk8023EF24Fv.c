// Behaviour-equivalent tier: runs one frame of the effect in its current state;
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023EF24.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F5BC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <math.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
int fn_801BE1A8(f32* pDst, const f32* pSrc);
s32 fn_8021CAF8(RPTnsSndObject* p);
void fn_8023EF24(Unk8023EF24* pObj, f32 f1, f32 f2);
}

extern f32 lbl_804A4770[];
extern u32 lbl_804A47AC[];
extern u8 lbl_804A6118[];
extern u8 lbl_804A477C[];
extern const f32 lbl_804C2D48;
extern const f32 lbl_804C2D4C;
extern const f32 lbl_804C2D50;
extern const f32 lbl_804C2D54;

/**
 * @brief One 12-byte row of the matrix block, copied as words
 */
struct Unk36Row {
    u32 words[3];
};

/**
 * @brief Runs one frame of the effect in the state it is in
 */
void Unk8023EF24::unk18() {
    Unk804A6118* pTable = (Unk804A6118*)lbl_804A6118;

    switch (mState) {
    case 0: {
        f32 target = (mUnkA0 != 0) ? lbl_804C2D48 : lbl_804C2D4C;

        mUnk9C = lbl_804C2D50 * (target - mUnk9C) + mUnk9C;

        f32 (*pScale)[2] = pTable->pairs;
        s32 index = mpSound->mUnk40;
        fn_8023EF24(this, pScale[index][0], pScale[index][1]);

        mVec8C = *(nw4r::math::VEC3*)pTable;

        if (fn_801BE1A8(&mVec8C.x, &mVec8C.x) == 0) {
            mVec8C = *(nw4r::math::VEC3*)lbl_804A477C;
        }

        if (fn_8021CAF8(mpSound) != 0) {
            mVec8C.z = -mVec8C.z;
        }

        break;
    }

    case 1: {
        s32 index = mpSound->mUnk40;
        nw4r::math::VEC3* pVec = (nw4r::math::VEC3*)pTable->vecs;
        mPos = pVec[index];

        *(Unk36Row*)&mMtx20._00 = *(Unk36Row*)&lbl_804A47AC[0];
        *(Unk36Row*)&mMtx20._10 = *(Unk36Row*)&lbl_804A47AC[3];
        *(Unk36Row*)&mMtx20._20 = *(Unk36Row*)&lbl_804A47AC[6];

        mMtx20._00 = lbl_804C2D54;
        mMtx20._22 = lbl_804C2D54;

        break;
    }

    default:
        break;
    }
}
