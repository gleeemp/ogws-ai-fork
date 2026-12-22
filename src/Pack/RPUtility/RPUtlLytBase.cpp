#include <Pack/RPUtility.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe.h>
#include <egg/math.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

// Declarations of data defined in this unit
extern "C" void* lbl_803C1988[8];
extern "C" const f32 lbl_804C1B30;
extern "C" const f32 lbl_804C1B34;
extern "C" const f32 lbl_804C1B38;
extern "C" const f32 lbl_804C1B3C;
extern "C" const f32 lbl_804C1B50;
extern "C" const f32 lbl_804C1B54;

// Declarations of functions defined in other units
extern "C" void fn_801C4704(void* pObj);

/**
 * @brief Layout entry used by the functions below
 */
struct Unk801C3374_Entry {
    u8 pad_0x00[0x05]; // at 0x00
    u8 mU8_05;        // at 0x05
    u16 mU16_06;      // at 0x06
    s16 mS16_08;      // at 0x08
    u8 pad_0x0A[0x0A]; // at 0x0A
    f32 mF32_14;      // at 0x14
};

/**
 * @brief Object operated on by the functions below
 */
struct Unk801C3374 {
    u8 pad_0x00[0x08];            // at 0x00
    u32 mIndex08;                // at 0x08
    u8 mFlag0C;                  // at 0x0C
    u8 mFlag0D;                  // at 0x0D
    u8 pad_0x0E[0x9C - 0x0E];     // at 0x0E
    Unk801C3374_Entry* mpEntries9C[2]; // at 0x9C
    Unk801C3374_Entry* mpEntriesA4[2]; // at 0xA4
    u8 mFlagAC;                  // at 0xAC
    u8 mFlagAD;                  // at 0xAD
    u8 pad_0xAE[0xB0 - 0xAE];     // at 0xAE
    void* mpObjB0;               // at 0xB0
};

/**
 * @brief Draws one line of a rectangle outline (inlined into fn_801C3D40)
 *
 * @param a Alpha
 * @param r Red
 * @param g Green
 * @param b Blue
 * @param width Line width
 * @param x1 First point X
 * @param y1 First point Y
 * @param x2 Second point X
 * @param y2 Second point Y
 */
static inline void drawRectLine(u8 a, u8 r, u8 g, u8 b, u8 width, f32 x1,
                                f32 y1, f32 x2, f32 y2) {
    GXColor lineColor;
    lineColor.a = a;
    lineColor.r = r;
    lineColor.g = g;
    lineColor.b = b;

    nw4r::math::MTX34 ident;

    ident._00 = lbl_804C1B50;
    ident._01 = lbl_804C1B54;
    ident._02 = lbl_804C1B54;
    ident._03 = lbl_804C1B54;
    ident._10 = lbl_804C1B54;
    ident._11 = lbl_804C1B50;
    ident._12 = lbl_804C1B54;
    ident._13 = lbl_804C1B54;
    ident._20 = lbl_804C1B54;
    ident._21 = lbl_804C1B54;
    ident._22 = lbl_804C1B50;
    ident._23 = lbl_804C1B54;

    GXLoadPosMtxImm(ident, GX_PNMTX0);
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS);

    nw4r::math::VEC3 points[2];
    points[0].x = x1;
    points[0].y = y1;
    points[0].z = lbl_804C1B54;
    points[1].x = x2;
    points[1].y = y2;
    points[1].z = lbl_804C1B54;

    EGG::DrawGX::DrawLine(points, 2, lineColor, width);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C40C0() {}

/**
 * @brief Builds an identity position matrix
 */
