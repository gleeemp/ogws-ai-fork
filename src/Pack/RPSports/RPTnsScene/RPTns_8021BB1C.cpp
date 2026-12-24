#include <Pack/types_pack.h>

#include <egg/gfxe.h>
#include <nw4r/math.h>
#include <nw4r/snd.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>
#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>

// Extern Data
extern "C" RPTnsSndMgr* lbl_804BF768;
extern "C" nw4r::math::VEC3 lbl_804A4770;

// Extern Functions
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_802191E0(void* pObj, void* pArg, BOOL flag);
extern "C" void fn_80222088(Unk803C40B8* pObj);
extern "C" void fn_8022209C(Unk803C40B8* pObj);

//! One keyframe of the curve at 0x8038B228 (fabricated)
struct RPTnsCurve {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    f32 unk24; // at 0x24
    f32 unk28; // at 0x28
    f32 unk2C; // at 0x2C
    f32 unk30; // at 0x30
    f32 unk34; // at 0x34
};

//! Key frames at the positions 0, 1 and 2
static const RPTnsCurve sCurves[3] = {
    {0.0f, 0.4f, 0.4f, 0.6f, 0.4f, 0.6f, 0.4f,
     0.0f, 0.0f, 0.2f, 0.8f, 0.7f, 0.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
     1.0f, 1.0f, 0.6f, 0.8f, 0.5f, 1.0f, 0.5f},
    {2.0f, 2.0f, 2.0f, 1.0f, 0.0f, 1.0f, 0.0f,
     1.0f, 1.0f, 1.0f, 1.0f, 0.3f, 1.0f, 0.0f},
};

extern "C" nw4r::math::MTX33 lbl_804A47AC;

//! Colour of the shadow below the player
static const GXColor sShadowColor = {128, 128, 170, 0};
//! Direction the shadow falls in
static nw4r::math::VEC3 sLightDir(-0.14892f, -0.36767f, -0.40429f);
//! Offset of the effects from the player
static nw4r::math::VEC3 sEffectOffset(0.0f, 0.0f, 0.0f);

// Extern Functions
extern "C" void* fn_8022C708(void* pObj);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80220AD4(void* pObj, void* pArg);
extern "C" void fn_802240C0(void* pObj, nw4r::math::VEC3* pVec, f32 value);
extern "C" void fn_802218FC(u8* pObj);
extern "C" s32 fn_80248BB8(void* pObj);

