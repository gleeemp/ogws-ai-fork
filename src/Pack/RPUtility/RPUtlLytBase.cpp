#include <Pack/RPUtility.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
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
extern "C" const f32 lbl_804C1B40;
extern "C" const f64 lbl_804C1B48;
extern "C" const f32 lbl_804C1B50;
extern "C" const f32 lbl_804C1B54;
extern "C" const f32 lbl_804C1B60;

// Declarations of functions defined in other units
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    EGG::Archive* pArchive, const char* pName, u32* pSize);
extern "C" void fn_801C4704(void* pObj);

// Declarations of functions defined in this unit
extern "C" EGG::Vector3f __pl__Q23EGG8Vector3fCFRCQ23EGG8Vector3f(
    const EGG::Vector3f& rA, const EGG::Vector3f& rB);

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

/**
 * @brief Adds the second vector to the first
 */
extern "C" EGG::Vector3f fn_801C32B4(const EGG::Vector3f* pVec) {
    return __pl__Q23EGG8Vector3fCFRCQ23EGG8Vector3f(pVec[0], pVec[1]);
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
    pObj->mpEntriesA4[pObj->mIndex08]->mF32_14 = lbl_804C1B40;
    pObj->mFlagAC = 1;
    pObj->mFlagAD = 0;
}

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
    pObj->mpEntries9C[pObj->mIndex08]->mF32_14 = lbl_804C1B40;

    if (pObj->mpObjB0 != NULL) {
        fn_801C4704(pObj->mpObjB0);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C348C() {}

/**
 * @brief Tests whether the specified point is within the tracked volume
 */
extern "C" bool fn_801C3490(void* pObj, const nw4r::math::VEC3* pPoint,
                           f32 radius) {
    const nw4r::math::VEC3* pPlanes = (const nw4r::math::VEC3*)((u8*)pObj + 0x90);
    const nw4r::math::VEC3* pCenter = (const nw4r::math::VEC3*)((u8*)pObj + 0xC0);

    nw4r::math::VEC3 vec = *pPoint - *pCenter;

    for (int i = 0; i < 4; i++) {
        f32 dot = vec.x * pPlanes[i].x + vec.y * pPlanes[i].y +
                  vec.z * pPlanes[i].z;
        if (dot < -radius) {
            return false;
        }
    }

    return true;
}

//! Object handled by fn_801C37EC (only the entry used here is named)
class Unk801C37EC {
public:
    u8 pad[0x30];         // at 0x00
    void** ppEntries;     // at 0x30
    u8 pad2[0x44 - 0x34];  // at 0x34

    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual u16 getNumEntries(); // at 0x5C
};

/**
 * @brief Writes a color into the entries of the object
 *
 * @param pObj Object to update
 * @param index Entry index, or 0xFFFF for every entry
 * @param colorIndex Color slot within an entry
 * @param pColor Color to write
 */
extern "C" void fn_801C37EC(Unk801C37EC* pObj, u16 index, u8 colorIndex,
                            const GXColor* pColor) {
    for (int i = 0; i < pObj->getNumEntries(); i++) {
        if (i == index || index == 0xFFFF) {
            GXColor* pDst;
            u32* pFlags;

            pFlags = (u32*)pObj->ppEntries[i];
            pDst = (GXColor*)((u8*)pFlags + colorIndex * 4 + 0x20);

            *pDst = *pColor;

            *pFlags |= 0x10;
        }
    }
}

/**
 * @brief Sets up the text writer and prints the specified string
 */
extern "C" void fn_801C38B8(void* pObj, u32 color, const char* pFormat,
                           f32 x, f32 y, f32 scale, bool flag);

/**
 * @brief Gets the table entry at the specified indices
 */
extern "C" u32 fn_801C389C(void* pObj, u16 i, u8 j) {
    void** ppTable = *(void***)((u8*)pObj + 0x30);
    return *(u32*)((u8*)ppTable[i] + j * 4 + 0x20);
}

/**
 * @brief Writes the specified position to the GX FIFO
 */
extern "C" void fn_801C39CC(f32 x, f32 y) {
    WGPIPE.f = x;
    WGPIPE.f = y;
    WGPIPE.f = *(const volatile f32*)&lbl_804C1B54;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C39E4() {}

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
 * @brief Does nothing
 */
extern "C" void fn_801C4030() {}

/**
 * @brief Mounts the specified archive
 */
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                           RPSysLytResAccessor* pAccessor) {
    void* pFile =
        GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
            pArchive, pName, NULL);
    pAccessor->mountArchive(pFile, NULL);
}

/**
 * @brief Constructor
 */
extern "C" void* fn_801C4074(void* pObj) {
    *(void**)pObj = lbl_803C1988;
    *(void**)((u8*)pObj + 0x4) = RPSysLytResAccessor::create(NULL);
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C40B8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_801C40BC() {}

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
    points[0].z = lbl_804C1B54;
    points[1].x = x2;
    points[1].y = y2;
    points[1].z = lbl_804C1B54;

    EGG::DrawGX::DrawLine(points, 2, lineColor, width);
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
 * @brief Begins drawing a line strip
 *
 * @param color Line color
 * @param num Number of vertices
 * @param width Line width
 */
void RPUtlLytBase::beginDrawLine(GXColor color, u16 num, u8 width) {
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
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXSetLineWidth(width, 0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, num);
}
