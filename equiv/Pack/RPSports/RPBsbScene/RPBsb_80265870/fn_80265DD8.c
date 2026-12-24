// Behaviour-equivalent tier: the umpire judges a pitch against the judge's
// boxes and the batter's models, returning whether the field or a model is
// hit. Written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

#include <nw4r/math/math_arithmetic.h>
#include <revolution/MTX/vec.h>

extern "C" void fn_80253060(nw4r::math::VEC3* pOut, RPBsbFieldData* pData);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, const void* pMtx);
extern "C" bool fn_80256FD4(Unk80265870Box* pBox,
                            const nw4r::math::VEC3* pVec);
extern "C" bool fn_802571DC(Unk80265870Box* pBox,
                            const nw4r::math::VEC3* pVec);
extern "C" int fn_80265074(Unk80265870Models* pModels, s32* pOut);
extern "C" int fn_80271178(Unk80265870Judge* pJudge, RPBsbField* pField,
                           int flag);
extern "C" int fn_80265B48(RPBsbUmpire* pObj, Unk80265870Context* pContext,
                           int flag) DECOMP_DONT_INLINE;

/**
 * @brief Judges the position of the field against the judge's boxes
 *
 * @param pObj Object
 * @param state Ball state of the object (1 or 2)
 * @return Whether the field or a model of the object is hit
 */
extern "C" int fn_80265DD8(RPBsbUmpire* pObj, s32 state) {
    Unk80265870Context* pContext = pObj->mpContext;
    RPBsbField* pField = pContext->mpField;
    RPBsbFieldData* pData = pField->mpData;

    nw4r::math::VEC3 dir;
    fn_80253060(&dir, pData);

    Unk80265870Box* pBox = pObj->mpJudge->mpBoxes->mpBox;
    Unk80265870Models* pModels = pContext->mpModels;

    f32 mag = PSVECMag((const Vec*)&dir);
    bool flag = dir.x > 0.0f && dir.z > 0.0f && mag > 0.1f;

    int judge = fn_80271178(pObj->mpJudge, pField, 1);
    bool notStateOne = state != 1;
    bool hit = false;

    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);

    nw4r::math::VEC3 scaled;
    scaled.x = (pos.x + pObj->mUnk160.x) * 0.5f;
    scaled.y = (pos.y + pObj->mUnk160.y) * 0.5f;
    scaled.z = (pos.z + pObj->mUnk160.z) * 0.5f;

    if (pObj->mFlags & 0x2000) {
        if (fn_802571DC(pBox, &pos)) {
            flag = false;
        }
        if (judge != 0 && !fn_80256FD4(pBox, &pos)) {
            flag = false;
        }
        if (!flag && judge != 0 && notStateOne) {
            if (pObj->mFlags & 0x4000) {
                if (fn_80256FD4(pBox, &scaled)) {
                    hit = true;
                }
            } else {
                hit = true;
            }
        }
        if (pModels != NULL && fn_80265074(pModels, NULL) != 0 &&
            notStateOne && !(pObj->mFlags & 0x4000)) {
            hit = true;
        }
    } else if (pData->mUnkAA != 0 && (pObj->mFlags & 0x8000) &&
               !(pObj->mFlags & 0x4000)) {
        hit = true;
    }

    if (fn_80265B48(pObj, pContext, 0) != 0) {
        hit = true;
    }
    return hit;
}