extern "C" void fn_80216D48(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" s32 fn_80248BB8(void* pObj);
extern "C" void fn_8022A3AC(f32 value, void* pObj, s32 index, void* pRef);
extern "C" void fn_801BE004(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::MTX33& rRot,
                            const nw4r::math::VEC3& rScale);
extern "C" void fn_80249740(void* p);
extern "C" void fn_802228D4(void* p);
extern "C" void fn_8022281C(void* p);
extern "C" void fn_802224DC(void* p);
extern "C" void fn_80220BB0(void* p, u32 index, u32 count);
extern "C" s32 fn_80216D98(void* p, u32 index);
extern "C" u8* fn_80221D74(void* p);
extern "C" s32 fn_80216BF4(void* p, u32 index);
struct RPTnsSndVec3Words {
    u32 w[3];
};
extern "C" void fn_80222764(void* p);
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void* fn_80249908(void* p);
extern "C" void* fn_801FFE98(void* p);

extern "C" void fn_8021BB1C(RPTnsSndObject* pObj, f32 frame);

/**
 * @brief Returns the slot after one, wrapping at the end
 *
 * @param pp Slot
 */
inline RPTnsSndEntry** RPTnsSndEntryList::Next(RPTnsSndEntry** pp) {
    pp++;
    if (pp > mpEnd) {
        pp = mpBase;
    }
    return pp;
}

/**
 * @brief Returns the slot before one, wrapping at the start
 *
 * @param pp Slot
 */
inline RPTnsSndEntry** RPTnsSndEntryList::Prev(RPTnsSndEntry** pp) {
    pp--;
    if (pp < mpBase) {
        pp = mpEnd;
    }
    return pp;
}

/**
 * @brief Removes an entry from the ring, shifting the rest down
 *
 * @param pEntry Entry to remove
 * @return Whether the entry was in the ring
 */
inline bool RPTnsSndEntryList::Remove(RPTnsSndEntry* pEntry) {
    RPTnsSndEntry** pIt = mpHead;
    while (pIt != mpTail) {
        if (pEntry == *pIt) {
            RPTnsSndEntry** pNext = Next(pIt);
            while (pNext != mpTail) {
                if (pNext == mpFree) {
                    mpFree = pIt;
                }
                *pIt = *pNext;
                pIt = pNext;
                pNext = Next(pNext);
            }
            if (mpTail == mpFree) {
                mpTail = Prev(mpTail);
                mpFree = mpTail;
            } else {
                mpTail = Prev(mpTail);
            }
            return true;
        }
        pIt = Next(pIt);
    }
    return false;
}

/**
 * @brief Tests whether an entry is in the used range of the ring
 *
 * @param pEntry Entry to look for
 */
inline bool RPTnsSndEntryList::Contains(RPTnsSndEntry* pEntry) {
    RPTnsSndEntry** pIt = mpHead;
    while (pIt != mpTail) {
        if (pEntry == *pIt) {
            return true;
        }
        pIt = Next(pIt);
    }
    return false;
}

/**
 * @brief Appends an entry unless it is already there or the ring is full
 *
 * @param pEntry Entry to append
 */
inline void RPTnsSndEntryList::Append(RPTnsSndEntry* pEntry) {
    if (Contains(pEntry)) {
        return;
    }
    if (Next(mpTail) == mpHead) {
        return;
    }
    *mpTail = pEntry;
    mpTail = Next(mpTail);
}

/**
 * @brief Mirrors a position vector when the manager flag for this object is set
 */
static inline void MirrorVec(RPTnsSndObject* pObj, nw4r::math::VEC3& rDst,
                             const nw4r::math::_VEC3& rSrc) {
    if (lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] &
        1) {
        rDst.x = -rSrc.x;
        rDst.y = rSrc.y;
        rDst.z = -rSrc.z;
    } else {
        rDst.x = rSrc.x;
        rDst.y = rSrc.y;
        rDst.z = rSrc.z;
    }
}

// TODO(fork): 77.69% scheduling: base construction adds a null check and the curve-field stores interleave differently.
/**
 * @brief Constructs a tennis scene sound object
 */
RPTnsSndObject::RPTnsSndObject(s32 index) {
    mUnk2C = 0;
    mUnk30 = 0;
    mUnk34 = 0;

    mpSndObject = new Unk803C3D38();

    mpUnk08 = NULL;
    mpUnk0C = NULL;
    mpUnk10 = NULL;
    mpUnk14 = NULL;
    mpUnk38 = NULL;
    mUnk40 = index;

    mVecs[0].x = lbl_804A4770.x;
    mVecs[0].y = lbl_804A4770.y;
    mVecs[0].z = lbl_804A4770.z;
    *(UnkRow*)&mVecs[1] = *(UnkRow*)&lbl_804A47AC.m[0][0];
    *(UnkRow*)&mVecs[2] = *(UnkRow*)&lbl_804A47AC.m[1][0];
    *(UnkRow*)&mVecs[3] = *(UnkRow*)&lbl_804A47AC.m[2][0];

    mUnk84 = sCurves[1].unk00;
    mUnk88 = sCurves[1].unk04;
    mUnk8C = sCurves[1].unk08;
    mUnk90 = sCurves[1].unk0C;
    mUnk94 = sCurves[1].unk10;
    mUnk98 = sCurves[1].unk14;
    mUnk9C = sCurves[1].unk18;
    mUnkA0 = sCurves[1].unk1C;
    mUnkA4 = sCurves[1].unk20;
    mUnkA8 = sCurves[1].unk24;
    mUnkAC = sCurves[1].unk28;
    mUnkB0 = sCurves[1].unk2C;
    mUnkB4 = sCurves[1].unk30;
    mUnkB8 = sCurves[1].unk34;

    mpUnkC4 = new RPTnsSndEntryList();

    mpShadowTexture = new RPGrpShadowTexture(0x80, 1, 0x80);
    mpShadowTexture->InitList();
    mpShadowTexture->SHORT_0x70 |= 2;
    mpShadowTexture->SetLightDir(sLightDir);
    RPGrpModelManager::GetCurrent()
        ->GetModelScene(0)
        ->mpDrawPathManager->GetDrawPathShadowTexture()
        ->SetTexture((u8)mUnk40, mpShadowTexture);

    mUnk2C = 0;
    mUnk30 = 0;
    mUnk34 = 0;
    mpRecord1 = NULL;
    mpRecord2 = NULL;

    void* p1 = ::operator new(0x5C);
    if (p1 != NULL) {
        p1 = fn_80249908(p1);
    }
    mpUnk1C = p1;

    void* p2 = ::operator new(0x14);
    if (p2 != NULL) {
        p2 = fn_801FFE98(p2);
    }
    mpUnk20 = p2;

    const char* pNames[6] = {
        "Tns_ply_good_blue",
        "Tns_ply_good_red",
        "Tns_ply_good_green",
        "Tns_ply_good_yellow",
        "Tns_ply_good_cpu",
        "Tns_ply_miss01",
    };
    for (s32 i = 5; i >= 0; i--) {
        mppEffects[i * 2] = new RPSysEffect(pNames[i], 1, 0);
        mppEffects[i * 2 + 1] = new RPSysEffect(pNames[i], 2, 0);
    }
}

