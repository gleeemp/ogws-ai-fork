#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

extern "C" s32 fn_802D98BC(void* pObj, s32 id);
extern "C" s32 fn_802CE2D0(void* pObj);
extern "C" BOOL fn_802CB9C4(void* pObj);
extern "C" void fn_802ECB84(void* pObj, u32 id);
extern "C" void fn_802ECC84(void* pObj, s32 index, s32 flag);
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

/**
 * @brief Destroys the glove
 */
RPBoxGlove::~RPBoxGlove() {}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E87B4(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E9650(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E58DC() {}

/**
 * @brief Does nothing
 */
void RPBoxGlove::ReferViewMtx(RPGrpModel* /* pModel */) {}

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
 * @brief Does nothing
 */
extern "C" void fn_802E8098() {}

/**
 * @brief Tests whether the value at 0x3148 is zero
 */
extern "C" bool fn_802E5AAC(Unk802E5B24Obj* pObj) {
    return pObj->mUnk3148 == 0;
}

/**
 * @brief Initialises the glove camera's state fields
 */
extern "C" void fn_802E9474(Unk802E9604Cam* pObj, u16 arg1, u32 arg2) {
    f32 value = 0.0f;

    pObj->mUnk17C = arg2;
    pObj->mUnk20C = value;
    pObj->mUnk210 = arg1;
    pObj->mUnk208 = value;
    pObj->mUnk178 = 1;
}

/**
 * @brief Copies a pose into the glove camera and marks it initialised
 */
extern "C" void fn_802E92F0(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc) {
    pObj->mUnk1EC = *pSrc;
    pObj->mUnk1C4 = 1;
}

/**
 * @brief Copies a pose into the glove camera and marks it initialised
 */
extern "C" void fn_802E9388(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc) {
    pObj->mUnk1A8 = *pSrc;
    pObj->mUnk180 = 1;
}
extern "C" f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);

//! Object the scene global's pointer at 0xAC points at (a pause/mode state)
struct Unk802E7F04State {
    s32 mUnk0;           // at 0x0
    char unk04[0x8 - 4]; // at 0x4
    f32 mUnk8;           // at 0x8
};

//! Scene object the global lbl_804BF958 points at
struct Unk802E7F04Scene {
    char unk00[0xAC];          // at 0x0
    Unk802E7F04State* mpUnkAC; // at 0xAC
};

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
 * @brief Returns an angle derived from the indexed object
 */
extern "C" f32 fn_802E8C80(void* pUnused, u32 index) {
    (void)pUnused;
    u8* p = *(u8**)&lbl_804BF958;

    u8* pEntry = *(u8**)(p + 0x9C) + ((u8)index) * 4;
    u8* pObj = *(u8**)(pEntry + 0x414);
    f32 x = *(f32*)(pObj + 0x144);
    f32 y = *(f32*)(pObj + 0x124);
    f32 angle = Atan2FIdx__Q24nw4r4mathFff(y, x);

    return 0.024543693f * angle / 3.1415927f * 180.0f;
}

/**
 * @brief Copies a pose matrix into the glove camera and clears its flag
 */
extern "C" void fn_802E9334(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc) {
    pObj->mUnk1C8 = *pSrc;
    pObj->mUnk1C4 = 0;
}

/**
 * @brief Copies a pose matrix into the glove camera and clears its flag
 */
extern "C" void fn_802E93CC(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc) {
    pObj->mUnk184 = *pSrc;
    pObj->mUnk180 = 0;
}

/**
 * @brief Builds the glove camera's target matrix from its own state
 */
extern "C" void fn_802E9420(Unk802E9604Cam* pObj) {
    pObj->mUnk184._00 = pObj->mTarget.x;
    pObj->mUnk184._01 = pObj->mTarget.y;
    pObj->mUnk184._02 = pObj->mTarget.z;
    pObj->mUnk184._10 = pObj->mPosition.x;
    pObj->mUnk184._11 = pObj->mPosition.y;
    pObj->mUnk184._12 = pObj->mPosition.z;
    pObj->mUnk184._20 = pObj->mUp.x;
    pObj->mUnk184._21 = pObj->mUp.y;
    pObj->mUnk184._22 = pObj->mUp.z;
    pObj->mUnk180 = 0;
}
extern "C" void fn_802E7CCC(Unk802E7F04Obj* pObj);
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, const void* pSrc,
                            u32 arg3);
// Extern Data
u16 lbl_804A97A8[28];
s8 lbl_804BE920[8] = {1, -1, 0, 0, 0, 0, 0, 0};
extern s32 lbl_804BF970;
//! Lookup tables of the glove
struct UnkBoxTables {
    u32 mResIdx[18];         // at 0x0
    s32 mHitAnm[8];          // at 0x48
    s32 mDodgeAnm[4];        // at 0x68
    s16 mPunchAnm[1][2][2];  // at 0x78
};
extern const UnkBoxTables lbl_80390128;

//! Three-by-four matrix
struct UnkMtx34 {
    f32 m[3][4]; // at 0x0
};

//! Three-component vector
struct UnkVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Functions
extern "C" s32 fn_802D9830(void* pObj);
extern "C" s32 fn_802D9818(void* pObj);
extern "C" s32 fn_802D97B8(void* pObj);
extern "C" s32 fn_802D97CC(void* pObj, s32 index);

//! Sets the alpha of the translucency snapshot
static inline void SetSnapAlpha(u8 alpha) {
    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathXluSnap()
        ->GetXluSnap()
        ->BYTE_0x7D = alpha;
}

//! Tells whether one arm of the glove's boxer is shown
static inline bool IsArmShown(RPBoxGlove* pGlove, s32 i) {
    bool shown = false;
    if (i > 1 && fn_802D97CC(pGlove->mpBoxer, i - 2) != 0) {
        shown = true;
    }
    return shown;
}

/**
 * @brief Refreshes the visibility of the four glove entries
 */
// TODO(fork): 97.8% register coloring
extern "C" void fn_802E43EC(RPBoxGlove* pGlove) {
    u8 alpha;
    s32 a = fn_802D9830(pGlove->mpBoxer);
    s32 b = fn_802D9818(pGlove->mpBoxer);
    s32 c = fn_802D97B8(pGlove->mpBoxer);

    fn_802E9774(pGlove->mpBoxer->mpUnkC0, &alpha);

    SetSnapAlpha(alpha);

    for (s32 i = 0; i <= 3; i++) {
        bool flag22 = true;
        bool flag23 = false;

        if (a != 0) {
            if (c == 0 && (u32)i <= 1 &&
                static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC != 0) {
                flag22 = false;
            }

            bool flag24 = true;
            if (i > 1) {
                if (!IsArmShown(pGlove, i)) {
                    flag24 = false;
                }
            }

            if (b != 0 && alpha < 0xFF && flag24) {
                flag23 = true;
            }
        }

        pGlove->mpModels[i]->mDrawGroup = flag23;

        RPGrpModel* pModel = pGlove->mpModels[i];
        if (flag22) {
            pModel->mFlags |= 1;
        } else {
            pModel->mFlags &= ~1;
        }
    }
}

//! Sets one column of a matrix
static inline void SetColumn(nw4r::math::MTX34* pMtx,
                             const nw4r::math::VEC3* pColumn, int column) {
    if (pColumn != NULL) {
        pMtx->m[0][column] = pColumn->x;
        pMtx->m[1][column] = pColumn->y;
        pMtx->m[2][column] = pColumn->z;
    }
}

/**
 * @brief Rebuilds the tracked matrix of one glove from its two pose vectors
 */
