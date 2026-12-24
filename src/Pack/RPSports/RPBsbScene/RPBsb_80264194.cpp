#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80264194.h>

#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_802539B8(RPBsbField* pDst, RPBsbField* pSrc);
extern "C" void* fn_80254340(void* pObj);
extern "C" void fn_80254AD0(Vec* pOut, const void* pObj);
extern "C" s32 fn_80256B7C(void* pMgr, void* pArg, void* pObj);
extern "C" void fn_802573EC(Vec* pOut, void* pMgr, s32 id);
extern "C" void fn_80257418(Vec* pOut, void* pMgr, s32 id);
extern "C" void fn_80258978(Vec* pOut, const Unk80260314Obj* pObj);
extern "C" void fn_802589C0(void* pObj, void* pArg);
extern "C" s32 fn_802629CC(Unk80260314Obj* pObj);
extern "C" void fn_80263138(Unk80260314Obj* pObj);
extern "C" void fn_80263140(Unk80260314Obj* pObj);
extern "C" void fn_80263150(Unk80260314Obj* pObj, const Vec* pVec, int flag);
extern "C" void fn_80263158(Unk80260314Obj* pObj);
extern "C" void fn_802631B0(Unk80260314Obj* pObj);
extern "C" void fn_802631C8(Unk80260314Obj* pObj, f32 scale, f32 factor);
extern "C" void fn_80263EEC(void* pObj);
extern "C" void fn_801BEB18(Mtx mtx);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pIn, f32 scale);

extern "C" void fn_80265264(Vec* pOut,
                            Unk80260314Obj* pModel) DECOMP_DONT_INLINE;

extern "C" void fn_80264194(RPBsbFielders* pObj, const Vec* pVec);
extern "C" void fn_80264390(RPBsbFielders* pObj, const Vec* pVec);
extern "C" void fn_8026459C(RPBsbFielders* pObj, const Vec* pVec);
extern "C" void fn_80264718(RPBsbFielders* pObj);
extern "C" void fn_80264880(RPBsbFielders* pObj, f32 f1);
extern "C" void fn_80264A14(RPBsbFielders* pObj, f32);
extern "C" void fn_80264B18(RPBsbFielders* pObj, void* pArg);
extern "C" Unk80260314Obj* fn_80264E68(RPBsbFielders* pObj, s32 index);
extern "C" int fn_80264E78(void*, s32 index);
extern "C" void fn_80264E98(Vec* pOut, RPBsbFielders* pObj);
extern "C" void fn_80264EB4(Vec* pOut, RPBsbFielders* pObj);
extern "C" u8 fn_80264ED0(RPBsbFielders* pObj);
extern "C" void fn_80264EE0(Vec* pOut, RPBsbFielders* pObj);
extern "C" int fn_80264EEC(RPBsbFielders* pObj);
extern "C" int fn_80264F58(RPBsbFielders* pObj, s32* pOut);
extern "C" int fn_80265008(RPBsbFielders* pObj);
extern "C" int fn_80265074(RPBsbFielders* pObj, s32* pOut);
extern "C" void fn_80265108(RPBsbFielders* pObj, s32 value);
extern "C" void fn_8026516C(RPBsbFielders* pObj);
extern "C" void fn_802651C4(RPBsbFielders* pObj);
extern "C" void fn_80265280(RPBsbFielders* pObj);
extern "C" void fn_802652CC(RPBsbFielders* pObj);
extern "C" void fn_80265350(RPBsbFielders* pObj);
extern "C" void fn_8026542C(RPBsbFielders* pObj);
extern "C" void fn_80265498(RPBsbFielders* pObj);
extern "C" void fn_80265590(RPBsbFielders* pObj, s32, s32 index, Unk80260314Obj* pModel);
extern "C" void fn_802655A0(RPBsbFielders* pObj, void* p44);

/**
 * @brief Constructor
 */
RPBsbFielders::RPBsbFielders()
    : mState(0), m08(0), mIndex(-1), m10(0.0f), mp14(NULL), mp18(NULL),
      mp1C(NULL), mp44(NULL), m48(0) {
    for (int i = 0; i < 9; i++) {
        mpModels[i] = NULL;
    }
}

/**
 * @brief Destructor
 */