/**
 * @brief Updates an object through its manager
 */
extern "C" void fn_8021DB78(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    fn_80249740(pObj->mpUnk1C);
}

/**
 * @brief Creates the model records
 */
extern "C" void fn_8021DAC4(u8* p, u16 frames, RPGrpModel* pModel1,
                            RPGrpModel* pModel2) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPGrpModelRecord* pRec = new RPGrpModelRecord(frames, pModel1);
    pObj->mpRecord1 = pRec;
    pRec->Clear();
    pRec = new RPGrpModelRecord(frames, pModel2);
    pObj->mpRecord2 = pRec;
    pRec->Clear();
    ((RPTnsSndModelHolder*)pObj->mpUnk1C)->mpModel->CreateRecord(frames);
    ((RPTnsSndModelHolder*)pObj->mpUnk1C)->mpModel->mpRecord->Clear();
}

/**
 * @brief Resets and mirrors the sound actor positions
 */
extern "C" void fn_8021D8AC(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    pObj->mUnk80 = 2;
    pObj->mUnk3C = 1;
    pObj->mUnkBC = 0;
    RPTnsSndEntryList* q = pObj->mpUnkC4;
    q->mpHead = q->mpBase;
    RPTnsSndEntry** v = q->mpBase;
    q->mpTail = v;
    q->mpFree = v;
    pObj->mpEntryC8 = NULL;
    pObj->mpEntryCC = NULL;
    pObj->mpUnk0C->unk1C();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mPos);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mRow20);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mRow2C);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mRow38);
    pObj->mFlagsC0 = 1;
    fn_8021BB1C((RPTnsSndObject*)p, 1.0f);
}

/**
 * @brief Updates the sound actor state
 */
extern "C" void fn_8021D634(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPTnsSndEntryList* q = pObj->mpUnkC4;
    q->mpHead = q->mpBase;
    RPTnsSndEntry** v = q->mpBase;
    q->mpTail = v;
    q->mpFree = v;
    pObj->mpEntryC8 = NULL;
    pObj->mpEntryCC = NULL;
    pObj->mpUnk0C->unk1C();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mPos);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mRow20);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mRow2C);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mRow38);
    pObj->mpUnk10->unk10();
    if (fn_80216D98(lbl_804BF768->mpInfoHolder->mpInfo,
                    pObj->mUnk40) != 0) {
        pObj->mUnkBC = 1;
    } else {
        pObj->mUnkBC = 2;
    }
    int i = 5;
    void** pPair = (void**)&pObj->mpRecord2;
    for (; i >= 0; i--) {
        ((RPSysEffect*)pPair[52])->forceKill();
        ((RPSysEffect*)pPair[53])->forceKill();
        pPair -= 2;
    }
}

/**
 * @brief Mirrors the sound actor positions
 */
extern "C" void fn_8021D44C(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    fn_80220BB0(lbl_804BF768->mpTable, pObj->mUnk40, 5);
    pObj->mpUnk0C->unk1C();
    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mPos);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mRow20);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mRow2C);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mRow38);
    pObj->mUnkBC = 0;
}

/**
 * @brief Gets the skill of a player
 */
static inline f32 GetSkill(const RPTnsSndSub* pPlayer) {
    return pPlayer->mUnk1C;
}

/**
 * @brief Picks the skill of a player that the computer controls
 *
 * @param pObj Object
 */