extern "C" void fn_802E4018(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
extern "C" void fn_802E4018(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx) {
    nw4r::math::VEC3 axis0;
    nw4r::math::VEC3 axis2;

    PSMTXCopy(*pGlove->mpModels[1]->GetWorldMtx(lbl_804A97A8[2]), *pMtx);

    const nw4r::math::MTX34* pNode =
        pGlove->mpModels[1]->GetWorldMtx(lbl_804A97A8[0]);

    GetColumn(*pNode, &axis0, 0);
    GetColumn(*pNode, &axis2, 2);

    nw4r::math::VEC3Scale(&axis2, &axis2, -1.0f);

    SetColumn(pMtx, &axis2, 1);
    SetColumn(pMtx, &axis0, 2);

    RPUtlDohMath::MTX34Normalize(
        pMtx, pMtx, RPUtlDohMath::AxisOrder_XY);
}

/**
 * @brief Positions the tracked matrix of one hand
 */
extern "C" void fn_802E4140(RPBoxGlove* pGlove, s32 index,
                            nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
// TODO(fork): 88.1% retail keeps the resource in r3
extern "C" void fn_802E4140(RPBoxGlove* pGlove, s32 index,
                            nw4r::math::MTX34* pMtx) {
    s32 res;
    nw4r::math::VEC3 pos;

    if (pGlove->mType == 0) {
        res = 7;
        if (!index) {
            res = 6;
        }
        s32 slot = index + 2;
        fn_802E2A84(res, pMtx,
                    pGlove->mpModels[slot]->GetScnObj()->GetMtxPtr(
                        nw4r::g3d::ScnObj::MTX_LOCAL),
                    1);

        const nw4r::math::MTX34* pNode = pGlove->mpModels[slot]->GetWorldMtx(
            lbl_804A97A8[index == 0 ? 0x11 : 0x13]);
        pos.x = pNode->_03;
        pos.y = pNode->_13;
        pos.z = pNode->_23;

        pMtx->_03 = pos.x;
        pMtx->_13 = pos.y;
        pMtx->_23 = pos.z;
    } else if (pGlove->mType == 1) {
        s32 slot = index + 2;
        RPGrpModel* pModel = pGlove->mpModels[slot];
        PSMTXCopy(*pModel->GetWorldMtx(lbl_804A97A8[index == 0 ? 0x15 : 0x17]),
                  *pMtx);
    }
}

// Extern Functions
extern "C" void fn_802E37D8(RPBoxGlove* pGlove);
extern "C" f32 fn_802D0C78(void* pObj);

/**
 * @brief Re-poses one tracked hand for the current mode
 */
void RPBoxGlove::EditWorldMtx(RPGrpModel* pModel) {
    if (lbl_804BF970 == 0) {
        return;
    }

    if (pModel == mpModels[1]) {
        fn_802E37D8(this);
        return;
    }

    if (pModel != mpModels[2] && pModel != mpModels[3]) {
        return;
    }

    bool first = pModel == mpModels[2];

    switch (mType) {
    case 0: {
        nw4r::math::MTX34* pNode =
            pModel->ReferWorldMtx(lbl_804A97A8[first ? 0x11 : 0x13]);
        nw4r::math::VEC3 up;
        up.x = pNode->_01;
        up.y = pNode->_11;
        up.z = pNode->_21;
        nw4r::math::MTX34* pMtx =
            pModel->ReferWorldMtx(lbl_804A97A8[first ? 0x12 : 0x14]);

        nw4r::math::VEC3 side = mpBoxer->mpArms[first ? 0 : 1]->mUnk498;
        side.x *= -1.0f;
        side.y *= -1.0f;
        side.z *= -1.0f;

        pMtx->_00 = side.x;
        pMtx->_10 = side.y;
        pMtx->_20 = side.z;
        pMtx->_01 = up.x;
        pMtx->_11 = up.y;
        pMtx->_21 = up.z;

        RPUtlDohMath::MTX34Normalize(
            pMtx, pMtx, RPUtlDohMath::AxisOrder_XY);
        break;
    }
    case 1: {
        nw4r::math::MTX34 rot;
        f32 angle = 0.2128f * fn_802D0C78(mpBoxer->mpArms[first ? 0 : 1]);
        angle = 3.1415927f * angle;
        PSMTXRotRad(rot, 'z', angle);

        nw4r::math::MTX34* pNode =
            pModel->ReferWorldMtx(lbl_804A97A8[first ? 0x16 : 0x18]);
        PSMTXConcat(*pNode, rot, *pNode);
        break;
    }
    }
}

/**
 * @brief Copies a pose matrix or re-poses a joint for the current pass
 */
void RPBoxGlove::EditJointWorldMtx(RPGrpModel* pModel, u16 index,
                                   nw4r::math::MTX34* pMtx) {
    if (pModel != mpModels[1]) {
        return;
    }

    switch (lbl_804BF970) {
    case 0:
        if (index == lbl_804A97A8[0]) {
            if (mAnmFlags & 1) {
                PSMTXCopy(mpBoxer->mpRoot->mMtx, *pMtx);
            }
            pModel->SetCallbackJointIndex(lbl_804A97A8[1]);
        }
        break;
    case 1:
        if (index == lbl_804A97A8[0]) {
            if (mAnmFlags & 2) {
                fn_802E2A84(0, pMtx, &mpBoxer->mpRoot->mMtx, 0);
            }
            pModel->SetCallbackJointIndex(lbl_804A97A8[9]);
        } else if (index == lbl_804A97A8[9]) {
            fn_802E2A84(lbl_80390128.mResIdx[1], pMtx, &mpBoxer->mpHead->mMtx, 0);
        }
        break;
    }
}

/**
 * @brief Updates the pose of a joint's local matrix for the current pass
 */
void RPBoxGlove::EditJointLocalMtx(RPGrpModel* pModel, u16 index,
                                   nw4r::math::MTX34* pMtx,
                                   nw4r::math::VEC3* /* pPos */) {
    if (pModel != mpModels[1]) {
        return;
    }

    switch (lbl_804BF970) {
    case 0:
        if (index == lbl_804A97A8[0]) {
            if (mAnmFlags & 2) {
                PSMTXConcat(mpBoxer->mpRoot->mUnk94, *pMtx, *pMtx);
            }
            PSMTXCopy(*pMtx, mMtx);
            mMtx._13 -= fn_80302A2C(mpBoxer->mpRoot);
        } else if (index == lbl_804A97A8[1]) {
            if (mAnmFlags & 1) {
                nw4r::math::MTX34 mtx = mpBoxer->mpTorso->mUnk148;

                mtx._02 = RPUtlDohMath::AXIS_ZP.x;
                mtx._12 = RPUtlDohMath::AXIS_ZP.y;
                mtx._22 = RPUtlDohMath::AXIS_ZP.z;

                RPUtlDohMath::MTX34Normalize(
                    &mtx, &mtx, RPUtlDohMath::AxisOrder_YZ);
                fn_802E2A84(lbl_80390128.mResIdx[1], &mtx, &mtx, 0);
                PSMTXConcat(mtx, *pMtx, *pMtx);
                *pMtx = mtx;
            }
        }
        break;
    }
}

/**
 * @brief Copies the matrix of the head joint
 */
extern "C" void fn_802E4270(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
// TODO(fork): 90.4% instruction order
extern "C" void fn_802E4270(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx) {
    PSMTXCopy(*pGlove->mpModels[1]->GetWorldMtx((u16)(lbl_804A97A8[9] + 1)),
              *pMtx);
}

//! Sub-object updated by fn_802E5ABC
struct Unk802E5ABCSub {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
};

/**
 * @brief Updates two sub-objects unless the state is 2
 */
extern "C" void fn_802E5ABC(void* pObj) {
    u8* p;
    s32 i;

    if (*(s32*)(*(u8**)pObj + 0x14) == 2) {
        return;
    }

    p = (u8*)pObj;
    for (i = 0; i < 2; i++) {
        (*(Unk802E5ABCSub**)(p + 0x3120))->v09();
        p += 4;
    }
}

static inline f32 Lerp(f32 start, f32 end, f32 t) {
    return start * (1.0f - t) + end * t;
}

/**
 * @brief Blends the pose from the two hands' players
 */
// TODO(fork): 73.8% scheduling of the two-hand sum loop, retail stores the int
// to float magic word once per conversion
extern "C" void fn_802E7CCC(Unk802E7F04Obj* pObj) {
    f32 speed = 1.0f;
    f32 step = lbl_804BDC30;
    f32 power = 0.0f;
    f32 weight = 0.0f;

    for (int i = 0; i < 2; i++) {
        UnkBoxer* pPlayer = pObj->mHands[i].mpPlayer;

        weight += pPlayer->mpArm->mUnk38 * lbl_804BE920[i];
        power += pPlayer->mUnk3C4 * lbl_804BE920[i];
        speed *= pPlayer->mUnk118;
    }

    f32 rate = 0.1f * step;
    pObj->mUnk1C0 = Lerp(pObj->mUnk1C0, speed, rate);

    f32 blend = pObj->mBlend.x * pObj->mUnk94 * pObj->mUnk1C0;
    pObj->mCurrent.mUnk10 =
        Lerp(pObj->mCurrent.mUnk10, weight * pObj->mUnk90, blend);

    f32 length = PSVECMag(&pObj->mCurrent.mUnk00) / pObj->mUnkA0;
    if (length > 1.0f) {
        length = 1.0f;
    }

    f32 keep = pObj->mUnk1C0 * pObj->mUnk9C;
    f32 gain = Lerp(0.5f, 1.0f, length);
    pObj->mUnk1B0 =
        Lerp(pObj->mUnk1B0, pObj->mUnk98 * (gain * power), keep);

    f32 move = pObj->mBlend.y * (step * pObj->mUnk1B0);
    pObj->mCurrent.mUnk00.x = pObj->mUnk1A4.x * move + pObj->mCurrent.mUnk00.x;
    pObj->mCurrent.mUnk00.y = pObj->mUnk1A4.y * move + pObj->mCurrent.mUnk00.y;
    pObj->mCurrent.mUnk00.z = pObj->mUnk1A4.z * move + pObj->mCurrent.mUnk00.z;

    f32 mag = PSVECMag(&pObj->mCurrent.mUnk00);
    if (mag >= pObj->mUnkA0) {
        nw4r::math::VEC3* pPos = (nw4r::math::VEC3*)&pObj->mCurrent.mUnk00;
        nw4r::math::VEC3Scale(pPos, pPos, pObj->mUnkA0 / mag);
    }

    pObj->mCurrent.mUnk0C = Lerp(pObj->mCurrent.mUnk0C,
                                 pObj->mParam[0].mUnk0C, pObj->mBlend.z);
}

/**
 * @brief Advances the three blend values and updates the pose
 */
extern "C" void fn_802E809C(Unk802E7F04Obj* pObj) {
    pObj->mBlend.x += pObj->mBlendRate.x;
    if (pObj->mBlend.x >= 1.0f) {
        pObj->mBlend.x = 1.0f;
    }

    pObj->mBlend.y += pObj->mBlendRate.y;
    if (pObj->mBlend.y >= 1.0f) {
        pObj->mBlend.y = 1.0f;
    }

    pObj->mBlend.z += pObj->mBlendRate.z;
    if (pObj->mBlend.z >= 1.0f) {
        pObj->mBlend.z = 1.0f;
    }

    fn_802E7CCC(pObj);
}

/**
 * @brief Resets the glove camera
 */
extern "C" void fn_802E958C(Unk802E9604Cam* pObj) {
    f32 value;

    pObj->Identity();
    value = 0.0f;

    pObj->mUnk1C4 = 2;
    pObj->mUnk180 = 2;
    pObj->mUnk17C = 0;
    pObj->mUnk20C = value;
    pObj->mUnk210 = 0;
    pObj->mUnk208 = value;
    pObj->mUnk178 = 1;
    pObj->mUnk218 = false;

    value = (EGG::Screen::GetTVMode() == 0) ? 50.0f : 45.0f;
    pObj->mUnk21C = value;
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E7F98(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[2];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E8018(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[1];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E82A4(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[1];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

// Extern Functions
extern "C" f32 fn_802D97B0(void* pObj);

/**
 * @brief Draws the glove's shadow
 */
// TODO(fork): 87.5% instruction order
extern "C" void fn_802E436C(RPBoxGlove* pGlove) {
    nw4r::math::MTX34 mtx;
    UnkBoxRoot* pRoot = pGlove->mpBoxer->mpRoot;
    f32 y;

    PSMTXScale(mtx, 50.0f, 1.0f, 50.0f);
    y = fn_802D97B0(pGlove->mpBoxer) + 0.05f;
    PSMTXTransApply(mtx, mtx, pRoot->mMtx._03, y, pRoot->mMtx._23);
    pGlove->mpShadow->DrawQuad(mtx, pGlove->mColor);
}

//! Three-component vector
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! Moves a position along an axis // fabricated
static inline void AddScaled(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& v, f32 s) {
    pOut->x = v.x * s + pOut->x;
    pOut->y = v.y * s + pOut->y;
    pOut->z = v.z * s + pOut->z;
}

/**
 * @brief Gets the position of part of a boxer
 */
extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut) {
    UnkBoxer* pBoxer = static_cast<UnkBoxScene*>(lbl_804BF958)
                           ->mpMgr->mpPlayers[player];

    switch (type) {
    case 0: {
        *pOut = pBoxer->mpHead->mpHolder->mPos;
        UnkBoxHead* pHead = pBoxer->mpHead;
        pOut->x = pHead->mMtx._03;
        pOut->y = pHead->mMtx._13;
        pOut->z = pHead->mMtx._23;

        nw4r::math::VEC3 axis;
        axis.x = pHead->mMtx._01;
        axis.y = pHead->mMtx._11;
        axis.z = pHead->mMtx._21;
        AddScaled(pOut, axis, -2.0f);
        break;
    }
    case 1: {
        nw4r::math::VEC3 offset(0.0f, 8.2f, 0.0f);
        PSMTXMultVec(pBoxer->mMtx, offset, *pOut);
        break;
    }
    case 2: {
        nw4r::math::MTX34 mtx;
        fn_802E4270(pBoxer->mpGlove, &mtx);
        pOut->x = mtx._03;
        pOut->y = mtx._13;
        pOut->z = mtx._23;

        nw4r::math::VEC3 axis;
        axis.x = mtx._01;
        axis.y = mtx._11;
        axis.z = mtx._21;
        AddScaled(pOut, axis, -2.0f);
        break;
    }
    case 3:
        *pOut = pBoxer->mpArms[0]->mpHolder->mPos;
        break;
    case 4:
        *pOut = pBoxer->mpArms[1]->mpHolder->mPos;
        break;
    case 5:
        *pOut = pBoxer->mpTorso->mpHolder->mPos;
        break;
    case 6: {
        nw4r::math::VEC3 a;
        nw4r::math::VEC3 b;
        fn_802E8CD4(pObj, 0, 0, &a);
        fn_802E8CD4(pObj, 1, 0, &b);
        nw4r::math::VEC3Add(pOut, &a, &b);
        nw4r::math::VEC3Scale(pOut, pOut, 0.5f);
        break;
    }
    case 7: {
        nw4r::math::VEC3 a;
        nw4r::math::VEC3 b;
        fn_802E8CD4(pObj, 0, 1, &a);
        fn_802E8CD4(pObj, 1, 1, &b);
        nw4r::math::VEC3Add(pOut, &a, &b);
        nw4r::math::VEC3Scale(pOut, pOut, 0.5f);
        break;
    }
    }
}

/**
 * @brief Converts a world position to screen space, offsets it and converts it back
 */
// TODO(fork): 87.5% instruction order
extern "C" void fn_802E8C00(Unk802E9604Cam* pObj, nw4r::math::VEC3* pDst,
                            const nw4r::math::VEC3* pSrc,
                            const nw4r::math::VEC3* pOffset) {
    nw4r::math::VEC3 v;

    pObj->GetWorldToScreen(&v, *pSrc, pObj->mpUnk214);
    v.x += pOffset->x;
    v.y += pOffset->y;
    pObj->GetScreenToWorld(pDst, v, pObj->mpUnk214);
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

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E7F04(Unk802E7F04Obj* pObj, s8 index) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;

    if (index != -1) {
        pObj->mHands[index].mActive = 1;
        pObj->mHands[1 - index].mActive = 0;
    } else {
        pObj->mHands[1].mActive = 0;
        pObj->mHands[0].mActive = 0;
    }

    pObj->mFlags |= 8;
}

// Extern Functions
extern "C" void
ChangeExpression__19RPSysKokeshiManagerFP10RPGrpModel13RFLExpression(
    void* pModel, u8 expression);

/**
 * @brief Sets the expression value on the active models
 */
extern "C" void fn_802E45E0(RPBoxGlove* pGlove, f32 value) {
    pGlove->mpModels[1]->mpRecord->SetFrame(value);

    switch (pGlove->mType) {
    case 0:
    case 1:
        pGlove->mpModels[2]->mpRecord->SetFrame(value);
        pGlove->mpModels[3]->mpRecord->SetFrame(value);
        break;
    case 2:
        break;
    }

    ChangeExpression__19RPSysKokeshiManagerFP10RPGrpModel13RFLExpression(
        pGlove->mpModels[0], pGlove->mpExpressions[(s32)value]);
}

// Extern Functions
extern "C" u8
GetExpression__19RPSysKokeshiManagerFP10RPGrpModel(void* pModel);

/**
 * @brief Sets the expression index on the active models
 */
extern "C" void fn_802E4538(RPBoxGlove* pGlove, u16 frame) {
    pGlove->mpModels[1]->mpRecord->SetIndex(frame);

    switch (pGlove->mType) {
    case 0:
    case 1:
        pGlove->mpModels[2]->mpRecord->SetIndex(frame);
        pGlove->mpModels[3]->mpRecord->SetIndex(frame);
        break;
    case 2:
        break;
    }

    pGlove->mpExpressions[frame] =
        GetExpression__19RPSysKokeshiManagerFP10RPGrpModel(pGlove->mpModels[0]);
}

/**
 * @brief Resets the motion state and both hands
 */
extern "C" void fn_802E8698(Unk802E7F04Obj* pObj) {
    pObj->mUnk1C8 = 0;
    pObj->mFlags = 0;

    for (int i = 0; i < 2; i++) {
        pObj->mHands[i].mpPlayer = static_cast<UnkBoxScene*>(lbl_804BF958)
                                       ->mpMgr->mpPlayers[(u8)i];
        PSMTXIdentity(pObj->mHands[i].mMtx);
        pObj->mHands[i].mCamState = pObj->mUnk124[0];
        pObj->mHands[i].mActive = 0;
    }

    pObj->mUnk1B0 = 0.0f;
    pObj->mUnk1A4 = RPUtlDohMath::AXIS_ZP;
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mUnk1C0 = 1.0f;
    pObj->mCurrent = pObj->mParam[0];
}

// Extern Functions
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, const void* pSrc,
                            u32 arg3);

/**
 * @brief Scales the matrix rows by the camera offset
 */
extern "C" void fn_802E42C8(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
// TODO(fork): 94.8% instruction order
extern "C" void fn_802E42C8(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx) {
    RPGrpModel* pModel = pGlove->mpModels[1];
    fn_802E2A84(1, pMtx, pModel->GetWorldMtx((u16)(lbl_804A97A8[9] + 1)), 1);

    nw4r::math::VEC3 axis;
    axis.x = pMtx->_01;
    axis.y = pMtx->_11;
    axis.z = pMtx->_21;

    f32 scale = 2.5f;
    pMtx->_03 = axis.x * scale + pMtx->_03;
    pMtx->_13 = axis.y * scale + pMtx->_13;
    pMtx->_23 = axis.z * scale + pMtx->_23;
}

//! Four-word block copied by fn_802E7B94
/**
 * @brief Copies the active camera state into the glove
 */
extern "C" void fn_802E7B94(Unk802E7F04Obj* pObj) {
    Unk802E7F04State* pState = ((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC;

    if ((s32)pState->mUnk8 != 0) {
        return;
    }

    switch (pState->mUnk0) {
    case 2:
        pObj->mHands[0].mCamState = pObj->mUnk124[0];
        pObj->mHands[1].mCamState = pObj->mUnk154[0];
        break;
    case 3:
        pObj->mHands[0].mCamState = pObj->mUnk124[1];
        pObj->mHands[1].mCamState = pObj->mUnk154[1];
        break;
    case 4:
        pObj->mHands[0].mCamState = pObj->mUnk124[2];
        pObj->mHands[1].mCamState = pObj->mUnk154[2];
        break;
    }

    f32 zero = 0.0f;
    u32 flags = pObj->mFlags;

    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags = flags | 8;
}

// Extern Functions
extern "C" const char* fn_802CA950(const char* pName);
extern u8 lbl_803901D0[];
const char* lbl_803C9178[4] = {
    "box_glove_blue",
    "box_glove_red",
    "box_glove_white",
    "box_glove_gym",
};
const char* lbl_803C9188[25] = {
    "skl_root",
    "chest1",
    "chest2",
    "arm_l1",
    "arm_l2",
    "wrist_l",
    "arm_r1",
    "arm_r2",
    "wrist_r",
    "head",
    "hip",
    "leg_l1",
    "leg_l2",
    "ankle_l",
    "leg_r1",
    "leg_r2",
    "ankle_r",
    "L_fist",
    "L_wrist",
    "R_fist",
    "R_wrist",
    "L_fist",
    "L_finger",
    "R_fist",
    "R_finger",
};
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
const char* lbl_804BE910[2] = {
    "box_glove_L",
    "box_glove_R",
};
const char* lbl_804BE918[2] = {
    "box_mitt_L",
    "box_mitt_R",
};
extern const u16 lbl_804C53D0;
extern const GXColor lbl_804C4FD0;
extern const GXColor lbl_804C4FD4;
extern GXColor lbl_804C5018;

/**
 * @brief Creates the two hand models and their animations
 */
extern "C" void fn_802E5728(RPBoxGlove* pGlove) {
    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();

    if (pGlove->mpBoxer->mUnk14 != 2) {
        const char* pName = fn_802CA950((const char*)lbl_803901D0 + 0x111);
        RPGrpHandle handle = pMgr->CreateData(
            RPGrpModelResManager::Type_ResFile, (void*)pName);

        for (int i = 2; i <= 3; i++) {
            RPGrpModel* pModel = RPGrpModel::Construct(
                handle, lbl_804BE910[i - 2], 3, 0, 0x108);
            pGlove->mpModels[i] = pModel;
            pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 4);

            for (int j = 0; j < 4; j++) {
                pModel->GetModelAnm()->RegistFromResFile(
                    RPGrpModelAnm::Anm_Clr, (u8)j, handle, lbl_803C9178[j]);
            }
        }
    } else {
        const char* pName = fn_802CA950((const char*)lbl_803901D0 + 0x125);
        RPGrpHandle handle = pMgr->CreateData(
            RPGrpModelResManager::Type_ResFile, (void*)pName);

        for (int i = 2; i <= 3; i++) {
            pGlove->mpModels[i] = RPGrpModel::Construct(
                handle, lbl_804BE918[i - 2], 3, 0, 0);
        }
    }

    for (int i = 2; i <= 3; i++) {
        pGlove->mpModels[i]->SetCallback(pGlove);
        pGlove->mpModels[i]->CreateBoundingInfo(1);
        pGlove->mpModels[i]->CreateRecord(lbl_804C53D0);
    }
}

// Extern Functions
extern "C" void fn_801FFE88(void* pObj, s32 arg1);
extern "C" s32 fn_802F5A7C(void* pObj);
extern "C" s32 fn_80304914(void* pObj, u8 arg1);
//! Names of the glove's effects
struct UnkBoxEffectNames {
    const char* mGlove[7][2];  // at 0x0
    const char* mHit[3][8];    // at 0x38
    const char* mHit2[4];      // at 0x98
    const char* mScreen[2][4]; // at 0xA8
};
extern const UnkBoxEffectNames lbl_803C9260;
extern u8 lbl_80390374[];

extern u8* lbl_804BF6B8;
extern "C" void fn_801FFD00(void* pObj);
extern "C" s32 fn_802CAD00(void* pObj, u8 arg);

//! List of the models drawn this frame
struct UnkModelList {
    char unk00[0x4];    // at 0x0
    u16 mCount;         // at 0x4
    RPGrpModel* mModels[1]; // at 0x8

    void Append(RPGrpModel* pModel) {
        mModels[mCount++] = pModel;
    }
};

//! Appends a model to the global model list
static void AppendModel(RPGrpModel* pModel) {
    (*(UnkModelList**)&lbl_804BF6B8)->Append(pModel);
}

//! Writes the world matrix of a model's scene object
static inline void SetModelMtx(RPGrpModel* pModel,
                               const nw4r::math::MTX34* pMtx) {
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
    }
}

/**
 * @brief Advances the glove's models for this frame
 */
extern "C" void fn_802E467C(RPBoxGlove* pGlove) {
    if (fn_802CE2D0(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode) == 0) {
        if (pGlove->mEffectTimer > 0.0f) {
            f32 step = lbl_804BDC30;
            if ((pGlove->mEffectTimer -= step) <= 0.0f) {
                fn_801FFE88(pGlove->mpUnk24, 0);
                pGlove->mEffectTimer = 0.0f;
            }
        }

        s32 mode = 0;
        s32 timer = 0;

        if (fn_802D98BC(pGlove->mpBoxer, 8) != 0 ||
            fn_802D98BC(pGlove->mpBoxer, 0x1D) != 0) {
            mode = 5;
            timer = 1;
        } else if (fn_802D98BC(pGlove->mpBoxer, 0xD) != 0 ||
                   fn_802D98BC(pGlove->mpBoxer, 0x25) != 0) {
            mode = 5;
            f32 r = RPUtlRandom::getF32() * 8.0f;
            timer = (s32)(r + 20.0f);
        }

        if ((u16)timer != 0) {
            fn_801FFE88(pGlove->mpUnk24, mode);
            pGlove->mEffectTimer = (f32)(u16)timer;
        }
        fn_801FFD00(pGlove->mpUnk24);
    }

    lbl_804BF970 = 1;

    pGlove->mpShadow->ResetList();

    for (s32 i = 0; i <= 1; i++) {
        pGlove->mpShadow->AddModel(pGlove->mpModels[i], 1.0f);
    }

    pGlove->mpModels[1]->SetCallback(pGlove);
    SetModelMtx(pGlove->mpModels[1], &pGlove->mpBoxer->mMtx);
    pGlove->mpModels[1]->SetCallbackJointIndex(lbl_804A97A8[0]);
    pGlove->mpModels[1]->Calc();
    AppendModel(pGlove->mpModels[1]);

    u16 index = lbl_804A97A8[9] + 1;
    SetModelMtx(pGlove->mpModels[0],
                pGlove->mpModels[1]->GetWorldMtx(index));
    pGlove->mpModels[0]->Calc();
    AppendModel(pGlove->mpModels[0]);

    switch (pGlove->mType) {
    case 0:
    case 1: {
        for (s32 i = 2; i <= 3; i++) {
            nw4r::math::MTX34 mtx = *pGlove->mpModels[1]->GetWorldMtx(
                lbl_804A97A8[i == 2 ? 5 : 8]);
            SetModelMtx(pGlove->mpModels[i], &mtx);
            pGlove->mpModels[i]->SetBaseScale(1.0f);
            pGlove->mpModels[i]->Calc();
            pGlove->mpShadow->AddModel(pGlove->mpModels[i], 1.0f);
            AppendModel(pGlove->mpModels[i]);
        }
        break;
    }
    case 2: {
        for (s32 i = 4; i <= 5; i++) {
            nw4r::math::MTX34 mtx = *pGlove->mpModels[1]->GetWorldMtx(
                lbl_804A97A8[i == 4 ? 5 : 8]);
            SetModelMtx(pGlove->mpModels[i], &mtx);
            pGlove->mpModels[i]->Calc();
            pGlove->mpShadow->AddModel(pGlove->mpModels[i], 1.0f);
            AppendModel(pGlove->mpModels[i]);
        }
        break;
    }
    }

    if (fn_802CAD00(lbl_804BF958, pGlove->mpBoxer->mNo) != 0) {
        pGlove->mpShadow->SHORT_0x70 |= 0x10;
    } else {
        pGlove->mpShadow->SHORT_0x70 &= ~0x10;
    }
}

extern "C" void fn_802E32DC(RPBoxGlove* pGlove);

//! Tells whether an action is on its first frame
static inline bool IsActionStart(const UnkBoxAction* pAction) {
    bool start = false;
    if (pAction->mStep == 1 && 0.0f == pAction->mTimer) {
        start = true;
    }
    return start;
}

/**
 * @brief Advances the glove's animations
 */
// TODO(fork): 95.3% register allocation, and retail converts the blend length
// and the team check differently
extern "C" void fn_802E4BDC(RPBoxGlove* pGlove) {
    const UnkBoxTables& tables = lbl_80390128;

    pGlove->mUnk48 = 0;

    switch (pGlove->mType) {
    case 0: {
        UnkBoxer* pBoxer = pGlove->mpBoxer;
        pGlove->mUnk48 = pBoxer->mNo != 0;

        if (pBoxer->mLook.mFlags & 0x20) {
            pGlove->mUnk48 = fn_802F5A7C(pBoxer->mpUnkB4);
        } else {
            s32 r = fn_80304914(
                static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpUnk438,
                pGlove->mUnk28);
            if (r != 0 || (pGlove->mpBoxer->mLook.mFlags & 0x400)) {
                pGlove->mUnk48 = 4;
            }
        }
        break;
    }
    case 1:
        break;
    }

    lbl_804BF970 = 0;
    RPGrpModel* pModel = pGlove->mpModels[1];

    if (pModel != NULL) {
        UnkBoxAction* pAction = pGlove->mpBoxer->mpAction;

        if (IsActionStart(pAction)) {
            s32 flags = 0;
            s32 timer = 0xC;
            s32 id = -1;

            switch (pAction->mKind) {
            case 1:
            case 2:
                flags |= 2;
                id = 2;
                break;
            case 3:
                id = 1;
                break;
            case 11:
                id = 3;
                break;
            case 5:
                id = 0;
                break;
            case 6:
                id = lbl_80390128.mHitAnm[pGlove->mpBoxer->mpUnk104->mKind];
                timer = 0x14;
                break;
            case 7:
                id = tables.mDodgeAnm[pGlove->mpBoxer->mpUnk100->mKind];
                timer = 0x14;
                break;
            case 8: {
                u32 n = pGlove->mpBoxer->mUnk3D4;
                u16 f = pGlove->mpBoxer->mLook.mFlags;

                flags |= 1;
                timer = 8;
                id = lbl_80390128.mPunchAnm[pGlove->mpBoxer->mpArms[n]->mUnk2F4]
                                           [((f >> 6) & 1) ^ 1][n];
                break;
            }
            case 9:
                id = 3;
                if (pGlove->mpBoxer->mUnk14 == 2) {
                    id = 6;
                }
                timer = 0x14;
                break;
            case 10:
                id = 4;
                break;
            case 12:
            case 13:
                id = -1;
                break;
            }

            if (id != -1) {
                s32 prev = pGlove->mAnmIndex;

                pGlove->mAnmFlags = flags;
                pGlove->mPrevAnmIndex = prev;
                pGlove->mAnmIndex = id;

                pModel->GetModelAnm()->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr,
                                                      1, 0);
                pModel->GetModelAnm()->SetBlendAnm(RPGrpModelAnm::Anm_Chr, 0,
                                                   pGlove->mAnmIndex);

                s32 prev2 = pGlove->mPrevAnmIndex;
                if (pGlove->mAnmIndex == prev2 || prev2 == -1) {
                    pGlove->mPrevAnmIndex = -1;
                    pGlove->mBlendFrame = -1.0f;
                } else {
                    pModel->GetModelAnm()->SetBlendAnm(RPGrpModelAnm::Anm_Chr,
                                                       1, prev2);
                    pGlove->mPrevAnmFrame = pModel->GetModelAnm()->GetFrame(
                        RPGrpModelAnm::Anm_Chr, prev2);
                    pGlove->mBlendFrame = 0.0f;
                    pGlove->mBlendLength = timer;
                }

                pGlove->mpBoxer->mpAction->mNumFrames =
                    pModel->GetModelAnm()->GetNumFrame(RPGrpModelAnm::Anm_Chr,
                                                       pGlove->mAnmIndex);
            }
        } else if (pAction->mStep == 2) {
            pGlove->mPrevAnmIndex = -1;
            pGlove->mAnmIndex = -1;
        }

        {
            f32 weight = 1.0f;

            if (pGlove->mBlendFrame != -1.0f) {
                pGlove->mBlendFrame += 1.0f;

                f32 limit = pGlove->mBlendLength;
                if (pGlove->mBlendFrame >= limit) {
                    pGlove->mBlendFrame = -1.0f;
                    pGlove->mBlendLength = 0;
                } else {
                    weight = pGlove->mBlendFrame / pGlove->mBlendLength;
                }
            }

            if (pGlove->mAnmIndex != -1) {
                pModel->GetModelAnm()->SetFrame(
                    RPGrpModelAnm::Anm_Chr, pGlove->mAnmIndex,
                    pGlove->mpBoxer->mpAction->mFrame);
            }
            if (pGlove->mPrevAnmIndex != -1) {
                pModel->GetModelAnm()->SetFrame(
                    RPGrpModelAnm::Anm_Chr, pGlove->mPrevAnmIndex,
                    pGlove->mPrevAnmFrame + pGlove->mBlendFrame);
            }

            pModel->GetModelAnm()->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 0,
                                                  weight, 0);
            pModel->GetModelAnm()->SetBlendWeight(RPGrpModelAnm::Anm_Chr, 1,
                                                  1.0f - weight, 0);

            pModel->SetCallbackJointIndex(lbl_804A97A8[0]);
            pModel->SetCallback(pGlove);

            SetModelMtx(pModel, &pGlove->mpBoxer->mMtx);
            pModel->Calc();
            fn_802E32DC(pGlove);
        }
    }

    switch (pGlove->mType) {
    case 0: {
        UnkBoxer* pBoxer = pGlove->mpBoxer;
        f32 damage = pBoxer->mpCondition->mDamage;
        f32 ratio = -damage * (damage - 2.0f);
        f32 frame = Lerp(0.0f, 1.0f, ratio);
        bool special = ((pBoxer->mLook.mFlags >> 5) & 1) != 0;
        u16 anm;

        if (special) {
            anm = 3;
        } else {
            anm = static_cast<u8>(pBoxer->mNo != 0);
        }

        switch (pGlove->mUnk48) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (special) {
                frame = fn_802F5A7C(pBoxer->mpUnkB4);
            }
            break;
        case 4:
            anm = 2;
            break;
        }

        for (s32 i = 2; i <= 3; i++) {
            if (pGlove->mpModels[i] != NULL) {
                for (s32 j = 0; j < 4; j++) {
                    pGlove->mpModels[i]->GetModelAnm()->Cancel(
                        RPGrpModelAnm::Anm_Clr,
                        static_cast<u8>(j));
                }
                pGlove->mpModels[i]->GetModelAnm()->Start(
                    RPGrpModelAnm::Anm_Clr, anm, 0.0f);
                pGlove->mpModels[i]->GetModelAnm()->SetFrame(
                    RPGrpModelAnm::Anm_Clr, anm, frame);
            }
        }
        break;
    }
    case 1:
        break;
    }
}

//! Four-byte color
struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};

extern "C" void fn_80304A5C(void* pObj, u32 arg1, void* pArg2);
extern "C" s32 fn_80304930(void* pObj, u32 arg1);
extern "C" void fn_801FFE90(void* pObj, void* pArg1);

/**
 * @brief Prepares the glove for a new round
 */
extern "C" void fn_802E51F8(RPBoxGlove* pGlove) {
    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathShadowTexture()
        ->SetTexture(pGlove->mpShadow);

    pGlove->mAnmIndex = pGlove->mPrevAnmIndex = -1;
    pGlove->mBlendFrame = -1.0f;
    pGlove->mBlendLength = 0;
    pGlove->mPrevAnmFrame = 0.0f;
    pGlove->mAnmFlags = 0;

    UnkBoxer* pBoxer = pGlove->mpBoxer;
    s32 flag = pBoxer->mUnk14 != 2;

    if (flag) {
        if (pBoxer->mLook.mUnk1C != 0) {
            pGlove->mUnk28 = fn_802F5A7C(pBoxer->mpUnkB4);
        } else {
            pGlove->mUnk28 = 4;
        }
    } else {
        pGlove->mUnk28 = 5;
    }

    fn_80304A5C(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpUnk438,
                pGlove->mUnk28, pGlove->mpModels);
    if (fn_80304930(
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpUnk438,
            pGlove->mUnk28) != 0) {
        UnkBoxerLook look = pGlove->mpBoxer->mLook;
        look.mFlags |= 0x40;
        pGlove->mpBoxer->mLook = look;
    }

    fn_801FFE90(pGlove->mpUnk24, pGlove->mpModels[0]);

    for (s32 i = 0; i < 25; i++) {
        switch (i) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        case 15: case 16:
            lbl_804A97A8[i] =
                pGlove->mpModels[1]->GetJointIndex(lbl_803C9188[i]);
            break;
        case 17: case 18:
            if (flag != 0) {
                lbl_804A97A8[i] =
                    pGlove->mpModels[2]->GetJointIndex(lbl_803C9188[i]);
            }
            break;
        case 19: case 20:
            if (flag != 0) {
                lbl_804A97A8[i] =
                    pGlove->mpModels[3]->GetJointIndex(lbl_803C9188[i]);
            }
            break;
        case 21: case 22:
            if (flag == 0) {
                lbl_804A97A8[i] =
                    pGlove->mpModels[2]->GetJointIndex(lbl_803C9188[i]);
            }
            break;
        case 23: case 24:
            if (flag == 0) {
                lbl_804A97A8[i] =
                    pGlove->mpModels[3]->GetJointIndex(lbl_803C9188[i]);
            }
            break;
        }
    }

    pGlove->mpModels[0]->SetDrawScene(0);
    pGlove->mpModels[1]->SetDrawScene(0);
    pGlove->mpModels[2]->SetDrawScene(0);
    pGlove->mpModels[3]->SetDrawScene(0);
    pGlove->mpModels[4]->SetDrawScene(0);
    pGlove->mpModels[5]->SetDrawScene(0);

    if (flag) {
        pGlove->mType = 0;
    } else if (static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk00 == 2) {
        pGlove->mType = 1;
    } else {
        pGlove->mType = 2;
    }

    for (s32 i = 0; i < 6; i++) {
        if (pGlove->mpModels[i] != NULL) {
            pGlove->mpModels[i]->unk3 = 13;
            pGlove->mpModels[i]->unk4 = 12;
        }
    }

    for (s32 i = 0; i < 30; i++) {
        pGlove->mpModels[1]->GetModelAnm()->Cancel(RPGrpModelAnm::Anm_Chr, i);
    }

    pGlove->mpModels[1]->mpRecord->Clear();
    for (s32 i = 2; i <= 3; i++) {
        pGlove->mpModels[i]->mpRecord->Clear();
    }

    PSMTXIdentity(pGlove->mMtx);
    pGlove->mEffectTimer = 0.0f;
    fn_801FFE88(pGlove->mpUnk24, 0);

    u16 count = lbl_804C53D0;
    for (s32 i = 0; i < count; i++) {
        pGlove->mpExpressions[i] = 0;
    }

    if ((pGlove->mpBoxer->mLook.mFlags & 0x20) == 0) {
        GXColor color = lbl_804C4FD0;
        pGlove->mColor = color;
    } else {
        GXColor color = lbl_804C4FD4;
        pGlove->mColor = color;
    }
}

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

    s32 request = pTrail->mState.mUnk314C;
    pTrail->mState.mUnk315C = pTrail->mState.mUnk3158;
    if (request != -1) {
        if (request != pTrail->mState.mUnk3148) {
            pTrail->mState.mUnk3150 = pTrail->mState.mUnk3148;
            pTrail->mState.mUnk3148 = request;
        }
        pTrail->mState.mUnk314C = -1;
    }

    if (pTrail->mState.mUnk3148 != pTrail->mState.mUnk3150) {
        pTrail->mState.mUnk3154 = pTrail->mState.mUnk3150;
        pTrail->mState.mUnk315C = 0.0f;
        pTrail->mState.mUnk3158 = 0.0f;
        pTrail->mState.mUnk3160 = 0;
    } else {
        pTrail->mState.mUnk3158 += 1.0f;
    }
    pTrail->mState.mUnk3150 = pTrail->mState.mUnk3148;

    switch (pTrail->mState.mUnk3148) {
    case 0:
        if (hit) {
            pTrail->mState.mUnk68 = 160;
            pTrail->mState.mUnk6A = 0;
            pTrail->mState.mUnk314C = 1;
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
        } else if (pTrail->mpBoxer->mUnk74 == 5) {
            if (!pTrail->mState.mUnk6C) {
                pTrail->mState.mUnk314C = 2;
            }
        } else if (!(pTrail->mpBoxer->mUnk74 != 1 &&
                     pTrail->mpBoxer->mUnk74 != 2)) {
            if (ratio > 0.3f) {
                if (pTrail->mState.mUnk68 != 0) {
                    pTrail->mState.mUnk68--;
                }
                if (pTrail->mState.mUnk68 == 0 && !pTrail->mState.mUnk6C) {
                    stop = TRUE;
                }
            }
        } else if (pTrail->mpBoxer->mUnk74 != 4) {
            stop = TRUE;
        }
        break;

    case 2:
        if (static_cast<u32>(pTrail->mState.mUnk3158) != 0) {
            if (static_cast<u32>(pTrail->mState.mUnk3158) == 80) {
                low = TRUE;
            } else if (static_cast<u32>(pTrail->mState.mUnk3158) > 80 &&
                       !pTrail->mState.mUnk6C) {
                pTrail->mState.mUnk314C = 0;
            }
        }
        if (pTrail->mpBoxer->mUnk74 != 1 && pTrail->mpBoxer->mUnk74 != 5) {
            stop = TRUE;
        }
        break;
    }

    if (stop) {
        pTrail->mState.mUnk314C = 0;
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

            if (pTrail->mState.mUnk3148 == 0) {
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

// TODO(fork): 91.1% retail loads the effect name table base earlier
extern "C" void fn_802E6178(UnkBoxTrail* pTrail, UnkTrailSample* pSample) {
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
                    s32 index = pSample->mBone[i];
                    RPSysEffect effect(lbl_803C9260.mHit[type][index], 0, 0);

                    effect.create();
                    effect.setMtx(*pMtxSrc);
                    effect.update();

                    if (index == 2) {
                        RPSysEffect effect2(lbl_803C9260.mHit2[index], 0, 0);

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
            u8* pEntry =
                *(u8**)((u8*)lbl_804BF958 + (u32)(u8)index * 4 + 0xB8);
            s32 n = *(s32*)*(u8**)((u8*)lbl_804BF958 + 0xA0);
            s32 tv = EGG::Screen::GetTVMode();
            RPSysEffect effect(lbl_803C9260.mScreen[n != 3][tv],
                               *(u8*)(pEntry + 1), 0);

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
// TODO(fork): 93.5% scheduling of the unrolled clearing loop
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

    ClearAhead(pTrail, index, lbl_804C53D0);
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
// TODO(fork): 98.5% registers, the table base retail shares between the rodata
// tables, and one bool conversion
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
        pTrail->mpBoxer->mUnk74 == 1 || pTrail->mpBoxer->mUnk74 == 6;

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
                        (pTrail->mpBoxer->mLook.mFlags >> 5) & 1);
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
    pTrail->mState.mUnk3154 = -1;
    pTrail->mState.mUnk3150 = -1;
    pTrail->mState.mUnk315C = 0.0f;
    pTrail->mState.mUnk3158 = 0.0f;
    pTrail->mState.mUnk3160 = 0;
    pTrail->mState.mUnk314C = 0;
    pTrail->mState.mUnk3148 = 0;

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

//! Frame count of the scene's state // fabricated
static inline s32 GetSceneFrame() {
    return ((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8;
}

/**
 * @brief Blends from the first parameter set to the second over time
 */

extern "C" void fn_802E810C(Unk802E7F04Obj* pObj) {
    s32 frame = GetSceneFrame();

    if (frame < pObj->mStartFrame) {
        (void)RangeRatio(frame, 0.0f, pObj->mStartFrame);
    } else if (frame <= pObj->mStartFrame + pObj->mBlendFrames) {
        f32 ratio = RangeRatio(frame, pObj->mStartFrame,
                               pObj->mStartFrame + pObj->mBlendFrames);

        if (frame == pObj->mStartFrame) {
            pObj->mFlags |= 4;
        }
        if (ratio >= 0.9f) {
            pObj->mFlags |= 2;
        }

        pObj->mCurrent.mUnk0C = Lerp(pObj->mParam[1].mUnk0C,
                                     pObj->mParam[0].mUnk0C, ratio);
        pObj->mBlend.x = ratio * ratio;
    } else {
        pObj->mFlags |= 1;
    }

    fn_802E7CCC(pObj);
}

// Extern Functions
extern "C" void fn_802E8F4C(nw4r::math::MTX34* pMtx, f32 value, u32 arg1,
                            u32* pArg2, u32* pArg3);

/**
 * @brief Advances the glove's shadow blend timer
 */
void Unk802E9604Cam::Update() {
    switch (mUnk178) {
    case 0:
        break;
    case 1:
        if (!mUnk218) {
            mCameraType = ECameraType_Anm;

            f32 step = lbl_804BDC30;
            mUnk20C += step;

            if (mUnk20C >= mUnk210) {
                mUnk178 = 0;
                mUnk20C = mUnk210;
                mUnk208 = 1.0f;
            } else {
                mUnk208 = mUnk20C / mUnk210;
            }

            nw4r::math::MTX34 mtx;
            fn_802E8F4C(&mtx, mUnk208, mUnk17C, &mUnk180, &mUnk1C4);
            PSMTXCopy(mtx, mAnmViewMtx);
        }
        break;
    }

    mUnk218 = false;
    CalcMatrix();
}

// Extern Functions
extern "C" u8* fn_801FFE98(u8* pObj);

/**
 * @brief Creates the glove of a boxer
 */
// TODO(fork): 91.8% scheduling: retail schedules the two blur radius copies
// across each other
RPBoxGlove::RPBoxGlove(UnkBoxer* pBoxer)
    : mpBoxer(pBoxer),
      mpUnk24(NULL),
      mUnk28(0),
      mpExpressions(NULL),
      mColor(lbl_804C5018) {
    mpModels[0] = NULL;
    mpModels[1] = NULL;
    mpModels[2] = NULL;
    mpModels[3] = NULL;
    mpModels[4] = NULL;
    mpModels[5] = NULL;

    mpShadow = new RPGrpShadowTexture(0xC8, 1, 6);
    mpShadow->InitList();
    mpShadow->SetLightDir(nw4r::math::VEC3(0.0f, -1.0f, 0.0f));
    mpShadow->SHORT_0x70 |= 2;
    mpShadow->mUnk74 = 1.5f;
    RPGrpShadowTexture* pShadow = mpShadow;
    pShadow->SetBlurRadius(0, 0.5f);
    pShadow->SetBlurRadius(1, 2.0f);

    u8* pEffect = static_cast<u8*>(::operator new(0x14));
    if (pEffect != NULL) {
        pEffect = fn_801FFE98(pEffect);
    }
    mpUnk24 = pEffect;
    mpExpressions = new u8[lbl_804C53D0];
}

// Extern Functions

//! Easing curves of the glove fade
static RPBoxCurve sFadeCurve0(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sFadeCurve1(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sFadeCurve2(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);

//! Three-component vector (temporary)
struct UnkVec3T {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Constructor
 */
Unk802E9604Cam::Unk802E9604Cam() : mpUnk214(NULL), mUnk21C(45.0f) {}

//! Index of the first joint of one arm // fabricated
static inline s32 GetArmTop(s32 i) {
    return i * 3 + 3;
}

//! Copies the three joint matrices of one arm // fabricated
static inline void SetArmMtx(RPBoxGlove* pGlove, UnkBoxArm* pArm, s32 i) {
    s32 base = i * 3;

    nw4r::math::MTX34 armMtx2;
    nw4r::math::MTX34 armMtx1;
    nw4r::math::MTX34 armMtx0;

    fn_802E2A84(lbl_80390128.mResIdx[base + 5], &armMtx0, &pArm->mMtx, 0);
    PSMTXCopy(armMtx0, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[base + 5]));

    fn_802E2A84(lbl_80390128.mResIdx[GetArmTop(i)], &armMtx1, &pArm->mUnk644, 0);
    PSMTXCopy(armMtx1, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[GetArmTop(i)]));

    fn_802E2A84(lbl_80390128.mResIdx[base + 4], &armMtx2, &pArm->mUnk5A8, 0);
    PSMTXCopy(armMtx2, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[base + 4]));
}

//! Copies the three joint matrices of one leg // fabricated
static inline void SetLegMtx(RPBoxGlove* pGlove, UnkBoxer* pBoxer, s32 i) {
    UnkBoxLeg* pLeg = pBoxer->mpLegs[i];
    s32 base = i * 3;

    nw4r::math::MTX34 legMtx2;
    nw4r::math::MTX34 legMtx1;
    nw4r::math::MTX34 legMtx0;

    fn_802E2A84(lbl_80390128.mResIdx[base + 11], &legMtx0, &pLeg->mUnk2C4, 0);
    PSMTXCopy(legMtx0, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[base + 11]));

    fn_802E2A84(lbl_80390128.mResIdx[base + 12], &legMtx1, &pLeg->mUnk360, 0);
    PSMTXCopy(legMtx1, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[base + 12]));

    fn_802E2A84(lbl_80390128.mResIdx[base + 13], &legMtx2, &pLeg->mMtx, 0);
    PSMTXCopy(legMtx2, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[base + 13]));
}

/**
 * @brief Copies the boxer's joint matrices onto the body model
 */
extern "C" void fn_802E37D8(RPBoxGlove* pGlove) {
    UnkBoxer* pBoxer = pGlove->mpBoxer;

    nw4r::math::MTX34 rootMtx;
    fn_802E2A84(lbl_80390128.mResIdx[0], &rootMtx, &pBoxer->mpRoot->mMtx, 0);
    PSMTXCopy(rootMtx, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[0]));

    nw4r::math::MTX34 torsoMtx0;
    fn_802E2A84(lbl_80390128.mResIdx[1], &torsoMtx0, &pBoxer->mpTorso->mMtx, 0);
    PSMTXCopy(torsoMtx0, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[1]));

    nw4r::math::MTX34 torsoMtx1;
    fn_802E2A84(lbl_80390128.mResIdx[2], &torsoMtx1, &pBoxer->mpTorso->mUnk270, 0);
    PSMTXCopy(torsoMtx1, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[2]));

    nw4r::math::MTX34 torsoMtx2;
    fn_802E2A84(lbl_80390128.mResIdx[10], &torsoMtx2, &pBoxer->mpTorso->mUnk33C, 0);
    PSMTXCopy(torsoMtx2, *pGlove->mpModels[1]->ReferWorldMtx(lbl_804A97A8[10]));

    for (s32 i = 0; i < 2; i++) {
        SetArmMtx(pGlove, pBoxer->mpArms[i], i);
    }

    for (s32 i = 0; i < 2; i++) {
        SetLegMtx(pGlove, pBoxer, i);
    }
}

