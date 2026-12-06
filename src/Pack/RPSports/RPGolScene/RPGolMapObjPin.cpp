#include <types.h>

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>

// Declarations of data defined in other units
extern "C" const f32 lbl_804C4510;
extern "C" const f32 lbl_804C4514;
extern "C" const f32 lbl_804C4518;
extern "C" const f32 lbl_804C451C;
extern "C" const f32 lbl_804C4520;
extern "C" const f32 lbl_804C4524;
extern "C" const f32 lbl_804C452C;
extern "C" const f32 lbl_804C44D4;
extern "C" const f32 lbl_804C44E0;
extern "C" u8 lbl_804C44D0;
extern "C" u8 lbl_804C44D1;
extern "C" u8 lbl_804C44D2;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* lbl_804BF890;

// Declarations of functions defined in other units
extern "C" void fn_80291D04(void* pObj);
extern "C" void fn_8029605C(nw4r::math::VEC3* pVec, nw4r::math::VEC3* pOut);
extern "C" void fn_8028FA1C(void* pObj, u32 flag);
extern "C" void fn_802B66C4(void* pArg, void* pUnk4C, void* p3, void* p4,
                           f32 f1, f32 f2, f32 f3);

/**
 * @brief Interface reached through the pointer at 0x44 of a model object
 *
 * @note Fabricated: only the vtable shape is known from the call site.
 */
class UnkModelInterface {
public:
    u8 pad_00[0x44];

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24(u16 idx);
};

extern "C" void fn_802ADF00(u8* pObj, u8* pArg, u32,
                           nw4r::math::MTX34* pMtx);

/**
 * @brief Rebuilds a world matrix from the pin object and notifies its model
 *
 * @param pObj Pin object
 * @param pArg Model object
 * @param pMtx World matrix to update
 */
extern "C" void fn_802ADF00(u8* pObj, u8* pArg, u32,
                           nw4r::math::MTX34* pMtx) {
    nw4r::math::VEC3 axes[4] = {
        nw4r::math::VEC3(pMtx->m[0][0], pMtx->m[1][0], pMtx->m[2][0]),
        nw4r::math::VEC3(pMtx->m[0][1], pMtx->m[1][1], pMtx->m[2][1]),
        nw4r::math::VEC3(pMtx->m[0][2], pMtx->m[1][2], pMtx->m[2][2]),
        nw4r::math::VEC3(pMtx->m[0][3], pMtx->m[1][3], pMtx->m[2][3])};
    axes[0].y = lbl_804C4510 * *(f32*)(pObj + 0xB8) + axes[0].y;
    axes[2].y = lbl_804C4514 * *(f32*)(pObj + 0xB8) + axes[2].y;
    fn_8029605C(&axes[0], &axes[0]);
    fn_8029605C(&axes[2], &axes[2]);
    axes[2].y = lbl_804C4518 * *(f32*)(pObj + 0xB8) + axes[2].y;
    pMtx->m[0][0] = axes[0].x;
    pMtx->m[0][1] = axes[1].x;
    pMtx->m[0][2] = axes[2].x;
    pMtx->m[0][3] = axes[3].x;
    pMtx->m[1][0] = axes[0].y;
    pMtx->m[1][1] = axes[1].y;
    pMtx->m[1][2] = axes[2].y;
    pMtx->m[1][3] = axes[3].y;
    pMtx->m[2][0] = axes[0].z;
    pMtx->m[2][1] = axes[1].z;
    pMtx->m[2][2] = axes[2].z;
    pMtx->m[2][3] = axes[3].z;
    ((UnkModelInterface*)pArg)->VF_0x24(*(u16*)(pObj + 0x60));
}

/**
 * @brief Passes an object to another function
 *
 * @param pObj Object to use
 * @param pArg Argument to pass
 */
extern "C" void fn_802AE064(void* pObj, void* pArg, void* p3, void* p4,
                          f32 f1) {
    fn_802B66C4(pArg, *(void**)((u8*)pObj + 0x4C), p3, p4, f1, lbl_804C451C,
                lbl_804C4520);
}