extern "C" void fn_8021D2D0(RPTnsSndObject* pObj) {
    if (pObj->mUnk30 == 1) {
        fn_8021BB1C(pObj, 1.0f);
        return;
    }
    if (lbl_804BF768->mpUnk14->mUnk20 != 0) {
        fn_8021BB1C(pObj, 1.0f);
        return;
    }
    BOOL found = TRUE;
    s32 i = 3;
    do {
        if (i != (s32)pObj->mUnk40 &&
            ((RPTnsSndObject**)lbl_804BF768->mpTable)[i + 1]->mUnk30 == 1) {
            found = FALSE;
            break;
        }
    } while (--i >= 0);
    if (found) {
        fn_8021BB1C(pObj, 0.2f * RPTnsRandom::getSignedF32() + 1.0f);
    } else {
        s32 index = fn_80216BF4(lbl_804BF768->mpInfoHolder->mpInfo, pObj->mUnk40);
        RPTnsSndObject* pOther =
            ((RPTnsSndObject**)lbl_804BF768->mpTable)[index + 1];
        if (pOther->mUnk30 == 1) {
            fn_8021BB1C(pObj, 2.0f * GetSkill(pOther->mpUnk38));
        } else {
            fn_8021BB1C(pObj, 1.0f);
        }
    }
}

/**
 * @brief Copies or mirrors a position vector
 */
extern "C" void fn_8021D26C(u8* p, f32* pOut, const f32* pIn) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    if (lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 1) {
        pOut[0] = -pIn[0];
        pOut[1] = pIn[1];
        pOut[2] = -pIn[2];
    } else {
        pOut[0] = pIn[0];
        pOut[1] = pIn[1];
        pOut[2] = pIn[2];
    }
}

/**
 * @brief Updates the sound actors
 */
extern "C" void fn_8021D200(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    pObj->mpUnk10->unk14();
    fn_802228D4(pObj->mpUnk14);
    pObj->mpUnk0C->unk10();
    pObj->mpUnk08->unk10();
}

/**
 * @brief Stops the sound actors
 */
extern "C" void fn_8021D194(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    pObj->mpUnk10->unk18();
    pObj->mpUnk0C->unk14();
    fn_8022281C(pObj->mpUnk14);
    pObj->mpUnk08->unk14();
}

// TODO(fork): 99.09% registers: the effect column keeps 0xD0 in its base where retail leaves it in
// each load (`addi r27, pObj, 0x4`, then `lwz r3, 0xd0(r29)`), and the -1.0f/0.0f pair sits in the
// other two FPRs (retail's 0.0f in f28, ours in f27). The local view pointer took the two extra
// loads of 0x8(pObj) off the column stores.
/**
 * @brief Updates the tennis sound object and its effects
 */
