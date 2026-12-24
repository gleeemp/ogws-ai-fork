#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>

extern "C" s32 fn_802D98BC(void* pObj, s32 id);
extern "C" s32 fn_802CE2D0(void* pObj);
extern "C" BOOL fn_802CB9C4(void* pObj);
extern "C" void fn_802ECB84(void* pObj, u32 id);
extern "C" void fn_802ECC84(void* pObj, s32 index, s32 flag, f32 value);

extern "C" void fn_802ECCDC(void* pObj, s32 index, s32 slot, s32 id,
                            f32 value);

extern "C" void fn_802ECE1C(void* pObj, s32 index, s32 slot, s32 id, s32 flag,
                            f32 value);
extern "C" void fn_802ED3F8(void* pObj, s32 kind, s32 index, f32 value);
extern "C" void fn_802ED6C0(void* pObj, s32 id, s32 index);
extern "C" void fn_80311DB8(Unk80311DB8* pObj, f32 scale);
extern "C" void fn_803126B8(Unk80311DB8* pObj, s32 mode);
extern "C" void fn_80312790(Unk80311DB8* pObj, f32 max, f32 value);

// Extern Data
const f32 lbl_80390308[8] = {2.0f, 2.0f, 1.8f, 2.0f, 1.0f, 2.0f, 2.0f, 1.0f};

//! Sample flags of each hand's punches
extern const u32 lbl_80390328[2][2] = {{0x4, 0x8}, {0x10, 0x20}};

//! Sample flags of each hand's swings
extern const u32 lbl_80390338[2][2] = {{0x40, 0x80}, {0x100, 0x200}};

//! Swing sound of each punch kind
extern const s32 lbl_80390348[] = {0, 1, 0, 3, 2, 0};

//! Effect size of each punch power
extern const s32 lbl_80390360[] = {0, 0, 1, 2, 2};
extern const nw4r::math::VEC2 lbl_804C5028;

//! Blends two values // fabricated
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    return start * (1.0f - t) + end * t;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B88() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B8C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E7B90() {}

/**
 * @brief Tests whether the value at 0x3148 is zero
 */
extern "C" bool fn_802E5AAC(Unk802E5B24Obj* pObj) {
    return pObj->mUnk3148 == 0;
}

//! Positions the sound player keeps
struct UnkBoxSound {
    //! Where one boxer is heard
    struct Voice {
        nw4r::math::VEC3 mHead;    // at 0x0
        nw4r::math::VEC3 mArms[2]; // at 0xC
        u8 unk24[0x34 - 0x24];     // at 0x24
    };

    u8 unk00[0x14];     // at 0x0
    Voice mPlayers[2];  // at 0x14
};

//! Hit the manager records
struct UnkBoxHitInfo {
    u8 unk00[0x9C]; // at 0x0
    s32 mUnk9C;     // at 0x9C
};

//! Hits the manager keeps, one per boxer side
struct UnkBoxHitTable {
    struct Entry {
        u8 unk00[0x4];          // at 0x0
        UnkBoxHitInfo* mpHit;   // at 0x4
        u8 unk08[0x10 - 0x8];   // at 0x8
    };

    u8 unk00[0x10];    // at 0x0
    Entry mEntries[2]; // at 0x10
};

/**
 * @brief Updates the trail's two drivers unless the state is 2
 */
extern "C" void fn_802E5ABC(UnkBoxTrail* pTrail) {
    if (pTrail->mpBoxer->mUnk14 == 2) {
        return;
    }

    for (s32 i = 0; i < 2; i++) {
        pTrail->mState.mpDrivers[i]->unk2C();
    }
}

// Extern Functions
extern "C" void fn_803128EC(void* pObj, bool flag);

/**
 * @brief Updates two sub-objects with the player state
 */
extern "C" void fn_802E5B24(Unk802E5B24Obj* pObj, u8 player) {
    s32 i;

    if (pObj->mpMode->mUnk14 == 2) {
        return;
    }
    if (pObj->mUnk3140 == 0) {
        return;
    }

    for (i = 0; i < 2; i++) {
        fn_803128EC(pObj->mpPlayers[i], pObj->mPlayerFlags[i] == player);
    }
}

