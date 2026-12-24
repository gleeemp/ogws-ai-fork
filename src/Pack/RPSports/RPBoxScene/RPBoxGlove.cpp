#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

extern "C" s32 fn_802D98BC(void* pObj, s32 id);
extern "C" s32 fn_802CE2D0(void* pObj);
//! Blends two values // fabricated
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    return start * (1.0f - t) + end * t;
}

/**
 * @brief Destroys the glove
 */
RPBoxGlove::~RPBoxGlove() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E58DC() {}

/**
 * @brief Does nothing
 */
void RPBoxGlove::ReferViewMtx(RPGrpModel* /* pModel */) {}

extern "C" void fn_802E2A84(u32 arg0, void* pMtx, const void* pSrc,
                            u32 arg3);

// Extern Data
u16 lbl_804A97A8[28];
extern s32 lbl_804BF970;

//! Lookup tables of the glove
struct UnkBoxTables {
    u32 mResIdx[18];         // at 0x0
    s32 mHitAnm[8];          // at 0x48
    s32 mDodgeAnm[4];        // at 0x68
    s16 mPunchAnm[1][2][2];  // at 0x78
};
extern const UnkBoxTables lbl_80390128;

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

// TODO(fork): 94.25% registers: retail keeps pGlove in r6, the resource in r3 and pMtx in r30
extern "C" void fn_802E4140(const RPBoxGlove* pGlove, s32 index,
                            nw4r::math::MTX34* pMtx) {
    s32 res;
    nw4r::math::VEC3 pos;

    if (pGlove->mType == 0) {
        res = 7;
        if (!index) {
            res = 6;
        }
        fn_802E2A84(res, pMtx,
                    pGlove->mpModels[index + 2]->GetScnObj()->GetMtxPtr(
                        nw4r::g3d::ScnObj::MTX_LOCAL),
                    1);

        const nw4r::math::MTX34* pNode = pGlove->mpModels[index + 2]->GetWorldMtx(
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

extern "C" void fn_802E4270(const RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx) {
    PSMTXCopy(*pGlove->mpModels[1]->GetWorldMtx((u16)(lbl_804A97A8[9] + 1)),
              *pMtx);
}

// Extern Functions
extern "C" f32 fn_802D97B0(void* pObj);

/**
 * @brief Draws the glove's shadow
 */
extern "C" void fn_802E436C(const RPBoxGlove* pGlove) {
    nw4r::math::MTX34 mtx;
    UnkBoxRoot* pRoot = pGlove->mpBoxer->mpRoot;
    f32 y;

    PSMTXScale(mtx, 50.0f, 1.0f, 50.0f);
    y = fn_802D97B0(pGlove->mpBoxer) + 0.05f;
    PSMTXTransApply(mtx, mtx, pRoot->mMtx._03, y, pRoot->mMtx._23);
    pGlove->mpShadow->DrawQuad(mtx, pGlove->mColor);
}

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

    RPSysKokeshiManager::ChangeExpression(
        pGlove->mpModels[0],
        static_cast<RFLExpression>(pGlove->mpExpressions[(s32)value]));
}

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
        RPSysKokeshiManager::GetExpression(pGlove->mpModels[0]);
}

// Extern Functions
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, const void* pSrc,
                            u32 arg3);

extern "C" void fn_802E42C8(const RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx) {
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

const char* lbl_804BE910[2] = {
    "box_glove_L",
    "box_glove_R",
};

const char* lbl_804BE918[2] = {
    "box_mitt_L",
    "box_mitt_R",
};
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

// Extern Functions
extern "C" u8* fn_801FFE98(u8* pObj);

/**
 * @brief Creates the glove of a boxer
 */
// TODO(fork): 96.2% scheduling: the two BlurParam copies get their stack slots
// in the other order and `this` is not reloaded between them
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
    mpShadow->SetBlurRadius(0.5f, 2.0f);

    u8* pEffect = static_cast<u8*>(::operator new(0x14));
    if (pEffect != NULL) {
        pEffect = fn_801FFE98(pEffect);
    }
    mpUnk24 = pEffect;
    mpExpressions = new u8[lbl_804C53D0];
}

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
// TODO(fork): 96.10% registers in the two loops: retail recomputes the middle
// arm index after the model call, addresses the later table loads through the
// strength-reduced index walkers, and computes the leg loop's later indices at
// the loop head; our allocator keeps them in callee-saved registers instead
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
        s32 j = i * 3;
        UnkBoxArm* pArm = pGlove->mpBoxer->mpArms[i];
        s32 k = j + 4;

        ReadJointMtx(pGlove, j + 5, mtx);
        PSMTXCopy(mtx, pArm->mUnk64);
        ReadJointMtx(pGlove, GetArmTop(i), mtx);
        PSMTXCopy(mtx, pArm->mUnk5E0);
        ReadJointMtx(pGlove, k, mtx);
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
