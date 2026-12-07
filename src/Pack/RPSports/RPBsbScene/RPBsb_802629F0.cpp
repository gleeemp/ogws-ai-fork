#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

// Declarations of functions defined in other units
extern "C" void fn_8025892C(Unk80260314Obj* pObj, void* pArg);
extern "C" void fn_80258978(void* pOut, Unk80260314Obj* pObj);
extern "C" void fn_80288C24(Unk80288E90* pObj);
extern "C" void fn_80288C2C(Unk80288E90* pObj);
extern "C" void fn_80288D1C(Unk80288E90* pObj);
extern "C" void fn_80288D88(Unk80288E90* pObj);
extern "C" void fn_802859B8(Unk80288E90* pObj);
extern "C" void fn_80258A74(Unk80260314Obj* pObj);
extern "C" void fn_802587B8(Unk80260314Obj* pObj);
extern "C" void fn_801BF308(void* pOut, void* pSrc0, void* pSrc1);
extern "C" void fn_802613E0(Unk80260314Obj* pObj, f32 value);
extern "C" void fn_801BF32C(void* pOut, void* pSrc, f32 value);
extern "C" void fn_80259164(Unk80260314Obj* pObj, void* pSrc, void* pDst);
extern "C" void fn_802590E0(Unk80260314Obj* pObj, f32 value);
extern "C" void fn_8025967C(Unk80260314Obj* pObj);
extern "C" void fn_80258CF8(Unk80260314Obj* pObj, f32 value);
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);
extern "C" void __register_global_object(void* pObject, void* pDestructor, void* pTable);
extern "C" void fn_801BEA7C(void* pObject);

// Declarations of data defined in other units
extern "C" f32 lbl_804A735C[3];
extern char lbl_804A7350[];
extern "C" s8 lbl_804BF7CE;
extern "C" f32 lbl_804A7374[3];
extern char lbl_804A7368[];
extern "C" s8 lbl_804BF7CF;
extern const f32 lbl_804C3660;
extern const f32 lbl_804C3664;
extern const f32 lbl_804BE190;

/**
 * @brief Copies the object's position into its cached vectors
 *
 * @param pObj Object
 */