const char* lbl_803C9288[36] = {
    "Box_afterimage01_blue",
    "Box_afterimage01_red",
    "Box_afterimage01_red",
    NULL,
    "Box_hit01_blue",
    "Box_hit02_blue",
    "Box_hit03_blue",
    "Box_guard01_blue",
    "Box_mitt_hit",
    "Box_paling01",
    "Box_sandbag_hit01",
    "Box_sandbag_crash",
    "Box_hit01_red",
    "Box_hit02_red",
    "Box_hit03_red",
    "Box_guard01_red",
    "Box_mitt_hit",
    "Box_paling01",
    "Box_sandbag_hit01",
    "Box_sandbag_crash",
    "Box_hit01_yellow",
    "Box_hit02_yellow",
    "Box_hit03_yellow",
    "Box_guard01_blue",
    "Box_mitt_hit",
    "Box_paling01",
    "Box_sandbag_hit01",
    "Box_sandbag_crash",
    "Box_hit04_blue",
    "Box_hit04_red",
    "Box_hit04_yellow",
    NULL,
    "Box_damageline_1p_s",
    "Box_damageline_1p_w",
    "Box_damageline_vs_s",
    "Box_damageline_vs_w",
};

//! Names of the glove's effects
struct UnkBoxEffectNames {
    const char* mGlove[5][2];   // at 0x0
    const char* mAfterimage[4]; // at 0x28
    const char* mHit[3][8];     // at 0x38
    const char* mHit2[4];       // at 0x98
    const char* mScreen[2][2];  // at 0xA8
};
extern const UnkBoxEffectNames lbl_803C9260;
extern u8 lbl_80390374[];

/**
 * @brief Positions the glove's trail effects
 */