//! One of the two training mitts
struct UnkBoxMitt {
    nw4r::math::MTX34 mMtx; // at 0x0
    u8 unk30[0x34 - 0x30];  // at 0x30
    Vec mPos;               // at 0x34
    f32 mAngle;             // at 0x40
    u8 mFlag;               // at 0x44
    u8 unk45[0x48 - 0x45];  // at 0x45
};

//! Placement of the pair of mitts
struct UnkBoxMittState {
    Vec mPos;     // at 0x0
    f32 mUnkC;    // at 0xC
    f32 mAngle;   // at 0x10
    f32 mTurn[2]; // at 0x14
};

//! Position and turn the mitts move to
struct UnkBoxMittAim {
    Vec mPos;   // at 0x0
    f32 mAngle; // at 0xC
};

//! The training mitts
struct UnkBoxMitts {
    UnkBoxMitt mMitts[2];          // at 0x0
    f32 mUnk90[8];                 // at 0x90
    UnkBoxMittState mStart;        // at 0xB0
    UnkBoxMittState mMiddle;       // at 0xCC
    UnkBoxMittState mNext;         // at 0xE8
    UnkBoxMittAim mAim0;           // at 0x104
    UnkBoxMittAim mAim1;           // at 0x114
    UnkBoxMittAim mAim2;           // at 0x124
    UnkBoxMittAim mAim3;           // at 0x134
    UnkBoxMittAim mAim4;           // at 0x144
    UnkBoxMittAim mAim5;           // at 0x154
    UnkBoxMittAim mAim6;           // at 0x164
    UnkBoxMittAim mAim7;           // at 0x174
    u16 mUnk184;                   // at 0x184
    u16 mUnk186;                   // at 0x186
    UnkBoxMittState mCurrent;      // at 0x188
    nw4r::math::VEC3 mUnk1A4;      // at 0x1A4
    u8 unk1B0[0x1B4 - 0x1B0];      // at 0x1B0
    Vec mUnk1B4;                   // at 0x1B4
    u8 unk1C0[0x1C4 - 0x1C0];      // at 0x1C0
    u32 mCount;                    // at 0x1C4
    u32 mPrevCount;                // at 0x1C8
    const void* mpVtable;          // at 0x1CC
};