static void makeIdentMtx(nw4r::math::MTX34* pMtx) {
    pMtx->_00 = lbl_804C1B50;
    pMtx->_01 = lbl_804C1B54;
    pMtx->_02 = lbl_804C1B54;
    pMtx->_03 = lbl_804C1B54;
    pMtx->_10 = lbl_804C1B54;
    pMtx->_11 = lbl_804C1B50;
    pMtx->_12 = lbl_804C1B54;
    pMtx->_13 = lbl_804C1B54;
    pMtx->_20 = lbl_804C1B54;
    pMtx->_21 = lbl_804C1B54;
    pMtx->_22 = lbl_804C1B50;
    pMtx->_23 = lbl_804C1B54;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C40BC() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C40B8() {}

/**
 * @brief Constructor: sets the vtable and creates the layout resource accessor
 *
 * TODO(fork): R4 kept. The accessor at 0x4 is a member of this class, but declaring it here moves every member
 * of the derived Unk8027B300 down four bytes (RPBsbResults.cpp, whose fn_8027B300 and fn_8027B75C encode those
 * offsets); it goes in with that unit's rewrite. The vtable store stays hand-written: this constructor's symbol
 * has no name to let the compiler emit one.
 */
extern "C" void* fn_801C4074(void* pObj) {
    *(void**)pObj = lbl_803C1988;
    *(void**)((u8*)pObj + 0x4) = RPSysLytResAccessor::create(NULL);
    return pObj;
}

/**
 * @brief Mounts the specified archive
 */
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                           RPSysLytResAccessor* pAccessor) {
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, pName, NULL);
    pAccessor->mountArchive(pFile, NULL);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C4030() {}

/**
 * @brief Draws a rectangle outline
 *
 * @param color Packed color (RGBA)
 * @param width Line width
 * @param x1 Left point
 * @param y1 Top point
 * @param x2 Right point
 * @param y2 Bottom point
 */
extern "C" void fn_801C3D40(u32 color, u8 width, f32 x1, f32 y1, f32 x2,
                            f32 y2) {
    u8 a = color >> 24;
    u8 r = color >> 16;
    u8 g = color >> 8;
    u8 b = color;

    drawRectLine(a, r, g, b, width, x1, y1, x2, y1);
    drawRectLine(a, r, g, b, width, x1, y1, x1, y2);
    drawRectLine(a, r, g, b, width, x1, y2, x2, y2);
    drawRectLine(a, r, g, b, width, x2, y1, x2, y2);
}

/**
 * @brief Draws a colored quad to the current screen
 *
 * @param color Packed color (RGBA)
 * @param x1 Left point
 * @param y1 Top point
 * @param x2 Right point
 * @param y2 Bottom point
 */
extern "C" void fn_801C3CB0(u32 color, f32 x1, f32 y1, f32 x2, f32 y2) {
    RPGrpRenderer::GetCurrentScreen()->BeginDrawQuad();

    GXColor quadColor;
    quadColor.a = color >> 24;
    quadColor.r = color >> 16;
    quadColor.g = color >> 8;
    quadColor.b = color;

    RPGrpRenderer::GetCurrentScreen()->DrawQuad(x1, y1, x2, y2, quadColor);
}

/**
 * @brief Draws a line between two points
 *
 * @param color Packed color (RGBA)
 * @param width Line width
 * @param x1 First point X
 * @param y1 First point Y
 * @param x2 Second point X
 * @param y2 Second point Y
 */
extern "C" void fn_801C3B94(u32 color, u8 width, f32 x1, f32 y1, f32 x2,
                            f32 y2) {
    GXColor lineColor;
    lineColor.a = color >> 24;
    lineColor.r = color >> 16;
    lineColor.g = color >> 8;
    lineColor.b = color;

    nw4r::math::MTX34 ident;
    makeIdentMtx(&ident);

    GXLoadPosMtxImm(ident, GX_PNMTX0);
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS);

    nw4r::math::VEC3 points[2];
    points[0].x = x1;
    points[0].y = y1;
    points[0].z = 0.0f;
    points[1].x = x2;
    points[1].y = y2;
    points[1].z = 0.0f;

    EGG::DrawGX::DrawLine(points, 2, lineColor, width);
}