extern "C" void fn_8021CC18(RPTnsSndObject* pObj) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX33 rot;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 scaleVec;

    pObj->mpUnk10->unk1C();
    fn_80222764(pObj->mpUnk14);
    pObj->mpUnk0C->unk18();

    MirrorVec(pObj, pObj->mVecs[0], pObj->mpUnk0C->mPos);
    MirrorVec(pObj, pObj->mVecs[1], pObj->mpUnk0C->mRow20);
    MirrorVec(pObj, pObj->mVecs[2], pObj->mpUnk0C->mRow2C);
    MirrorVec(pObj, pObj->mVecs[3], pObj->mpUnk0C->mRow38);

    pObj->mVec74.x = pObj->mVecs[0].x - 5.0f * pObj->mVecs[2].x;
    pObj->mVec74.y =
        (pObj->mVecs[0].y + 5.0f) - 5.0f * pObj->mVecs[2].y;
    pObj->mVec74.z = pObj->mVecs[0].z - 5.0f * pObj->mVecs[2].z;

    Unk803C3998* pView = pObj->mpUnk08;
    pView->mVec0C.x = pObj->mVec74.x;
    pView->mVec0C.y = pObj->mVec74.y;
    pView->mVec0C.z = pObj->mVec74.z;
    *(RPTnsSndVec3Words*)&pView->mRow18 =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[1];
    *(RPTnsSndVec3Words*)&pView->mRow24 =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[2];
    *(RPTnsSndVec3Words*)&pView->mRow30 =
        *(const RPTnsSndVec3Words*)&pObj->mVecs[3];
    pObj->mpUnk08->unk18();

    pObj->mpSndObject->set3DPosition(pObj->mVecs[0]);

    for (s32 j = 1; j >= 0; j--) {
        Unk803C4658* pNode = lbl_804BF768->mpUnk14;
        Unk803C42D0** ppCamera = &pNode->mpUnk18;
        Unk803C42A8* pActor = ppCamera[j]->mpCurrent;

        rot = lbl_804A47AC;
        if (pActor->mRot.m[0][0] < 0.0f) {
            rot.m[0][0] = -1.0f;
            rot.m[2][2] = -1.0f;
        }

        nw4r::math::VEC3Add(&pos, &pObj->mVecs[0],
                            &sEffectOffset);
        fn_801BE098(&mtx, &pos, &rot);

        nw4r::math::VEC3Sub(&diff, &pActor->mPos, &pObj->mVecs[0]);
        f32 dist = diff.x * pActor->mRot.m[2][0] +
                   diff.y * pActor->mRot.m[2][1] +
                   diff.z * pActor->mRot.m[2][2];

        u32 mirror = 0;
        if (lbl_804BF768
                ->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] &
            1) {
            mirror = 1;
        }
        if (pActor->mRot.m[0][0] < 0.0f) {
            mirror ^= 1;
        }
        f32 factor = mirror != 0 ? 0.03f : 0.04f;

        f32 angle = (f32)tan(0.024543693f *
                             (0.7111111f * (0.5f * pActor->mUnk38)));
        f32 scale = factor * angle * dist;

        scaleVec.x = scale;
        scaleVec.y = scale;
        scaleVec.z = scale;

        RPSysEffect** ppEffect = &pObj->mppEffects[j];

        for (s32 i = 5; i >= 0; i--) {
            ppEffect[i * 2]->setLocalScale(scaleVec);
            ppEffect[i * 2]->setMtx(mtx);
            ppEffect[i * 2]->update();
        }
    }
}

/**
 * @brief Calls a virtual function unless a flag is set
 */
extern "C" void fn_8021CBF4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    if ((pObj->mFlagsC0 & 0x8) == 0) {
        pObj->mpUnk08->unk1C();
    }
}

/**
 * @brief Draws the shadow quad of this object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8021CB60(RPTnsSndObject* pObj) {
    if ((pObj->mFlagsC0 & 8) != 0) {
        return;
    }

    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 scale(100.0f, 1.0f, 100.0f);
    nw4r::math::VEC3 pos = (nw4r::math::VEC3&)pObj->mpUnk08->mVec3C;
    pos.y = 0.1f;

    fn_801BE004(&mtx, pos, lbl_804A47AC, scale);
    pObj->mpShadowTexture->DrawQuad(mtx, sShadowColor);
}

/**
 * @brief Returns the sound handle at offset 0x14
 */
extern "C" u8* fn_8021CB54(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return (u8*)&pObj->mpUnk0C->mPos;
}

/**
 * @brief Returns the sound handle at offset 0x8
 */
extern "C" u8* fn_8021CB48(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return (u8*)&pObj->mpUnk0C->mPos2;
}

/**
 * @brief Returns the XOR of a table entry and a global flag
 */
extern "C" u32 fn_8021CB1C(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    RPTnsSndInfoArray* pInfo = lbl_804BF768->mpInfoHolder->mpInfo;
    return pInfo->mUnk14 ^ (pInfo->mFlags[pObj->mUnk40] & 1);
}

/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAF8(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 1;
}

/**
 * @brief Returns a masked entry of a global table
 */
