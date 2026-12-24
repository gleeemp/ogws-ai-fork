#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>


#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

#include <nw4r/math.h>

extern "C" {
// Extern Functions
void fn_80290CFC(void* pArg);
void* fn_80292294(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_80296E30(void* pDst, void* pArg1, void* pArg2);
void fn_8029C2F8(RPGolCameraStatic* pObj);
f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                const nw4r::math::VEC2* pVecB);
void fn_802A35EC(nw4r::math::_VEC2* pVec, s32 arg, f32 rad);
void fn_802A36E0(const nw4r::math::VEC2* pIn, nw4r::math::VEC2* pOut, f32 rad);
void fn_802A37C8(void* pDst, void* pSrc);
void fn_802A39E0(void* pOut, const void* pIn);
void fn_802A3DE4(void* pArg1, void* pArg2, void* pArg3, int arg4, int arg5,
                 int arg6);
void fn_80295B78(void* pObj);
u32 fn_8029D3AC();
void fn_802957E4(f32* pMtx, const nw4r::math::VEC2* pVec, f32 angle);

// Extern Data
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern void* lbl_804BF908;
f32 lbl_804BF8B8;
f32 lbl_804BF8BC;

extern Unk8029C180Root* lbl_804BF8D0;

extern RPGolConfig* lbl_804BF8C4;
}

extern "C" void fn_8029C5FC(RPGolCameraStatic* pObj, int flag);

/**
 * @brief Resets the two static camera values
 */
extern "C" void fn_8029CA3C() {
    lbl_804BF8B8 = RPGolCamera::scDefaultFovY;
    lbl_804BF8BC = RPGolCamera::scDefaultFovY;
}

/**
 * @brief Destructor
 */
RPGolCameraStatic::~RPGolCameraStatic() {}

/**
 * @brief Constructor
 */
RPGolCameraStatic::RPGolCameraStatic() {
    mState = 1;
}

// TODO(fork): 99.36% registers: retail keeps the bool and the two zero stores
// in r4 and the config pointer in r5; here the bool takes r5 and the pointer r4
/**
 * @brief Starts the camera of this unit
 */
void RPGolCameraStatic::unk14() {
    bool useEntry = false;

    m54 = 0;
    m50 = 1.0f;
    m55 = 0;

    if (lbl_804BF8C4->field_94 == 3 || lbl_804BF8C4->field_94 == 6) {
        useEntry = true;
    }

    if (useEntry) {
        Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;
        nw4r::math::_VEC3 pos;
        nw4r::math::_VEC3* pPos = &pContext->mPos;
        void* pMark = fn_80292294(lbl_804BF868);

        fn_80296E30(&pos, pMark, pPos);
        fn_802A37C8(&mUnk48, &pos);
    } else {
        Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

        mUnk48.x = pContext->field_0x40;
        mUnk48.y = pContext->field_0x44;
    }

    fn_8029C5FC(this, 1);
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, this);
    fn_80290CFC(lbl_804BF868);
}

/**
 * @brief Runs the camera's update from its copy slot
 */
void RPGolCameraStatic::unk18(const RPGolCamera* /* pSrc */) {
    unk14();
}

/**
 * @brief Sets up the camera without an argument
 */
void RPGolCameraStatic::unk1C() {
    fn_8029C5FC(this, 0);
}

/**
 * @brief Gets the point a distance along a direction from a base point
 * fabricated: the inlined helper is inferred from the operand order
 */
static inline void AddScaled(nw4r::math::VEC2& rOut, const nw4r::math::VEC2& rBase,
                             const nw4r::math::VEC2& rDir, f32 scale) {
    rOut.x = rBase.x + rDir.x * scale;
    rOut.y = rBase.y + rDir.y * scale;
}

/**
 * @brief Updates the static camera for this frame
 *
 * @param pObj Object
 * @param flag Whether the field of view is kept
 */
// TODO(fork): 98.74% registers: splitting the m50 +/- 0.05f into two
// statements fixes the load order (member before constant) but the FPR
// allocation still puts m50 in f2 instead of retail's f1; the tilt fmadds
// and FOV tail keep rotated FPRs
extern "C" void fn_8029C5FC(RPGolCameraStatic* pObj, int flag) {
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

    if (pObj->m55 != 0) {
        fn_8029C2F8(pObj);
        return;
    }

    if (pObj->m54 != 0) {
        f32 value = pObj->m50;
        value = value - 0.05f;

        pObj->m50 = value < 0.0f ? 0.0f : value;
    } else {
        f32 value = pObj->m50;
        value = value + 0.05f;

        pObj->m50 = value > 1.0f ? 1.0f : value;
    }

    u16 mode = pContext->mUnk6C;
    bool turn = mode == 6 || mode == 10 || mode == 11;

    if (turn) {
        f32 limit = 0.17453292f;
        Unk8029C180Ctx* pCtx = lbl_804BF8D0->pContext;
        nw4r::math::VEC2* pVecB = (nw4r::math::VEC2*)&pCtx->field_0x40;
        f32 pos[3];

        fn_80296E30(&pos, fn_80292294(lbl_804BF868), &pCtx->mPos);
        fn_802A37C8(&pObj->mUnk48, &pos);

        f32 angle = fn_802A3560(&pObj->mUnk48, pVecB);

        if (angle > limit) {
            f32 result = Remap(-limit, 0.0f, limit, 3.1415927f, angle);

            fn_802A36E0(pVecB, &pObj->mUnk48, result);
        } else if (angle < -limit) {
            f32 result = Remap(limit, 0.0f, -limit, -3.1415927f, angle);

            fn_802A36E0(pVecB, &pObj->mUnk48, result);
        }
    } else {
        pObj->mUnk48.x = pContext->field_0x40;
        pObj->mUnk48.y = pContext->field_0x44;
    }

    f32 vec[2];

    vec[0] = pObj->mUnk48.x;
    vec[1] = -pObj->mUnk48.y;
    vec[0] = -vec[0];

    f32 angle = 0.0f;
    angle += pObj->m50 * 14.0f;

    fn_802957E4((f32*)pObj->mpRow, (nw4r::math::VEC2*)vec,
                0.017453292f * angle);

    f32 scale = pObj->m50;
    nw4r::math::VEC3* pDst = pObj->mpPos;

    pDst->x = pContext->mPos.x;
    f32 f4 = scale * 13.0f + 20.0f;
    pDst->y = pContext->mPos.y;
    f32 f2 = scale * 14.0f + 6.0f;
    pDst->z = pContext->mPos.z;

    pDst = pObj->mpPos;
    pDst->x += vec[0] * f4;

    pDst = pObj->mpPos;
    pDst->y += f2;

    pDst = pObj->mpPos;
    pDst->z += vec[1] * f4;

    if (flag == 0) {
        pObj->mFovY = pObj->m50 * (lbl_804BF8BC - lbl_804BF8B8) + lbl_804BF8B8;
    }
}