// TODO(fork): 99.6% registers and load order; retail loads mUnk3148 twice for
// the copy and the switch
extern "C" void fn_802E5BB8(UnkBoxTrail* pTrail) {
    if (pTrail->mpBoxer->mUnk14 == 2) {
        return;
    }

    UnkBoxStrength* pStrength = pTrail->mpBoxer->mpStrength;
    f32 scale = pStrength->mUnk2C;
    f32 max = scale * pStrength->mUnkC;
    f32 ratio = scale * pStrength->mUnk8;

    pTrail->mState.mUnk6C = pTrail->mState.mpDrivers[0]->m4C != 0 ||
                            pTrail->mState.mpDrivers[1]->m4C != 0;

    BOOL hit = FALSE;
    if (fn_802D98BC(pTrail->mpBoxer, 13) &&
        (static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound->mUnk44 & 1)) {
        hit = TRUE;
    }

    BOOL guard = fn_802D98BC(pTrail->mpBoxer, 7);

    BOOL start = FALSE;
    BOOL stop = FALSE;
    BOOL low = FALSE;

    pTrail->mState.mState.Calc(1.0f);

    switch (pTrail->mState.mState.mState) {
    case 0:
        if (hit) {
            pTrail->mState.mUnk68 = 160;
            pTrail->mState.mUnk6A = 0;
            pTrail->mState.mState.mNextState = EUnkTrailState_1;
            start = TRUE;
        }
        break;

    case 1:
        if (hit || guard) {
            pTrail->mState.mUnk68 = 160;
            start = TRUE;
        } else if (fn_802D98BC(pTrail->mpBoxer, 10)) {
            start = TRUE;
            fn_802ECB84(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound, 8);
        } else if (pTrail->mpBoxer->mState74.mState == 5) {
            if (!pTrail->mState.mUnk6C) {
                pTrail->mState.mState.mNextState = EUnkTrailState_2;
            }
        } else if (!(pTrail->mpBoxer->mState74.mState != 1 &&
                     pTrail->mpBoxer->mState74.mState != 2)) {
            if (ratio > 0.3f) {
                if (pTrail->mState.mUnk68 != 0) {
                    pTrail->mState.mUnk68--;
                }
                if (pTrail->mState.mUnk68 == 0 && !pTrail->mState.mUnk6C) {
                    stop = TRUE;
                }
            }
        } else if (pTrail->mpBoxer->mState74.mState != 4) {
            stop = TRUE;
        }
        break;

    case 2:
        if (static_cast<u32>(pTrail->mState.mState.mTimer) != 0) {
            if (static_cast<u32>(pTrail->mState.mState.mTimer) == 80) {
                low = TRUE;
            } else if (static_cast<u32>(pTrail->mState.mState.mTimer) > 80 &&
                       !pTrail->mState.mUnk6C) {
                pTrail->mState.mState.mNextState = EUnkTrailState_0;
            }
        }
        if (pTrail->mpBoxer->mState74.mState != 1 && pTrail->mpBoxer->mState74.mState != 5) {
            stop = TRUE;
        }
        break;
    }

    if (stop) {
        pTrail->mState.mState.mNextState = EUnkTrailState_0;
    }

    for (int i = 0; i < 2; i++) {
        s32 type = -1;
        if (i == 0) {
            type = pTrail->mpBoxer->mLook.mUnk1A;
        } else if (pTrail->mpBoxer->mpPartner != NULL) {
            type = pTrail->mpBoxer->mpPartner->mLook.mUnk1A;
        }

        if (type != -1) {
            f32 scale = i == 0 ? -120.0f : 100.0f;
            RPGrpView* pView = static_cast<UnkBoxScene*>(lbl_804BF958)
                                   ->mpViews[static_cast<u8>(type)];

            nw4r::math::VEC3 pos;
            pView->GetWorldToScreen(&pos,
                                    i == 0
                                        ? pTrail->mpBoxer->mpTorso->mpHolder->mPos
                                        : pTrail->mpBoxer->mpHead->mpHolder->mPos);

            nw4r::math::VEC2 screen;
            screen.x = pos.x;
            screen.y = pos.y + (i == 0 ? lbl_804C5028.y : 0.0f);

            if (pTrail->mState.mState.mState == EUnkTrailState_0) {
                pTrail->mState.mPos[i].x = screen.x;
                pTrail->mState.mPos[i].y = screen.y;
                pTrail->mState.mUnk70 = 0.0f;
            } else {
                nw4r::math::VEC2 diff;
                diff.y = pTrail->mState.mPos[i].y - screen.y;
                diff.x = pTrail->mState.mPos[i].x - screen.x;

                f32 length = nw4r::math::VEC2Len(&diff);
                f32 rate = pTrail->mState.mUnk70 < length ? 0.05f : 0.1f;

                pTrail->mState.mPos[i].x =
                    Lerp(pTrail->mState.mPos[i].x, screen.x, rate);
                pTrail->mState.mPos[i].y =
                    Lerp(pTrail->mState.mPos[i].y, screen.y, rate);
                pTrail->mState.mUnk70 = length;
            }

            nw4r::math::VEC2 draw;
            draw.x = pTrail->mState.mPos[i].x;
            draw.y = pTrail->mState.mPos[i].y;
            pTrail->mState.mpDrivers[i]->unk30(pView, &draw, scale);
            fn_80311DB8(pTrail->mState.mpDrivers[i], 1.0f);

            if (!fn_802CB9C4(
                    static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode) &&
                fn_802CE2D0(
                    static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode)) {
                fn_803126B8(pTrail->mState.mpDrivers[i], 0);
            } else if (start) {
                pTrail->mState.mActive[i] = type;
                fn_80312790(pTrail->mState.mpDrivers[i], max, ratio);
            } else if (stop) {
                fn_803126B8(pTrail->mState.mpDrivers[i], 0);
            } else if (low) {
                fn_803126B8(pTrail->mState.mpDrivers[i], 1);
            }
        }

        bool visible = true;
        if (static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk00 == 1) {
            visible = false;
        }
        pTrail->mState.mpDrivers[i]->unk28(visible);
    }
}

/**
 * @brief Places the glove's effect at the punch matrix
 */