extern "C" u32 fn_8021CAD4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 2;
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CAB4(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return lbl_804BF768->mpTable[(pObj->mUnk40 ^ 2) + 1];
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA94(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return lbl_804BF768->mpTable[(pObj->mUnk40 ^ 1) + 1];
}

/**
 * @brief Returns an entry of a global table
 */
extern "C" u32 fn_8021CA74(u8* p) {
    RPTnsSndObject* pObj = (RPTnsSndObject*)p;
    return lbl_804BF768->mpTable[(pObj->mUnk40 ^ 3) + 1];
}

/**
 * @brief Updates one sound actor
 */
extern "C" void fn_8021C9D4(RPTnsSndObject* pObj, int mode) {
    fn_802224DC(pObj->mpUnk14);
    pObj->mpUnk0C->unk34();
    RPTnsSndEntry* pObj2 = (RPTnsSndEntry*)fn_80221D74(pObj->mpUnk14);
    if (pObj2 != NULL) {
        pObj->mpUnk10->unk28(pObj2);
        pObj2->mUnk1EC = mode;
    }
    pObj->mpUnk08->unk24(mode);
}

/**
 * @brief Starts a sound entry from this object's position and selects its animations
 *
 * @param pObj Object
 * @param value Blend value
 * @return Whether an entry was started
 */
extern "C" s32 fn_8021C4BC(RPTnsSndObject* pObj, f32 value) {
    if ((pObj->mFlagsC0 & 1) == 0) {
        return 0;
    }
    if (pObj->mpEntryC8 != NULL) {
        return 0;
    }

    f32 scale = pObj->mpUnk38->mUnk14 != 0 ? (-5.0f) : 5.0f;

    nw4r::math::VEC3 vec;
    vec.x = pObj->mpUnk0C->mPos.x - scale * pObj->mpUnk0C->mRow20.x;
    vec.y = 5.0f + pObj->mpUnk0C->mPos.y;
    vec.z = 2.0f * pObj->mpUnk0C->mRow38.z + pObj->mpUnk0C->mPos.z;
    MirrorVec(pObj, vec, vec);

    RPTnsSndEntry* pEntry =
        (RPTnsSndEntry*)fn_8022C708(*(void**)((u8*)lbl_804BF768 + 0x1C));
    if (pEntry == NULL) {
        return 0;
    }
    fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 9);
    fn_80220AD4((void*)lbl_804BF768->mpTable, pEntry);
    pObj->mpEntryC8 = pEntry;
    fn_802240C0(pEntry, &vec, value);
    pObj->mpUnk08->unk20();
    fn_802218FC((u8*)pObj->mpUnk14);

    if (pObj->mUnk30 == 1) {
        pObj->mpSndObject->mRemoteFlag = fn_80248BB8(pObj->mpUnk38);
        pObj->mpSndObject->startSound(0xEu, 0);
        pObj->mpSndObject->startSound(0xFu, 0);
    } else {
        pObj->mpSndObject->startSound(0x10u, 0);
    }
    return 1;
}

/**
 * @brief Compares the selected slot's flag with the current entries
 *
 * @param pObj Object
 */
extern "C" u32 fn_8021C480(RPTnsSndObject* pObj) {
    RPTnsSndInfoArray* pArray = lbl_804BF768->mpInfoHolder->mpInfo;
    u32* pFlags = &pArray->mFlags[pObj->mUnk40];

    return (pArray->mUnk14 ^ (*pFlags & 1)) == pArray->mUnk10;
}

/**
 * @brief Advances one entry's animation and its sound-table slots
 *
 * @param pObj Object
 * @param pEntry Entry
 */
extern "C" void fn_8021C1D4(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry) {
    if (pObj->mUnkBC == 1) {
        pObj->mpUnk10->unk20(pEntry);
        fn_80216D48(lbl_804BF768->mpInfoHolder->mpInfo, pObj, 0);
        fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 7);

        s32 index2;
        s32 index1;
        s32 index3;
        if (pEntry->mUnk1C8 & 4) {
            index1 = 5;
            index2 = 6;
            index3 = 7;
        } else {
            index1 = 2;
            index2 = 3;
            index3 = 4;
        }

        if (pObj->mUnk30 == 1) {
            pObj->mpSndObject->mRemoteFlag = fn_80248BB8(pObj->mpUnk38);
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, index1, (void*)pObj->mUnk40);
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, index2, (void*)pObj->mUnk40);
        } else {
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, index3, (void*)pObj->mUnk40);
        }
    } else {
        pObj->mpUnk10->unk24(pEntry);
        fn_80216C9C(lbl_804BF768->mpInfoHolder->mpInfo, pEntry, 8);

        if (pObj->mUnk30 == 1) {
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, 8, (void*)pObj->mUnk40);
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, 9, (void*)pObj->mUnk40);
        } else {
            fn_8022A3AC(pEntry->mUnk1D8, pObj->mpSndObject, 0xA, (void*)pObj->mUnk40);
        }
    }

    u32* pFlags = &lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40];
    fn_802191E0(pEntry->mpUnk1E0, pEntry, !(*pFlags & 1));

    RPTnsSndObject* pEntry2;
    RPTnsSndObject* pEntry1;
    pEntry1 =
        ((RPTnsSndObject**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 1) + 1];
    pEntry2 =
        ((RPTnsSndObject**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 3) + 1];

    pEntry1->mpUnk0C->unk20(pEntry);
    pEntry1->mpUnk10->unk2C();
    pEntry2->mpUnk0C->unk20(pEntry);
    pEntry2->mpUnk10->unk2C();

    ((RPTnsSndObject**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 2) + 1]
        ->mpUnk0C->unk28(pEntry);
    pObj->mpUnk0C->unk28(pEntry);

    fn_80216D48(lbl_804BF768->mpInfoHolder->mpInfo, pObj, 1);
}

