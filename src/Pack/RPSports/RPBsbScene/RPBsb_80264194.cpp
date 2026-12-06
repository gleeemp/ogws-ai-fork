#include <types.h>
#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

// Extern Data
extern "C" u32 lbl_803C5C30[]; // vtable of the object below
extern "C" u32 lbl_804A73B0;
extern "C" u32 lbl_804A73C0;
extern "C" u32 lbl_804A73D8;
extern "C" u32 lbl_804A73E8;
extern "C" f32 lbl_804BE1B8;
extern "C" s32 lbl_804BE1BC;
extern "C" f32 lbl_804BE1C0;
extern "C" s32 lbl_804BE1C4;
extern "C" f32 lbl_804BE1C8;
extern "C" f32 lbl_804BE1CC;
extern "C" s32 lbl_804BE1EC;
extern "C" u8 lbl_804BF7D8;
extern "C" u8 lbl_804BF7D9;
extern "C" f32 lbl_804C36C0;
extern "C" f32 lbl_804C36C4;
extern "C" f32 lbl_804C36C8;
extern "C" f32 lbl_804C36CC;
extern "C" f32 lbl_804C36D0;
extern "C" f32 lbl_804C36D4;
extern "C" f32 lbl_804C36D8;
extern "C" f32 lbl_804C36DC;

// Extern Functions
extern "C" void __register_global_object(void* pObject, void* pDtor, void* pReg);
extern "C" void fn_802539B8(void* pObj, void* pArg);
extern "C" void* fn_80254340(void* pObj);
extern "C" void fn_80254AD0(Vec* pOut, const void* pObj);
extern "C" void fn_80256850(void);
extern "C" s32 fn_80256B7C(void* pMgr, void* pArg, void* pObj);
extern "C" void fn_802573EC(Vec* pOut, void* pMgr, s32 id);
extern "C" void fn_80257418(Vec* pOut, void* pMgr, s32 id);
extern "C" void fn_80258978(Vec* pOut, const void* pObj);
extern "C" void fn_802589C0(void* pObj, void* pArg);
extern "C" s32 fn_802629CC(void* pObj);
extern "C" void fn_80263138(void* pObj);
extern "C" void fn_80263140(void* pObj);
extern "C" void fn_80263150(void* pObj, const Vec* pVec, int flag);
extern "C" void fn_80263158(void* pObj);
extern "C" void fn_802631B0(void* pObj);
extern "C" void fn_802631C8(void* pObj, f32 a, f32 b);
extern "C" void fn_80263EEC(void* pObj);
extern "C" void fn_801BEB18(Mtx mtx);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pIn, f32 scale);

/**
 * @brief Character object reached through the two sub objects
 */
struct Unk80264194Char {
    u8 pad_00[0xC];  // at 0x0
    f32 m0C;         // at 0xC
    u8 pad_10[0xC];  // at 0x10
    f32 m1C;         // at 0x1C
    u8 pad_20[0xC];  // at 0x20
    f32 m2C;         // at 0x2C
    u8 pad_30[0x7B]; // at 0x30
    u8 mAB;          // at 0xAB
    u8 pad_AC[1];    // at 0xAC
    u8 mAD;          // at 0xAD
};

/**
 * @brief Sub object with a virtual table
 */
class Unk80264194Sub {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18

    u8 pad_04[4];            // at 0x4
    Unk80264194Char* mpChar; // at 0x8
};

/**
 * @brief Base of the model object, holding the data before its table
 */
struct Unk80264194ModelBase {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Model object held by the table of the object below
 */
class Unk80264194Model : public Unk80264194ModelBase {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C
    virtual void VF_30(f32 value); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(); // at 0x48
    virtual s32 VF_4C(); // at 0x4C
    virtual s32 VF_50(); // at 0x50
    virtual s32 VF_54(); // at 0x54
    virtual s32 VF_58(); // at 0x58
    virtual s32 VF_5C(); // at 0x5C

