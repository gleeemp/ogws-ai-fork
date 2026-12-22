#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_801C48F4(RPBsbAreaHit* pObj, void* pAction);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, RPBsbFieldData* pData);
extern "C" void fn_80281A88(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pUnk);

// Extern Data
extern f32 lbl_804BE5FC;

//! @brief Updates the hit target position and advances the hit state
extern "C" void fn_80282398(RPBsbAreaHit* pObj) {
    RPBsbField* pField = pObj->mpField;
    RPBsbFieldData* pData = pField->mpData;
    RPBsbFieldData2* pData2 = pField->mpData2;

    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0: {
        nw4r::math::VEC3 pos;
        fn_80254AD0(&pos, pData);
        pObj->mUnk264.x = pos.x;
        pObj->mUnk264.y = pos.y;
        pObj->mUnk264.z = pos.z;
        if (pData->mUnkAA != 0) {
            switch (pData2->mUnk0C) {
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
                break;
            default:
                pObj->mUnkFC++;
                break;
            }
        }
        break;
    }
    case 1:
        break;
    }
    if (pObj->mUnkF8 > lbl_804BE5FC) {
        fn_801C48F4(pObj, &pObj->mSubActions[5]);
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);
    fn_80281A88(pObj, &pos, &pObj->mUnk264);
}