// TODO(fork): 96.93% registers: retail's callee-saved map still differs, and
// the mScreen row address is an addi plus indexed load where ours folds the
// offset into the load
extern "C" void fn_802E6178(UnkBoxTrail* pTrail, UnkTrailSample* pSample) {
    const UnkBoxEffectNames* pNames = &lbl_803C9260;
    RPBoxGlove* pB8 = pTrail->mpBoxer->mpGlove;
    nw4r::math::MTX34 mtx;

    fn_802E42C8(pB8, &mtx);

    if (pSample->mFlags & 0x4000) {
        pTrail->mpEffect->create();
        pTrail->mpEffect->setMtx(mtx);

        f32 mag = PSVECMag(pSample->mUnk68);
        pTrail->mpEffect->setPowerSpecDir(mag);

        if (mag > 0.0f) {
            nw4r::math::VEC3 vec;
            nw4r::math::VEC3Scale(&vec, &pSample->mUnk68,
                                 1.0f / mag);
            pTrail->mpEffect->setSpecDir(vec);
        }

        f32 t = pSample->mUnk74;
        pTrail->mpEffect
            ->setEmitRatio(Lerp(0.005f, 0.6f, t));
        pTrail->mpEffect->update();
    }

    if (pSample->mFlags & 1) {
        f32 t = pSample->mUnk78;
        f32 a = Lerp(25.0f, 60.0f, t);
        f32 b = Lerp(0.7f, 1.2f, t);
        f32 c = Lerp(0.3f, 0.7f, t);

        RPSysEffect effect((const char*)(lbl_80390374 + 0x26A), 0, 0);

        effect.create();
        effect.setMtx(mtx);
        effect.setEmitRatio(a);
        effect.setPowerRadiationDir(b);
        effect.setPowerSpecDir(c);
        effect.update();
    }

    if (pSample->mFlags & 2) {
        pTrail->mpEffect54->create();
    }
    if (pSample->mFlags & 0x400) {
        pTrail->mpEffect58->create();
    }

    {
        nw4r::math::MTX34 mtx2;

        fn_802E4018(pB8, &mtx2);
        pTrail->mpEffect54->setMtx(mtx2);
        pTrail->mpEffect58->setMtx(mtx2);
        pTrail->mpEffect54->update();
        pTrail->mpEffect58->update();
    }

    if (pSample->mFlags & 0x800) {
        nw4r::math::MTX34 mtx3;

        fn_802E4270(pB8, &mtx3);
        pTrail->mpEffect60->create();
        pTrail->mpEffect60->setMtx(mtx3);

        nw4r::math::VEC2 scale;
        scale.x = 1.4f;
        scale.y = 1.4f;
        pTrail->mpEffect60->setParticleScale(scale);
        pTrail->mpEffect60->update();
    } else if (pSample->mFlags & 0x1000) {
        pTrail->mpEffect60->forceKill();
    } else {
        pTrail->mpEffect60->fade();
    }

    {
        const u32* pMask = lbl_80390328[0];
        const u32* pMask2 = lbl_80390338[0];
        nw4r::math::MTX34* pMtxSrc = pSample->mMtx;
        const char* const (*pHit)[8] = pNames->mHit;
        const char* const* pHit2 = pNames->mHit2;

        for (s32 i = 0; i < 2; i++) {
            const u32* pM = pMask;
            const u32* pM2 = pMask2;

            for (s32 j = 0; j < 2; j++) {
                u32 index = i + (pB8->mUnk48 << 1);

                if (pSample->mFlags & *pM) {
                    pTrail->mpPunchEffects[index][j]
                        ->create();
                }

                if ((pSample->mFlags & *pM2) || (pSample->mFlags & *pM)) {
                    nw4r::math::MTX34 m;

                    fn_802E4140(pB8, static_cast<u8>(i), &m);
                    pTrail->mpPunchEffects[index][j]
                        ->create();
                    pTrail->mpPunchEffects[index][j]
                        ->setMtx(m);
                    pTrail->mpPunchEffects[index][j]
                        ->update();
                } else {
                    pTrail->mpPunchEffects[index][j]
                        ->fade();
                }

                pM++;
                pM2++;
            }

            if (pSample->mBone[i] != -1) {
                s32 type;

                if (pTrail->mpBoxer->mUnk14 == 2) {
                    type = 2;
                } else {
                    UnkBoxer* p = pTrail->mpBoxer->mpPartner;

                    if (p != NULL) {
                        if (p->mUnk14 != 2) {
                            type = p->mNo;
                        } else {
                            type = 2;
                        }
                    } else {
                        type = 0;
                    }
                }

                {
                    RPSysEffect effect(pHit[type][pSample->mBone[i]], 0, 0);

                    effect.create();
                    effect.setMtx(*pMtxSrc);
                    effect.update();

                    if (pSample->mBone[i] == 2) {
                        RPSysEffect effect2(pHit2[pSample->mBone[i]], 0, 0);

                        effect2.create();
                        effect2.setMtx(*pMtxSrc);
                        effect2.update();
                    }
                }
            }

            pMask += 2;
            pMask2 += 2;
            pMtxSrc++;
        }
    }

    if (pSample->mFlags & 0x2000) {
        s8 index = pTrail->mpBoxer->mLook.mUnk1B;

        if (index != -1) {
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            s32 n = pScene->mpA0->mState;
            s32 tv = EGG::Screen::GetTVMode();
            RPSysEffect effect(pNames->mScreen[n != 3][tv],
                               pScene->mpViews[(u8)index]->GetDrawScene(), 0);

            effect.create();
            effect.update();
        }
    }
}