/**
 * @brief Builds the matrices of the training mitts
 */
extern "C" void fn_802E8324(UnkBoxMitts* pMitts) {
    UnkBoxMode* pMode = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode;

    switch (pMode->mUnk00) {
    case 0:
    case 1:
    case 7: {
        bool update = true;

        if (pMode->mUnk04 == 9) {
            if (pMitts->mMitts[0].mFlag != 0 || pMitts->mMitts[1].mFlag != 0) {
                for (s32 i = 0; i < 2; i++) {
                    nw4r::math::MTX34 rot;
                    nw4r::math::MTX34 trans;
                    f32 sign = i == 0 ? -1.0f : 1.0f;

                    if (pMitts->mMitts[i].mFlag != 0) {
                        PSMTXRotRad(rot, 'y',
                                    NW4R_MATH_DEG_TO_RAD(
                                        180.0f * pMitts->mAim0.mAngle +
                                        (i == 1 ? 180.0f : 0.0f)));
                        PSMTXTrans(trans, pMitts->mAim0.mPos.x, pMitts->mAim0.mPos.y,
                                   sign * pMitts->mAim0.mPos.z);
                    } else {
                        PSMTXRotRad(rot, 'y',
                                    NW4R_MATH_DEG_TO_RAD(
                                        180.0f * -pMitts->mAim1.mAngle +
                                        180.0f * (i == 0 ? 0.0f : 1.0f)));
                        PSMTXTrans(trans, pMitts->mAim1.mPos.x * sign,
                                   pMitts->mAim1.mPos.y, pMitts->mAim1.mPos.z * sign);
                    }

                    PSMTXConcat(trans, rot, pMitts->mMitts[i].mMtx);
                }

                update = false;
            } else {
                update = true;
                pMitts->mCurrent = pMitts->mNext;
                pMitts->mUnk1B4.x = 0.0f;
                pMitts->mUnk1B4.y = 0.0f;
                pMitts->mUnk1B4.z = 0.0f;
            }
        }

        if (update) {
            nw4r::math::MTX34 baseRot;
            PSMTXRotRad(baseRot, 'y',
                        NW4R_MATH_DEG_TO_RAD(180.0f * pMitts->mCurrent.mAngle));
            PSMTXMultVec(baseRot, RPUtlDohMath::AXIS_ZP, pMitts->mUnk1A4);

            for (s32 i = 0; i < 2; i++) {
                nw4r::math::MTX34 local;
                PSMTXTrans(pMitts->mMitts[i].mMtx, 0.0f, 0.0f,
                           lbl_804BE920[i] * pMitts->mCurrent.mUnkC);
                PSMTXRotRad(local, 'y',
                            NW4R_MATH_DEG_TO_RAD(180.0f *
                                                 pMitts->mCurrent.mTurn[i]));
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &pMitts->mMitts[i].mMtx, &local);
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &baseRot, &pMitts->mMitts[i].mMtx);
                PSMTXTrans(local, pMitts->mCurrent.mPos.x,
                           pMitts->mCurrent.mPos.y, pMitts->mCurrent.mPos.z);
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &local, &pMitts->mMitts[i].mMtx);
            }
        }
        break;
    }
    case 2:
    case 3:
    case 4:
        for (s32 i = 0; i < 2; i++) {
            nw4r::math::MTX34 rot;
            nw4r::math::MTX34 trans;
            PSMTXRotRad(rot, 'y',
                        NW4R_MATH_DEG_TO_RAD(180.0f * pMitts->mMitts[i].mAngle));
            PSMTXTrans(trans, pMitts->mMitts[i].mPos.x,
                       pMitts->mMitts[i].mPos.y, pMitts->mMitts[i].mPos.z);
            PSMTXConcat(trans, rot, pMitts->mMitts[i].mMtx);
        }
        break;
    }

    pMitts->mPrevCount = pMitts->mCount;
    pMitts->mCount = 0;
}

