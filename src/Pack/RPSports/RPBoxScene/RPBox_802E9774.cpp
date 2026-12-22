#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>

// Extern Functions
extern "C" void fn_802E2928(void* pObj, u32 id);
extern u32 lbl_804BF620;

//! Virtual interface of the sound handles below
struct UnkSoundHandle {
    virtual void vFn08();
    virtual void vFn0C();
    virtual void vFn10();
    virtual void vFn14();
    virtual void vFn18();
};

//! Overlay for the sound manager's members past the base class
struct RSndAudioMgrEx {
    u8 pad_00[0x924]; // at 0x0
    void* mp924;     // at 0x924
    u8 pad_928[0x4];  // at 0x928
    void* mp92C;     // at 0x92C
};

/**
 * @brief Does nothing
 */
extern "C" void fn_802EBEC8() {}

/**
 * @brief Returns the global at lbl_804BF620
 */
extern "C" u32 fn_802E996C() {
    return lbl_804BF620;
}

/**
 * @brief Stores a value at offset 0x8
 */
extern "C" void fn_802EBEC0(void* pObj, s32 value) {
    static_cast<UnkBoxState*>(pObj)->mUnk08 = value;
}

/**
 * @brief Changes the sound scene
 */
extern "C" void fn_802EC8D4() {
    RPSndAudioMgr::instance()->changeScene();
}

/**
 * @brief Calls fn_802E2928 on the object at 0x6C
 */
extern "C" void fn_802EC8DC(void* pObj) {
    fn_802E2928(static_cast<UnkBoxAudio*>(pObj)->mpUnk6C, 0x8C);
}

/**
 * @brief Updates the sound handle at 0x92C
 */
extern "C" void fn_802EC8E8() {
    void* pSound = ((RSndAudioMgrEx*)RPSndAudioMgr::instance())->mp92C;

    if (pSound == NULL) {
        return;
    }
    if (pSound == NULL) {
        return;
    }

    ((UnkSoundHandle*)pSound)->vFn18();
}

/**
 * @brief Updates the sound handle at 0x924
 */
extern "C" void fn_802EC910() {
    void* pSound = ((RSndAudioMgrEx*)RPSndAudioMgr::instance())->mp924;

    if (pSound == NULL) {
        return;
    }
    if (pSound == NULL) {
        return;
    }

    ((UnkSoundHandle*)pSound)->vFn18();
}
extern "C" void fn_802EBC20(void* pObj, s32 index);

/**
 * @brief Resets both sub-objects
 */
extern "C" void fn_802EBECC(void* pObj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_802EBC20(pObj, i);
    }
}
f32 lbl_804A9904[7];

/**
 * @brief Constructor
 */
RPBoxMainGameObjA0::RPBoxMainGameObjA0() : mState(1), mUnk64(0) {
    for (s32 i = 0; i < 2; i++) {
        mSlots[i].mpCamera = new RPGrpCamera();
        mSlots[i].mpCamera->mCameraType = RPGrpCamera::ECameraType_Anm;
        mSlots[i].mUnk00 = 0.0f;
        mSlots[i].mpUnk0C = NULL;
        mSlots[i].mpRecord = NULL;
        mSlots[i].mpScreen = NULL;
    }
}

// Extern Functions
extern "C" void fn_802EA170(Unk802EB22CCam* pCam);
extern "C" void fn_802E9974(Unk802EB22CCam* pCam);

/**
 * @brief Moves a value a part of the way to another
 */
static inline f32 Blend(f32 from, f32 to, f32 rate) {
    return from * (1.0f - rate) + to * rate;
}

/**
 * @brief Per-frame update of the fight camera
 */
void Unk802EB22CCam::Update() {
    mCameraType = ECameraType_LookAt;

    mUnk40C = 0.0f;
    mUnk414 = 0.0f;

    switch (mUnk224) {
    case 0:
        fn_802EA170(this);
        fn_802E9974(this);
        break;
    case 1:
        break;
    }

    mUnk408 = Blend(mUnk408, mUnk40C, 0.05f);
    mUnk410 = Blend(mUnk410, mUnk414, 0.04f);

    Unk802E9604Cam::Update();
}

// Extern Functions
extern "C" void fn_801C734C(UnkViewValue* pValue, const f32* pTarget,
                            f32 threshold, f32 rateUp, f32 rateDown);
extern "C" void fn_80302A34(UnkBoxRoot* pRoot, nw4r::math::MTX34* pMtx);
// Extern Data
const f32 lbl_80390708[92] = {1.0f, -4.0f, 0.0f, 0.05f, 0.06f, 0.0f, 0.2f, 0.4f, 1.0f, 0.2f, 0.2f, 0.2f, 0.0f, 3.0f, 2.73f, 0.0f, 4.32f, -5.17f, -2.73f, 0.06f, 0.0517f, -0.05f, -0.05f, 0.05f, 24.13f, -10.0f, -4.54f, 0.08f, 0.5f, 0.0f, 0.0f, 0.08f, 0.04f, 4.0f, 0.0f, 0.0f, 3.32f, 0.0f, 0.0f, 0.06f, 0.051f, 0.0f, 0.0f, 0.05f, 18.3f, 0.0f, 0.0f, 0.08f, 0.4f, 0.0f, 0.0f, 0.08f, 0.02f, 4.0f, 0.0f, 0.0f, 2.73f, 0.0f, 0.0f, 0.06f, 0.06f, 0.0f, 0.0f, 0.05f, 30.27f, -5.0f, 5.0f, 0.08f, 0.4f, -0.0f, 0.0f, 0.08f, 0.04f, 4.0f, 0.0f, 0.0f, 4.9f, 0.0f, 0.0f, 0.06f, -0.015f, 0.0f, 0.0f, 0.05f, 24.0f, -2.0f, 4.0f, 0.08f, 0.4f, 0.0f, 0.0f, 0.08f};

extern "C" void fn_802EB834(void* pObj, s32 state);

/**
 * @brief Updates the state of the glove
 */
extern "C" void fn_802EBB34(void* pObj) {
    RPBoxMainGameObjA0* pCam = static_cast<RPBoxMainGameObjA0*>(pObj);
    UnkBoxRecord* pData = static_cast<UnkBoxScene*>(lbl_804BF958)
                              ->mpMgr->mpInfo->mpRecord;

    if (pCam->mUnk38 == 0.0f) {
        fn_802EB834(pObj, 3);
        static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
        pCam->mSlots[0].mpRecord = pData;
        pCam->mSlots[0].mUnk00 = 1.0f;

        UnkBoxMode* pMode =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode;
        s32 state = pMode->mState;

        if (state == 3) {
            pData->RequestState(7);
        } else if (state == 1 || (pMode->mUnk00 == 1 && state == 2)) {
            pData->RequestState(3);
        } else {
            pData->RequestState(4);
        }
    } else if (pData->mState.mState == 0) {
        pCam->mUnk04.mNextState = ERPBoxCamState_Idle;
    }
}