/**
 * @brief Updates the static camera's position and view
 *
 * @param pObj Object
 */
// TODO(fork): 99.19% registers: retail keeps vec.x's positive store before
// the negated one, and the x/z updates of mpPos load mpRow in r4 and mpPos in r5
extern "C" void fn_8029C2F8(RPGolCameraStatic* pObj) {
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f1;
    nw4r::math::VEC2 points[5];
    nw4r::math::_VEC3 out;
    nw4r::math::_VEC2 vec;
    nw4r::math::VEC2 to;
    nw4r::math::VEC2 from;

    f32 x = pContext->field_0x40;
    f32 nx = -x;

    pObj->mUnk48.x = x;
    pObj->mUnk48.y = pContext->field_0x44;
    vec.x = x;
    vec.x = nx;
    vec.y = -pObj->mUnk48.y;

    if (fn_8029D3AC() != 0) {
        f28 = 0.5f;
        f1 = -180.0f;
        f31 = 5.0f;
        f30 = 4.7f;
        f29 = 23.0f;
    } else {
        u16 mode = lbl_804BF8D0->pContext->mUnk6C;
        bool turn = mode == 6 || mode == 10 || mode == 11;

        if (turn) {
            f28 = -10.0f;
            f1 = -170.0f;
            f31 = 0.5f;
            f30 = 3.5f;
            f29 = 22.0f;
        } else {
            f28 = -8.0f;
            f1 = -180.0f;
            f31 = 3.5f;
            f30 = 4.0f;
            f29 = 22.0f;
        }
    }

    if (pContext->field_0x80 != 0) {
        f31 = -f31;
    }

    f1 = 0.017453292f * f1;
    if (lbl_804BF8D0->pContext->field_0x80 != 0) {
        f1 = -f1;
    }

    fn_802A35EC(&vec, 0, f1);
    fn_802957E4((f32*)pObj->mpRow, (nw4r::math::VEC2*)&vec,
                0.017453292f * f28);

    nw4r::math::VEC3* pUp = pObj->mpPos;
    pUp->x = pContext->mPos.x;
    pUp->y = pContext->mPos.y;
    pUp->z = pContext->mPos.z;

    pObj->mpPos->x = pObj->mpPos->x +
                          (pObj->mpRow[0].x * f31 + pObj->mpRow[2].x * f29);
    pObj->mpPos->y = pObj->mpPos->y + f30;
    pObj->mpPos->z = pObj->mpPos->z +
                          (pObj->mpRow[0].z * f31 + pObj->mpRow[2].z * f29);

    fn_802A39E0(&to, (const Vec*)pObj->mpRow);
    fn_802A39E0(&from, (const Vec*)pObj->mpPos);

    points[0] = from;
    AddScaled(points[1], from, to, -10.0f);
    AddScaled(points[2], from, to, -5.0f);
    AddScaled(points[3], from, to, 5.0f);
    AddScaled(points[4], from, to, 10.0f);

    f32 savedY = pObj->mpPos->y;
    for (int i = 0; i < 5; i++) {
        fn_802A3DE4(lbl_804BF908, &points[i], &out, 0, 0, 0);
        f32 y = out.y + f30;
        if (y > pObj->mpPos->y) {
            pObj->mpPos->y = y;
        }
    }

    if (pObj->mpPos->y > savedY) {
        f32 diff = pObj->mpPos->y - savedY;

        pObj->mpRow[2].y += diff / f29;
        fn_80295B78(pObj->mpRow);
    }
}

/**
 * @brief Toggles the camera sound of the local player
 *
 * @param pObj Object
 */
extern "C" void fn_8029C180(RPGolCameraStatic* pObj) {
    if (pObj->m54 != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x1F, 1 << lbl_804BF8D0->pContext->field_0x84);

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x20, 1 << lbl_804BF8D0->pContext->field_0x84);
    } else {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x21, 1 << lbl_804BF8D0->pContext->field_0x84);

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x22, 1 << lbl_804BF8D0->pContext->field_0x84);
    }

    pObj->m54 = !pObj->m54;
}

/**
 * @brief Returns the flag at the end of the specified object
 *
 * @param pObj Object
 */
extern "C" u8 fn_8029C178(RPGolCameraStatic* pObj) {
    return pObj->m55;
}