RPBsbFielders::~RPBsbFielders() {}

/**
 * @brief Creates the two sub objects
 */
extern "C" void fn_802655A0(RPBsbFielders* pObj, void* p44) {
    pObj->mp44 = p44;

    RPBsbField* pSub = (RPBsbField*)::operator new(0x94);
    if (pSub != NULL) {
        pSub = (RPBsbField*)fn_80254340(pSub);
    }
    pObj->mp18 = pSub;

    pSub = (RPBsbField*)::operator new(0x94);
    if (pSub != NULL) {
        pSub = (RPBsbField*)fn_80254340(pSub);
    }
    pObj->mp1C = pSub;
}

/**
 * @brief Stores a model in the table
 */
extern "C" void fn_80265590(RPBsbFielders* pObj, s32, s32 index, Unk80260314Obj* pModel) {
    pObj->mpModels[index] = pModel;
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_80265498(RPBsbFielders* pObj) {
    pObj->mState = 0;
    pObj->mp18->VF_14();
    pObj->mp1C->VF_14();
    pObj->mIndex = -1;
    pObj->mC0 = 0.0f;
    pObj->mBC = 0.0f;
    pObj->mB8 = 0.0f;
    pObj->mCC = 0.0f;
    pObj->mC8 = 0.0f;
    pObj->mC4 = 0.0f;
    pObj->mD8 = 0.0f;
    pObj->mD4 = 0.0f;
    pObj->mD0 = 0.0f;

    for (s32 i = 0; i < 9; i++) {
        pObj->m4C[i] = 0;
        pObj->m70[i] = 0;
        pObj->m94[i] = 0;
    }
}

/**
 * @brief Calls the second update of the nine models
 */
extern "C" void fn_8026542C(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->VF_0x2C();
        fn_802631B0(pModel);
    }
}

/**
 * @brief Stores the matrix of the models
 */
extern "C" void fn_80265350(RPBsbFielders* pObj) {
    Vec pos;
    fn_802573EC(&pos, pObj->mp44, pObj->m08);
    Mtx mtx;
    fn_801BEB18(mtx);
    mtx[0][3] = pos.x;
    mtx[1][3] = pos.y;
    mtx[2][3] = pos.z;

    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->mMtx7C._00 = mtx[0][0];
        pModel->mMtx7C._01 = mtx[0][1];
        pModel->mMtx7C._02 = mtx[0][2];
        pModel->mMtx7C._03 = mtx[0][3];
        pModel->mMtx7C._10 = mtx[1][0];
        pModel->mMtx7C._11 = mtx[1][1];
        pModel->mMtx7C._12 = mtx[1][2];
        pModel->mMtx7C._13 = mtx[1][3];
        pModel->mMtx7C._20 = mtx[2][0];
        pModel->mMtx7C._21 = mtx[2][1];
        pModel->mMtx7C._22 = mtx[2][2];
        pModel->mMtx7C._23 = mtx[2][3];
        fn_80263158(pModel);
    }
}

/**
 * @brief Stores the position of each model
 */
extern "C" void fn_802652CC(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        Vec pos;
        fn_80257418(&pos, pObj->mp44, pModel->mUnk114);
        pModel->mUnk1B8.x = pos.x;
        pModel->mUnk1B8.y = pos.y;
        pModel->mUnk1B8.z = pos.z;
    }
}

/**
 * @brief Resets the nine models
 */
extern "C" void fn_80265280(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        fn_80263138(pObj->mpModels[i]);
    }
}

/**
 * @brief Copies the model position vector
 */
extern "C" void fn_80265264(Vec* pOut, Unk80260314Obj* pModel) {
    pOut->x = pModel->mUnk1B8.x;
    pOut->y = pModel->mUnk1B8.y;
    pOut->z = pModel->mUnk1B8.z;
}

/**
 * @brief Sets up the nine models
 */
extern "C" void fn_802651C4(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        Vec pos;
        fn_80265264(&pos, pModel);
        fn_80263150(pModel, &pos, 1);
        if (fn_802629CC(pModel) != 0) {
            fn_802631C8(pModel, 2.0f, 1.0f);
        } else {
            fn_802631C8(pModel, 3.0f, 1.0f);
        }
    }
}

/**
 * @brief Calls the first update of the nine models
 */