/**
 * @brief Advances this object's two animation tracks and the slot's two entries
 *
 * @param pObj Object
 * @param pArg Object the calls are forwarded to
 */
extern "C" void fn_8021C0F0(RPTnsSndObject* pObj, RPTnsSndEntry* pArg) {
    RPTnsSndInfoArray* pArray = lbl_804BF768->mpInfoHolder->mpInfo;
    u32* pFlags = &pArray->mFlags[pObj->mUnk40];

    fn_802191E0(pArg->mpUnk1E0, pArg, !(*pFlags & 1));
    pObj->mpUnk0C->unk3C(pArg);
    ((RPTnsSndObject**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 1) + 1]
        ->mpUnk0C->unk38(pArg);
    ((RPTnsSndObject**)lbl_804BF768->mpTable)[(pObj->mUnk40 ^ 3) + 1]
        ->mpUnk0C->unk38(pArg);
}

/**
 * @brief Calls the virtual at 0x44 on this+0xC
 *
 * @param pObj Object
 * @param mode Argument handed on
 */
extern "C" void fn_8021C0DC(RPTnsSndObject* pObj, int mode) {
    pObj->mpUnk0C->unk44(mode);
}

/**
 * @brief Appends an entry to the ring unless it is there or the ring is full
 *
 * @param pObj Object
 * @param pEntry Entry to append
 */
extern "C" void fn_8021C04C(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry) {
    pObj->mpUnkC4->Append(pEntry);
}

// TODO(fork): 96.30% registers: every instruction is identical, but MWCC
// colours three values one step apart (the ring sits in r5 where retail has r6,
// the next slot in r6 where retail has r7, the tail re-read in r7 where retail
// has r5): the temps' band order is what differs, not the code.
/**
 * @brief Returns an entry to the ring and updates the current-entry pointers
 *
 * @param pObj Object
 * @param pEntry Entry
 * @param arg Whether the entry becomes the current one
 */
extern "C" void fn_8021BE50(RPTnsSndObject* pObj, RPTnsSndEntry* pEntry,
                           s32 arg) {
    if (arg != 0) {
        if (pObj->mpUnkC4->Remove(pEntry)) {
            pObj->mpEntryCC = pEntry;
        }
    } else {
        pObj->mpUnkC4->Remove(pEntry);
        if (pObj->mpEntryCC == pEntry) {
            pObj->mpEntryCC = NULL;
        }
    }
    if (pObj->mpEntryC8 == pEntry) {
        pObj->mpEntryC8 = NULL;
    }
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BE0C(RPTnsSndObject* pObj) {
    pObj->mpUnk0C->unk2C();
    fn_8022209C((Unk803C40B8*)pObj->mpUnk14);
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDC8(RPTnsSndObject* pObj) {
    pObj->mpUnk0C->unk30();
    fn_80222088((Unk803C40B8*)pObj->mpUnk14);
}

/**
 * @brief Calls the virtual at 0x24 on this+0xC
 *
 * @param pObj Object
 * @param pArg Argument handed on
 */
extern "C" void fn_8021BDB4(RPTnsSndObject* pObj, void* pArg) {
    pObj->mpUnk0C->unk24(pArg);
}

/**
 * @brief Calls the virtual at 0x40 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDA0(RPTnsSndObject* pObj) {
    pObj->mpUnk0C->unk40();
}

/**
 * @brief Gets the current entry, if any
 *
 * @param pObj Object
 */
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj) {
    RPTnsSndEntry* pEntry = pObj->mpEntryC8;

    if (pEntry != NULL) {
        return pEntry;
    }

    RPTnsSndEntryList* pList = pObj->mpUnkC4;
    RPTnsSndEntry** pIt = pList->mpHead;

    if (pIt == pList->mpTail) {
        pEntry = NULL;
    } else {
        pEntry = *pIt;
    }
    if (pEntry != NULL) {
        return pEntry;
    }

    pEntry = pObj->mpEntryCC;
    if (pEntry != NULL) {
        return pEntry;
    }
    return NULL;
}

// TODO(fork): 98.89% registers: every instruction, branch and referent is retail's, but the ring band
// differs (retail keeps the ring in r4 and its head in r5, MWCC here the other way round). The band is set
// by the declaration order inside fn_8021BD48's body, which is inlined here: declaring that body's ring
// iterator before its list pointer puts this function at 100% and takes fn_8021BD48 down to 98.64 (its own
// band mirrors), so both sites read one body and the pair cannot match from one spelling.
/**
 * @brief Gets the current entry's position, or the zero vector
 *
 * @param pObj Object
 */
extern "C" nw4r::math::VEC3* fn_8021BCDC(RPTnsSndObject* pObj) {
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj);

    return pEntry != NULL ? &pEntry->mVec08 : &lbl_804A4770;
}