/**
 * @brief Draws the pin's line
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE07C(u8* pObj) {
    nw4r::math::VEC3 points[2] = {
        *(nw4r::math::_VEC3*)(*(u8**)(pObj + 0x4C)),
        *(nw4r::math::_VEC3*)(*(u8**)(pObj + 0x4C))};
    points[1].y += lbl_804C4520 * *(f32*)(pObj + 0x40);

    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_XLU);

    GXColor color;
    color.r = lbl_804C44D0;
    color.g = lbl_804C44D1;
    color.b = lbl_804C44D2;
    color.a = (u8)(lbl_804C4524 * *(f32*)(pObj + 0x54));

    EGG::DrawGX::DrawLine(points, 2, color, 6);
}

/**
 * @brief Checks the pin against the camera and updates its state
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE234(u8* pObj) {
    pObj[0x5C] = 1;
    BOOL flag = *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 6 ||
                *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 10 ||
                *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 11;
    if (flag) {
        nw4r::math::VEC3* pA = *(nw4r::math::VEC3**)(pObj + 0x4C);
        nw4r::math::VEC3* pB =
            *(nw4r::math::VEC3**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
        f32 dZ = pA->z - pB->z;
        f32 dX = pA->x - pB->x;
        nw4r::math::VEC3 dist;
        dist.x = dX;
        dist.y = dZ;
        f32 dist2 = dist.x * dist.x + dist.y * dist.y;
        BOOL isNear = dist2 < lbl_804C452C;
        if (isNear) {
            if (pObj[0x5C] != 0) {
                pObj[0x5C] = 0;
            }
            fn_8028FA1C(pObj, 0);
        }
    }
    *(f32*)(pObj + 0x54) =
        (pObj[0x5C] != 0) ? lbl_804C44D4 : lbl_804C44E0;
    fn_8028FA1C(pObj, 1);
    *(f32*)(pObj + 0xB8) = lbl_804C44E0;
}

/**
 * @brief Checks the pin against the camera and updates its state
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE33C(u8* pObj) {
    pObj[0x5C] = 1;
    BOOL flag = *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 6 ||
                *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 10 ||
                *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C) == 11;
    if (flag) {
        nw4r::math::VEC3* pA = *(nw4r::math::VEC3**)(pObj + 0x4C);
        nw4r::math::VEC3* pB =
            *(nw4r::math::VEC3**)(*(u8**)(lbl_804BF890 + 0x6B4) + 0x4C);
        f32 dZ = pA->z - pB->z;
        f32 dX = pA->x - pB->x;
        nw4r::math::VEC3 dist;
        dist.x = dX;
        dist.y = dZ;
        f32 dist2 = dist.x * dist.x + dist.y * dist.y;
        BOOL isNear = dist2 < lbl_804C452C;
        if (isNear) {
            if (pObj[0x5C] != 0) {
                pObj[0x5C] = 0;
            }
            fn_8028FA1C(pObj, 0);
        }
    }
    *(f32*)(pObj + 0x54) =
        (pObj[0x5C] != 0) ? lbl_804C44D4 : lbl_804C44E0;
    fn_8028FA1C(pObj, 1);
    *(f32*)(pObj + 0xB8) = lbl_804C44E0;
}

/**
 * @brief Destructor thunk of the object at 0x50
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_802AE9DC(void* pObj, u8* pArg, u32 arg,
                           nw4r::math::MTX34* pMtx) {
    fn_802ADF00((u8*)pObj - 0x50, pArg, arg, pMtx);
}

/**
 * @brief Destructor thunk of the object at 0x50
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_802AE9E4(void* pObj) {
    fn_80291D04((u8*)pObj - 0x50);
}

extern "C" u32 lbl_803C7F5C[];
extern "C" void fn_80290A48(void* pObj);

extern "C" u8* fn_802AE988(u8* pObj) {
    fn_80290A48(pObj);
    *(u32*)(pObj + 0x00) = (u32)lbl_803C7F5C;
    *(u32*)(pObj + 0x50) = (u32)lbl_803C7F5C + 0xC;
    fn_80290A48(pObj + 0x64);
    *(f32*)(pObj + 0xB8) = 0.0f;
    return pObj;
}