extern "C" void fn_8026516C(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->VF_0x44();
    }
}

/**
 * @brief Resets the models that do not carry the value
 */
extern "C" void fn_80265108(RPBsbFielders* pObj, s32 value) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (value != pModel->mUnk114) {
            fn_80263140(pModel);
        }
    }
}

/**
 * @brief Finds the first model that reports a hit of another kind
 */
extern "C" int fn_80265074(RPBsbFielders* pObj, s32* pOut) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x50() != 0) {
            if (pOut != NULL) {
                *pOut = pModel->mUnk114;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Tests whether a model reports a hit
 */
extern "C" int fn_80265008(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x5C() != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Finds the first model that reports a hit
 */
extern "C" int fn_80264F58(RPBsbFielders* pObj, s32* pOut) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x54() != 0 ||
            pModel->VF_0x58() != 0) {
            if (pOut != NULL) {
                *pOut = pModel->mUnk114;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Tests whether every model is ready
 */
extern "C" int fn_80264EEC(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x4C() == 0) {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief Copies the character position
 */
extern "C" void fn_80264EE0(Vec* pOut, RPBsbFielders* pObj) {
    fn_80254AD0(pOut, pObj->mp18->mpData);
}

/**
 * @brief Tests whether the character is registered
 */
extern "C" u8 fn_80264ED0(RPBsbFielders* pObj) {
    return pObj->mp18->mpData->mUnkAB;
}

/**
 * @brief Copies the first stored vector
 */
extern "C" void fn_80264EB4(Vec* pOut, RPBsbFielders* pObj) {
    pOut->x = pObj->mB8;
    pOut->y = pObj->mBC;
    pOut->z = pObj->mC0;
}

/**
 * @brief Copies the second stored vector
 */
extern "C" void fn_80264E98(Vec* pOut, RPBsbFielders* pObj) {
    pOut->x = pObj->mC4;
    pOut->y = pObj->mC8;
    pOut->z = pObj->mCC;
}

/**
 * @brief Tests whether the index is a player index
 */
extern "C" int fn_80264E78(void*, s32 index) {
    if (index >= 1 && index <= 6) {
        return 1;
    } else {
        return 0;
    }
}

/**
 * @brief Gets the model at the index
 */
extern "C" Unk80260314Obj* fn_80264E68(RPBsbFielders* pObj, s32 index) {
    return pObj->mpModels[index];
}

/**
 * @brief Finds the model of a fielding position
 */
static inline Unk80260314Obj* FindModel(RPBsbFielders* pObj, s32 value) {
    for (int i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (value == pModel->mUnk114) {
            return pModel;
        }
    }
    return NULL;
}

/**
 * @brief Gives every model its place in the batting order
 */
static inline void SetPositions(RPBsbFielders* pObj) {
    for (s32 i = 0; i < 9; i++) {
        s32 value = pObj->m4C[i];
        FindModel(pObj, value)->mUnk400 = i;
    }
}

/**
 * @brief Follows the ball and moves the fielders
 */
void RPBsbFielders::calc(f32 f1) {
    s32 state = mState;
    RPBsbField* pField = mp14;

    switch (state) {
    case 0:
        if (pField->mpData->mUnkAD != 0) {
            fn_802539B8(mp1C, pField);
            mState = 10;
        }
        break;
    case 10: {
        fn_802539B8(mp18, pField);
        fn_80264A14(this, f1);

        Vec pos1;
        fn_80254AD0(&pos1, mp18->mpData);
        fn_8026459C(this, &pos1);

        SetPositions(this);

        Vec pos2;
        fn_80254AD0(&pos2, mp18->mpData);
        fn_80264390(this, &pos2);
        Vec pos3;
        fn_80254AD0(&pos3, mp18->mpData);
        fn_80264194(this, &pos3);
        fn_80263EEC(this);
        m10 = 0.0f;
        mState++;
        break;
    }
    case 11:
        fn_80264880(this, f1);
        fn_80264718(this);
        static f32 sWait = 3.0f;
        m10 += f1;
        if (m10 > sWait) {
            mState = 10;
        }
        break;
    }

    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = mpModels[i];
        pModel->mpUnk54 = (Unk80260314Model*)pField;
        pModel->VF_0x30(f1);
    }
}

/**
 * @brief Draws the fielders
 */
void RPBsbFielders::draw() {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = mpModels[i];
        if (pModel != NULL) {
            pModel->mUnkE8.x = mD0;
            pModel->mUnkE8.y = mD4;
            pModel->mUnkE8.z = mD8;
            pModel->VF_0x34();
        }
    }
}

/**
 * @brief Releases the nine models
 */
extern "C" void fn_80264B18(RPBsbFielders* pObj, void* pArg) {
    for (s32 i = 0; i < 9; i++) {
        if (pObj->mpModels[i] != NULL) {
            fn_802589C0(pObj->mpModels[i], pArg);
        }
    }
}

/**
 * @brief Follows the model position of the first sub object
 */
extern "C" void fn_80264A14(RPBsbFielders* pObj, f32) {
    RPBsbField* pSub = pObj->mp18;
    RPBsbFieldData* pChar = pSub->mpData;

    static RPBsbFieldData2 sHit;

    static s32 sStepNum = 60;
    static f32 sStep = 1.0f;
    for (s32 i = 0; i < sStepNum; i++) {
        pSub->VF_18(sStep);
        if (fn_80256B7C(pObj->mp44, &sHit, pSub) != 0) {
            Vec pos;
            fn_80254AD0(&pos, pChar);
            pObj->mC4 = pos.x;
            pObj->mC8 = pos.y;
            pObj->mCC = pos.z;
            pObj->mC8 = 0.0f;
        }
    }
}

/**
 * @brief Registers the global object once and follows the nearest model
 */
extern "C" void fn_80264880(RPBsbFielders* pObj, f32 f1) {
    RPBsbFieldData* pChar = pObj->mp1C->mpData;
    RPBsbField* pSub = pObj->mp1C;

    static RPBsbFieldData2 sHit;

    if (pChar->mUnkAB != 0) {
        return;
    }

    static s32 sStepNum = 60;
    static f32 sStep = 1.0f;
    f32 f31 = 0.0f;
    for (s32 i = 0; i < sStepNum; i++) {
        Vec a;
        fn_80254AD0(&a, pChar);
        pSub->VF_18(sStep * f1);
        Vec b;
        fn_80254AD0(&b, pChar);

        if (fn_80256B7C(pObj->mp44, &sHit, pSub) != 0) {
            pObj->mB8 = b.x;
            pObj->mBC = b.y;
            pObj->mC0 = b.z;
            pObj->mBC = 0.0f;
            break;
        }
        if (b.y < f31) {
            Vec cross;
            fn_801BF308(&cross, &a, &b);
            Vec dir;
            fn_801BF32C(&dir, &cross, 0.5f);
            pObj->mB8 = dir.x;
            pObj->mBC = dir.y;
            pObj->mC0 = dir.z;
            pObj->mBC = 0.0f;
            pChar->mUnkAB = 1;
            break;
        }
    }
}

/**
 * @brief Selects the nearest model to the stored position
 */
extern "C" void fn_80264718(RPBsbFielders* pObj) {
    RPBsbFieldData* pChar = pObj->mp1C->mpData;
    Vec pos;
    pos.x = pObj->mB8;
    pos.y = pObj->mBC;
    pos.z = pObj->mC0;

    if (pObj->mIndex >= 0) {
        return;
    }
    if (pChar->mUnkAB == 0) {
        return;
    }
    bool flag = pos.x * pos.x + pos.y * pos.y + pos.z * pos.z <= 0.00000011920929f;
    if (flag) {
        return;
    }

    f32 lengths[9];
    for (s32 i = 0; i < 9; i++) {
        Vec sub;
        Vec modelPos;
        fn_80258978(&modelPos, pObj->mpModels[i]);
        fn_801BF1CC(&sub, &pos, &modelPos);
        lengths[i] = PSVECMag(&sub);
    }

    Unk80260314Obj* pModel;
    s32 best = -1;
    f32 bestLen = 9999.9f;
    for (s32 i = 0; i < 9; i++) {
        pModel = pObj->mpModels[i];
        if (lengths[i] < bestLen) {
            best = pModel->mUnk10C;
            bestLen = lengths[i];
        }
    }
    static f32 sNear = 10.0f;
    if (bestLen < sNear) {
        pObj->mIndex = best;
    }
}

/**
 * @brief Picks a free slot for the nearest model
 */
extern "C" void fn_8026459C(RPBsbFielders* pObj, const Vec* pVec) {
    f32 lengths[9];

    for (s32 i = 0; i < 9; i++) {
        Vec sub;
        Vec pos;
        fn_80258978(&pos, pObj->mpModels[i]);
        fn_801BF1CC(&sub, pVec, &pos);
        lengths[i] = PSVECMag(&sub);
        pObj->m4C[i] = 0;
    }

    Unk80260314Obj* pModel;
    for (s32 i = 0; i < 9; i++) {
        f32 w = lengths[i];
        s32 rank = 0;

        for (s32 k = 0; k < 9; k++) {
            if (lengths[k] < w) {
                rank++;
            }
        }

        pModel = pObj->mpModels[i];
        for (s32 j = 0; j < 9; j++) {
            if (pObj->m4C[rank] == 0) {
                pObj->m4C[rank] = pModel->mUnk114;
                break;
            }
            rank++;
        }
    }
}

/**
 * @brief Picks a free slot for the four nearest of the first models
 */
extern "C" void fn_80264390(RPBsbFielders* pObj, const Vec* pVec) {
    f32 weights[9];

    for (s32 i = 2; i <= 5; i++) {
        Vec tmp;
        fn_80258978(&tmp, pObj->mpModels[i]);
        Vec dir;
        dir.y = pVec->y;
        tmp.y = 0.0f;
        dir.x = pVec->x;
        dir.z = pVec->z;
        dir.y = 0.0f;

        if (tmp.x != 0.0f || tmp.y != 0.0f || tmp.z != 0.0f) {
            PSVECNormalize(&tmp, &tmp);
        }
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
            PSVECNormalize(&dir, &dir);
        }

        f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&tmp,
                                      (const nw4r::math::VEC3*)&dir);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }

        pObj->m70[i] = 0;
        weights[i] = -1.0f * dot + 1.0f;
    }

    Unk80260314Obj* pModel;
    for (s32 i = 2; i <= 5; i++) {
        f32 w = weights[i];
        s32 rank = 0;

        for (s32 k = 0; k < 4; k++) {
            if (weights[k + 2] < w) {
                rank++;
            }
        }

        pModel = pObj->mpModels[i];
        s32 slot = rank + 2;
        for (s32 j = 0; j < 4; j++) {
            if (pObj->m70[slot] == 0) {
                pObj->m70[slot] = pModel->mUnk114;
                break;
            }
            slot++;
        }
    }
}