//! Empties the samples that follow the write position // fabricated
static inline void ClearAhead(UnkBoxTrail* pTrail, s32 index, u16 count) {
    for (int i = 1; i <= 15; i++) {
        pTrail->mState.mpSamples[(index + i) % count].Clear();
    }
}

/**
 * @brief Copies one entry of the glove's ring buffer
 */
// TODO(fork): 99.33% registers: the unrolled ClearAhead keeps index+1, count
// and i in r5/r6/r4 where retail has r4/r5/r6
extern "C" void fn_802E6790(UnkBoxTrail* pTrail, s32 index) {
    for (int i = 0; i < pTrail->mState.mNumHistory + 1; i++) {
        UnkTrailSample& rDst = pTrail->mState.mpSamples[index];
        const UnkTrailSample& rSrc = pTrail->mHistory[i];

        rDst.Clear();
        u32 flags = rSrc.mFlags;

        if (flags & 1) {
            rDst.mFlags |= 1;
            rDst.mUnk78 = rSrc.mUnk78;
        }
        if (flags & 0x4000) {
            rDst.mFlags |= 0x4000;
            rDst.mUnk68.x = rSrc.mUnk68.x;
            rDst.mUnk68.y = rSrc.mUnk68.y;
            rDst.mUnk68.z = rSrc.mUnk68.z;
            rDst.mUnk74 = rSrc.mUnk74;
        }

        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                if (flags & lbl_80390328[j][k]) {
                    rDst.mFlags |= lbl_80390328[j][k];
                }
                if (flags & lbl_80390338[j][k]) {
                    rDst.mFlags |= lbl_80390338[j][k];
                }
            }

            if (rSrc.mBone[j] != -1) {
                rDst.mBone[j] = rSrc.mBone[j];
                PSMTXCopy(rSrc.mMtx[j], rDst.mMtx[j]);
            }
        }
    }

    pTrail->mState.mIndex = index;

    ClearAhead(pTrail, (u32)index, lbl_804C53D0);
}

//! Scales a direction and adds an offset // fabricated
static inline void ScaleAdd(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& v,
                            const nw4r::math::VEC3& add, f32 s) {
    pOut->x = v.x * s + add.x;
    pOut->y = v.y * s + add.y;
    pOut->z = v.z * s + add.z;
}

/**
 * @brief Runs the glove's hit timer and records the trail sample of the frame
 */