//! Curves of the glove camera
static RPBoxCurve sCameraCurve0(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCameraCurve1(0.0f, 0.0f, 30.0f, 1.0f, 0.0f, 0.0f);
static RPBoxCurve sCameraCurve2(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCameraCurve3(0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
static RPBoxCurve sCameraCurve4(0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 0.0f);

// Extern Data

/**
 * @brief Resets the glove and its two sub-objects to their initial state
 */
extern f32 lbl_804C51A8;
extern "C" void fn_802EC618(RPBoxMainGameObjA0* pThis) {
    for (s32 i = 0; i < 2; i++) {
        pThis->mSlots[i].mUnk00 = 0.0f;
        pThis->mSlots[i].mpUnk0C = static_cast<UnkBoxScene*>(lbl_804BF958)
                                       ->mpMgr->mpPlayers[i]->mpUnkC0;
        pThis->mSlots[i].mpRecord = NULL;
        pThis->mSlots[i].mpScreen = NULL;
    }

    switch (static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk00) {
    case 5:
        fn_802EB834(pThis, 0);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        fn_802EB834(pThis, 1);
        break;
    case 8:
        fn_802EB834(pThis, 1);
        break;
    }

    RPGrpRenderer::GetCurrent()->GetView(1)->AttachCamera(
        static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpCamera);

    pThis->mUnk04.Reset();
    pThis->mUnk24.Reset();
    pThis->mUnk38 = 0.0f;

    RPBoxCamColor color = {0x80, 0x80, 0x80, 0x80};
    pThis->mUnk68 = color;
    pThis->mUnk6C = 0;
    pThis->mUnk6E = 0;
}

/**
 * @brief Selects the glove's state and enables the render objects it needs
 */
extern "C" void fn_802EB834(void* pObject, s32 state) {
    RPBoxMainGameObjA0* pThis = static_cast<RPBoxMainGameObjA0*>(pObject);
    RPGrpRenderer* pRenderer;
    u32 i;

    if (pThis->mState == state) {
        return;
    }

    RPGrpRenderer::GetCurrent()->GetView(0)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(1)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(2)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(3)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(4)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(5)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(6)->ClearFlags(1);
    RPGrpRenderer::GetCurrent()->GetView(7)->ClearFlags(1);

    RPGrpRenderer::GetCurrent()->GetView(7)->SetFlags(1);

    switch (state) {
    case 0:
        RPGrpRenderer::GetCurrent()->GetView(0)->SetFlags(1);
        break;
    case 2:
        pRenderer = RPGrpRenderer::GetCurrent();

        for (i = 0; i < 2; i++) {
            pRenderer->GetView((u8)(i + 3))
                ->AttachCamera(static_cast<UnkBoxScene*>(lbl_804BF958)
                                   ->mpMgr->mpInfo->mpCameras[(u8)i]);

            // the call above may replace the camera list, so read it again
            static_cast<UnkBoxScene*>(lbl_804BF958)
                ->mpMgr->mpInfo->mpCameras[(u8)i]
                ->mpUnk214 = pRenderer->GetView((u8)(i + 3))->GetScreen();
        }
        break;
    case 3:
        RPGrpRenderer::GetCurrent()->GetView(1)->SetFlags(1);
        RPGrpRenderer::GetCurrent()->GetView(2)->SetFlags(1);

        RPGrpRenderer::GetCurrent()->GetView(2)->AttachCamera(
            pThis->mSlots[0].mpCamera);

        pThis->mSlots[0].mpScreen =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpScreens[0];
        pThis->mSlots[0].mpUnk0C->mpUnk214 = pThis->mSlots[0].mpScreen;
        break;
    case 4:
        RPGrpRenderer::GetCurrent()->GetView(3)->SetFlags(1);
        RPGrpRenderer::GetCurrent()->GetView(4)->SetFlags(1);
        RPGrpRenderer::GetCurrent()->GetView(5)->SetFlags(1);
        RPGrpRenderer::GetCurrent()->GetView(6)->SetFlags(1);

        RPGrpRenderer::GetCurrent()->GetView(3)->AttachCamera(
            pThis->mSlots[0].mpCamera);

        pThis->mSlots[0].mpScreen =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpScreens[1];
        pThis->mSlots[0].mpUnk0C->mpUnk214 = pThis->mSlots[0].mpScreen;

        RPGrpRenderer::GetCurrent()->GetView(4)->AttachCamera(
            pThis->mSlots[1].mpCamera);

        pThis->mSlots[1].mpScreen =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpScreens[2];
        pThis->mSlots[1].mpUnk0C->mpUnk214 = pThis->mSlots[1].mpScreen;
        break;
    case 5:
        RPGrpRenderer::GetCurrent()->GetView(2)->SetFlags(1);

        RPGrpRenderer::GetCurrent()->GetView(2)->AttachCamera(
            pThis->mSlots[0].mpCamera);

        pThis->mSlots[0].mpScreen =
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpScreens[0];
        pThis->mSlots[0].mpUnk0C->mpUnk214 = pThis->mSlots[0].mpScreen;
        break;
    }

    pThis->mState = state;
}

// Extern Functions
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

/**
 * @brief Height at x of the Hermite curve from (x0, y0) to (x1, y1)
 */
static inline f32 CalcCurve(f32 x, f32 x0, f32 y0, f32 slope0, f32 x1, f32 y1,
                            f32 slope1) {
    f32 p = x - x0;
    f32 u = p / (x1 - x0);
    f32 u2 = u * u;
    f32 v = u2 - u;

    return y0 + (y0 - y1) * ((u + u) * v - u2) -
           p * (u * slope0 - (slope0 * v + slope0 + slope1 * v));
}

/**
 * @brief Blends two matrices, the rotation through quaternions
 */
static inline void BlendMtx(nw4r::math::MTX34* pOut,
                            const nw4r::math::MTX34& rFrom,
                            const nw4r::math::MTX34& rTo, f32 t) {
    if (t <= 0.0f) {
        PSMTXCopy(rFrom, *pOut);
    } else if (t >= 1.0f) {
        PSMTXCopy(rTo, *pOut);
    } else {
        nw4r::math::VEC3 pos;
        nw4r::math::QUAT blend;
        nw4r::math::QUAT from;
        nw4r::math::QUAT to;

        pos.z = (1.0f - t) * rFrom._23 + t * rTo._23;
        pos.y = (1.0f - t) * rFrom._13 + t * rTo._13;
        pos.x = (1.0f - t) * rFrom._03 + t * rTo._03;

        C_QUATMtx(from, rFrom);
        C_QUATMtx(to, rTo);
        C_QUATSlerp(from, to, blend, t);
        PSMTXQuat(*pOut, blend);

        pOut->_03 = pos.x;
        pOut->_13 = pos.y;
        pOut->_23 = pos.z;
    }
}

/**
 * @brief Blends the sub-object's matrix towards its target and updates the
 * camera
 */
// TODO(fork): 78.7% 168 retail against 166 built instructions, source shape differs
extern "C" void fn_802EBC20(void* pObj, s32 index) {
    RPBoxCamSlot* pSlot =
        &static_cast<RPBoxMainGameObjA0*>(pObj)->mSlots[index];

    if (pSlot->mpScreen == NULL) {
        return;
    }

    nw4r::math::MTX34 mtx;
    const RPGrpCamera* pTo = pSlot->mpRecord;
    const RPGrpCamera* pFrom = pSlot->mpUnk0C;

    if (pTo != NULL && pSlot->mUnk00 > 0.0f) {
        BlendMtx(&mtx, pFrom->mViewMtx, pTo->mViewMtx,
                 CalcCurve(pSlot->mUnk00, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f));
        pSlot->mpScreen->SetFovy(Blend(pSlot->mpUnk0C->mUnk21C,
                                       pSlot->mpRecord->mUnk21C,
                                       pSlot->mUnk00));
    } else {
        PSMTXCopy(pFrom->mViewMtx, mtx);
        pSlot->mpScreen->SetFovy(pSlot->mpUnk0C->mUnk21C);
    }

    PSMTXCopy(mtx, pSlot->mpCamera->mAnmViewMtx);
    pSlot->mpCamera->CalcMatrix();
}

// Extern Functions
extern "C" s32 fn_802CE34C(void* pObj);
extern "C" u32 __cvt_fp2unsigned(f32 value);

// Extern Data
extern u8 lbl_804C51A4[4];

/**
 * @brief Time that a number of whole frames takes
 */
static inline f32 FramesToTime(s32 frames, f32 step) {
    return frames * step;
}

/**
 * @brief How far a value is on its way from min to max, from 0 to 1
 */
static inline f32 CalcRate(f32 value, f32 min, f32 max) {
    if (value <= min) {
        return 0.0f;
    }
    if (value >= max) {
        return 1.0f;
    }
    return (value - min) / max;
}

/**
 * @brief Per-frame state machine of the glove
 */
// TODO(fork): 83.0% 448 retail against 435 built instructions, source shape differs
extern "C" void fn_802EBF18(void* pObj) {
    RPBoxMainGameObjA0* pThis = static_cast<RPBoxMainGameObjA0*>(pObj);

    pThis->mUnk04.Calc(1.0f);
    pThis->mUnk38 = FramesToTime(pThis->mUnk04.mTimer, lbl_804BDC30);

    if (0.0f == pThis->mUnk38) {
        pThis->mUnk24.Reset();
    }

    if (0.0f == pThis->mUnk38 && pThis->mUnk04.mState != ERPBoxCamState_Idle) {
        pThis->mUnk6C = false;
    } else {
        pThis->mUnk6C |=
            pThis->mUnk04.mNextState == ERPBoxCamState_Idle ||
            pThis->mUnk04.mState == ERPBoxCamState_Idle;
    }

    pThis->mUnk24.Calc(1.0f);

    switch (pThis->mUnk04.mState) {
    case ERPBoxCamState_1: {
        if (0.0f == pThis->mUnk38) {
            pThis->mSlots[0].mUnk00 = 1.0f;
            fn_802EB834(pThis, 2);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpCameras[0]->RequestState(1);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpCameras[1]->RequestState(1);
        }
        break;
    }
    case ERPBoxCamState_2:
    case ERPBoxCamState_3: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpRecord;

        if (0.0f == pThis->mUnk38) {
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
            pRecord->RequestState(1);
            fn_802EB834(pThis, 3);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
        } else if (pRecord->IsDone(1)) {
            pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        }
        break;
    }
    case ERPBoxCamState_4: {
        if (0.0f == pThis->mUnk38) {
            if (static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk00 == 1) {
                fn_802EB834(pThis, 4);
            } else {
                fn_802EB834(pThis, 3);
            }

            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 1;
            pThis->mSlots[0].mUnk00 = 0.0f;
            pThis->mSlots[1].mUnk00 = 0.0f;
        }

        pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        break;
    }
    case ERPBoxCamState_7: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpRecord;

        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 3);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            pRecord->RequestState(2);
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
        }

        if (pRecord->IsDone(2)) {
            pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        }
        break;
    }
    case ERPBoxCamState_8: {
        fn_802EBB34(pThis);
        break;
    }
    case ERPBoxCamState_9: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpRecord;

        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 3);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
            pRecord->RequestState(5);
        } else if (pRecord->mState.mState == 0) {
            pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        }
        break;
    }
    case ERPBoxCamState_11: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpUnk14;

        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 3);
            pRecord->RequestState(lbl_804C51A4[static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnkD5]);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
        } else {
            pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        }
        break;
    }
    case ERPBoxCamState_12: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpRecord;

        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 5);
            pRecord->RequestState(9);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
        } else if (pRecord->IsDone(9)) {
            pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        }
        break;
    }
    case ERPBoxCamState_13: {
        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 3);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 1;
            pThis->mSlots[0].mUnk00 = 0.0f;
        }

        pThis->mUnk04.mNextState = ERPBoxCamState_Idle;
        break;
    }
    case ERPBoxCamState_10: {
        UnkBoxRecord* pRecord = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMgr->mpInfo->mpRecord;

        if (0.0f == pThis->mUnk38) {
            fn_802EB834(pThis, 3);
            pRecord->RequestState(8);
            static_cast<UnkBoxScene*>(lbl_804BF958)->mUnkFC = 0;
            pThis->mSlots[0].mpRecord = pRecord;
            pThis->mSlots[0].mUnk00 = 1.0f;
        }
        break;
    }
    }

    if (fn_802CE34C(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode)) {
        if (static_cast<u32>(static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk08) == 0) {
            pThis->mUnk6E = 0;
        } else {
            pThis->mUnk6E++;
            if (pThis->mUnk6E >= 60) {
                pThis->mUnk6E = 60;
            }
        }
    } else if (pThis->mUnk6E != 0) {
        pThis->mUnk6E--;
    }

    static_cast<UnkBoxScene*>(lbl_804BF958)->mpFade->mpUnk10->mUnk20 =
        70.0f * CalcRate(pThis->mUnk6E, 0.0f, 60.0f);

    for (int i = 0; i < 2; i++) {
        if (pThis->mSlots[i].mpUnk0C != NULL) {
            pThis->mSlots[i].mpUnk0C->mpUnk214 = pThis->mSlots[i].mpScreen;
        }
        if (pThis->mSlots[i].mpRecord != NULL) {
            pThis->mSlots[i].mpRecord->mpUnk214 = pThis->mSlots[i].mpScreen;
        }
    }
}

