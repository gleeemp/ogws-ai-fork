#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

// Extern Data
extern "C" u32 lbl_803C5C30[]; // vtable of the object below
extern u8 lbl_804A73B0[];
extern RPBsbFieldData2 lbl_804A73C0;
extern u8 lbl_804A73D8[];
extern RPBsbFieldData2 lbl_804A73E8;
s8 lbl_804BF7D8;
f32 lbl_804BE1B8 = 3.0f;
s32 lbl_804BE1BC = 60;
f32 lbl_804BE1C0 = 1.0f;
s32 lbl_804BE1C4 = 60;
f32 lbl_804BE1C8 = 1.0f;
f32 lbl_804BE1CC = 10.0f;
extern "C" s32 lbl_804BE1EC;
extern "C" s8 lbl_804BF7D9;

// Extern Functions
extern "C" void __register_global_object(void* pObject, void* pDtor, void* pReg);
extern "C" void fn_802539B8(RPBsbField* pDst, RPBsbField* pSrc);
extern "C" void* fn_80254340(void* pObj);
extern "C" void fn_80254AD0(Vec* pOut, const void* pObj);
extern "C" void fn_80256850(void);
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

/**
 * @brief Object managed by this unit
 */
struct Unk80264194 {
    void* mpVtbl;                 // at 0x0
    s32 mState;                   // at 0x4
    s32 m08;                      // at 0x8
    s32 mIndex;                   // at 0xC
    f32 m10;                      // at 0x10
    RPBsbField* mp14;             // at 0x14 (source of the copies)
    RPBsbField* mp18;             // at 0x18
    RPBsbField* mp1C;             // at 0x1C
    Unk80260314Obj* mpModels[9];  // at 0x20
    void* mp44;                   // at 0x44
    s32 m48;                      // at 0x48
    s32 m4C[9];                   // at 0x4C
    s32 m70[9];                   // at 0x70
    s32 m94[9];                   // at 0x94
    f32 mB8;                      // at 0xB8
    f32 mBC;                      // at 0xBC
    f32 mC0;                      // at 0xC0
    f32 mC4;                      // at 0xC4
    f32 mC8;                      // at 0xC8
    f32 mCC;                      // at 0xCC
    f32 mD0;                      // at 0xD0
    f32 mD4;                      // at 0xD4
    f32 mD8;                      // at 0xD8
};

/**
 * @brief One row of the score table the two getters below index (0x28 bytes)
 *
 * A row is a header of four words the unit does not read, then the counters
 * from 0x10 to the next row.
 *
 * TODO(fork): no unit names the object the table belongs to, and the count
 * lbl_804BE1EC holds may exceed the six counters that fit in a row.
 */
struct Unk80264194Row {
    char unk00[0x10]; // at 0x0
    s32 mCounts[6];   // at 0x10
};

extern "C" void fn_80265264(Vec* pOut, Unk80260314Obj* pModel);

/**
 * @brief Picks a free slot for the three heaviest of the last models
 */
