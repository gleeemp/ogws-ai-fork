// Behaviour-equivalent tier: advances the glove shadow's blend timer while the camera is fading it in,
// rebuilds the shadow matrix from the camera's pose, then updates the camera's own matrix.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Extern Functions
extern "C" void fn_802E8F4C(void* pMtx, u32 arg1, u8* pArg2, u8* pArg3, f32 value);
extern "C" void CalcMatrix__11RPGrpCameraFv(void* pObj);
extern "C" void PSMTXCopy(const f32 (*pSrc)[4], f32 (*pDst)[4]);

// Extern Data
extern f32 lbl_804BDC30;
extern f32 lbl_804C50DC;

/**
 * @brief Advances the glove's shadow blend timer
 */
extern "C" void fn_802E9494(Unk802E9604Cam* pCam) {
    if (pCam->mUnk178 == 1 && !pCam->mUnk218) {
        *(u32*)((u8*)pCam + 0x10C) = 0;

        f32 time = (f32)pCam->mUnk210;
        pCam->mUnk20C += lbl_804BDC30;

        if (pCam->mUnk20C >= time) {
            pCam->mUnk178 = 0;
            pCam->mUnk208 = lbl_804C50DC;
            pCam->mUnk20C = time;
        } else {
            pCam->mUnk208 = pCam->mUnk20C / time;
        }

        f32 mtx[12];
        fn_802E8F4C(mtx, pCam->mUnk17C, (u8*)&pCam->mUnk180,
                    (u8*)&pCam->mUnk1C4, pCam->mUnk208);
        PSMTXCopy((const f32(*)[4])mtx, (f32(*)[4]) & ((u8*)pCam)[0x60]);
    }

    pCam->mUnk218 = false;
    CalcMatrix__11RPGrpCameraFv(pCam);
}