// Extern Functions
extern "C" void fn_801C739C(UnkViewValue* pValue);

// Extern Data

/**
 * @brief Constructs the fight camera and loads its view tables
 */
// TODO(fork): 100.0% registers or constant labels only
Unk802EB22CCam::Unk802EB22CCam(void* pStage)
    : mpStage(static_cast<UnkBoxer*>(pStage)), mUnk224(0), mpViewParam(NULL) {
    mUnk288 = 0.01f;

    UnkViewBase base = {{0.05f, 0.06f, 0.0f, 0.2f, 0.4f, 1.0f, 0.2f, 0.2f,
                         0.2f}};
    mViewBase = base;

    UnkViewParam param0 = {0.0f,  3.0f,   2.73f,  0.0f,    4.32f,  -5.17f, -2.73f,
         0.06f, 0.0517f, -0.05f, -0.05f, 0.05f,  24.13f, -10.0f,
         -4.54f, 0.08f, 0.5f,   0.0f,    0.0f,   0.08f};
    mViewParams[0] = param0;

    UnkViewParam param1 = {0.04f, 4.0f,  0.0f,  0.0f, 3.32f, 0.0f, 0.0f, 0.06f, 0.051f, 0.0f,
         0.0f,  0.05f, 18.3f, 0.0f, 0.0f,  0.08f, 0.4f, 0.0f, 0.0f,   0.08f};
    mViewParams[1] = param1;

    UnkViewParam param2 = {0.02f, 4.0f,  0.0f,   0.0f,  2.73f, 0.0f, 0.0f, 0.06f, 0.06f, 0.0f,
         0.0f,  0.05f, 30.27f, -5.0f, 5.0f,  0.08f, 0.4f, -0.0f, 0.0f, 0.08f};
    mViewParams[2] = param2;

    UnkViewParam param3 = {0.04f, 4.0f,  0.0f,  0.0f,  4.9f,  0.0f, 0.0f, 0.06f, -0.015f, 0.0f,
         0.0f,  0.05f, 24.0f, -2.0f, 4.0f,  0.08f, 0.4f, 0.0f, 0.0f,    0.08f};
    mViewParams[3] = param3;

    mUnk3F0 = 32.0f;
    mUnk3F4 = 80.0f;
}