extern "C" void fn_80264194(Unk80264194* pObj, const Vec* pVec) {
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

/**
 * @brief Picks a free slot for the four nearest of the first models
 */
extern "C" void fn_80264390(Unk80264194* pObj, const Vec* pVec) {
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
 * @brief Picks a free slot for the nearest model
 */
extern "C" void fn_8026459C(Unk80264194* pObj, const Vec* pVec) {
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
 * @brief Selects the nearest model to the stored position
 */
extern "C" void fn_80264718(Unk80264194* pObj) {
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
    if (bestLen < lbl_804BE1CC) {
        pObj->mIndex = best;
    }
}

/**
 * @brief Registers the global object once and follows the nearest model
 */
extern "C" void fn_80264880(Unk80264194* pObj, f32 f1) {
    RPBsbFieldData* pChar = pObj->mp1C->mpData;
    RPBsbField* pSub = pObj->mp1C;

    if (lbl_804BF7D9 == 0) {
        lbl_804A73E8.mUnk10 = 0xD;
        lbl_804A73E8.mUnk14 = 1;
        lbl_804A73E8.mUnk15 = 0;
        __register_global_object(&lbl_804A73E8, (void*)fn_80256850, lbl_804A73D8);
        lbl_804BF7D9 = 1;
    }

    if (pChar->mUnkAB != 0) {
        return;
    }

    f32 f31 = 0.0f;
    for (s32 i = 0; i < lbl_804BE1C4; i++) {
        Vec a;
        fn_80254AD0(&a, pChar);
        pSub->VF_18(lbl_804BE1C8 * f1);
        Vec b;
        fn_80254AD0(&b, pChar);

        if (fn_80256B7C(pObj->mp44, &lbl_804A73E8, pSub) != 0) {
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
 * @brief Follows the model position of the first sub object
 */
extern "C" void fn_80264A14(Unk80264194* pObj, f32) {
    RPBsbField* pSub = pObj->mp18;
    RPBsbFieldData* pChar = pSub->mpData;

    if (lbl_804BF7D8 == 0) {
        lbl_804A73C0.mUnk10 = 0xD;
        lbl_804A73C0.mUnk14 = 1;
        lbl_804A73C0.mUnk15 = 0;
        __register_global_object(&lbl_804A73C0, (void*)fn_80256850, lbl_804A73B0);
        lbl_804BF7D8 = 1;
    }

    for (s32 i = 0; i < lbl_804BE1BC; i++) {
        pSub->VF_18(lbl_804BE1C0);
        if (fn_80256B7C(pObj->mp44, &lbl_804A73C0, pSub) != 0) {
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
 * @brief Releases the nine models
 */
extern "C" void fn_80264B18(Unk80264194* pObj, void* pArg) {
    for (s32 i = 0; i < 9; i++) {
        if (pObj->mpModels[i] != NULL) {
            fn_802589C0(pObj->mpModels[i], pArg);
        }
    }
}

/**
 * @brief Updates the position of the nine models
 */
extern "C" void fn_80264B7C(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel != NULL) {
            pModel->mUnkE8.x = pObj->mD0;
            pModel->mUnkE8.y = pObj->mD4;
            pModel->mUnkE8.z = pObj->mD8;
            pModel->VF_0x34();
        }
    }
}

/**
 * @brief Advances the state machine of this object
 */
// TODO(fork): 97.07% registers: the nine-way model lookup keeps the value in r6 and the pointer in r3 against retail's r3/r6, and the m10 store sits after the branch; all else pairs.
extern "C" void fn_80264C00(Unk80264194* pObj, f32 f1) {
    s32 state = pObj->mState;
    RPBsbField* pField = pObj->mp14;

    switch (state) {
    case 0:
        if (pField->mpData->mUnkAD != 0) {
            fn_802539B8(pObj->mp1C, pField);
            pObj->mState = 10;
        }
        break;
    case 10: {
        fn_802539B8(pObj->mp18, pField);
        fn_80264A14(pObj, f1);

        Vec pos1;
        fn_80254AD0(&pos1, pObj->mp18->mpData);
        fn_8026459C(pObj, &pos1);

        for (s32 i = 0; i < 9; i++) {
            Unk80260314Obj* pModel;
            s32 value = pObj->m4C[i];
            if (pObj->mpModels[0]->mUnk114 == value) {
                pModel = pObj->mpModels[0];
            } else if (pObj->mpModels[1]->mUnk114 == value) {
                pModel = pObj->mpModels[1];
            } else if (pObj->mpModels[2]->mUnk114 == value) {
                pModel = pObj->mpModels[2];
            } else if (pObj->mpModels[3]->mUnk114 == value) {
                pModel = pObj->mpModels[3];
            } else if (pObj->mpModels[4]->mUnk114 == value) {
                pModel = pObj->mpModels[4];
            } else if (pObj->mpModels[5]->mUnk114 == value) {
                pModel = pObj->mpModels[5];
            } else if (pObj->mpModels[6]->mUnk114 == value) {
                pModel = pObj->mpModels[6];
            } else if (pObj->mpModels[7]->mUnk114 == value) {
                pModel = pObj->mpModels[7];
            } else if (pObj->mpModels[8]->mUnk114 == value) {
                pModel = pObj->mpModels[8];
            } else {
                pModel = NULL;
            }
            pModel->mUnk400 = i;
        }

        Vec pos2;
        fn_80254AD0(&pos2, pObj->mp18->mpData);
        fn_80264390(pObj, &pos2);
        Vec pos3;
        fn_80254AD0(&pos3, pObj->mp18->mpData);
        fn_80264194(pObj, &pos3);
        fn_80263EEC(pObj);
        pObj->m10 = 0.0f;
        pObj->mState++;
        break;
    }
    case 11:
        fn_80264880(pObj, f1);
        fn_80264718(pObj);
        f32 time = pObj->m10 + f1;
        if (time > lbl_804BE1B8) {
            pObj->mState = 10;
        }
        pObj->m10 = time;
        break;
    }

    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->mpUnk54 = (Unk80260314Model*)pField;
        pModel->VF_0x30(f1);
    }
}

/**
 * @brief Gets the model at the index
 */
extern "C" Unk80260314Obj* fn_80264E68(Unk80264194* pObj, s32 index) {
    return pObj->mpModels[index];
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
 * @brief Copies the second stored vector
 */
extern "C" void fn_80264E98(Vec* pOut, Unk80264194* pObj) {
    pOut->x = pObj->mC4;
    pOut->y = pObj->mC8;
    pOut->z = pObj->mCC;
}

/**
 * @brief Copies the first stored vector
 */
extern "C" void fn_80264EB4(Vec* pOut, Unk80264194* pObj) {
    pOut->x = pObj->mB8;
    pOut->y = pObj->mBC;
    pOut->z = pObj->mC0;
}

/**
 * @brief Tests whether the character is registered
 */
extern "C" u8 fn_80264ED0(Unk80264194* pObj) {
    return pObj->mp18->mpData->mUnkAB;
}

/**
 * @brief Copies the character position
 */
extern "C" void fn_80264EE0(Vec* pOut, Unk80264194* pObj) {
    fn_80254AD0(pOut, pObj->mp18->mpData);
}

/**
 * @brief Tests whether every model is ready
 */
extern "C" int fn_80264EEC(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x4C() == 0) {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief Finds the first model that reports a hit
 */
extern "C" int fn_80264F58(Unk80264194* pObj, s32* pOut) {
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
 * @brief Tests whether a model reports a hit
 */
extern "C" int fn_80265008(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (pModel->VF_0x5C() != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Finds the first model that reports a hit of another kind
 */
extern "C" int fn_80265074(Unk80264194* pObj, s32* pOut) {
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
 * @brief Resets the models that do not carry the value
 */
extern "C" void fn_80265108(Unk80264194* pObj, s32 value) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        if (value != pModel->mUnk114) {
            fn_80263140(pModel);
        }
    }
}

/**
 * @brief Calls the first update of the nine models
 */
extern "C" void fn_8026516C(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->VF_0x44();
    }
}

/**
 * @brief Sets up the nine models
 */
extern "C" void fn_802651C4(Unk80264194* pObj) {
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
 * @brief Copies the model position vector
 */
extern "C" void fn_80265264(Vec* pOut, Unk80260314Obj* pModel) {
    pOut->x = pModel->mUnk1B8.x;
    pOut->y = pModel->mUnk1B8.y;
    pOut->z = pModel->mUnk1B8.z;
}

/**
 * @brief Resets the nine models
 */
extern "C" void fn_80265280(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        fn_80263138(pObj->mpModels[i]);
    }
}

/**
 * @brief Stores the position of each model
 */
extern "C" void fn_802652CC(Unk80264194* pObj) {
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
 * @brief Stores the matrix of the models
 */
extern "C" void fn_80265350(Unk80264194* pObj) {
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
 * @brief Calls the second update of the nine models
 */
extern "C" void fn_8026542C(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80260314Obj* pModel = pObj->mpModels[i];
        pModel->VF_0x2C();
        fn_802631B0(pModel);
    }
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_80265498(Unk80264194* pObj) {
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
 * @brief Stores a model in the table
 */
extern "C" void fn_80265590(Unk80264194* pObj, s32, s32 index, Unk80260314Obj* pModel) {
    pObj->mpModels[index] = pModel;
}

/**
 * @brief Creates the two sub objects
 */
extern "C" void fn_802655A0(Unk80264194* pObj, void* p44) {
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
 * @brief Frees this object
 */
extern "C" void* fn_802655FC(void* pBlock, s32 flag) {
    if (pBlock != NULL && flag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Constructor
 */
extern "C" void fn_8026563C(Unk80264194* pObj) {
    f32 f0 = 0.0f;
    s32 zero = 0;
    s32 minusOne = -1;

    pObj->mpVtbl = lbl_803C5C30;
    pObj->mState = zero;
    pObj->m08 = zero;
    pObj->mIndex = minusOne;
    pObj->m10 = f0;
    pObj->mp14 = NULL;
    pObj->mp18 = NULL;
    pObj->mp1C = NULL;
    pObj->mp44 = NULL;
    pObj->m48 = zero;

    for (s32 i = 0; i < 9; i++) {
        pObj->mpModels[i] = NULL;
    }
}

/**
 * @brief Empty function registered as a global constructor
 */
extern "C" void fn_802656A0() {}

/**
 * @brief Gets a value of the row table
 */
extern "C" s32 fn_802656A4(Unk80264194Row* pTable, s32 row, s32 column) {
    return pTable[row].mCounts[column];
}

/**
 * @brief Sums a row of the row table
 */
extern "C" s32 fn_802656BC(Unk80264194Row* pTable, s32 row) {
    s32 sum = 0;
    for (s32 i = 1; i <= lbl_804BE1EC; i++) {
        sum += pTable[row].mCounts[i];
    }
    return sum;
}

/**
 * @brief Gets the row count
 */
extern "C" s32 fn_80265828() {
    return lbl_804BE1EC;
}

/**
 * @brief Frees this object
 */
extern "C" void* fn_80265830(void* pBlock, s32 flag) {
    if (pBlock != NULL && flag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}
