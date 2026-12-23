#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_801B9EC0(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);

// Extern Data
extern f32 lbl_804C4E10;
extern f32 lbl_804C4E14;
extern f32 lbl_804C4E40;
extern f32 lbl_8038FBD4[];
extern f32 lbl_8038FBE8[];

/**
 * @brief Owner of the byte read into the new object by fn_802D54EC
 */
struct Unk802D54EC_Data {
    u8 pad00[0x18]; // at 0x00
    u8 unk18;       // at 0x18
};

/**
 * @brief Object pointed to by field 0x64
 */
struct Unk802D54EC_Owner {
    Unk802D54EC_Data* unk0; // at 0x0
};

/**
 * @brief Object allocated by fn_802D54EC
 */
struct Unk802D54EC_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    void* unkC; // at 0xC
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk802D5298 {
    u8 pad00[0x20];          // at 0x00
    u32 unk20;               // at 0x20
    f32 unk24;               // at 0x24
    f32 unk28;               // at 0x28
    f32 unk2C;               // at 0x2C
    f32 unk30;               // at 0x30
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
    u8 pad3C[0x4];           // at 0x3C
    Unk802D54EC_Entry* unk40; // at 0x40
    u32 unk44;               // at 0x44
    u8 pad48[0x1C];          // at 0x48
    Unk802D54EC_Owner* unk64; // at 0x64
    u8 unk68;                // at 0x68
    u8 pad69[0xCF];          // at 0x69
    u32 unk138;              // at 0x138
    u32 unk13C;              // at 0x13C
};

// ---- retry: fn_802D5298 ----

/**
 * @brief Adds the specified bits to the two masks of the object
 *
 * @param pObj Object to update
 * @param bits Bits to add
 */
extern "C" void fn_802D5570(Unk802D5298* pObj, u32 bits) {
    pObj->unk138 |= bits;
    pObj->unk13C |= bits;
}

/**
 * @brief Tests whether the object is in the given mode
 *
 * @param pObj Object to test
 * @param flag Which flag to test
 */
extern "C" int fn_802D5550(Unk802D5298* pObj, int flag) {
    switch (flag) {
    case 0:
        return (pObj->unk44 >> 2) & 1;
    default:
        return 0;
    }
}

/**
 * @brief Creates the entry held by the specified object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_802D54EC(Unk802D5298* pObj) {
    Unk802D54EC_Entry* pEntry =
        static_cast<Unk802D54EC_Entry*>(::operator new(sizeof(Unk802D54EC_Entry)));

    pEntry->unk0 = 0;
    pEntry->unk4 = pObj->unk64->unk0->unk18;
    pEntry->unk6 = 3;
    pEntry->unk8 = pObj->unk68;
    pEntry->unkC = pObj->unk64;
    pObj->unk40 = pEntry;
}

/**
 * @brief Clears the counters of the specified object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802D54C4(Unk802D5298* pObj) {
    f32 value = lbl_804C4E10;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Takes a hit on a point of the torso's rope
 *
 * @param pThis First argument
 * @param pOther Second argument
 * @param pContact Third argument
 * @param f Value compared against the threshold
 */
extern "C" void fn_802D5298(RPBoxRopeHit* pThis, Unk803C9080* pOther,
                            const RPBoxBallContact* pContact, f32 f) {
    const RPBoxBallHitData* pData =
        static_cast<RPBoxBallHitData*>(pOther->unk40);
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3Add(&pos, &pThis->mPos, pContact->mpOffset);

    switch (pData->mKind) {
    case 0: {
        if (pData->mUnk6 > 3) {
            break;
        }
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce *
            (f > lbl_804C4E10 ? lbl_804C4E14 : lbl_804C4E40);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBD4[0],
                    lbl_8038FBD4[1], lbl_8038FBD4[2], lbl_8038FBD4[3],
                    lbl_8038FBD4[4]);
        break;
    }
    case 1: {
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce *
            (f > lbl_804C4E10 ? lbl_804C4E14 : lbl_804C4E40);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pTorso->mpBoxer->mUnk74 == 4) {
            if (pTorso->unk44() == 1 &&
                pTorso->mpBoxer->mpRoot->mUnk170 == 2) {
                pTorso->mUnk44 |= 0x40;
            }
            if (!(pTorso->mUnk44 & 0x10)) {
                if (pTorso->unk44() == 1 || pTorso->unk44() == 0) {
                    if (!(pTorso->mpBoxer->mpHead->mUnk44 & 0x10) &&
                        !(pTorso->mpBoxer->mpTorso->mUnk44 & 0x10)) {
                        pTorso->mUnk44 |= 0x20;
                        pTorso->mpBoxer->mpHead->mUnk44 |= 0x10;
                        pTorso->mpBoxer->mpTorso->mUnk44 |= 0x10;
                    }
                }
                pTorso->mUnk44 |= 0x10;
            }
        }
        break;
    }
    }
}
