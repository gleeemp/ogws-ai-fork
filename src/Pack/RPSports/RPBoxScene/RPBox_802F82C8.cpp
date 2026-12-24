#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Data
u16 lbl_804A9948[8];
extern "C" s32 lbl_80390F38[];

/**
 * @brief Entry of the model array at 0x10
 */
struct Unk802F82C8Elem {
    RPGrpModel* unk0; // at 0x0
    void* unk4;       // at 0x4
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
 * @brief Object reached from a rope point
 */
struct Unk802F82C8PointObj {
    u8 pad00[0x8];        // at 0x0
    nw4r::math::VEC3 unk8; // at 0x8
};

/**
 * @brief Entry of the rope point array at 0xEC (0x3C bytes)
 */
struct Unk802F82C8Point {
    Unk802F82C8PointObj* unk00; // at 0x0
    u8 pad04[0x3C - 0x04];       // at 0x4
};

/**
 * @brief Owner of the rope point array
 */
struct Unk802F82C8Owner {
    u8 pad00[0xEC];         // at 0x0
    Unk802F82C8Point* unkEC; // at 0xEC
};

/**
 * @brief View of the rope point array as one object
 */
struct Unk802F82C8Deep {
    u8 pad00[0x3C]; // at 0x0
    f32* unk3C;     // at 0x3C
};

/**
 * @brief Callback object operated on by fn_802F82C8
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
 * @brief Sets one local axis of a matrix from a base vector
 */
static void MTX34SetBaseInline(nw4r::math::MTX34* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Sets up the transforms of the object's draw entries
 *
 * @param pObj Callback object
 * @param pModel Model whose world matrices are edited
 */
// TODO(fork): 99.43% registers: 18 instructions of the second and third loops
// disagree on callee-saved GPRs only; every instruction is in its retail
// position. Retail colours the second loop's joint-id base first (r31), the
// strength-reduced index pointer second (r30) and the address of v0 last
// (r25); here the index pointer takes r31, the address of v0 r30 and the base
// r25, and the third loop rotates the same three registers. Naming the index
// pointer, a named joint index, a named or nested PSMTXCopy result, a pointer
// or const pointer base, and s32/u16/u32 counters all keep or worsen it
// (attempts in the archive). Holding the table base in
// a local before the loop does buy v0's address its r25, but it leaves the
// base lowest of the live set (23 differ); binding that local to a reference
// lifts it only to third (18); a lookup inline, an inline returning the table
// and re-assigning the first loop's pointer leave the rotation unchanged, and
// the last also loses 0.4.
extern "C" void fn_802F82C8(Unk802F82C8* pObj, RPGrpModel* pModel) {
    if (((pObj->unk98 == 0) && (pModel == pObj->unk10[pObj->unk94].unk0)) ||
        (pObj->unk98 == 1)) {
        const nw4r::math::MTX34* pMtx = pModel->GetModelEx()
                                           ->getScnObj()
                                           ->GetMtxPtr(
                                               nw4r::g3d::ScnObj::MTX_LOCAL);
        Unk802F82C8Transform* pEntry = &pObj->unkBC[0];
        u16* pIds = lbl_804A9948;
        nw4r::math::VEC3 v0;

        v0.x = pMtx->_00;
        v0.y = pMtx->_10;
        v0.z = pMtx->_20;

        for (s32 i = 0; i < 2; i++) {
            nw4r::math::MTX34* pOut = pModel->ReferWorldMtx(*pIds);

            pOut->m[0][3] = pEntry->unk0;
            pOut->m[1][3] = pEntry->unk4;
            pOut->m[2][3] = pEntry->unk8;

            nw4r::math::VEC3* pBase;
            if (i == 2) {
                pBase = (nw4r::math::VEC3*)(((Unk802F82C8Deep*)pObj->unk88->unkEC)
                                               ->unk3C +
                                           2);
            } else {
                pBase = (nw4r::math::VEC3*)&pObj->unkBC[i + 1u];
            }

            nw4r::math::VEC3 vDiff;
            nw4r::math::VEC3 vTmp = *pBase;
            nw4r::math::VEC3Sub(&vDiff, (const nw4r::math::VEC3*)pEntry,
                                &vTmp);

            PSVECNormalize((Vec*)&vDiff, (Vec*)&vDiff);

            MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_X, &v0);
            MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Y, &vDiff);

            RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)pOut,
                                         (const nw4r::math::MTX34*)pOut,
                                         RPUtlDohMath::AxisOrder_YX);

            pIds++;
            pEntry++;
        }

        for (s32 j = 1; j < 4; j++) {
            nw4r::math::MTX34* pOut =
                pModel->ReferWorldMtx(lbl_804A9948[lbl_80390F38[j]]);
            Unk802F82C8PointObj* pElem =
                pObj->unk88->unkEC[(u8)j].unk00;

            pOut->m[0][3] = pElem->unk8.x;
            pOut->m[1][3] = pElem->unk8.y;
            pOut->m[2][3] = pElem->unk8.z;

            nw4r::math::VEC3 vDiff;
            nw4r::math::VEC3Sub(
                &vDiff, &pObj->unk88->unkEC[(u8)(j - 1)].unk00->unk8,
                &pElem->unk8);

            PSVECNormalize((Vec*)&vDiff, (Vec*)&vDiff);

            MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_X, &v0);
            MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Y, &vDiff);

            RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)pOut,
                                         (const nw4r::math::MTX34*)pOut,
                                         RPUtlDohMath::AxisOrder_YX);
        }
    } else {
        u16* pIds = lbl_804A9948;
        for (s32 i = 0; i < 6; i++) {
            RPGrpModel* pElem =
                pObj->unk10[pObj->unk94].unk0;
            const nw4r::math::MTX34* pSrc = pElem->GetWorldMtx(*pIds);
            nw4r::math::MTX34* pDst = pModel->ReferWorldMtx(*pIds);

            PSMTXCopy(*pSrc, *pDst);
            pIds++;
        }
    }
}