//! A camera placement, in one of three forms
struct UnkViewSpec {
    s32 mType;                 // at 0x0
    Vec mTarget;               // at 0x4
    Vec mPos;                  // at 0x10
    u8 unk1C[0x28 - 0x1C];     // at 0x1C
    Vec mCenter;               // at 0x28
    nw4r::math::VEC3 mAngle;   // at 0x34
    f32 mDistance;             // at 0x40
};

/**
 * @brief Blends the view matrices of two camera placements
 */
// TODO(fork): 95.4% the easing curves are static objects of retail's unit, so
// their address is not hoisted here; 0x10 more stack
extern "C" void fn_802E8F4C(nw4r::math::MTX34* pMtx, f32 t, u32 mode,
                            u32* pFrom, u32* pTo) {
    const UnkViewSpec* pSpecs[2] = {
        reinterpret_cast<const UnkViewSpec*>(pFrom),
        reinterpret_cast<const UnkViewSpec*>(pTo)};
    nw4r::math::MTX34 mtx[2];

    for (s32 i = 0; i < 2; i++) {
        RPGrpCamera camera;

        switch (pSpecs[i]->mType) {
        case 0: {
            camera.mCameraType = RPGrpCamera::ECameraType_LookAt;

            nw4r::math::VEC3 pos = pSpecs[i]->mPos;
            camera.mPosition = pos;

            nw4r::math::VEC3 target = pSpecs[i]->mTarget;
            camera.mTarget = target;

            camera.mUp.x = 0.0f;
            camera.mUp.y = 1.0f;
            camera.mUp.z = 0.0f;
            break;
        }
        case 1: {
            camera.mCameraType = RPGrpCamera::ECameraType_Orbit;

            nw4r::math::VEC3 center = pSpecs[i]->mCenter;
            camera.mTarget = center;

            camera.mRotation = nw4r::math::VEC3(pSpecs[i]->mAngle.x,
                                                pSpecs[i]->mAngle.y,
                                                pSpecs[i]->mAngle.z);
            camera.mDistance = pSpecs[i]->mDistance;
            break;
        }
        case 2:
            camera.Identity();
            break;
        }

        camera.CalcMatrix();
        PSMTXCopy(camera.mViewMtx, mtx[i]);
    }

    switch (mode) {
    case 0:
        break;
    case 1:
        t = sFadeCurve0.Eval(t);
        break;
    case 2:
        t = sFadeCurve1.Eval(t);
        break;
    case 3:
        t = sFadeCurve2.Eval(t);
        break;
    }

    if (t <= 0.0f) {
        PSMTXCopy(mtx[0], *pMtx);
    } else if (t >= 1.0f) {
        PSMTXCopy(mtx[1], *pMtx);
    } else {
        nw4r::math::QUAT from;
        nw4r::math::QUAT to;
        nw4r::math::QUAT blend;
        nw4r::math::VEC3 pos;

        pos.z = (1.0f - t) * mtx[0]._23 + t * mtx[1]._23;
        pos.y = (1.0f - t) * mtx[0]._13 + t * mtx[1]._13;
        pos.x = (1.0f - t) * mtx[0]._03 + t * mtx[1]._03;

        C_QUATMtx(from, mtx[0]);
        C_QUATMtx(to, mtx[1]);
        C_QUATSlerp(from, to, blend, t);
        PSMTXQuat(*pMtx, blend);

        pMtx->_03 = pos.x;
        pMtx->_13 = pos.y;
        pMtx->_23 = pos.z;
    }
}