/**
 * @brief Puts the fight camera back to its starting view
 */
// TODO(fork): 86.4% 162 retail against 181 built instructions, source shape differs
void Unk802EB22CCam::Reset() {
    fn_802E958C(this);

    mCameraType = ECameraType_Orbit;

    nw4r::math::VEC3 target(0.0f, 12.99f, 0.0f);
    nw4r::math::VEC3 rotation(-22.0f, 0.0f, 0.0f);
    f32 distance = -32.0f;

    mTarget = target;
    mRotation = rotation;
    mDistance = distance;
    CalcMatrix();
    mCameraType = ECameraType_LookAt;

    fn_801C739C(&mValue0);
    fn_801C739C(&mValue1);
    fn_801C739C(&mValue2);

    mUnk280 = 0.0f;
    mUnk284 = 0.0f;
    mUnk234 = RPUtlDohMath::VEC3_ZERO;
    mUnk270 = RPUtlDohMath::VEC3_ZERO;
    mUnk3FC = mUnk400 = 1.0f;
    mUnk228 = mUnk22C = mUnk230 = 0.0f;

    switch (static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode->mUnk00) {
    case 2:
        mpViewParam = &mViewParams[1];
        break;
    case 3:
        mpViewParam = &mViewParams[2];
        break;
    case 4:
        mpViewParam = &mViewParams[3];
        break;
    default:
        mpViewParam = &mViewParams[0];
        break;
    }

    PSMTXIdentity(mUnk240);
    mUnk27C = 0.0f;
    mUnk404 = 0.0f;
    mUnk448 = 0.0f;
    mUnk21C = EGG::Screen::GetTVMode() == 0 ? 36.0f : 30.0f;

    mUnk454 = RPUtlDohMath::AXIS_YP;
    mUnk478 = mUnk49C = RPUtlDohMath::AXIS_ZP;
    mUnk460 = mUnk484 = RPUtlDohMath::VEC3_ZERO;
    mUnk46C = mUnk490 = RPUtlDohMath::AXIS_YP;
    mUnk424 = mUnk43C = RPUtlDohMath::VEC3_ZERO;
    mUnk430 = RPUtlDohMath::AXIS_YP;

    mUnk408 = mUnk40C = 0.0f;
    mUnk410 = mUnk414 = 0.0f;
    mUnk44C = 0.0f;
    mUnk418 = 0.0f;
    mUnk41C = 0.0f;
    mUnk420 = 0.0f;
}

// Extern Data

// TODO(fork): 91.73% registers: retail keeps the lerp constant and the 0/1 clamp bounds live in f31
// (frame 0x50 against our 0x40) and multiplies by the 1.0f symbol; our allocation runs out of them.
/**
 * @brief Computes the glove's blend factor and stores it as a byte
 */