// TODO(fork): 98.5% registers: retail's callee-saved map differs; the hit id
// arg materializes as an unsigned shift plus bool normalization where ours
// shifts signed, and retail walks i*4 for mpArms where our (u8) cast reloads
extern "C" void fn_802E6A00(UnkBoxTrail* pTrail) {
    if (pTrail->mState.mTimer != 0) {
        if (--pTrail->mState.mTimer == 0) {
            fn_802ED6C0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mState.mUnk44, -1);
        }
    }

    UnkTrailSample sample;
    sample.Clear();
    nw4r::math::VEC3Scale(&sample.mUnk68, &pTrail->mpBoxer->mpHead->mUnk1E8,
                          0.5f);

    if (fn_802D98BC(pTrail->mpBoxer, 13)) {
        if (pTrail->mpBoxer->mUnk14 == 2) {
            pTrail->mState.mUnk44 = 6;
            pTrail->mState.mTimer = 2;
        } else {
            sample.mFlags |= 1;
        }
    }

    if (pTrail->mpBoxer->mUnk14 != 2 &&
        !(pTrail->mpBoxer->mLook.mFlags & 0x20)) {
        sample.mFlags |= 0x4000;
    }

    {
        const nw4r::math::VEC3& rPos = pTrail->mpBoxer->mpHead->mpHolder->mPos;
        UnkBoxSound* pSound = static_cast<UnkBoxSound*>(
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound);
        nw4r::math::VEC3& rDst = pSound->mPlayers[pTrail->mpBoxer->mNo].mHead;

        rDst.x = rPos.x;
        rDst.y = rPos.y;
        rDst.z = rPos.z;
    }

    if (fn_802D98BC(pTrail->mpBoxer, 19)) {
        UnkBoxHitTable* pTable = static_cast<UnkBoxHitTable*>(
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpUnk438);
        s32 hit =
            pTable->mEntries[pTrail->mpBoxer->mpGlove->mUnk28].mpHit->mUnk9C;

        fn_802ED6C0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                    (hit >> 31) != 0, pTrail->mpBoxer->mNo);
    }

    if (fn_802D98BC(pTrail->mpBoxer, 4)) {
        fn_802ED6C0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound, 4,
                    pTrail->mpBoxer->mNo);
    }

    if (pTrail->mpBoxer->mpArm->mUnk94 > 0.0f) {
        fn_802ED3F8(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound, 0,
                    pTrail->mpBoxer->mNo, pTrail->mpBoxer->mpArm->mUnk94);
    }

    if (!fn_802CB9C4(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode) &&
        fn_802D98BC(pTrail->mpBoxer, 9)) {
        sample.mFlags |= 0x800;
    }

    if (fn_802D98BC(pTrail->mpBoxer, 6)) {
        if (pTrail->mpBoxer->mLook.mUnk1C != 0 &&
            pTrail->mpBoxer->mpPartner != NULL &&
            pTrail->mpBoxer->mpPartner->mLook.mUnk1C != 0) {
            sample.mFlags |= 0x400;
        } else {
            sample.mFlags |= 2;
        }
    }

    if (fn_802D98BC(pTrail->mpBoxer, 36)) {
        fn_802ED6C0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound, 5,
                    pTrail->mpBoxer->mNo);
    }

    BOOL effects =
        pTrail->mpBoxer->mState74.mState == 1 || pTrail->mpBoxer->mState74.mState == 6;

    for (int i = 0; i < 2; i++) {
        {
            const nw4r::math::VEC3& rPos =
                pTrail->mpBoxer->mpArms[static_cast<u8>(i)]->mpHolder->mPos;
            UnkBoxSound* pSound = static_cast<UnkBoxSound*>(
                static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound);
            nw4r::math::VEC3& rDst =
                pSound->mPlayers[pTrail->mpBoxer->mNo]
                    .mArms[static_cast<u8>(i)];

            rDst.x = rPos.x;
            rDst.y = rPos.y;
            rDst.z = rPos.z;
        }

        UnkBoxArm* pArm = pTrail->mpBoxer->mpArms[i];

        if (pArm->unk40(1) && effects) {
            if (pArm->mUnk2F4 == 0) {
                sample.mFlags |= lbl_80390328[i][0];
            } else if (!(pArm->mUnk2F4 != 4 && pArm->mUnk2F4 != 3 &&
                         pArm->mUnk2F4 != 1 && pArm->mUnk2F4 != 2)) {
                sample.mFlags |= lbl_80390328[i][1];
            }
        }

        if (pArm->unk40(2)) {
            s32 id = lbl_80390348[pArm->mUnk2F4];
            if (pArm->mUnk3DC & 0x80) {
                id = 4;
            }

            f32 volume = pArm->mUnk2F8;
            if (volume < 0.0f) {
                volume = 0.0f;
            } else if (volume > 1.0f) {
                volume = 1.0f;
            }

            fn_802ECE1C(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), id,
                        (pTrail->mpBoxer->mLook.mFlags >> 5) & 1, volume);

            if (effects) {
                if (pArm->mUnk2F4 == 0) {
                    sample.mFlags |= lbl_80390338[i][0];
                } else if (!(pArm->mUnk2F4 != 4 && pArm->mUnk2F4 != 3 &&
                         pArm->mUnk2F4 != 1 && pArm->mUnk2F4 != 2)) {
                    sample.mFlags |= lbl_80390338[i][1];
                }
            }
        }

        s32 type = -1;

        if (pArm->mUnk680 & 0x20) {
            s32 kind = pArm->mUnk3E0;
            s32 power = pArm->mUnk3E4;
            f32 volume = pArm->mUnk2F8 * pArm->mUnk3C0;

            switch (kind) {
            case 3:
            case 4:
                if (pTrail->mpBoxer->mpPartner != NULL &&
                    pTrail->mpBoxer->mpPartner->mUnk14 == 2) {
                    fn_802ECCDC(
                        static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), 8, volume);
                } else {
                    s32 id = 1;
                    if (power == 4) {
                        id = 4;
                    } else if (kind == 4) {
                        id = 5;
                    } else if (power == 2) {
                        id = 2;
                    } else if (power == 3) {
                        id = 3;
                    }

                    fn_802ECCDC(
                        static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), id, volume);
                }
                break;

            case 1:
            case 2:
                if (pArm->mUnk680 & 0x2000) {
                    fn_802ECCDC(
                        static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), 0, volume);
                    type = 5;
                } else {
                    fn_802ECCDC(
                        static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), 0, volume);
                    type = 3;
                }
                break;

            case 9: {
                u32 strong = (pArm->mUnk680 >> 9) & 1;
                type = strong + 6;
                fn_802ECCDC(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                            pTrail->mpBoxer->mNo, static_cast<u8>(i), 9,
                            volume);
                if (strong != 0) {
                    fn_802ECCDC(
                        static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo, static_cast<u8>(i), 10, volume);
                }
                break;
            }

            case 7:
                pTrail->mState.mUnk44 = 8;
                pTrail->mState.mTimer = 2;
                fn_802ECCDC(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                            pTrail->mpBoxer->mNo, static_cast<u8>(i), 6,
                            volume);
                break;

            case 8:
                pTrail->mState.mUnk44 = 7;
                pTrail->mState.mTimer = 2;
                fn_802ECCDC(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                            pTrail->mpBoxer->mNo, static_cast<u8>(i), 7,
                            volume);
                break;
            }

            if (pArm->mUnk3E0 == 3 || pArm->mUnk3E0 == 4 ||
                pArm->mUnk3E0 == 8) {
                type = lbl_80390360[power];
            }
        }

        if (pArm->mUnk680 & 0x01000000) {
            type = 4;
        }

        if (type != -1) {
            if (type != 4) {
                PSMTXCopy(pArm->mMtx, sample.mMtx[i]);

                nw4r::math::VEC3 axis(sample.mMtx[i].m[0][2],
                                      sample.mMtx[i].m[1][2],
                                      sample.mMtx[i].m[2][2]);
                nw4r::math::VEC3 pos;
                ScaleAdd(&pos, axis, pArm->mUnk3E8, -1.0f);

                nw4r::math::MTX34& rMtx = sample.mMtx[i];
                rMtx.m[0][3] = pos.x;
                rMtx.m[1][3] = pos.y;
                rMtx.m[2][3] = pos.z;
            } else {
                fn_802E4140(pTrail->mpBoxer->mpGlove, static_cast<u8>(i),
                            &sample.mMtx[i]);
            }

            nw4r::math::MTX34 scale;
            PSMTXScale(scale, lbl_80390308[type], lbl_80390308[type],
                       lbl_80390308[type]);
            PSMTXConcat(sample.mMtx[i], scale, sample.mMtx[i]);
        }

        sample.mBone[i] = type;
    }

    for (int i = 0; i < 2; i++) {
        if (pTrail->mpBoxer->mpLegs[i]->mUnk1A4 > 0.0f) {
            fn_802ECC84(static_cast<UnkBoxScene*>(lbl_804BF958)->mpSound,
                        pTrail->mpBoxer->mNo,
                        (pTrail->mpBoxer->mLook.mFlags >> 5) & 1,
                        pTrail->mpBoxer->mpLegs[i]->mUnk1A4);
        }
    }

    if ((fn_802D98BC(pTrail->mpBoxer, 13) ||
         fn_802D98BC(pTrail->mpBoxer, 35)) &&
        pTrail->mpBoxer->mLook.mUnk1B != -1) {
        sample.mFlags |= 0x2000;
    }

    sample.mUnk74 = 1.0f - pTrail->mpBoxer->mpStrength->mUnk8;
    sample.mUnk78 = (1.0f - pTrail->mpBoxer->mpStrength->mUnk1C) * 0.4f +
                    pTrail->mpBoxer->mUnk1B8 * 0.6f;

    if (!fn_802CE2D0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode)) {
        pTrail->mHistory[pTrail->mState.mNumHistory] = sample;

        if (static_cast<UnkBoxScene*>(lbl_804BF958)
                ->mpEffectCreator->isSlowEffect()) {
            for (int i = 0; i < pTrail->mState.mNumHistory + 1; i++) {
                fn_802E6178(pTrail, &pTrail->mHistory[i]);
            }

            UnkBoxReplay* pReplay =
                static_cast<UnkBoxScene*>(lbl_804BF958)->mpReplay;
            if (pReplay->mFlags & 4) {
                fn_802E6790(pTrail, pReplay->mIndex);
            }

            pTrail->mState.mNumHistory = 0;
        } else {
            if (++pTrail->mState.mNumHistory >= 100) {
                pTrail->mState.mNumHistory = 99;
            }
        }
    } else if (static_cast<UnkBoxScene*>(lbl_804BF958)
                   ->mpEffectCreator->isSlowEffect()) {
        UnkBoxReplay* pReplay =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpReplay;

        if (pReplay->mMode == 1 && !(pReplay->mFlags & 2)) {
            UnkTrailSample replay =
                pTrail->mState.mpSamples[static_cast<int>(pReplay->mFrame)];
            replay.mFlags |= 0x1000;
            fn_802E6178(pTrail, &replay);
        } else {
            UnkTrailSample empty;
            empty.Clear();
            fn_802E6178(pTrail, &empty);
        }
    }
}