extern u32 lbl_803C9330[];

/**
 * @brief Constructs the training mitts
 */
// TODO(fork): 99.6% only the offsets into the unit's rodata differ
extern "C" UnkBoxMitts* fn_802E87F4(UnkBoxMitts* pMitts) {
    Vec zero0 = {0.0f, 0.0f, 0.0f};
    Vec zero1 = {0.0f, 0.0f, 0.0f};

    pMitts->mpVtable = lbl_803C9330;
    pMitts->mUnk90[0] = -0.5f;
    pMitts->mUnk90[1] = 0.005f;
    pMitts->mUnk90[2] = -0.1f;
    pMitts->mUnk90[3] = 0.1f;
    pMitts->mUnk90[4] = 16.0f;
    pMitts->mUnk90[5] = 0.01f;
    pMitts->mUnk90[6] = 0.01f;
    pMitts->mUnk90[7] = 0.01f;

    UnkBoxMittState start = {{0.0f, 0.0f, 0.0f}, 10.0f, 0.0f, {1.0f, 0.0f}};
    start.mPos = zero0;
    pMitts->mStart = start;

    UnkBoxMittState middle = {{0.0f, 0.0f, 0.0f}, 32.0f, -0.25f, {1.0f, 0.0f}};
    middle.mPos = zero1;
    pMitts->mMiddle = middle;

    Vec nextPos = {0.0f, 0.0f, -6.0f};
    UnkBoxMittState next = {{0.0f, 0.0f, 0.0f}, 10.0f, -0.5f, {0.6f, 0.4f}};
    next.mPos = nextPos;
    pMitts->mNext = next;

    UnkBoxMittAim aim0 = {{0.0f, 0.0f, -4.0f}, 0.0f};
    pMitts->mAim0 = aim0;

    UnkBoxMittAim aim1 = {{19.0f, 0.0f, -19.0f}, -0.9f};
    pMitts->mAim1 = aim1;

    UnkBoxMittAim aim2 = {{75.0f, 4.0f, -45.0f}, 1.0f};
    pMitts->mAim2 = aim2;

    UnkBoxMittAim aim5 = {{75.0f, 4.0f, -65.0f}, 0.0f};
    pMitts->mAim5 = aim5;

    UnkBoxMittAim aim3 = {{-85.0f, 0.0f, -30.0f}, 1.0f};
    pMitts->mAim3 = aim3;

    UnkBoxMittAim aim6 = {{-85.0f, 0.0f, -70.0f}, 0.0f};
    pMitts->mAim6 = aim6;

    UnkBoxMittAim aim4 = {{0.0f, 0.0f, 0.0f}, 1.0f};
    pMitts->mAim4 = aim4;

    UnkBoxMittAim aim7 = {{-16.0f, 0.0f, -45.0f}, 0.13f};
    pMitts->mAim7 = aim7;

    pMitts->mUnk184 = 250;
    pMitts->mUnk186 = 60;

    return pMitts;
}