extern f32 lbl_804C50F0;
extern f32 lbl_804C50F4;
extern f32 lbl_804C50F8;
extern f32 lbl_804C50FC;
extern f32 lbl_804C5100;
extern f32 lbl_804C5104;
extern "C" void fn_802E9774(void* pObj, u8* pOut) {
    u8* p = (u8*)pObj;
    u8* base;
    f32 vec[3];
    nw4r::math::VEC3 dotVec;
    f32 z;
    f32 lo;
    f32 hi;
    f32 t;
    f32 u;
    f32 u2;
    f32 h;
    f32 s;
    f32 angle;
    f32 dot;
    f32 r;
    f32 blend;
    f32 m;

    base = (u8*)((u32 (*)())fn_802E996C)();
    PSMTXMultVec(
        (const f32(*)[4])base,
        (const Vec*)(*(u8**)(*(u8**)(*(u8**)(p + 0x220) + 0xE0) + 0x140) + 0x68),
        (Vec*)vec);

    z = -vec[2];
    lo = *(f32*)(p + 0x3F0);
    hi = *(f32*)(p + 0x3F4);
    if (z <= lo) {
        t = lbl_804C50F0;
    } else if (z >= hi) {
        t = lbl_804C50F4;
    } else {
        t = (z - lo) / (hi - lo);
    }

    u = (*(f32*)(p + 0x418) - lbl_804A9904[0]) /
        (lbl_804A9904[3] - lbl_804A9904[0]);
    u2 = u * u;
    {
        f32 a;
        f32 b;
        f32 c;
        f32 d;
        f32 e;
        f32 f;

        h = u2 - u;
        a = lbl_804A9904[2] * h + lbl_804A9904[2];
        b = (u + u) * h - u2;
        c = lbl_804A9904[5] * h + a;
        d = b * (lbl_804A9904[1] - lbl_804A9904[4]) + lbl_804A9904[1];
        e = u * lbl_804A9904[2] - c;
        f = d - *(f32*)(p + 0x418) * e;
        m = lbl_804C50F4 - f;
        s = *(f32*)(p + 0x404) * m + lbl_804C50F4 * f;
    }

    if (s < lbl_804C50F0) {
        s = lbl_804C50F0;
    } else if (s > lbl_804C50F4) {
        s = lbl_804C50F4;
    }

    dotVec.x = *(f32*)(*(u8**)(p + 0x220) + 0x124);
    dotVec.y = *(f32*)(*(u8**)(p + 0x220) + 0x134);
    dotVec.z = *(f32*)(*(u8**)(p + 0x220) + 0x144);
    dot = nw4r::math::VEC3Dot(&dotVec, (const nw4r::math::VEC3*)(base + 0x100));

    angle = *(f32*)(p + 0x408);
    blend = s * (1 - angle) + lbl_804C50F0 * angle;

    if (dot <= lbl_804C50F8) {
        r = lbl_804C50F0;
    } else if (dot >= lbl_804C5100) {
        r = lbl_804C50F4;
    } else {
        r = (dot - lbl_804C50F8) / lbl_804C50FC;
    }

    m = (lbl_804C50F4 - r) * blend + lbl_804C50F4 * r;
    m = m * (lbl_804C50F4 - t) + lbl_804C50F4 * t;
    *pOut = (u8)(s32)(lbl_804C5104 * m);
}

//! Rotates a vector by a unit quaternion
static inline void RotateByQuat(const nw4r::math::QUAT& rQuat,
                                const nw4r::math::VEC3& rIn,
                                nw4r::math::VEC3& rOut) {
    nw4r::math::QUAT t;
    t.x = rQuat.w * rIn.x + (rQuat.y * rIn.z - rQuat.z * rIn.y);
    t.y = rQuat.w * rIn.y + (-rQuat.x * rIn.z + rQuat.z * rIn.x);
    t.z = rQuat.w * rIn.z + (rQuat.x * rIn.y - rQuat.y * rIn.x);
    t.w = -rQuat.x * rIn.x - rQuat.y * rIn.y - rQuat.z * rIn.z;

    rOut.x = t.w * -rQuat.x +
             (t.x * rQuat.w + t.y * -rQuat.z - t.z * -rQuat.y);
    rOut.z = t.w * -rQuat.z +
             (t.z * rQuat.w + (t.x * -rQuat.y - t.y * -rQuat.x));
    rOut.y = t.w * -rQuat.y +
             (t.z * -rQuat.x + (-t.x * -rQuat.z + t.y * rQuat.w));
}

/**
 * @brief Places the fight camera
 */