    u8 pad_2C[0x28];   // at 0x2C
    s32 m54;           // at 0x54
    u8 pad_58[0x90];   // at 0x58
    f32 mE8;           // at 0xE8
    f32 mEC;           // at 0xEC
    f32 mF0;           // at 0xF0
    u8 pad_F4[0x18];   // at 0xF4
    s32 m10C;          // at 0x10C
    u8 pad_110[4];     // at 0x110
    s32 m114;          // at 0x114
    u8 pad_118[0xA0];  // at 0x118
    f32 m1B8;          // at 0x1B8
    f32 m1BC;          // at 0x1BC
    f32 m1C0;          // at 0x1C0
    u8 pad_1C4[0x23C]; // at 0x1C4
    s32 m400;          // at 0x400
};

/**
 * @brief Object managed by this unit
 */
struct Unk80264194 {
    void* mpVtbl;                 // at 0x0
    s32 mState;                   // at 0x4
    s32 m08;                      // at 0x8
    s32 mIndex;                   // at 0xC
    f32 m10;                      // at 0x10
    void* mp14;                   // at 0x14
    Unk80264194Sub* mp18;         // at 0x18
    Unk80264194Sub* mp1C;         // at 0x1C
    Unk80264194Model* mpModels[9]; // at 0x20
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

typedef void (*Unk80264194VtFn)(void* pObj);
typedef void (*Unk80264194VtFnF)(void* pObj, f32 value);
typedef s32 (*Unk80264194VtFnI)(void* pObj);

extern "C" void fn_80265264(Vec* pOut, Unk80264194Model* pModel);

#define CALL_VT(pObj, offset) \
    (*(Unk80264194VtFn*)(*(u32*)((u8*)(pObj) + 0x28) + (offset)))(pObj)
#define CALL_VTF(pObj, offset, value) \
    (*(Unk80264194VtFnF*)(*(u32*)((u8*)(pObj) + 0x28) + (offset)))(pObj, value)

/**
 * @brief Picks a free slot for the three heaviest of the last models
 */
// TODO(fork): 96.20% scheduling: retail reserves 0x10 more frame (0x90) and puts the weights array at 0x38, so every stack offset shifts; the clamp is fmadds in both.
extern "C" void fn_80264194(Unk80264194* pObj, const Vec* pVec) {
    f32 weights[3];

    for (s32 i = 6; i <= 8; i++) {
        Vec tmp;
        fn_80258978(&tmp, pObj->mpModels[i]);
        Vec dir;
        dir.x = pVec->x;
        dir.y = pVec->y;
        dir.z = pVec->z;
        dir.y = 0.0f;
        tmp.y = 0.0f;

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
        weights[i - 6] = -1.0f * dot + 1.0f;
    }

    for (s32 i = 6; i <= 8; i++) {
        f32 w = weights[i - 6];
        s32 rank = 0;

        if (weights[0] < w) {
            rank = 1;
        }
        if (weights[1] < w) {
            rank++;
        }
        if (weights[2] < w) {
            rank++;
        }

        Unk80264194Model* pModel = pObj->mpModels[i];
        s32 slot = rank + 6;
        for (s32 j = 0; j < 3; j++) {
            if (pObj->m94[slot] == 0) {
                pObj->m94[slot] = pModel->m114;
                break;
            }
            slot++;
        }
    }
}

/**
 * @brief Picks a free slot for the four nearest of the first models
 */
// TODO(fork): 96.31% scheduling: same 0x10 frame gap, weights array at 0x28 against our 0x20; everything else pairs.
extern "C" void fn_80264390(Unk80264194* pObj, const Vec* pVec) {
    f32 weights[4];

    for (s32 i = 2; i <= 5; i++) {
        Vec tmp;
        fn_80258978(&tmp, pObj->mpModels[i]);
        Vec dir;
        dir.x = pVec->x;
        dir.y = pVec->y;
        dir.z = pVec->z;
        tmp.y = 0.0f;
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
        weights[i - 2] = -1.0f * dot + 1.0f;
    }

    for (s32 i = 2; i <= 5; i++) {
        f32 w = weights[i - 2];
        s32 rank = 0;

        if (weights[0] < w) {
            rank = 1;
        }
        if (weights[1] < w) {
            rank++;
        }
        if (weights[2] < w) {
            rank++;
        }
        if (weights[3] < w) {
            rank++;
        }

        Unk80264194Model* pModel = pObj->mpModels[i];
        s32 slot = rank + 2;
        for (s32 j = 0; j < 4; j++) {
            if (pObj->m70[slot] == 0) {
                pObj->m70[slot] = pModel->m114;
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

    for (s32 i = 0; i < 9; i++) {
        f32 w = lengths[i];
        s32 rank = 0;

        for (s32 k = 0; k < 9; k++) {
            if (lengths[k] < w) {
                rank++;
            }
        }

        Unk80264194Model* pModel = pObj->mpModels[i];
        for (s32 j = 0; j < 9; j++) {
            if (pObj->m4C[rank] == 0) {
                pObj->m4C[rank] = pModel->m114;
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
    Unk80264194Char* pChar = pObj->mp1C->mpChar;
    Vec pos;
    pos.x = pObj->mB8;
    pos.y = pObj->mBC;
    pos.z = pObj->mC0;

    if (pObj->mIndex >= 0) {
        return;
    }
    if (pChar->mAB == 0) {
        return;
    }
    if (pos.x * pos.x + pos.y * pos.y + pos.z * pos.z > lbl_804C36CC) {
        return;
    }

    f32 lengths[9];
    for (s32 i = 0; i < 9; i++) {
        Vec modelPos;
        fn_80258978(&modelPos, pObj->mpModels[i]);
        Vec sub;
        fn_801BF1CC(&sub, &pos, &modelPos);
        lengths[i] = PSVECMag(&sub);
        pObj->m4C[i] = 0;
    }

    s32 best = -1;
    f32 bestLen = lbl_804C36D0;
    for (s32 i = 0; i < 9; i++) {
        if (lengths[i] < bestLen) {
            best = pObj->mpModels[i]->m10C;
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
    Unk80264194Sub* pSub = pObj->mp1C;
    Unk80264194Char* pChar = pSub->mpChar;

    if (lbl_804BF7D9 == 0) {
        *(s32*)((u8*)&lbl_804A73E8 + 0x10) = 0xD;
        *(u8*)((u8*)&lbl_804A73E8 + 0x14) = 1;
        *(u8*)((u8*)&lbl_804A73E8 + 0x15) = 0;
        __register_global_object(&lbl_804A73E8, (void*)fn_80256850, &lbl_804A73D8);
        lbl_804BF7D9 = 1;
    }

    if (pChar->mAB != 0) {
        return;
    }

    f32 f31 = 0.0f;
    for (s32 i = 0; i < lbl_804BE1C4; i++) {
        Vec a;
        fn_80254AD0(&a, pChar);
        ((Unk80264194VtFnF) * (u32*)(*(u32*)pSub + 0x18))(pSub, lbl_804BE1C8 * f1);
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
            fn_801BF32C(&dir, &cross, lbl_804C36D4);
            pObj->mB8 = dir.x;
            pObj->mBC = dir.y;
            pObj->mC0 = dir.z;
            pObj->mBC = 0.0f;
            pChar->mAB = 1;
            break;
        }
    }
}

/**
 * @brief Follows the model position of the first sub object
 */
extern "C" void fn_80264A14(Unk80264194* pObj) {
    Unk80264194Sub* pSub = pObj->mp18;
    Unk80264194Char* pChar = pSub->mpChar;

    if (lbl_804BF7D8 == 0) {
        *(s32*)((u8*)&lbl_804A73C0 + 0x10) = 0xD;
        *(u8*)((u8*)&lbl_804A73C0 + 0x14) = 1;
        *(u8*)((u8*)&lbl_804A73C0 + 0x15) = 0;
        __register_global_object(&lbl_804A73C0, (void*)fn_80256850, &lbl_804A73B0);
        lbl_804BF7D8 = 1;
    }

    for (s32 i = 0; i < lbl_804BE1BC; i++) {
        ((Unk80264194VtFnF) * (u32*)(*(u32*)pSub + 0x18))(pSub, lbl_804BE1C0);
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (pModel != NULL) {
            pModel->mE8 = pObj->mD0;
            pModel->mEC = pObj->mD4;
            pModel->mF0 = pObj->mD8;
            pModel->VF_34();
        }
    }
}

/**
 * @brief Advances the state machine of this object
 */
extern "C" void fn_80264C00(Unk80264194* pObj, f32 f1) {
    s32 state = pObj->mState;
    void* p14 = pObj->mp14;

    switch (state) {
    case 0:
        if (((Unk80264194Char*)((Unk80264194Sub*)p14)->mpChar)->mAD != 0) {
            fn_802539B8(pObj->mp1C, p14);
            pObj->mState = 10;
        }
        break;
    case 10: {
        fn_802539B8(pObj->mp18, p14);
        fn_80264A14(pObj);

        Vec pos;
        fn_80254AD0(&pos, pObj->mp18->mpChar);
        fn_8026459C(pObj, &pos);

        for (s32 i = 0; i < 9; i++) {
            Unk80264194Model* pModel = NULL;
            s32 value = pObj->m4C[i];
            for (s32 j = 0; j < 9; j++) {
                if (pObj->mpModels[j]->m114 == value) {
                    pModel = pObj->mpModels[j];
                    break;
                }
            }
            pModel->m400 = i;
        }

        fn_80254AD0(&pos, pObj->mp18->mpChar);
        fn_80264390(pObj, &pos);
        fn_80254AD0(&pos, pObj->mp18->mpChar);
        fn_80264194(pObj, &pos);
        fn_80263EEC(pObj);
        pObj->m10 = 0.0f;
        pObj->mState++;
        break;
    }
    case 11:
        fn_80264880(pObj, f1);
        fn_80264718(pObj);
        pObj->m10 += f1;
        if (pObj->m10 > lbl_804BE1B8) {
            pObj->mState = 10;
        }
        break;
    }

    for (s32 i = 0; i < 9; i++) {
        Unk80264194Model* pModel = pObj->mpModels[i];
        pModel->m54 = (s32)p14;
        pModel->VF_30(f1);
    }
}

/**
 * @brief Gets the model at the index
 */
extern "C" Unk80264194Model* fn_80264E68(Unk80264194* pObj, s32 index) {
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
    return pObj->mp18->mpChar->mAB;
}

/**
 * @brief Copies the character position
 */
extern "C" void fn_80264EE0(Vec* pOut, Unk80264194* pObj) {
    fn_80254AD0(pOut, pObj->mp18->mpChar);
}

/**
 * @brief Tests whether every model is ready
 */
extern "C" int fn_80264EEC(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (pModel->VF_4C() == 0) {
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (pModel->VF_54() != 0 ||
            pModel->VF_58() != 0) {
            if (pOut != NULL) {
                *pOut = pModel->m114;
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (pModel->VF_5C() != 0) {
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (pModel->VF_50() != 0) {
            if (pOut != NULL) {
                *pOut = pModel->m114;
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        if (value != pModel->m114) {
            fn_80263140(pModel);
        }
    }
}

/**
 * @brief Calls the first update of the nine models
 */
extern "C" void fn_8026516C(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80264194Model* pModel = pObj->mpModels[i];
        pModel->VF_44();
    }
}

/**
 * @brief Sets up the nine models
 */
extern "C" void fn_802651C4(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80264194Model* pModel = pObj->mpModels[i];
        Vec pos;
        fn_80265264(&pos, pModel);
        fn_80263150(pModel, &pos, 1);
        if (fn_802629CC(pModel) != 0) {
            fn_802631C8(pModel, lbl_804C36D8, lbl_804C36C4);
        } else {
            fn_802631C8(pModel, lbl_804C36DC, lbl_804C36C4);
        }
    }
}

/**
 * @brief Copies the model position vector
 */
extern "C" void fn_80265264(Vec* pOut, Unk80264194Model* pModel) {
    pOut->x = pModel->m1B8;
    pOut->y = pModel->m1BC;
    pOut->z = pModel->m1C0;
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        Vec pos;
        fn_80257418(&pos, pObj->mp44, pModel->m114);
        pModel->m1B8 = pos.x;
        pModel->m1BC = pos.y;
        pModel->m1C0 = pos.z;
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
        Unk80264194Model* pModel = pObj->mpModels[i];
        f32* pDst = (f32*)((u8*)pModel + 0x7C);
        pDst[0] = mtx[0][0];
        pDst[1] = mtx[0][1];
        pDst[2] = mtx[0][2];
        pDst[3] = mtx[0][3];
        pDst[4] = mtx[1][0];
        pDst[5] = mtx[1][1];
        pDst[6] = mtx[1][2];
        pDst[7] = mtx[1][3];
        pDst[8] = mtx[2][0];
        pDst[9] = mtx[2][1];
        pDst[10] = mtx[2][2];
        pDst[11] = mtx[2][3];
        fn_80263158(pModel);
    }
}

/**
 * @brief Calls the second update of the nine models
 */
extern "C" void fn_8026542C(Unk80264194* pObj) {
    for (s32 i = 0; i < 9; i++) {
        Unk80264194Model* pModel = pObj->mpModels[i];
        pModel->VF_2C();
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
extern "C" void fn_80265590(Unk80264194* pObj, s32, s32 index, Unk80264194Model* pModel) {
    pObj->mpModels[index] = pModel;
}

/**
 * @brief Creates the two sub objects
 */
extern "C" void fn_802655A0(Unk80264194* pObj, void* p44) {
    pObj->mp44 = p44;

    Unk80264194Sub* pSub = (Unk80264194Sub*)::operator new(0x94);
    if (pSub != NULL) {
        pSub = (Unk80264194Sub*)fn_80254340(pSub);
    }
    pObj->mp18 = pSub;

    pSub = (Unk80264194Sub*)::operator new(0x94);
    if (pSub != NULL) {
        pSub = (Unk80264194Sub*)fn_80254340(pSub);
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
    f32 f0 = lbl_804C36C0;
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
extern "C" s32 fn_802656A4(u8* pTable, s32 row, s32 column) {
    return ((s32*)(pTable + row * 0x28 + 0x10))[column];
}

/**
 * @brief Sums a row of the row table
 */
extern "C" s32 fn_802656BC(u8* pTable, s32 row) {
    s32 sum = 0;
    for (s32 i = 1; i <= lbl_804BE1EC; i++) {
        sum += ((s32*)(pTable + row * 0x28))[i + 4];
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
