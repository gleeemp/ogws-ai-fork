#include <Pack/RPUtility.h>

#include <Pack/RPUtility/RPUtlLytBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelMaterial.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <Pack/RPKernel/RPSysTextWriter.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe.h>

#include <egg/math.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

extern "C" const f32 lbl_804C1B50;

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
    ident._01 = 0.0f;
    ident._02 = 0.0f;
    ident._03 = 0.0f;
    ident._10 = 0.0f;
    ident._11 = lbl_804C1B50;
    ident._12 = 0.0f;
    ident._13 = 0.0f;
    ident._20 = 0.0f;
    ident._21 = 0.0f;
    ident._22 = lbl_804C1B50;
    ident._23 = 0.0f;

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
 * @brief Does nothing
 */
void RPUtlLytBase::draw() {}

/**
 * @brief Builds an identity position matrix
 */
static void makeIdentMtx(nw4r::math::MTX34* pMtx) {
    pMtx->_00 = lbl_804C1B50;
    pMtx->_01 = 0.0f;
    pMtx->_02 = 0.0f;
    pMtx->_03 = 0.0f;
    pMtx->_10 = 0.0f;
    pMtx->_11 = lbl_804C1B50;
    pMtx->_12 = 0.0f;
    pMtx->_13 = 0.0f;
    pMtx->_20 = 0.0f;
    pMtx->_21 = 0.0f;
    pMtx->_22 = lbl_804C1B50;
    pMtx->_23 = 0.0f;
}

/**
 * @brief Does nothing
 */
void RPUtlLytBase::calc() {}

/**
 * @brief Does nothing
 */
void RPUtlLytBase::reset() {}

/**
 * @brief Constructor
 */
RPUtlLytBase::RPUtlLytBase() {
    mpAccessor = RPSysLytResAccessor::create(NULL);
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
 * @brief Writes the specified position to the GX FIFO
 */
extern "C" void fn_801C39CC(f32 x, f32 y) {
    WGPIPE.f = x;
    WGPIPE.f = y;
    WGPIPE.f = 0.0f;
}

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
// TODO(fork): 99.59% registers: nearZ, width and height land in a rotated set of
// FPRs (f1/f7/f3 against f7/f3/f1); declaration reorders do not move them
extern "C" void fn_801C3574(Unk801C3574* pObj, const EGG::Frustum* pFrustum,
                            const RPGrpCamera* pCamera) {
    f32 width = (f32)EGG::Screen::GetSizeXMax();
    f32 height = (f32)EGG::Screen::GetSizeYMax();
    f32 aspect = width / height;
    f32 nearZ = pFrustum->GetNearZ();
    f32 tanFovy = pFrustum->GetTanFovy();
    f32 ny = nearZ * tanFovy * lbl_804C1B50;
    f32 nx = ny * aspect;

    nw4r::math::VEC3 v[4];
    v[0] = nw4r::math::VEC3(-nx, 0.0f, -nearZ);
    v[1] = nw4r::math::VEC3(0.0f, ny, -nearZ);
    v[2] = nw4r::math::VEC3(nx, 0.0f, -nearZ);
    v[3] = nw4r::math::VEC3(0.0f, -ny, -nearZ);

    for (int i = 0; i < 4; i++) {
        nw4r::math::VEC3Normalize(&v[i], &v[i]);
        pObj->mUnk00[i] = v[i];
        nw4r::math::VEC3TransformNormal(&pObj->mUnk30[i],
                                        &pCamera->mWorldMtx,
                                        &pObj->mUnk00[i]);
    }

    pObj->mUnk60[0] = nw4r::math::VEC3(-v[0].z, 0.0f, v[0].x);
    pObj->mUnk60[1] = nw4r::math::VEC3(0.0f, v[1].z, -v[1].y);
    pObj->mUnk60[2] = nw4r::math::VEC3(v[2].z, 0.0f, -v[2].x);
    pObj->mUnk60[3] = nw4r::math::VEC3(0.0f, -v[3].z, v[3].y);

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
extern "C" bool fn_801C3490(const Unk801C3574* pObj,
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
void RPUtlLytBase::vfn_18() {}