/**
 * @brief Resets the glove's per-round state
 */
extern "C" void fn_802E7550(UnkBoxTrail* pTrail) {
    pTrail->mState.mTimer = 0;
    pTrail->mState.mUnk44 = 0;
    pTrail->mpEffect->forceKill();

    if (pTrail->mpBoxer->mUnk14 != 2) {
        for (int i = 0; i < 2; i++) {
            pTrail->mState.mpDrivers[i]->unk24();
            pTrail->mState.mActive[i] = 0;
            pTrail->mState.mPos[i].x = pTrail->mState.mPos[i].y = 0.0f;
        }
    }

    pTrail->mState.mUnk68 = 0;
    pTrail->mState.mUnk6C = 0;
    pTrail->mState.mUnk6A = 0;
    pTrail->mState.mUnk70 = 0.0f;
    pTrail->mState.mState.Reset(EUnkTrailState_0);

    PSMTXIdentity(pTrail->mState.mMtx);

    pTrail->mState.mOffset = RPUtlDohMath::VEC3_ZERO;

    pTrail->mState.mNumHistory = 0;

    s32 count = lbl_804C53D0;
    for (s32 i = 0; i < count; i++) {
        pTrail->mState.mpSamples[i].Clear();
    }
    pTrail->mState.mIndex = count;
}