/**
 * @brief Links a node at this+0x8 and calls its virtual at 0x28
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCC0(RPTnsSndObject* pObj, Unk803C3998* pNode) {
    pObj->mpUnk08 = pNode;
    pNode->mpUnk04 = pObj;
    pObj->mpUnk08->unk28();
}

/**
 * @brief Links a node at this+0x10
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCB4(RPTnsSndObject* pObj, Unk803C3C78* pNode, s32, s32,
                            s32) {
    pObj->mpUnk10 = pNode;
    pNode->mpUnk04 = pObj;
}

/**
 * @brief Links a node at this+0x14
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCA8(RPTnsSndObject* pObj, RPTnsSndSub* pNode) {
    pObj->mpUnk14 = pNode;
    pNode->mpOwner = pObj;
}

/**
 * @brief Links a node at this+0xC
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BC9C(RPTnsSndObject* pObj, Unk803C3950* pNode, s32, s32,
                            s32) {
    pObj->mpUnk0C = pNode;
    pNode->mpSound = pObj;
}

/**
 * @brief Interpolates the sound object's curve values at a frame
 *
 * @param pObj Object
 * @param frame Curve position
 */
extern "C" void fn_8021BB1C(RPTnsSndObject* pObj, f32 frame) {
    const RPTnsCurve* pA;
    const RPTnsCurve* pB;
    f32 w;
    f32 t;

    if (frame >= 1.0f) {
        pA = &sCurves[2];
        pB = &sCurves[1];
        t = frame - 1.0f;
    } else {
        pA = &sCurves[1];
        pB = &sCurves[0];
        t = frame;
    }

    w = 1.0f - t;

    f32 v0 = pB->unk04 * w + pA->unk04 * t;
    f32 v1 = pB->unk08 * w + pA->unk08 * t;
    f32 v2 = pB->unk0C * w + pA->unk0C * t;
    f32 v3 = pB->unk10 * w + pA->unk10 * t;

    pObj->mUnk84 = frame;
    pObj->mUnk88 = v0;
    pObj->mUnk8C = v1;
    pObj->mUnk90 = v2;
    pObj->mUnk94 = v3;

    if (pObj->mUnk30 == 0 &&
        (lbl_804BF768->mpInfoHolder->mpInfo->mFlags[pObj->mUnk40] & 2)) {
        f32 x = pB->unk28 * w + pA->unk28 * t;
        f32 y = pB->unk2C * w + pA->unk2C * t;
        pObj->mUnk98 = x;
        pObj->mUnk9C = y;
    } else {
        f32 x = pB->unk14 * w + pA->unk14 * t;
        f32 y = pB->unk18 * w + pA->unk18 * t;
        pObj->mUnk98 = x;
        pObj->mUnk9C = y;
    }

    f32 u0 = pB->unk1C * w + pA->unk1C * t;
    f32 u1 = pB->unk20 * w + pA->unk20 * t;
    f32 u2 = pB->unk24 * w + pA->unk24 * t;
    f32 u3 = pB->unk30 * w + pA->unk30 * t;
    f32 u4 = pB->unk34 * w + pA->unk34 * t;

    pObj->mUnkA0 = u0;
    pObj->mUnkA4 = u1;
    pObj->mUnkA8 = u2;
    pObj->mUnkB4 = u3;
    pObj->mUnkB8 = u4;
}