/**
 * @brief Picks a free slot for the three heaviest of the last models
 */
extern "C" void fn_80264194(RPBsbFielders* pObj, const Vec* pVec) {
    f32 weights[9];

    for (s32 i = 6; i <= 8; i++) {
        Vec tmp;
        fn_80258978(&tmp, pObj->mpModels[i]);
        Vec dir;
        dir.y = pVec->y;
        tmp.y = 0.0f;
        dir.x = pVec->x;
        dir.z = pVec->z;
        dir.y = 0.0f;

        if (tmp.x != 0.0f || tmp.y != 0.0f || tmp.z != 0.0f) {
            PSVECNormalize(&tmp, &tmp);
        }
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
            PSVECNormalize(&dir, &dir);
        }

        f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&tmp,
                                      (const nw4r::math::VEC3*)&dir);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }

        pObj->m94[i] = 0;
        weights[i] = -1.0f * dot + 1.0f;
    }

    Unk80260314Obj* pModel;
    for (s32 i = 6; i <= 8; i++) {
        f32 w = weights[i];
        s32 rank = 0;

        for (s32 k = 0; k < 3; k++) {
            if (weights[k + 6] < w) {
                rank++;
            }
        }

        pModel = pObj->mpModels[i];
        s32 slot = rank + 6;
        for (s32 j = 0; j < 3; j++) {
            if (pObj->m94[slot] == 0) {
                pObj->m94[slot] = pModel->mUnk114;
                break;
            }
            slot++;
        }
    }
}

//! Retail runs an empty initialiser for this file; what it built is not known
static nw4r::math::VEC3 sUnused;