//! Reads one joint of the body model into the boxer's space
static inline void ReadJointMtx(RPBoxGlove* pGlove, s32 index,
                                nw4r::math::MTX34& rMtx) {
    if (index == 0) {
        if (pGlove->mAnmFlags & 1) {
            PSMTXCopy(pGlove->mMtx, rMtx);
        } else {
            fn_802E2A84(0, &rMtx, &pGlove->mMtx, 1);
        }
    } else {
        fn_802E2A84(lbl_80390128.mResIdx[index], &rMtx,
                    pGlove->mpModels[1]->GetWorldMtx(lbl_804A97A8[index]), 1);
    }
}

/**
 * @brief Copies the body model's joint matrices back into the boxer
 */
// TODO(fork): 95.9% registers in the two loops
extern "C" void fn_802E32DC(RPBoxGlove* pGlove) {
    nw4r::math::MTX34 mtx;

    ReadJointMtx(pGlove, 0, mtx);
    PSMTXCopy(mtx, pGlove->mpBoxer->mpRoot->mUnkD4);
    ReadJointMtx(pGlove, 9, mtx);
    PSMTXCopy(mtx, pGlove->mpBoxer->mpHead->mUnk64);
    ReadJointMtx(pGlove, 1, mtx);
    PSMTXCopy(mtx, pGlove->mpBoxer->mpTorso->mUnk64);
    ReadJointMtx(pGlove, 2, mtx);
    PSMTXCopy(mtx, pGlove->mpBoxer->mpTorso->mUnk20C);
    ReadJointMtx(pGlove, 10, mtx);
    PSMTXCopy(mtx, pGlove->mpBoxer->mpTorso->mUnk2D8);

    for (s32 i = 0; i < 2; i++) {
        UnkBoxArm* pArm = pGlove->mpBoxer->mpArms[i];
        s32 j = i * 3;

        ReadJointMtx(pGlove, j + 5, mtx);
        PSMTXCopy(mtx, pArm->mUnk64);
        ReadJointMtx(pGlove, j + 3, mtx);
        PSMTXCopy(mtx, pArm->mUnk5E0);
        ReadJointMtx(pGlove, j + 4, mtx);
        PSMTXCopy(mtx, pArm->mUnk544);
    }

    for (s32 i = 0; i < 2; i++) {
        s32 j = i * 3;
        UnkBoxLeg* pLeg = pGlove->mpBoxer->mpLegs[i];

        ReadJointMtx(pGlove, j + 11, mtx);
        PSMTXCopy(mtx, pLeg->mUnk260);
        ReadJointMtx(pGlove, j + 12, mtx);
        PSMTXCopy(mtx, pLeg->mUnk2FC);
        ReadJointMtx(pGlove, j + 13, mtx);
        PSMTXCopy(mtx, pLeg->mUnk64);
    }
}
