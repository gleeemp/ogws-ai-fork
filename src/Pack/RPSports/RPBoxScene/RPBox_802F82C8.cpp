#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

// Extern Data
extern "C" u16 lbl_804A9948[];
extern "C" s32 lbl_80390F38[];

/**
 * @brief Matrix returned by the interface calls
 */
struct Unk802F82C8Mtx {
    f32 m[3][4]; // at 0x0
};

/**
 * @brief Interface at 0x44 of the objects used by fn_802F82C8
 */
struct Unk802F82C8Vtbl {
    u8 pad00[0x40];                      // at 0x0
    Unk802F82C8Mtx* (*unk40)(void*, u16); // at 0x40
    Unk802F82C8Mtx* (*unk44)(void*, u16); // at 0x44
};

/**
 * @brief Object at 0x40 of the argument
 */
struct Unk802F82C8Sub {
    u8 pad00[0x8];        // at 0x0
    Unk802F82C8Mtx* unk8; // at 0x8
};

/**
 * @brief Argument passed to fn_802F82C8
 */
struct Unk802F82C8Arg {
    u8 pad00[0x40];         // at 0x0
    Unk802F82C8Sub* unk40;  // at 0x40
    Unk802F82C8Vtbl* unk44; // at 0x44
};

/**
 * @brief Object stored in the array at 0x10
 */
struct Unk802F82C8ElemObj {
    u8 pad00[0x44];         // at 0x0
    Unk802F82C8Vtbl* unk44; // at 0x44
};

/**
 * @brief Entry of the array at 0x10
 */
struct Unk802F82C8Elem {
    Unk802F82C8ElemObj* unk0; // at 0x0
    void* unk4;              // at 0x4
};

/**
 * @brief Transform entry of the array at 0xBC
 */
struct Unk802F82C8Transform {
    f32 unk0;      // at 0x0
    f32 unk4;      // at 0x4
    f32 unk8;      // at 0x8
    u8 padC[0x10]; // at 0xC
};

/**
 * @brief Object held by the array at 0xEC
 */
struct Unk802F82C8SlotObj {
    u8 pad00[0x8];             // at 0x0
    nw4r::math::VEC3 unk8;      // at 0x8
};

/**
 * @brief Entry of the array at 0xEC
 */
struct Unk802F82C8Slot {
    Unk802F82C8SlotObj* unk00; // at 0x0
    u8 pad04[0x3C - 0x04];      // at 0x4
};

/**
 * @brief View of the array at 0xEC as one object
 */
struct Unk802F82C8Deep {
    u8 pad00[0x3C]; // at 0x0
    f32* unk3C;     // at 0x3C
};

struct Unk802F82C8Owner {
    u8 pad00[0xEC];          // at 0x0
    Unk802F82C8Slot* unkEC;  // at 0xEC
};

/**
 * @brief Object operated on by fn_802F82C8
 */
struct Unk802F82C8 {
    u8 pad00[0x10];                // at 0x0
    Unk802F82C8Elem unk10[15];     // at 0x10
    Unk802F82C8Owner* unk88;       // at 0x88
    u8 pad8C[0x94 - 0x8C];         // at 0x8C
    u32 unk94;                    // at 0x94
    s32 unk98;                    // at 0x98
    u8 pad9C[0xBC - 0x9C];         // at 0x9C
    Unk802F82C8Transform unkBC[6]; // at 0xBC
};

/**
 * @brief Sets up the transforms of the object's draw entries
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_802F82C8(Unk802F82C8* pObj, Unk802F82C8Arg* pArg) {
    if (((pObj->unk98 == 0) &&
         (pArg == (Unk802F82C8Arg*)pObj->unk10[pObj->unk94].unk0)) ||
        (pObj->unk98 == 1)) {
        Unk802F82C8Mtx* pMtx = pArg->unk40->unk8;
        Unk802F82C8Transform* pEntry = &pObj->unkBC[0];
        u16* pIds = lbl_804A9948;
        nw4r::math::VEC3 v0;

        v0.x = pMtx->m[0][3];
        v0.y = pMtx->m[1][3];
        v0.z = pMtx->m[2][3];

        for (s32 i = 0; i < 2; i++) {
            Unk802F82C8Mtx* pOut = pArg->unk44->unk44(pArg, *pIds);

            pOut->m[0][3] = pEntry->unk0;
            pOut->m[1][3] = pEntry->unk4;
            pOut->m[2][3] = pEntry->unk8;

            nw4r::math::VEC3* pBase;
            if (i == 2) {
                pBase = (nw4r::math::VEC3*)(((Unk802F82C8Deep*)pObj->unk88->unkEC)
                                                 ->unk3C + 2);
            } else {
                pBase = (nw4r::math::VEC3*)&pObj->unkBC[i + 1];
            }

            nw4r::math::VEC3 vDiff;
            nw4r::math::VEC3 vTmp = *pBase;
            nw4r::math::VEC3Sub(&vDiff, (const nw4r::math::VEC3*)pEntry,
                                &vTmp);

            PSVECNormalize((Vec*)&vDiff, (Vec*)&vDiff);

            if (&v0 != NULL) {
                pOut->m[0][0] = v0.x;
                pOut->m[1][0] = v0.y;
                pOut->m[2][0] = v0.z;
            }
            if (&vDiff != NULL) {
                pOut->m[0][1] = vDiff.x;
                pOut->m[1][1] = vDiff.y;
                pOut->m[2][1] = vDiff.z;
            }

            RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)pOut,
                                         (const nw4r::math::MTX34*)pOut,
                                         RPUtlDohMath::AxisOrder_YX);

            pEntry++;
            pIds++;
        }

        for (s32 j = 1; j < 4; j++) {
            Unk802F82C8Mtx* pOut =
                pArg->unk44->unk44(pArg, lbl_804A9948[lbl_80390F38[j]]);
            Unk802F82C8SlotObj* pElem =
                pObj->unk88->unkEC[(u8)j].unk00;
            Unk802F82C8SlotObj* pPrev =
                pObj->unk88->unkEC[(u8)(j - 1)].unk00;

            pOut->m[0][3] = pElem->unk8.x;
            pOut->m[1][3] = pElem->unk8.y;
            pOut->m[2][3] = pElem->unk8.z;

            nw4r::math::VEC3 vDiff;
            nw4r::math::VEC3Sub(&vDiff, &pPrev->unk8, &pElem->unk8);

            PSVECNormalize((Vec*)&vDiff, (Vec*)&vDiff);

            if (&v0 != NULL) {
                pOut->m[0][0] = v0.x;
                pOut->m[1][0] = v0.y;
                pOut->m[2][0] = v0.z;
            }
            if (&vDiff != NULL) {
                pOut->m[0][1] = vDiff.x;
                pOut->m[1][1] = vDiff.y;
                pOut->m[2][1] = vDiff.z;
            }

            RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)pOut,
                                         (const nw4r::math::MTX34*)pOut,
                                         RPUtlDohMath::AxisOrder_YX);
        }
    } else {
        u16* pIds = lbl_804A9948;
        for (s32 i = 0; i < 6; i++) {
            Unk802F82C8ElemObj* pElem = pObj->unk10[pObj->unk94].unk0;
            Unk802F82C8Mtx* pDst = pElem->unk44->unk40(pElem, *pIds);
            Unk802F82C8Mtx* pSrc = pArg->unk44->unk44(pArg, *pIds);

            PSMTXCopy((const f32 (*)[4])pDst->m, (f32 (*)[4])pSrc->m);
            pIds++;
        }
    }
}