// TODO(fork): 89.1% vector temporaries, the quaternion rotation and register order
extern "C" void fn_802E9974(Unk802EB22CCam* pCam) {
    f32 time = static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound->mUnk14;
    pCam->mUnk46C = pCam->mUp;

    UnkBoxRound* pRound =
        static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound;

    switch (pRound->mState) {
    case 1: {
        if (time == 0.0f) {
            u8 near = (pRound->mUnk29 & 1) ^ 1;
            u8 far = near == 0;

            UnkBoxer* pBoxer = static_cast<UnkBoxScene*>(lbl_804BF958)
                                   ->mpMgr->mpPlayers[far];

            u32 type = 6;
            if (pBoxer->mUnk3D4 == 0) {
                type = 5;
            }
            fn_802E8CD4(pCam, far, type, &pCam->mUnk460);

            nw4r::math::VEC3 target;
            PSMTXMultVec(pCam->mViewMtx, pCam->mUnk460, target);

            nw4r::math::VEC3 nearPos;
            fn_802E8CD4(pCam, near, 0, &nearPos);

            nw4r::math::VEC3 farPos;
            fn_802E8CD4(pCam, far, 0, &farPos);

            farPos -= nearPos;
            pCam->mUnk450 = 0.6f * PSVECMag(farPos);

            pCam->mUnk454 = RPUtlDohMath::VEC3_ZERO;

            for (int i = 0; i < 2; i++) {
                UnkBoxTorso* pTorso = static_cast<UnkBoxScene*>(lbl_804BF958)
                                          ->mpMgr->mpPlayers[i]
                                          ->mpTorso;

                nw4r::math::VEC3 up;
                up.x = pTorso->mMtx._01;
                up.y = pTorso->mMtx._11;
                up.z = pTorso->mMtx._21;

                pCam->mUnk454 += up;
            }

            pCam->mUnk454 *= 0.5f;
            PSVECNormalize(pCam->mUnk454, pCam->mUnk454);

            pCam->mUnk460 += nearPos;
            pCam->mUnk460 *= 0.5f;
            PSMTXMultVec(pCam->mViewMtx, nearPos, nearPos);

            pCam->mUnk44C = nearPos.x - target.x > 0.0f ? 1.0f : -1.0f;

            nw4r::math::VEC3 view;
            PSMTXMultVec(pCam->mViewMtx, pCam->mUnk460, view);
            PSMTXMultVec(pCam->mViewMtx, pCam->mUnk424, pCam->mUnk484);
            pCam->mUnk484.z = view.z;
            PSMTXMultVec(pCam->mWorldMtx, pCam->mUnk484, pCam->mUnk484);

            pCam->mUnk490 = pCam->mUnk430;
            pCam->mUnk49C = pCam->mUnk43C;
            pCam->mUnk478 = pCam->mUnk43C;
            pCam->mUnk46C = pCam->mUnk430;
            pCam->mUnk448 = 0.0f;
        } else {
            f32 x = pRound->mUnk24;
            f32 turn = sCameraCurve2.Eval(x);
            f32 zoom = sCameraCurve3.Eval(x);

            nw4r::math::VEC3 offset = pCam->mUnk49C - pCam->mTarget;
            offset *= 1.0f + pCam->mUnk450 * zoom / PSVECMag(offset);

            f32 sin;
            f32 cos;
            nw4r::math::SinCosFIdx(
                &sin, &cos,
                NW4R_MATH_RAD_TO_FIDX(0.5f * (0.7853982f * turn)));

            nw4r::math::QUAT quat;
            quat.x = pCam->mUnk454.x * sin;
            quat.y = pCam->mUnk454.y * sin;
            quat.z = pCam->mUnk454.z * sin;
            quat.w = cos;

            RotateByQuat(quat, offset, offset);

            pCam->mUnk43C = pCam->mTarget + offset;
        }

        pCam->mUnk448 += 0.05f;
        if (pCam->mUnk448 < 0.0f) {
            pCam->mUnk448 = 0.0f;
        } else if (pCam->mUnk448 > 1.0f) {
            pCam->mUnk448 = 1.0f;
        }

        f32 rate = static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound->mUnk24;

        nw4r::math::VEC3 look;
        if (rate == 0.0f) {
            look = pCam->mUnk484;
        } else if (rate == 1.0f) {
            look = pCam->mUnk460;
        } else {
            look.x = rate * (pCam->mUnk460.x - pCam->mUnk484.x) +
                     pCam->mUnk484.x;
            look.y = rate * (pCam->mUnk460.y - pCam->mUnk484.y) +
                     pCam->mUnk484.y;
            look.z = rate * (pCam->mUnk460.z - pCam->mUnk484.z) +
                     pCam->mUnk484.z;
        }

        pCam->mPosition = pCam->mUnk43C;
        pCam->mTarget = look;
        break;
    }

    case 2:
        pCam->mUnk490 = pCam->mUnk430;
        pCam->mUnk49C = pCam->mUnk43C;
        pCam->mUnk484 = pCam->mUnk424;

        if (pRound->mUnk29 &
            (1 << pCam->mpStage->mNo)) {
            pCam->mUnk40C = 1.0f;
        }
        break;

    case 7:
        pCam->mUnk490 = pCam->mUnk430;
        pCam->mUnk49C = pCam->mUnk43C;
        pCam->mUnk484 = pCam->mUnk424;
        break;

    case 0:
        pCam->mUnk490 = pCam->mUnk430;
        pCam->mUnk49C = pCam->mUnk43C;
        pCam->mUnk484 = pCam->mUnk424;
        break;

    default:
        pCam->mUnk490 = pCam->mUnk430;
        pCam->mUnk49C = pCam->mUnk43C;
        pCam->mUnk484 = pCam->mUnk424;
        break;
    }
}

//! Cubic curve between two keys
struct UnkBoxCurve {
    //! Frame, value and slope
    struct Key {
        f32 mFrame; // at 0x0
        f32 mValue; // at 0x4
        f32 mSlope; // at 0x8
    };

    Key mKeys[2];            // at 0x0
    u8 unk18[0x28 - 0x18];   // at 0x18

    //! Evaluates the curve with a Hermite spline
    f32 Calc(f32 frame) const {
        f32 offset = frame - mKeys[0].mFrame;
        f32 t = offset / (mKeys[1].mFrame - mKeys[0].mFrame);
        f32 t2 = t * t;
        f32 diff = t2 - t;

        return mKeys[0].mValue +
               (2.0f * t * diff - t2) * (mKeys[0].mValue - mKeys[1].mValue) -
               offset * (t * mKeys[0].mSlope -
                         (mKeys[0].mSlope * diff + mKeys[0].mSlope +
                          mKeys[1].mSlope * diff));
    }
};

// Extern Data
UnkBoxCurve lbl_804A9864;
UnkBoxCurve lbl_804A988C;

//! Gets 1 for a positive value and -1 for any other
static inline f32 SignOf(f32 value) {
    return value > 0.0f ? 1.0f : -1.0f;
}

//! Blends between two positions
static inline void LerpPos(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3& rFrom,
                           const nw4r::math::VEC3& rTo, f32 ratio) {
    if (ratio == 0.0f) {
        pOut->x = rFrom.x;
        pOut->y = rFrom.y;
        pOut->z = rFrom.z;
    } else if (ratio == 1.0f) {
        pOut->x = rTo.x;
        pOut->y = rTo.y;
        pOut->z = rTo.z;
    } else {
        pOut->x = rFrom.x + ratio * (rTo.x - rFrom.x);
        pOut->y = rFrom.y + ratio * (rTo.y - rFrom.y);
        pOut->z = rFrom.z + ratio * (rTo.z - rFrom.z);
    }
}

/**
 * @brief Moves the fight camera after the boxer it follows
 */