/**
 * @brief Begins a triangle strip for a line with the specified color
 *
 * @param color Packed color (RGBA)
 * @param num Number of vertices
 * @param zMode Depth test mode
 */
extern "C" void fn_801C3AD0(u32 color, s32 num, int zMode) {
    GXColor lineColor;
    lineColor.a = color >> 24;
    lineColor.r = color >> 16;
    lineColor.g = color >> 8;
    lineColor.b = color;

    nw4r::math::MTX34 ident;
    makeIdentMtx(&ident);

    GXLoadPosMtxImm(ident, GX_PNMTX0);
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               (EGG::DrawGX::ZMode)zMode);
    GXSetChanMatColor(GX_COLOR0A0, lineColor);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, num);
}

/**
 * @brief Writes the specified position to the GX FIFO
 */
extern "C" void fn_801C3ABC(f32 x, f32 y, f32 z) {
    WGPIPE.f = x;
    WGPIPE.f = y;
    WGPIPE.f = z;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C3AB8() {}

/**
 * @brief Begins drawing a line strip
 *
 * @param color Line color
 * @param num Number of vertices
 * @param width Line width
 */
void RPUtlLytBase::beginDrawLine(u32 color, u32 num, u8 width) {
    GXColor lineColor;
    lineColor.a = color >> 24;
    lineColor.r = color >> 16;
    lineColor.g = color >> 8;
    lineColor.b = color;

    nw4r::math::MTX34 ident;

    ident._00 = 1.0f;
    ident._01 = 0.0f;
    ident._02 = 0.0f;
    ident._03 = 0.0f;
    ident._10 = 0.0f;
    ident._11 = 1.0f;
    ident._12 = 0.0f;
    ident._13 = 0.0f;
    ident._20 = 0.0f;
    ident._21 = 0.0f;
    ident._22 = 1.0f;
    ident._23 = 0.0f;

    GXLoadPosMtxImm(ident, GX_PNMTX0);
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS);
    GXSetChanMatColor(GX_COLOR0A0, lineColor);
    GXSetLineWidth(width, 0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, num);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C39E4() {}

/**
 * @brief Sets up the text writer and prints the specified string
 */
extern "C" void fn_801C38B8(const char* pFormat, u32 color, int flag, f32 x,
                           f32 y, f32 scale) {
    RPSysTextWriter* pWriter = RPSysTextWriter::instance();

    if (pWriter != NULL) {
        pWriter->Begin();

        u32 drawFlag = pWriter->GetDrawFlag();
        if (flag == 0) {
            pWriter->SetDrawFlag(RPSysTextWriter::DRAWFLAG_ALIGN_V_CENTER);
        } else {
            pWriter->SetDrawFlag(RPSysTextWriter::DRAWFLAG_ALIGN_V_CENTER |
                                 RPSysTextWriter::DRAWFLAG_ALIGN_H_CENTER);
        }

        pWriter->SetTextColor(
            nw4r::ut::Color(color >> 16, color >> 8, color, color >> 24));

        f32 s = 0.7f * scale;
        pWriter->SetScale(s, s);
        pWriter->Printf(x, y, pFormat);

        pWriter->SetDrawFlag(drawFlag);
        pWriter->End();
    }
}

/**
 * @brief Writes the specified position to the GX FIFO
 */
extern "C" void fn_801C39CC(f32 x, f32 y) {
    WGPIPE.f = x;
    WGPIPE.f = y;
    WGPIPE.f = 0.0f;
}

/**
 * @brief Gets the specified color of one of the model's materials
 */
extern "C" GXColor fn_801C389C(RPGrpModel* pModel, u16 matIdx, u8 colorIdx) {
    return pModel->GetMaterial(matIdx)->GetTevKColor(
        (RPGrpModelMaterial::ETevKColor)colorIdx);
}

/**
 * @brief Writes a color into the materials of the specified model
 *
 * @param pModel Model to update
 * @param idx Material index, or 0xFFFF for every material
 * @param colorIdx Color slot within a material
 * @param pColor Color to write
 */
extern "C" void fn_801C37EC(RPGrpModel* pModel, u16 idx, u8 colorIdx,
                            const GXColor* pColor) {
    for (int i = 0; i < pModel->GetMaterialNum(); i++) {
        if (i == idx || idx == 0xFFFF) {
            RPGrpModelMaterial* pMaterial = pModel->mppMaterials[i];

            pMaterial->SetTevKColor((RPGrpModelMaterial::ETevKColor)colorIdx,
                                    *pColor);
            pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
        }
    }
}

/**
 * @brief Builds the four culling directions and their camera-space copies
 */
// TODO(fork): 72.76% scheduling: the load and pointer-increment order differs
extern "C" void fn_801C3574(Unk801C3574* pObj, const EGG::Frustum* pFrustum,
                            const RPGrpCamera* pCamera) {
    f32 aspect = (f32)EGG::Screen::GetSizeXMax() /
                 (f32)EGG::Screen::GetSizeYMax();
    f32 nearZ = pFrustum->GetNearZ();
    f32 tanFovy = pFrustum->GetTanFovy();
    f32 ny = nearZ * tanFovy * 1.0f;
    f32 nx = ny * aspect;

    nw4r::math::VEC3 v[12];

    v[4].x = 0.0f;
    v[4].y = -ny;
    v[4].z = -nearZ;
    v[5].x = nx;
    v[5].y = 0.0f;
    v[5].z = -nearZ;
    v[6].x = 0.0f;
    v[6].y = ny;
    v[6].z = -nearZ;
    v[7].x = -nx;
    v[7].y = 0.0f;
    v[7].z = -nearZ;

    v[8].x = -nx;
    v[8].y = 0.0f;
    v[8].z = -nearZ;
    v[9].x = 0.0f;
    v[9].y = ny;
    v[9].z = -nearZ;
    v[10].x = nx;
    v[10].y = 0.0f;
    v[10].z = -nearZ;
    v[11].x = 0.0f;
    v[11].y = -ny;
    v[11].z = -nearZ;

    nw4r::math::VEC3* pVec = &v[8];
    for (int i = 0; i < 4; i++) {
        nw4r::math::VEC3Normalize(pVec, pVec);
        pObj->mUnk00[i] = *pVec;
        nw4r::math::VEC3TransformNormal(&pObj->mUnk30[i],
                                        &pCamera->mWorldMtx,
                                        &pObj->mUnk00[i]);
        pVec++;
    }

    v[3].x = -v[8].z;
    v[3].y = 0.0f;
    v[3].z = v[8].x;
    pObj->mUnk60[0].x = v[3].x;
    pObj->mUnk60[0].y = v[3].y;
    pObj->mUnk60[0].z = v[3].z;

    v[2].x = 0.0f;
    v[2].y = v[9].z;
    v[2].z = -v[9].y;
    pObj->mUnk60[1].x = v[2].x;
    pObj->mUnk60[1].y = v[2].y;
    pObj->mUnk60[1].z = v[2].z;

    v[1].x = v[10].z;
    v[1].y = 0.0f;
    v[1].z = -v[10].x;
    pObj->mUnk60[2].x = v[1].x;
    pObj->mUnk60[2].y = v[1].y;
    pObj->mUnk60[2].z = v[1].z;

    v[0].x = 0.0f;
    v[0].y = -v[11].z;
    v[0].z = v[11].y;
    pObj->mUnk60[3].x = v[0].x;
    pObj->mUnk60[3].y = v[0].y;
    pObj->mUnk60[3].z = v[0].z;

    for (int i = 0; i < 4; i++) {
        nw4r::math::VEC3Normalize(&pObj->mUnk60[i], &pObj->mUnk60[i]);
        nw4r::math::VEC3TransformNormal(&pObj->mUnk90[i],
                                        &pCamera->mWorldMtx,
                                        &pObj->mUnk60[i]);
    }

    pObj->mUnkC0 = pCamera->mPosition;
}

/**
 * @brief Tests whether the specified point is within the tracked volume
 */
// TODO(fork): 95.04% scheduling: only the load/subtract order before the plane tests differs
extern "C" bool fn_801C3490(Unk801C3574* pObj,
                           const nw4r::math::VEC3* pPoint, f32 radius) {
    nw4r::math::VEC3 vec = *pPoint - pObj->mUnkC0;

    for (int i = 0; i < 4; i++) {
        f32 dot = vec.x * pObj->mUnk90[i].x + vec.y * pObj->mUnk90[i].y +
                  vec.z * pObj->mUnk90[i].z;
        if (dot < -radius) {
            return false;
        }
    }

    return true;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C348C() {}

/**
 * @brief Selects an entry
 */
extern "C" void fn_801C33F0(Unk801C3374* pObj, u32 index) {
    if (pObj->mFlag0C != 0) {
        return;
    }

    pObj->mIndex08 = index;
    pObj->mFlag0C = 1;
    pObj->mFlag0D = 0;

    Unk801C3374_Entry* pEntry = pObj->mpEntries9C[index];
    pEntry->mF32_14 = (f32)pEntry->mS16_08;
    pEntry->mU8_05 = 0;
    pEntry->mU16_06 = 1;
    pObj->mpEntries9C[pObj->mIndex08]->mF32_14 = 0.0f;

    if (pObj->mpObjB0 != NULL) {
        fn_801C4704(pObj->mpObjB0);
    }
}

/**
 * @brief Prepares the current entry
 */
extern "C" void fn_801C3374(Unk801C3374* pObj) {
    if (pObj->mFlagAC != 0) {
        return;
    }

    Unk801C3374_Entry* pEntry = pObj->mpEntriesA4[pObj->mIndex08];
    pEntry->mF32_14 = (f32)pEntry->mS16_08;
    pEntry->mU8_05 = 0;
    pEntry->mU16_06 = 1;
    pObj->mpEntriesA4[pObj->mIndex08]->mF32_14 = 0.0f;
    pObj->mFlagAC = 1;
    pObj->mFlagAD = 0;
}

/**
 * @brief Applies the specified easing function to a normalized value
 */
extern "C" f32 fn_801C32BC(int type, f32 value) {
    if (value < lbl_804C1B30) {
        value = lbl_804C1B30;
    }
    if (value > lbl_804C1B34) {
        value = lbl_804C1B34;
    }

    switch (type) {
    case 0:
        return value;
    case 1:
        value = EGG::Math<f32>::sin(value * lbl_804C1B3C * lbl_804C1B38);
        break;
    case 2:
        value = value * value;
        break;
    case 3:
        value = EGG::Math<f32>::sqrt(value);
        break;
    case 4:
        value = lbl_804C1B38 *
                (lbl_804C1B34 - EGG::Math<f32>::cos(value * lbl_804C1B3C));
        break;
    default:
        value = lbl_804C1B30;
        break;
    }

    return value;
}

/**
 * @brief Adds the second vector to the first
 */
extern "C" EGG::Vector3f fn_801C32B4(const EGG::Vector3f* pVec) {
    return pVec[0] + pVec[1];
}

/**
 * @brief Multiplies the specified vector by the specified matrix
 */
extern "C" void fn_801C3250(nw4r::math::VEC3* pOut, const nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pVec) {
    f32 x = pMtx->_00 * pVec->x + pMtx->_01 * pVec->y + pMtx->_02 * pVec->z;
    f32 y = pMtx->_10 * pVec->x + pMtx->_11 * pVec->y + pMtx->_12 * pVec->z;
    f32 z = pMtx->_20 * pVec->x + pMtx->_21 * pVec->y + pMtx->_22 * pVec->z;

    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
}
