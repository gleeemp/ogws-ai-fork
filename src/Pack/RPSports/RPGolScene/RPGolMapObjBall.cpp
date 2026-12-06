#include <types.h>

#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" void fn_80291044(void* a, void* b, void* c, void* d);
extern "C" void fn_8029B0CC(void* pObj);

//! Small-data constants
extern f32 lbl_804C4030;
extern const f32 lbl_804C4044;
extern const f32 lbl_804C4050;

//! Global pointers
extern u8* lbl_804BF868;
extern u8* lbl_804BF878;

//! Global table copied into new objects
extern u32 lbl_804A89CC[3];

// Declarations of functions defined in this unit
extern "C" void fn_8029AF9C();
extern "C" f32 fn_80297924();
extern "C" f32 fn_8029792C();
extern "C" BOOL fn_80297074(void* pObj);
extern "C" void fn_8029B238(void* pObj);

/**
 * @brief Empty function
 */
extern "C" void fn_8029AF9C() {}

/**
 * @brief Returns a small-data float constant
 */
extern "C" f32 fn_80297924() {
    return lbl_804C4050;
}

/**
 * @brief Returns a small-data float constant
 */
extern "C" f32 fn_8029792C() {
    return lbl_804C4044;
}

/**
 * @brief Tests whether the object's state is 15
 *
 * @param pObj Object
 */
extern "C" BOOL fn_80297074(void* pObj) {
    return *(u16*)((u8*)pObj + 0x90) == 15;
}

/**
 * @brief Destructor thunk
 *
 * @param pObj Object
 */
extern "C" void fn_8029B238(void* pObj) {
    fn_8029B0CC((u8*)pObj - 0x10);
}

// Additional declarations
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void* fn_80292294(void* pCtx);
extern "C" void fn_8029A0E0(void* pObj);
extern "C" void fn_8029A5EC(void* a, void* b, s32 c);
extern "C" void fn_8029AD94(void* pObj);


/**
 * @brief Tests whether the object is in a restartable state
 */
extern "C" s32 fn_802978F0(void* pObj) {
    s32 result = 0;
    if ((*(s32*)((u8*)pObj + 0x54) < 8 || *(u16*)((u8*)pObj + 0x90) == 0) &&
        *(s32*)((u8*)pObj + 0x98) != 1) {
        result = 1;
    }
    return result;
}

/**
 * @brief Resets the object's animation state
 */
extern "C" void fn_8029A1D0(void* pObj) {
    fn_8029A0E0(pObj);
    *(s32*)((u8*)pObj + 0x138) = 0;
}

/**
 * @brief Frees a block and returns it
 */
extern "C" void* fn_8029855C(void* pBlock, s32 size) {
    if (pBlock != NULL && size > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Constructs a buffer of 16-bit elements
 */
extern "C" void* fn_8029AF24(void* pObj, s32 count);
extern "C" void* fn_8029AFA0(void* pObj, s32 count);
extern "C" void* fn_8029AFF8(void* pObj, s32 count);
extern u8* lbl_804BF87C;
extern u8* lbl_804BF880;
extern u8* lbl_804BF884;
extern u8* lbl_804BF888;
extern "C" void* fn_8029AB78(void* p, int x);

extern "C" void fn_8029A038(void) {
    void* p;
    p = ::operator new(0x1AC);
    if (p != NULL) {
        p = fn_8029AB78(p, 0);
    }
    lbl_804BF878 = (u8*)p;
    p = ::operator new(0x1AC);
    if (p != NULL) {
        p = fn_8029AB78(p, 0);
    }
    lbl_804BF87C = (u8*)p;
    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8029AF24(p, 3);
    }
    lbl_804BF880 = (u8*)p;
    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8029AFA0(p, 3);
    }
    lbl_804BF884 = (u8*)p;
    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8029AFF8(p, 3);
    }
    lbl_804BF888 = (u8*)p;
}