// TODO(fork): 85.4% registers and stack slots, the order of the curve and
// matrix operations, and the inline forms of the round flag tests
extern "C" void fn_802EA170(Unk802EB22CCam* pCam) {
    pCam->mUnk3FC = pCam->mUnk3FC * (1.0f - pCam->mUnk288) +
                    pCam->mUnk400 * pCam->mUnk288;

    f32 step = lbl_804BDC30;
    UnkViewParam* pParam = pCam->mpViewParam;
    UnkBoxer* pBoxer = pCam->mpStage;

    nw4r::math::MTX34 boxerMtx;
    nw4r::math::MTX34 rot;
    nw4r::math::MTX34 rootMtx;
    nw4r::math::MTX34 roll;
    nw4r::math::MTX34 mtx;
    PSMTXCopy(pBoxer->mMtx, boxerMtx);

    nw4r::math::VEC3 basePos;
    nw4r::math::VEC3 axisX;
    nw4r::math::VEC3 axisY;
    nw4r::math::VEC3 axisZ;
    GetColumn(boxerMtx, &axisX, 0);
    GetColumn(boxerMtx, &axisY, 1);
    GetColumn(boxerMtx, &axisZ, 2);
    basePos.x = boxerMtx.m[0][3];
    basePos.y = boxerMtx.m[1][3];
    basePos.z = boxerMtx.m[2][3];

    f32 lean = pCam->mpStage->mpArm->mUnk38;
    nw4r::math::VEC3 input(lean, -nw4r::math::FAbs(lean),
                           pCam->mpStage->mpArm->mUnk40);

    input.x = SignOf(input.x) * RangeRatio(nw4r::math::FAbs(input.x),
                                           pCam->mViewBase.mValue[6], 1.0f);
    input.y = SignOf(input.y) * RangeRatio(nw4r::math::FAbs(input.y),
                                           pCam->mViewBase.mValue[7], 1.0f);
    input.z = SignOf(input.z) * RangeRatio(nw4r::math::FAbs(input.z),
                                           pCam->mViewBase.mValue[8], 1.0f);

    f32 speed = pCam->mUnk3FC * step *
                pCam->mpStage->mUnk118;
    nw4r::math::VEC3 rate(pCam->mViewBase.mValue[0] * speed,
                          pCam->mViewBase.mValue[1] * speed,
                          pCam->mViewBase.mValue[2] * speed);

    fn_801C734C(&pCam->mValue0, &input.x, pCam->mViewBase.mValue[3], rate.x,
                rate.x * 0.4f);
    fn_801C734C(&pCam->mValue1, &input.y, pCam->mViewBase.mValue[4], rate.y,
                rate.y * 0.4f);
    fn_801C734C(&pCam->mValue2, &input.z, pCam->mViewBase.mValue[5], rate.z,
                rate.z * 0.4f);

    nw4r::math::VEC3 center;
    nw4r::math::VEC3 target(pCam->mValue0.mValue, pCam->mValue1.mValue,
                            pCam->mpStage
                                ->mpArm->mUnk40);

    f32 heightGoal;
    f32 baseGoal;
    f32 sideGoal;
    f32 pitchGoal;
    if (target.z < 0.0f) {
        f32 amount = -target.z;
        heightGoal = pParam->mPair5.x + amount * pParam->mPair6.x;
        baseGoal = pParam->mPair3.x + amount * pParam->mPair4.x;
        sideGoal = pParam->mPair1.x + amount * pParam->mPair2.x;
        pitchGoal = pParam->mPair7.x + amount * pParam->mPair8.x;
    } else {
        heightGoal =
            pParam->mPair5.x + target.z * pParam->mPair5.y;
        baseGoal = pParam->mPair3.x + target.z * pParam->mPair3.y;
        sideGoal = pParam->mPair1.x + target.z * pParam->mPair1.y;
        pitchGoal = pParam->mPair7.x + target.z * pParam->mPair7.y;
    }

    pCam->mUnk284 = pCam->mUnk284 * (1.0f - pParam->mPair2.y) +
                    sideGoal * pParam->mPair2.y;
    pCam->mUnk280 = pCam->mUnk280 * (1.0f - pParam->mPair6.y) +
                    heightGoal * pParam->mPair6.y;
    pCam->mUnk234.x = pCam->mUnk234.x * (1.0f - pParam->mPair4.y) +
                      baseGoal * pParam->mPair4.y;
    pCam->mUnk404 = pCam->mUnk404 * (1.0f - pParam->mPair8.y) +
                    pitchGoal * pParam->mPair8.y;
    if (pCam->mUnk404 < 0.0f) {
        pCam->mUnk404 = 0.0f;
    } else if (pCam->mUnk404 > 1.0f) {
        pCam->mUnk404 = 1.0f;
    }

    f32 curve = lbl_804A988C.Calc(
        pCam->mpStage->mUnk3CC / 3.0f);

    center.x = axisY.x * pCam->mUnk284 + basePos.x;
    center.y = axisY.y * pCam->mUnk284 + basePos.y;
    center.z = axisY.z * pCam->mUnk284 + basePos.z;

    nw4r::math::VEC3 offset(target.x * pParam->mPair0.x,
                            target.y * pParam->mPair0.y,
                            target.z * pParam->mUnkC.x);
    center.x = axisZ.x * offset.z +
               (axisY.x * offset.y + (axisX.x * offset.x + center.x));
    center.y = axisZ.y * offset.z +
               (axisY.y * offset.y + (axisX.y * offset.x + center.y));
    center.z = axisZ.z * offset.z +
               (axisY.z * offset.y + (axisX.z * offset.x + center.z));

    f32 weight = 0.0f;
    pCam->mUnk27C = pCam->mUnk27C * (1.0f - 0.9f * step) +
                    weight * curve * (0.9f * step);

    s32 state = pCam->mpStage->mUnk74;
    if (state == 2 &&
        static_cast<u32>(pCam->mpStage->mUnk84) <=
            10) {
        weight = 1.0f;
    }
    if (state == 4) {
        weight = 1.0f;
    }

    f32 follow = pCam->mUnk418 > weight ? 0.1f : 0.95f;
    pCam->mUnk418 = pCam->mUnk418 * (1.0f - follow) + weight * follow;

    UnkBoxRound* pRound = static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound;
    u8 no = pCam->mpStage->mNo;
    bool winning = false;
    if (!pRound->IsHit(no) && pRound->IsHit(1 - no)) {
        winning = true;
    }
    bool losing = pRound->IsHit(no);
    if (winning) {
        pCam->mUnk40C = 1.0f;
    }
    if (losing) {
        pCam->mUnk414 = 1.0f;
    }

    f32 closeGoal = 0.0f;
    f32 tiltGoal = 0.0f;
    if (static_cast<UnkBoxScene*>(lbl_804BF958)->mpRound->mUnk33 != 0) {
        closeGoal = 0.6f;
        tiltGoal = 0.15f;
    } else if (pCam->mpStage->mUnk50 == 6) {
        closeGoal = 1.0f;
    }

    if (pCam->mpStage->mUnk50 == 13) {
        closeGoal = 0.1f;
    } else if (pCam->mpStage->mUnk74 == 7) {
        closeGoal = 0.6f;
    } else if (pCam->mpStage->mUnk50 == 3) {
        closeGoal = 0.0f;
    }

    f32 closeRate = pCam->mUnk41C < closeGoal ? 0.008f : 0.05f;
    pCam->mUnk41C =
        pCam->mUnk41C * (1.0f - closeRate) + closeGoal * closeRate;
    f32 tiltRate = pCam->mUnk420 < tiltGoal ? 0.008f : 0.05f;
    pCam->mUnk420 = pCam->mUnk420 * (1.0f - tiltRate) + tiltGoal * tiltRate;

    nw4r::math::VEC3 look;
    nw4r::math::VEC3 eye;
    nw4r::math::VEC3 dir;
    PSMTXRotAxisRad(rot, axisY,
                    3.1415927f * (target.x * pParam->mUnk0.x));
    PSMTXMultVec(rot, axisZ, dir);

    f32 distance =
        pCam->mUnk280 + pCam->mUnk27C - 10.0f * pCam->mUnk408 +
        15.0f * pCam->mUnk410 +
        11.0f * static_cast<u32>(static_cast<UnkBoxScene*>(lbl_804BF958)
                                     ->mpMode->mUnk00 == 1);
    distance = distance * (1.0f - pCam->mUnk41C) + 50.0f * pCam->mUnk41C;

    nw4r::math::VEC3Add(&look, &center, &dir);
    f32 back = -distance;
    dir.x *= back;
    dir.y *= back;
    dir.z *= back;

    PSMTXRotAxisRad(rot, axisX,
                    3.1415927f * (pCam->mUnk234.x + pCam->mUnk420));
    PSMTXMultVec(rot, dir, dir);
    nw4r::math::VEC3Add(&eye, &center, &dir);

    nw4r::math::VEC3 up = axisY;

    fn_80302A34(pCam->mpStage->mpRoot, &rootMtx);
    rootMtx.m[1][3] =
        fn_80302A2C(pCam->mpStage->mpRoot);

    f32 blend = 0.2f * step;
    nw4r::math::VEC3 rootPos;
    nw4r::math::VEC3 oldPos;
    oldPos.x = pCam->mUnk240.m[0][3];
    oldPos.y = pCam->mUnk240.m[1][3];
    oldPos.z = pCam->mUnk240.m[2][3];
    rootPos.x = rootMtx.m[0][3];
    rootPos.y = rootMtx.m[1][3];
    rootPos.z = rootMtx.m[2][3];
    LerpPos(&rootPos, oldPos, rootPos, blend);

    nw4r::math::VEC3 rootAxis;
    rootAxis.x = rootMtx.m[0][2];
    rootAxis.y = rootMtx.m[1][2];
    rootAxis.z = rootMtx.m[2][2];

    f32 angle = 0.024543693f * nw4r::math::Atan2FIdx(rootAxis.z, rootAxis.y) -
                1.5707964f;
    if (angle < -1.5707964f) {
        angle = -1.5707964f;
    } else if (angle > 1.5707964f) {
        angle = 1.5707964f;
    }

    f32 swing = SignOf(angle) *
                RangeRatio(nw4r::math::FAbs(angle), 0.0f, 1.5f);
    f32 rollAmount =
        SignOf(swing) * lbl_804A9864.Calc(nw4r::math::FAbs(swing));
    PSMTXRotRad(roll, 'z', 3.1415927f * (-0.1f * rollAmount));

    f32 keep = 1.0f - 0.8f * step;
    pCam->mUnk270.y = pCam->mUnk270.y * keep +
                      lbl_80390708[0] * swing * (0.8f * step);
    pCam->mUnk270.z = pCam->mUnk270.z * keep +
                      lbl_80390708[1] * nw4r::math::FAbs(swing) *
                          (0.8f * step);

    nw4r::math::VEC3 shake;
    nw4r::math::VEC3 span;
    Quaternion toQuat;
    Quaternion fromQuat;
    Quaternion quat;
    nw4r::math::VEC3 saved;
    saved.x = pCam->mUnk240.m[0][3];
    saved.y = pCam->mUnk240.m[1][3];
    saved.z = pCam->mUnk240.m[2][3];
    C_QUATMtx(&fromQuat, pCam->mUnk240);
    C_QUATMtx(&toQuat, roll);
    C_QUATSlerp(&fromQuat, &toQuat, &quat, 0.6f * step);
    PSMTXQuat(pCam->mUnk240, &quat);
    pCam->mUnk240.m[0][3] = saved.x;
    pCam->mUnk240.m[1][3] = saved.y;
    pCam->mUnk240.m[2][3] = saved.z;
    pCam->mUnk240.m[0][3] = rootPos.x;
    pCam->mUnk240.m[1][3] = rootPos.y;
    pCam->mUnk240.m[2][3] = rootPos.z;

    nw4r::math::VEC3Add(&rootPos, &rootPos, &pCam->mUnk270);
    nw4r::math::VEC3TransformNormal(&shake, &boxerMtx, &rootPos);
    PSMTXConcat(boxerMtx, pCam->mUnk240, mtx);
    nw4r::math::VEC3Add(&look, &look, &shake);
    nw4r::math::VEC3Add(&eye, &eye, &shake);
    nw4r::math::VEC3TransformNormal(&up, &mtx, &up);

    pCam->mUnk43C.x = eye.x;
    pCam->mUnk43C.y = eye.y;
    pCam->mUnk43C.z = eye.z;
    pCam->mUnk424.x = look.x;
    pCam->mUnk424.y = look.y;
    pCam->mUnk424.z = look.z;
    pCam->mUnk430.x = up.x;
    pCam->mUnk430.y = up.y;
    pCam->mUnk430.z = up.z;

    nw4r::math::VEC3Sub(&span, &pCam->mUnk43C, &pCam->mUnk424);
    if (PSVECMag(span) <= 1e-22f) {
        pCam->mUnk43C.x = RPUtlDohMath::AXIS_ZP.x;
        pCam->mUnk43C.y = RPUtlDohMath::AXIS_ZP.y;
        pCam->mUnk43C.z = RPUtlDohMath::AXIS_ZP.z;
        pCam->mUnk424.x = RPUtlDohMath::VEC3_ZERO.x;
        pCam->mUnk424.y = RPUtlDohMath::VEC3_ZERO.y;
        pCam->mUnk424.z = RPUtlDohMath::VEC3_ZERO.z;
    }

    pCam->mPosition.x = pCam->mUnk43C.x;
    pCam->mPosition.y = pCam->mUnk43C.y;
    pCam->mPosition.z = pCam->mUnk43C.z;
    pCam->mTarget.x = pCam->mUnk424.x;
    pCam->mTarget.y = pCam->mUnk424.y;
    pCam->mTarget.z = pCam->mUnk424.z;
    pCam->mUp.x = pCam->mUnk430.x;
    pCam->mUp.y = pCam->mUnk430.y;
    pCam->mUp.z = pCam->mUnk430.z;
}