/**
 * @brief Creates the glove's trail effects
 */
extern "C" void fn_802E77B4(UnkBoxTrail* pTrail) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 2; j++) {
            pTrail->mpPunchEffects[i * 2][j] =
                new RPSysEffect(lbl_803C9260.mGlove[i][j], 0, 0);
            pTrail->mpPunchEffects[i * 2 + 1][j] =
                new RPSysEffect(lbl_803C9260.mGlove[i][j], 0, 0);
        }
    }

    pTrail->mpEffect54 =
        new RPSysEffect(lbl_803C9288[pTrail->mpBoxer->mUnk14], 0, 0);
    pTrail->mpEffect58 =
        new RPSysEffect((const char*)(lbl_80390374 + 0x27C), 0, 0);
    pTrail->mpEffect =
        new RPSysEffect((const char*)(lbl_80390374 + 0x28D), 0, 0);
    pTrail->mpEffect60 =
        new RPSysEffect((const char*)(lbl_80390374 + 0x29E), 0, 0);

    if (pTrail->mpBoxer->mUnk14 != 2) {
        for (int i = 0; i < 2; i++) {
            pTrail->mState.mpDrivers[i] = new Unk80311DB8;
            pTrail->mState.mpDrivers[i]->unk20(0, pTrail->mpBoxer->mNo != 0);
        }
    }

    pTrail->mState.mpSamples = new UnkTrailSample[lbl_804C53D0];
}

/**
 * @brief Initialises the punch trail
 */
// TODO(fork): 98.4% registers: the zero and the member vtable address swap r4/r5
UnkBoxTrail::UnkBoxTrail(UnkBoxer* pBoxer) : mpBoxer(pBoxer) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 2; j++) {
            mpPunchEffects[i][j] = NULL;
        }
    }

    mpEffect54 = NULL;
    mpEffect = NULL;
    mState.mpDrivers[0] = NULL;
    mState.mpDrivers[1] = NULL;
    mState.mUnk68 = 0;
    mState.mUnk6C = 0;
    mState.mUnk70 = 0.0f;
    mState.mUnk6A = 0;
}