extern "C" void fn_80263158(Unk80260314Obj* pObj) {
    nw4r::math::VEC3 v;

    fn_80258978(&v, pObj);

    f32 z, y, x;
    x = v.x;
    pObj->mUnk17C.x = x;
    y = v.y;
    pObj->mUnk17C.y = y;
    z = v.z;
    pObj->mUnk17C.z = z;

    pObj->mUnk1C4.x = x;
    pObj->mUnk1C4.y = y;
    pObj->mUnk1C4.z = z;
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263150(Unk80260314Obj* pObj) {
    fn_802859B8(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263148(Unk80260314Obj* pObj) {
    fn_80288D88(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263140(Unk80260314Obj* pObj) {
    fn_80288C2C(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263138(Unk80260314Obj* pObj) {
    fn_80288D1C(pObj->mpUnk230);
}

/**
 * @brief Sets a parameter and initializes the object on first use
 *
 * @param pObj Object
 * @param value Parameter value
 */
extern "C" void fn_802630E8(Unk80260314Obj* pObj, u32 value) {
    s32 prev = pObj->mUnk40C;
    pObj->mUnk410 = value;

    if (prev == 0) {
        fn_8025892C(pObj, &pObj->mUnkDC);
        pObj->mUnk3FF = 0;
    }

    fn_80288C24(pObj->mpUnk230);
}

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262EDC(Unk80260314Obj* pThis, f32 value) {
    Vec v44;
    nw4r::math::VEC3 v38, v2C, v20, v14, v08;

    pThis->mUnk118 = value;
    fn_8025967C(pThis);
    pThis->mpUnk230->unk0C();
    fn_80258CF8(pThis, value);

    fn_80258978(&v38, pThis);
    fn_801BF1CC(&v44, &v38, &pThis->mUnk17C);

    f32 mag = PSVECMag(&v44);
    mag *= lbl_804BE190;
    nw4r::ut::Clamp(mag, lbl_804C3660, lbl_804C3664);

    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, &pThis->mUnk170, value);

    pThis->mUnk164.x += v20.x;
    pThis->mUnk164.y += v20.y;
    pThis->mUnk164.z += v20.z;

    fn_801BF32C(&v2C, &pThis->mUnk164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    pThis->mUnk17C.x = x;
    y = v08.y;
    pThis->mUnk17C.y = y;
    z = v08.z;
    pThis->mUnk17C.z = z;
    pThis->mUnk1C4.x = x;
    pThis->mUnk1C4.y = y;
    pThis->mUnk1C4.z = z;

    if (!lbl_804BF7CE) {
        lbl_804A735C[0] = lbl_804C3664;
        lbl_804A735C[1] = lbl_804C3664;
        lbl_804A735C[2] = lbl_804C3664;

        __register_global_object(lbl_804A735C, (void*)fn_801BEA7C, lbl_804A7350);
        lbl_804BF7CE = 1;
    }

    fn_80259164(pThis, lbl_804A735C, &pThis->mMtx7C);
    fn_802590E0(pThis, value);
    pThis->VF_0x64(value);
    pThis->VF_0x68(lbl_804C3664);
}

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262D54(Unk80260314Obj* pThis, f32 value) {
    nw4r::math::VEC3 v2C, v20, v14, v08;

    pThis->mUnk118 = value;
    pThis->mpUnk230->unk0C();
    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, &pThis->mUnk170, value);

    pThis->mUnk164.x += v20.x;
    pThis->mUnk164.y += v20.y;
    pThis->mUnk164.z += v20.z;

    fn_801BF32C(&v2C, &pThis->mUnk164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    pThis->mUnk17C.x = x;
    y = v08.y;
    pThis->mUnk17C.y = y;
    z = v08.z;
    pThis->mUnk17C.z = z;
    pThis->mUnk1C4.x = x;
    pThis->mUnk1C4.y = y;
    pThis->mUnk1C4.z = z;

    if (!lbl_804BF7CF) {
        lbl_804A7374[0] = lbl_804C3664;
        lbl_804A7374[1] = lbl_804C3664;
        lbl_804A7374[2] = lbl_804C3664;

        __register_global_object(lbl_804A7374, (void*)fn_801BEA7C, lbl_804A7368);
        lbl_804BF7CF = 1;
    }

    fn_80259164(pThis, lbl_804A7374, &pThis->mMtx7C);
    fn_802590E0(pThis, value);
}

/**
 * @brief Updates the scene object
 *
 * @param pThis Object
 */
extern "C" void fn_80262A98(Unk80260314Obj* pThis) {
    nw4r::math::VEC3 v20, v14, v08;

    fn_80258A74(pThis);

    pThis->VF_0x3C();
    pThis->VF_0x40();

    Unk80263878Obj* pMtx = pThis->mpMtx258;
    pMtx->mMtx._00 = pThis->mMtx25C._00;
    pMtx->mMtx._01 = pThis->mMtx25C._01;
    pMtx->mMtx._02 = pThis->mMtx25C._02;
    pMtx->mMtx._03 = pThis->mMtx25C._03;
    pMtx->mMtx._10 = pThis->mMtx25C._10;
    pMtx->mMtx._11 = pThis->mMtx25C._11;
    pMtx->mMtx._12 = pThis->mMtx25C._12;
    pMtx->mMtx._13 = pThis->mMtx25C._13;
    pMtx->mMtx._20 = pThis->mMtx25C._20;
    pMtx->mMtx._21 = pThis->mMtx25C._21;
    pMtx->mMtx._22 = pThis->mMtx25C._22;
    pMtx->mMtx._23 = pThis->mMtx25C._23;
    pThis->mpMtx258->unk18();

    if (pThis->mUnkF4) {
        if (pThis->mUnk248) {
            if (pThis->mpUnk64->mUnk0C != pThis->mUnk24C) {
                pThis->mpUnk238->fade();
                pThis->mpUnk23C->fade();

                pThis->mUnk248 = 0;
                if (pThis->mUnkF4) {
                    pThis->mUnk248 = 1;

                    switch (pThis->mpUnk64->mUnk0C) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        pThis->mpUnk238->create();
                        break;
                    case 5:
                        break;
                    case 6:
                    case 7:
                        pThis->mpUnk23C->create();
                        break;
                    }

                    pThis->mUnk24C = pThis->mpUnk64->mUnk0C;
                }
            }
        }

        pThis->mpMtx258->unk1C();

        if (pThis->mpMtx28C != NULL) {
            pThis->mpMtx28C->unk1C();
        }
        if (pThis->mpMtx290 != NULL) {
            pThis->mpMtx290->unk1C();
        }

        fn_802587B8(pThis);
    }

    fn_801BF308(&v14, &pThis->mUnk1C4, &pThis->mUnk1D0);
    pThis->mpUnk238->setPos(v14);
    pThis->mpUnk238->update();

    fn_801BF308(&v08, &pThis->mUnk1C4, &pThis->mUnk1D0);
    pThis->mpUnk23C->setPos(v08);
    pThis->mpUnk23C->update();

    pThis->mpUnk240->setMtx(pThis->mMtx1DC);
    pThis->mpUnk240->update();

    fn_80258978(&v20, pThis);
    pThis->mpSound5C->unk48(&v20);
}

/**
 * @brief Updates the scene object
 *
 * @param pObj Object
 */
extern "C" void fn_802629F0(Unk80260314Obj* pObj) {
    nw4r::math::VEC3 v1, v0;

    fn_80258A74(pObj);

    pObj->VF_0x40();

    fn_802587B8(pObj);
    fn_801BF308(&v0, &pObj->mUnk1C4, &pObj->mUnk1D0);

    pObj->mpUnk238->setPos(v0);
    pObj->mpUnk238->update();

    fn_80258978(&v1, pObj);

    pObj->mpSound5C->unk48(&v1);
}