extern "C" void* fn_8029AFF8(void* pObj, s32 count) {
    if (count > 0) {
        *(void**)((u8*)pObj + 0x0) = ::operator new[](count * 2);
    }
    *(s32*)((u8*)pObj + 0x4) = count;
    *(s32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

/**
 * @brief Constructs a buffer of 8-bit elements
 */
extern "C" void* fn_8029AFA0(void* pObj, s32 count) {
    if (count > 0) {
        *(void**)((u8*)pObj + 0x0) = ::operator new[](count);
    }
    *(s32*)((u8*)pObj + 0x4) = count;
    *(s32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

/**
 * @brief Tests whether the object's animation has ended
 */
extern "C" s32 fn_802970BC(void* pObj) {
    f32 frame = *(f32*)((u8*)pObj + 0xE8);
    if ((u16)(*(u16*)((u8*)pObj + 0x120) + 0xFFF6) <= 1 &&
        frame < *(f32*)((u8*)fn_80292294(lbl_804BF868) + 0x4)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the object's animation has ended
 */
extern "C" s32 fn_80297124(void* pObj) {
    f32 frame = *(f32*)((u8*)(*(void**)((u8*)pObj + 0x4C)) + 0x4);
    if ((u16)(*(u16*)((u8*)pObj + 0x90) + 0xFFF6) <= 1 &&
        frame < *(f32*)((u8*)fn_80292294(lbl_804BF868) + 0x4)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Virtual call thunk
 */
class Unk80296FD8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

extern "C" void fn_80296FD8(void* pObj) {
    (*(Unk80296FD8**)((u8*)pObj + 0x140))->v4();
}

/**
 * @brief Forwards the object's data to a helper
 */
extern "C" void fn_802973DC(void* pObj) {
    fn_80291044(lbl_804BF868, *(void**)((u8*)pObj + 0xBC), (u8*)pObj + 0xC0,
                *(void**)((u8*)pObj + 0x4C));
}

/**
 * @brief Initializes the object from a global table
 */


/**
 * @brief Scales a vector
 */
extern "C" void fn_8029859C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pIn,
                           f32 scale) {
    nw4r::math::VEC3Scale(pOut, pIn, scale);
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8029B1DC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! Sound player of the current scene
extern u8* lbl_804BF878;
extern "C" void fn_8029A5EC(void* a, void* b, s32 c);
extern "C" void fn_8029AD94(void* pObj);
extern "C" void fn_80299C70(void* a, s32 b, s32 c);

/**
 * @brief Initializes the ball sound and animation
 */
extern "C" void fn_80299C20(void* pObj) {
    fn_8029A5EC(lbl_804BF878, pObj, 0);
    *(u8*)((u8*)pObj + 0x129) = 1;
    fn_80299C70(pObj, -1, 0);
}

/**
 * @brief Starts the ball's idle animation when it is not already active
 */
extern "C" void fn_80299BE4(void* pObj) {
    BOOL flag = *(s32*)((u8*)pObj + 0x138) == 0 && *(s32*)((u8*)pObj + 0x114) >= 0;
    if (flag) {
        return;
    }
    fn_80299C70(pObj, (s32)((u8*)*(void**)((u8*)pObj + 0x108) + 0x3C), 0);
}

extern "C" void* __construct_new_array(void* pBlock, void (*pCtor)(), void (*pDtor)(),
                                       u32 elemSize, s32 count);
extern "C" void* fn_8029047C(void* pBlock, s32 size);

/**
 * @brief Constructs an array of 16-byte elements
 */
extern "C" void* fn_8029AEAC(void* pObj, s32 count) {
    if (count > 0) {
        *(void**)pObj = __construct_new_array(
            ::operator new[](count * 0x10 + 0x10), (void (*)())fn_8029AD94,
            (void (*)())fn_8029855C, (u32)0x10, count);
    }
    *(s32*)((u8*)pObj + 0x4) = count;
    *(s32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

/**
 * @brief Constructs an array of 12-byte elements
 */
extern "C" void* fn_8029AF24(void* pObj, s32 count) {
    if (count > 0) {
        *(void**)pObj = __construct_new_array(
            ::operator new[](count * 0xC + 0x10), (void (*)())fn_8029AF9C,
            (void (*)())fn_8029047C, (u32)0xC, count);
    }
    *(s32*)((u8*)pObj + 0x4) = count;
    *(s32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8029B050(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        u8* pMember = (u8*)pObj + 0x150;
        if (pMember != NULL) {
            if (pMember != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pMember, 0);
            }
        }
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
            }
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 value);
extern "C" void* fn_80292294(void* pCtx);
extern u8* lbl_804BF890;


/**
 * @brief Resets the ball when the shot is over
 */
extern "C" void fn_802977C8(void* pObj) {
    void* pCtx = *(void**)(lbl_804BF890 + 0x6B4);
    if (*(u8*)((u8*)pCtx + 0x5D) != 0 || *(s32*)((u8*)pCtx + 0x138) == 0) {
        *(u8*)((u8*)pObj + 0x5C) = 0;
        *(f32*)((u8*)pObj + 0x78) = 0.0f;
        *(f32*)((u8*)pObj + 0x7C) = 0.0f;
        *(f32*)((u8*)pObj + 0x80) = 0.0f;
        *(f32*)((u8*)pObj + 0x1A0) = 0.0f;
        *(f32*)((u8*)pObj + 0x1A4) = 0.0f;
        *(f32*)((u8*)pObj + 0x1A8) = 0.0f;
        if (*(u8*)((u8*)pObj + 0x50) == 0) {
            (*(Unk80296FD8**)((u8*)pObj + 0x13C))->v2();
        }
        if (*(u16*)((u8*)pObj + 0x90) == 0xE) {
            *(u8*)((u8*)pObj + 0xB8) = 1;
        }
    }
}

extern u8* lbl_804BF8D0;
extern u8* lbl_804BF900;
extern "C" void fn_8029A204(void* pObj, f32* pA, s32 value, f32 b, f32 c);

//! Object with a two-entry virtual table
class Unk80297868Virtual {
public:
    virtual void v0();
    virtual void v1(void* p, u16 h, f32* pA, f32* pB);
};


#include <egg/gfxe/eggDrawGX.h>

extern const f32 lbl_804C4034;
extern const f32 lbl_804C4054;
extern "C" void fn_80295D28(f32 a, f32 b, const Vec* pVec, Mtx pMtx);


extern f32 lbl_804A8AC0[17];
extern f32 lbl_804A8B04[17];
extern const f32 lbl_804C40BC;
extern const f32 lbl_804C4100;
extern const f32 lbl_804C4104;
extern const f32 lbl_804C4048;
extern const f32 lbl_804C40C4;
extern const f32 lbl_804C40B4;
extern const f32 lbl_804C4038;
extern "C" void fn_802AA6B0();

extern "C" void fn_8029ADBC(void) {
    lbl_804A8AC0[0] = lbl_804C40BC;
    lbl_804A8AC0[1] = lbl_804C4100;
    lbl_804A8AC0[2] = lbl_804C4044;
    lbl_804A8AC0[3] = lbl_804C4034;
    lbl_804A8AC0[4] = lbl_804C40C4;
    lbl_804A8AC0[5] = lbl_804C4034;
    lbl_804A8AC0[6] = lbl_804C4048;
    lbl_804A8AC0[7] = lbl_804C4034;
    lbl_804A8AC0[8] = lbl_804C4034;
    lbl_804A8AC0[9] = lbl_804C40BC;
    lbl_804A8AC0[10] = lbl_804C40B4;
    lbl_804A8AC0[11] = lbl_804C40BC;
    lbl_804A8AC0[12] = lbl_804C40BC;
    lbl_804A8AC0[13] = lbl_804C4034;
    lbl_804A8AC0[14] = lbl_804C4038;
    lbl_804A8AC0[15] = lbl_804C4100;
    lbl_804A8AC0[16] = lbl_804C4034;
    fn_802AA6B0();
    lbl_804A8B04[0] = lbl_804C4044;
    lbl_804A8B04[1] = lbl_804C4044;
    lbl_804A8B04[2] = lbl_804C4100;
    lbl_804A8B04[3] = lbl_804C40B4;
    lbl_804A8B04[4] = lbl_804C40BC;
    lbl_804A8B04[5] = lbl_804C40B4;
    lbl_804A8B04[6] = lbl_804C4044;
    lbl_804A8B04[7] = lbl_804C40B4;
    lbl_804A8B04[8] = lbl_804C40B4;
    lbl_804A8B04[9] = lbl_804C4044;
    lbl_804A8B04[10] = lbl_804C4104;
    lbl_804A8B04[11] = lbl_804C4044;
    lbl_804A8B04[12] = lbl_804C4044;
    lbl_804A8B04[13] = lbl_804C40B4;
    lbl_804A8B04[14] = lbl_804C4044;
    lbl_804A8B04[15] = lbl_804C4044;
    lbl_804A8B04[16] = lbl_804C40B4;
    fn_802AA6B0();
}

/**
 * @brief Reads the current animation frame and forwards it to the ball
 */
extern "C" void fn_80297868(void* pObj, void* pArg) {
    f32 a;
    f32 b;
    u8* pLayout = *(u8**)(lbl_804BF8D0 + 0x334);
    s32 index = *(s32*)(lbl_804BF900 + 0x1C);
    Unk80297868Virtual* pVirtual = *(Unk80297868Virtual**)(lbl_804BF900 + index * 4 + 0xC);

    pVirtual->v1(pLayout + 0x40, *(u16*)(pLayout + 0x6C), &a, &b);
    fn_8029A204(pObj, &a, (s32)pArg, b, lbl_804C4030);
}

/**
 * @brief Horizontal distance from the object to the camera target
 */
extern "C" f32 fn_80296FEC(void* pObj) {
    struct Vec2 {
        f32 x;
        f32 z;
    } v;
    u8* pSelf = *(u8**)((u8*)pObj + 0x4C);
    u8* pCtx = (u8*)fn_80292294(lbl_804BF868);
    v.z = *(f32*)(pSelf + 0x8) - *(f32*)(pCtx + 0x8);
    v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pCtx + 0x0);
    f32 sq = v.x * v.x + v.z * v.z;
    return sq <= lbl_804C4030 ? lbl_804C4030 : sq * FrSqrt__Q24nw4r4mathFf(sq);
}

/**
 * @brief Tests whether the object's state is one of 6, 10 or 11
 */
extern "C" s32 fn_80297088(void* pObj) {
    // TODO(fork): 93.46% registers: temp stays in r5 and the shift constant
    // takes r4; retail overwrites r4 in place.
    u32 temp = *(u16*)((u8*)pObj + 0x90);
    s32 result = 0;

    temp += 0xFFFA;
    if ((u16)temp <= 5 && ((1 << temp) & 0x31)) {
        result = 1;
    }
    return result;
}

/**
 * @brief Branchless test of the object's flags
 */
extern "C" u32 fn_802973C0(void* pObj) {
    s32 value = *(s32*)((u8*)pObj + 0x54);
    return (u32)(((value ^ 0x1C20) >> 1) - ((value ^ 0x1C20) & value)) >> 31;
}

/**
 * @brief Draws the two shadow cones of the ball
 */
extern "C" void fn_80297934(void* pObj) {
    nw4r::math::MTX34 mtx;
    GXColor color;

    fn_80295D28(lbl_804C4054, lbl_804C4034, *(const Vec**)((u8*)pObj + 0x4C), mtx);

    EGG::DrawGX::BeginDrawCornY();
    GXSetZMode(GX_TRUE, GX_GEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_FRONT);

    GXColor white = EGG::DrawGX::WHITE;
    color = white;
    EGG::DrawGX::DrawCornY(EGG::DrawGX::CIRCLE_32, mtx, color);

    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_BACK);

    color = white;
    EGG::DrawGX::DrawCornY(EGG::DrawGX::CIRCLE_32, mtx, color);
}
