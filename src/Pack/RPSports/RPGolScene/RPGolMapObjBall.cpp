#include <types.h>

#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Declarations of functions defined in other units
extern "C" void fn_80291044(void* pMgr, s32 index, nw4r::math::VEC3* pIn,
                           nw4r::math::VEC3* pOut);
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
extern "C" BOOL fn_80297074(RPGolSimulateManagerObj* pObj);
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
extern "C" BOOL fn_80297074(RPGolSimulateManagerObj* pObj) {
    return pObj->field_90 == 15;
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
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" nw4r::math::VEC3* fn_80292294(void* pCtx);
extern "C" void fn_8029A0E0(void* pObj);
extern "C" void fn_8029A5EC(void* a, void* b, s32 c);
extern "C" void fn_8029AD94(void* pObj);


/**
 * @brief Tests whether the object is in a restartable state
 */
extern "C" s32 fn_802978F0(RPGolSimulateManagerObj* pObj) {
    s32 result = 0;
    if ((pObj->field_54 < 8 || pObj->field_90 == 0) && pObj->field_98 != 1) {
        result = 1;
    }
    return result;
}

/**
 * @brief Resets the object's animation state
 */
extern "C" void fn_8029A1D0(RPGolSimulateManagerObj* pObj) {
    fn_8029A0E0(pObj);
    pObj->field_138 = 0;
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
extern "C" void* fn_8029AF24(RPGolArray<RPGolArrayEntry12>* pObj, s32 count);
extern "C" void* fn_8029AFA0(RPGolArray<u8>* pObj, s32 count);
extern "C" void* fn_8029AFF8(RPGolArray<u16>* pObj, s32 count);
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
        p = fn_8029AF24((RPGolArray<RPGolArrayEntry12>*)p, 3);
    }
    lbl_804BF880 = (u8*)p;
    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8029AFA0((RPGolArray<u8>*)p, 3);
    }
    lbl_804BF884 = (u8*)p;
    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8029AFF8((RPGolArray<u16>*)p, 3);
    }
    lbl_804BF888 = (u8*)p;
}

extern "C" void* fn_8029AFF8(RPGolArray<u16>* pObj, s32 count) {
    pObj->Init(count);
    return pObj;
}

/**
 * @brief Constructs a buffer of 8-bit elements
 */
extern "C" void* fn_8029AFA0(RPGolArray<u8>* pObj, s32 count) {
    pObj->Init(count);
    return pObj;
}

/**
 * @brief Tests whether the object's animation has ended
 */
extern "C" s32 fn_802970BC(RPGolSimulateManagerObj* pObj) {
    f32 frame = pObj->field_E8;
    if ((u16)(pObj->field_120 + 0xFFF6) <= 1 &&
        frame < fn_80292294(lbl_804BF868)->y) {
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the object's animation has ended
 */
extern "C" s32 fn_80297124(RPGolSimulateManagerObj* pObj) {
    f32 frame = pObj->mpUnk4C->y;
    if ((u16)(pObj->field_90 + 0xFFF6) <= 1 &&
        frame < fn_80292294(lbl_804BF868)->y) {
        return 1;
    }
    return 0;
}

/**
 * @brief Kills the ball's second effect
 */
extern "C" void fn_80296FD8(RPGolSimulateManagerObj* pObj) {
    pObj->field_140->forceKill();
}

/**
 * @brief Forwards the object's data to a helper
 */
extern "C" void fn_802973DC(RPGolSimulateManagerObj* pObj) {
    fn_80291044(lbl_804BF868, pObj->field_BC, &pObj->field_C0, pObj->mpUnk4C);
}

/**
 * @brief Initializes the object from a global table
 */
// TODO(fork): 83% registers: the source pointer stays in r4, so the first load
// misses retail's folded lwzu; the remaining word copy matches.
extern "C" void fn_8029AD94(void* pObj) {
    *(u16*)pObj = 0;
    *(u32*)((u8*)pObj + 0x4) = lbl_804A89CC[0];
    *(u32*)((u8*)pObj + 0x8) = lbl_804A89CC[1];
    *(u32*)((u8*)pObj + 0xC) = lbl_804A89CC[2];
}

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
// TODO(fork): mangled dtor kept: `p->T::~T()` passes freeFlag -1 where retail
// passes 0, and only a class's own destructor body produces 0.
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
extern "C" void fn_80299C20(RPGolSimulateManagerObj* pObj) {
    fn_8029A5EC(lbl_804BF878, pObj, 0);
    pObj->field_129 = 1;
    fn_80299C70(pObj, -1, 0);
}

/**
 * @brief Starts the ball's idle animation when it is not already active
 */
extern "C" void fn_80299BE4(RPGolSimulateManagerObj* pObj) {
    BOOL flag = pObj->field_138 == 0 && pObj->field_114 >= 0;
    if (flag) {
        return;
    }
    fn_80299C70(pObj, (s32)(pObj->field_108 + 0x3C), 0);
}

extern "C" void* __construct_new_array(void* pBlock, void (*pCtor)(), void (*pDtor)(),
                                       u32 elemSize, s32 count);
extern "C" void* fn_8029047C(void* pBlock, s32 size);

/**
 * @brief Constructs an array of 16-byte elements
 */
RPGolArrayEntry10::RPGolArrayEntry10() {
    mUnk0 = 0;
    mUnk4 = lbl_804A89CC[0];
    mUnk8 = lbl_804A89CC[1];
    mUnkC = lbl_804A89CC[2];
}

RPGolArrayEntry10::~RPGolArrayEntry10() {}

RPGolArrayEntry12::RPGolArrayEntry12() {}

RPGolArrayEntry12::~RPGolArrayEntry12() {}

extern "C" void* fn_8029AEAC(RPGolArray<RPGolArrayEntry10>* pObj, s32 count) {
    pObj->Init(count);
    return pObj;
}

/**
 * @brief Constructs an array of 12-byte elements
 */
extern "C" void* fn_8029AF24(RPGolArray<RPGolArrayEntry12>* pObj, s32 count) {
    pObj->Init(count);
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
// TODO(fork): mangled dtor kept: `p->T::~T()` passes freeFlag -1 where retail
// passes 0, and only a class's own destructor body produces 0.
extern "C" void* fn_8029B050(RPGolSimulateManagerObj* pObj, int freeFlag) {
    if (pObj != NULL) {
        RPGolMapObjBase* pMember = &pObj->field_150;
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
extern "C" nw4r::math::VEC3* fn_80292294(void* pCtx);


/**
 * @brief Resets the ball when the shot is over
 */
extern "C" void fn_802977C8(RPGolSimulateManagerObj* pObj) {
    RPGolSimulateManagerObj* pCtx =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
    if (pCtx->field_5D != 0 || pCtx->field_138 == 0) {
        pObj->field_5C = 0;
        pObj->field_78.x = 0.0f;
        pObj->field_78.y = 0.0f;
        pObj->field_78.z = 0.0f;
        pObj->field_1A0.x = 0.0f;
        pObj->field_1A0.y = 0.0f;
        pObj->field_1A0.z = 0.0f;
        if (pObj->field_50 == 0) {
            pObj->field_13C->fade();
        }
        if (pObj->field_90 == 0xE) {
            pObj->field_B8 = 1;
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
extern "C" f32 fn_80296FEC(RPGolSimulateManagerObj* pObj) {
    nw4r::math::VEC2 v;
    nw4r::math::VEC3* pSelf = pObj->mpUnk4C;
    nw4r::math::VEC3* pCtx = fn_80292294(lbl_804BF868);
    v.y = pSelf->z - pCtx->z;
    v.x = pSelf->x - pCtx->x;
    f32 sq = v.x * v.x + v.y * v.y;
    return sq <= lbl_804C4030 ? lbl_804C4030 : sq * nw4r::math::FrSqrt(sq);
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

struct Unk802972E0Obj;

//! Ball object fields used to update its effects (fabricated)
struct Unk802973F4Ball {
    char unk00[0x48];
    nw4r::math::VEC3* unk48; // at 0x48
    nw4r::math::VEC3* mpPos; // at 0x4C
    u8 unk50;                // at 0x50
    char unk51[0x54 - 0x51];
    s32 unk54; // at 0x54
    s32 unk58; // at 0x58
    u8 unk5C;  // at 0x5C
    char unk5D[0x5E - 0x5D];
    u8 unk5E; // at 0x5E
    char unk5F[0x60 - 0x5F];
    nw4r::math::VEC3 unk60; // at 0x60
    nw4r::math::VEC3 unk6C; // at 0x6C
    nw4r::math::VEC3 mVel; // at 0x78
    f32 unk84;             // at 0x84
    f32 unk88;             // at 0x88
    f32 unk8C;             // at 0x8C
    u16 unk90;             // at 0x90
    u16 unk92;             // at 0x92
    s32 unk94; // at 0x94
    s32 unk98; // at 0x98
    s32 unk9C; // at 0x9C
    u8* mpHistory;        // at 0xA0
    s32 mHistoryCount;    // at 0xA4
    s32 mHistoryIndex;    // at 0xA8
    nw4r::math::VEC3 mLastPos; // at 0xAC
    char unkB8[0xBC - 0xB8];
    void* unkBC; // at 0xBC
    nw4r::math::VEC3 unkC0; // at 0xC0
    char unkCC[0x110 - 0xCC];
    s32 unk110; // at 0x110
    char unk114[0x13C - 0x114];
    RPSysEffect* mpEffect1;     // at 0x13C
    RPSysEffect* mpEffect2;     // at 0x140
    Unk802972E0Obj* mpEffect3;  // at 0x144
    u8 unk148; // at 0x148
    u8 unk149; // at 0x149
    u8 unk14A; // at 0x14A
    u8 unk14B; // at 0x14B
    void* unk14C; // at 0x14C
    char unk150[0x18C - 0x150];
    f32 unk18C; // at 0x18C
    f32 unk190; // at 0x190
    f32 unk194; // at 0x194
    f32* unk198; // at 0x198
    nw4r::math::VEC3* unk19C; // at 0x19C
    nw4r::math::VEC3 mField1A0; // at 0x1A0
};

//! Scene object holding a state field at 0x94 (fabricated)
struct Unk802985B8Scene {
    char unk00[0x94];
    s32 mState; // at 0x94
};

//! Layout object holding the ball position (fabricated)
struct Unk802973F4Layout {
    char unk00[0x54];
    nw4r::math::VEC3 mPos; // at 0x54
    char unk60[0x6C - 0x60];
    u16 unk6C; // at 0x6C
};

//! Scene object holding the layout (fabricated)
struct Unk802973F4Scene {
    char unk00[0x334];
    Unk802973F4Layout* mpLayout; // at 0x334
};

/**
 * @brief Updates the two ball effects from the current layout
 *
 * @param pObj Object
 */
extern "C" void fn_802973F4(Unk802973F4Ball* pObj) {
    if (pObj->unk50 != 0) {
        return;
    }

    Unk802973F4Layout* pLayout =
        ((Unk802973F4Scene*)lbl_804BF8D0)->mpLayout;
    nw4r::math::VEC3 pos = pLayout->mPos;
    pos.y += lbl_804C4048;

    pObj->mpEffect1->setPos(*pObj->mpPos);
    pObj->mpEffect2->setPos(pos);
    pObj->mpEffect1->update();
    pObj->mpEffect2->update();
}

extern "C" void fn_802B7AD0(u8* pObj, u32 type, f32 frame);
extern "C" void fn_802B7C0C(u8* pObj, u32 type, f32 frame);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern const f32 lbl_804C403C;
extern const f32 lbl_804C4040;

//! Maps a value from one range to another (fabricated)
static inline f32 RemapFrame(f32 value, f32 inMin, f32 outMin, f32 inMax, f32 outMax) {
    f32 range = inMax - inMin;
    return (outMin == range) ? outMin : outMin + (outMax * (value - inMin)) / range;
}

//! Object whose virtual table sits after its data (fabricated)
struct Unk802972E0Obj {
    u8 pad_00[0x78];

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48(void* p);
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void VF_0x60(s32 id, s32 arg);
};

/**
 * @brief Updates the ball's effect from the given type and value
 *
 * @param pObj Object
 * @param type Effect type
 * @param flag Whether to force the update
 * @param value Effect value
 */
// TODO(fork): 98.27% registers: the inlined remap allocates inMax/outMin to
// f2/f3 where retail uses f3/f2, swapping fmuls/fdivs operands.
extern "C" void fn_80297190(u8* pObj, u32 type, s32 flag, f32 value) {
    if (*(u8*)(pObj + 0x50) == 0 || flag != 0) {
        if (type == 0xB) {
            if (*(u8*)(pObj + 0x149) == 0) {
                *(u8*)(pObj + 0x149) = 1;
                fn_802B7C0C(*(u8**)(pObj + 0x144), 0xB, lbl_804C4034);
            }
        } else if (type == 0xA) {
            f32 ratio = RemapFrame(value, lbl_804C403C, lbl_804C4030, lbl_804C4038,
                                   lbl_804C4034);
            fn_802B7C0C(*(u8**)(pObj + 0x144), type,
                        fn_8029683C(ratio, lbl_804C4030, lbl_804C4034));
        } else if (value > lbl_804C4040 && *(s32*)(pObj + 0x58) >= 0xF) {
            f32 ratio = RemapFrame(value, lbl_804C4040, lbl_804C4030, lbl_804C4044,
                                   lbl_804C4034);
            f32 clamped = fn_8029683C(ratio, lbl_804C4030, lbl_804C4034);
            if (*(s32*)(pObj + 0x98) != 1 || ++*(s32*)(pObj + 0x9C) < 0x14) {
                fn_802B7C0C(*(u8**)(pObj + 0x144), type, clamped);
            }
        }
    }
}

/**
 * @brief Updates the ball's animation frame and effect
 *
 * @param pObj Object
 */
// TODO(fork): 99.46% registers: declaring max before min gives retail's load
// order (max, min, value), but inMax lands in f2 where retail keeps f3 for it
// and f2 for the (value - inMin) temporary.
extern "C" void fn_802972E0(u8* pObj) {
    if (*(u8*)(pObj + 0x5C) != 0) {
        s32 flag = 0;
        if ((*(s32*)(pObj + 0x54) < 8 || *(u16*)(pObj + 0x90) == 0) &&
            *(s32*)(pObj + 0x98) != 1) {
            flag = 1;
        }
        if (!flag) {
            f32 frame = *(f32*)(pObj + 0x84);
            f32 max = lbl_804C4044;
            f32 min = lbl_804C4030;
            f32 ratio = RemapFrame(frame, min, min, max, lbl_804C4034);
            if (ratio < lbl_804C4030) {
                ratio = lbl_804C4030;
            } else if (ratio > lbl_804C4034) {
                ratio = lbl_804C4034;
            }
            fn_802B7AD0(*(u8**)(pObj + 0x144), *(u16*)(pObj + 0x90), ratio);
        }
    }
    (*(Unk802972E0Obj**)(pObj + 0x144))->VF_0x48(*(void**)(pObj + 0x4C));
}

extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB);
extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec);
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" s32 fn_802A3DE4(u8* pObj, void* pA, void* pB, void* pC, void* pD,
                           s32 arg5);
extern "C" f32 PSVECSquareDistance(const Vec* pA, const Vec* pB);
extern u8 lbl_804BE840;
extern const f32 lbl_804C404C;
extern u8* lbl_804BF908;

/**
 * @brief Casts the ball's path until it finds a clear point
 *
 * @param pObj Object holding the start position
 * @param pOutPos Found position (optional)
 * @param pOutType Found type (optional)
 * @return Whether a clear point was found
 */
// TODO(fork): 98.12% registers: the initial pos copy is lfs/stfs where retail
// copies words (lwz x3 then stw x3), and the loop-head loads index/count in
// the opposite order.
extern "C" s32 fn_802974B0(u8* pObj, nw4r::math::VEC3* pOutPos, u16* pOutType) {
    nw4r::math::VEC2 dir;
    Vec pos;
    nw4r::math::VEC2 v2;
    u16 hitType;

    nw4r::math::VEC3* pCtx = (nw4r::math::VEC3*)fn_80292294(lbl_804BF868);
    fn_802A39BC(&dir, (const Vec*)pCtx, (const Vec*)(pObj + 0xAC));
    pos = *(Vec*)(pObj + 0xAC);
    fn_802A38E0(&dir);

    {
        u8* pBuf = lbl_804BF884;
        for (s32 i = 0; i < *(s32*)(pBuf + 4); i++) {
            *(u8*)(*(u8**)pBuf + i) = lbl_804BE840;
        }
        *(s32*)(pBuf + 8) = 0;
    }

    f32 step = lbl_804C404C;
    u8* pCol = lbl_804BF908;

    while (*(u8*)(*(u8**)lbl_804BF884 +
                   (*(s32*)(lbl_804BF884 + 4) + *(s32*)(lbl_804BF884 + 8) - 1) %
                       *(s32*)(lbl_804BF884 + 4)) == 0 ||
           *(u8*)(*(u8**)lbl_804BF884 +
                   (*(s32*)(lbl_804BF884 + 4) + *(s32*)(lbl_804BF884 + 8) - 2) %
                       *(s32*)(lbl_804BF884 + 4)) == 0 ||
           *(u8*)(*(u8**)lbl_804BF884 +
                   (*(s32*)(lbl_804BF884 + 4) + *(s32*)(lbl_804BF884 + 8) - 3) %
                       *(s32*)(lbl_804BF884 + 4)) == 0) {
            pos.x += dir.x * step;
            pos.z += dir.y * step;

            fn_802A39E0(&v2, &pos);
            if (fn_802A3DE4(pCol, &v2, &pos, 0, &hitType, 0) != 0) {

            {
                u8* pBuf = lbl_804BF880;
                *(Vec*)(*(u8**)pBuf + *(s32*)(pBuf + 8) * 0xC) = pos;
                s32 next = *(s32*)(pBuf + 8) + 1;
                *(s32*)(pBuf + 8) = next;
                if (next >= *(s32*)(pBuf + 4)) {
                    *(s32*)(pBuf + 8) = 0;
                }
            }
            {
                u8* pBuf = lbl_804BF884;
                *(u8*)(*(u8**)pBuf + *(s32*)(pBuf + 8)) =
                    ((1 << hitType) & 0x8246) != 0;
                s32 next = *(s32*)(pBuf + 8) + 1;
                *(s32*)(pBuf + 8) = next;
                if (next >= *(s32*)(pBuf + 4)) {
                    *(s32*)(pBuf + 8) = 0;
                }
            }
            {
                u8* pBuf = lbl_804BF888;
                *(u16*)(*(u8**)pBuf + *(s32*)(pBuf + 8) * 2) = hitType;
                s32 next = *(s32*)(pBuf + 8) + 1;
                *(s32*)(pBuf + 8) = next;
                if (next >= *(s32*)(pBuf + 4)) {
                    *(s32*)(pBuf + 8) = 0;
                }
            }

            if (((1 << hitType) & 0x10030) != 0) {
                return 0;
            }
            } else {
                return 0;
            }
    }
    {
            u8* pBuf = lbl_804BF880;
            s32 bufCount = *(s32*)(pBuf + 4);
            s32 idx = (bufCount + *(s32*)(pBuf + 8) - 2) % bufCount;
            Vec* pEntry = (Vec*)(*(u8**)pBuf + idx * 0xC);

            f32 dist = PSVECSquareDistance(
                (const Vec*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x54),
                (const Vec*)pCtx);
            if (dist < PSVECSquareDistance(pEntry, (const Vec*)pCtx)) {
                return 0;
            }

            if (pOutPos != NULL) {
                *pOutPos = *(nw4r::math::VEC3*)pEntry;
            }
            if (pOutType != NULL) {
                u8* pBuf888 = lbl_804BF888;
                s32 count888 = *(s32*)(pBuf888 + 4);
                s32 idx888 =
                    (count888 + *(s32*)(pBuf888 + 8) - 2) % count888;
                *pOutType = *(u16*)(*(u8**)pBuf888 + idx888 * 2);
            }
            return 1;
    }
}

extern "C" s32 fn_802911C0(void* pCtx, void* pPos, nw4r::math::VEC3* pVec, f32* pOut,
                           f32 scale);
extern "C" s32 fn_802911C8(void* pCtx, void* pPos, nw4r::math::VEC3* pVec, f32* pOut,
                           f32 scale);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" void fn_802A0164(void* pObj, s32 idx);
extern "C" void fn_802A01A0(void* pObj, s32 idx);
extern "C" f32 fn_80295FE0(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut,
                            f32 scale);
extern "C" void fn_80290B44(void* pObj, f32 value);
extern u8* lbl_804BF8C4;
extern const f32 lbl_804C4058;
extern const f32 lbl_804C4060;
extern const f32 lbl_804C4064;
extern const f32 lbl_804C4098;
extern const f32 lbl_804C409C;
extern const f32 lbl_804C40A0;
extern const f32 lbl_804C40A4;
extern const f32 lbl_804C40A8;
extern const f32 lbl_804C40AC;
extern const f32 lbl_804C40B0;
extern const f32 lbl_804C40B8;
extern const f32 lbl_804C40C0;
extern const f32 lbl_804C40C8;

/**
 * @brief Advances the ball position by the given vector and updates its
 * velocity from the contact normal
 *
 * @param pObj Object
 * @param pVec Contact vector
 * @param flag Whether to normalize the vector first
 * @param scale Position advance scale
 * @param scale2 Projection scale
 * @param scale3 Friction limit scale
 */
// TODO(fork): 98.72% registers: the remap block allocates its range/result
// to f5/f3 where retail uses f3/f1 (the RemapFrame register wall).
extern "C" void fn_80298A44(Unk802973F4Ball* pObj, nw4r::math::VEC3* pVec, s32 flag, f32 scale,
                            f32 scale2, f32 scale3) {
    nw4r::math::VEC3* pPos = pObj->mpPos;
    pPos->x += pVec->x * scale;
    pPos->y += pVec->y * scale;
    pPos->z += pVec->z * scale;

    if (flag != 0) {
        pVec->y = lbl_804C4030;
        fn_8029605C(pVec, pVec);
    }

    nw4r::math::VEC3* pVel = &pObj->mVel;
    f32 dot = nw4r::math::VEC3Dot(pVel, pVec);
    f32 negDot = -dot;

    nw4r::math::VEC3 proj;
    nw4r::math::VEC3Scale(&proj, pVec, dot);
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3Sub(&diff, pVel, &proj);

    nw4r::math::VEC3 cross;
    nw4r::math::VEC3Cross(&cross, pVec, &diff);
    nw4r::math::VEC3Scale(&cross, &cross, lbl_804C40C8);

    f32 range = lbl_804C4058 - lbl_804C4030;
    f32 ratio = (lbl_804C4030 == range)
                    ? lbl_804C4060
                    : lbl_804C4060 +
                          (lbl_804C4064 * (negDot - lbl_804C4030)) / range;
    if (ratio < lbl_804C4060) {
        ratio = lbl_804C4060;
    } else if (ratio > lbl_804C4034) {
        ratio = lbl_804C4034;
    }

    nw4r::math::VEC3* pField = &pObj->mField1A0;
    nw4r::math::VEC3Lerp(pField, pField, &cross, ratio);

    if (negDot > 0.0f) {
        nw4r::math::VEC3Scale(&proj, &proj, -scale2);
    }

    f32 limit = negDot * scale3;
    f32 mag = nw4r::math::VEC3Len(&diff);
    if (limit < mag) {
        nw4r::math::VEC3Scale(&diff, &diff, limit / mag);
    }

    pObj->unk88 = 0.0f;
    pObj->unk8C = 0.0f;
    pVel->x = diff.x;
    pVel->y = diff.y;
    pVel->z = diff.z;
    nw4r::math::VEC3Add(pVel, pVel, &proj);
}

/**
 * @brief Tests the ball against the ground and updates its velocity on contact
 *
 * @param pObj Object
 * @param arg1 Whether to force the update
 */
extern "C" void fn_802988E0(Unk802973F4Ball* pObj, s32 arg1) {
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 scaled;
    f32 value;

    if (fn_802911C8(lbl_804BF868, pObj->mpPos, &vec, &value,
                    lbl_804C4044) != 0) {
        if ((pObj->unk50 == 0 || arg1 != 0) && pObj->unk84 > lbl_804C4038) {
            pObj->mpEffect3->VF_0x60(0x4A, 0);
            if ((u32)(((Unk802985B8Scene*)lbl_804BF8C4)->mState - 9) <= 3) {
                fn_802A01A0(((Unk802973F4Scene*)lbl_804BF8D0)->mpLayout, 1);
            }
        }

        f32 dot = nw4r::math::VEC3Dot(&pObj->mVel, &vec);
        f32 negDot = -dot;
        nw4r::math::VEC3Scale(&scaled, &vec, dot);

        f32 ratio = (negDot - lbl_804C4044) / lbl_804C40C0;
        f32 curve = lbl_804C40B8 * fn_802A3CF4(lbl_804C40BC, ratio) +
                    lbl_804C40B4;
        if (curve < lbl_804C40B4) {
            curve = lbl_804C40B4;
        } else if (curve > lbl_804C40BC) {
            curve = lbl_804C40BC;
        }

        nw4r::math::VEC3 copied = vec;
        fn_80298A44(pObj, &copied, 1, value, lbl_804C40C4, curve);
    }
}

//! Plays the ball sound unless a BGM label is playing (fabricated helper,
//! same shape as PlayWindSeSystem in RPGolWind.cpp)
static inline void PlayBallSe(u8* pMgr) {
    if (*(u8*)(pMgr + 0x970) != 0) {
        const char* pName =
            ((nw4r::snd::SoundArchive*)(*(void**)(pMgr + 0x100)))
                ->GetSoundLabelString(0);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }
    ((RPSndAudioMgrVt*)pMgr)->V44(pMgr + 0x928, 0);
}

/**
 * @brief Updates the ball velocity from the ground contact
 *
 * @param pObj Object
 * @param arg1 Whether to force the update
 * @return Whether the contact was handled
 */
// TODO(fork): 99.48% registers: the tail is instruction for instruction, but
// the blend block's float temporaries land one slot apart (retail keeps diff.y
// and the blend constant in f2/f3, this body in f4/f5). The clamp is written as
// a select because that is the shape retail's `fcmpo`/`b`/`fmr` gives.
extern "C" s32 fn_802985B8(Unk802973F4Ball* pObj, s32 arg1) {
    s32 result = 0;
    nw4r::math::VEC3 vec;
    f32 value;

    if (fn_802911C0(lbl_804BF868, pObj->mpPos, &vec, &value,
                    lbl_804C4044) != 0) {
        nw4r::math::VEC3* pVel = &pObj->mVel;
        f32 dot = nw4r::math::VEC3Dot(pVel, &vec);
        f32 negDot = -dot;

        nw4r::math::VEC3 proj;
        nw4r::math::VEC3Scale(&proj, &vec, dot);
        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, pVel, &proj);

        if (negDot < 0.0f) {
            return 0;
        }

        if (pObj->unk50 == 0 || arg1 != 0) {
            if (pObj->unk14A == 0) {
                pObj->unk14A = 1;
                PlayBallSe((u8*)RPSndAudioMgr::instance());
            }
            if ((u32)(((Unk802985B8Scene*)lbl_804BF8C4)->mState - 9) <= 3) {
                fn_802A0164(((Unk802973F4Scene*)lbl_804BF8D0)->mpLayout, 1);
            }
        }

        nw4r::math::VEC2 dir;
        fn_802A39BC(&dir, (const Vec*)pObj->mpPos,
                    (const Vec*)fn_80292294(lbl_804BF868));
        fn_802A38E0(&dir);
        dir.x *= lbl_804C4098;
        dir.y *= lbl_804C4098;

        if (value < 0.0f) {
            nw4r::math::VEC3* pPos = pObj->mpPos;
            f32 step = -value;
            pPos->x += vec.x * step;
            pPos->y += vec.y * step;
            pPos->z += vec.z * step;
        }

        value = value < 0.0f ? 0.0f : value;
        f32 limit = value * lbl_804C4044;
        limit = (negDot > limit) ? limit : negDot;
        fn_80295FE0(&proj, &proj, limit);

        f32 coeff = pVel->y > 0.0f ? lbl_804C4038 : lbl_804C409C;
        diff.y *= coeff;
        diff.x += lbl_804C40A0 * (dir.x - diff.x);
        diff.z += lbl_804C40A0 * (dir.y - diff.z);

        pVel->x = proj.x;
        pVel->y = proj.y;
        pVel->z = proj.z;
        nw4r::math::VEC3Add(pVel, pVel, &diff);

        if (pVel->y < lbl_804C40A4) {
            pVel->y *= lbl_804C40A8;
        }
        if (pVel->y < lbl_804C40AC && (pObj->unk50 == 0 || arg1 != 0)) {
            fn_80290B44(lbl_804BF868, lbl_804C40B0);
        }
        result = 1;
    }
    return result;
}

extern "C" void fn_802A599C(u8* pObj, const nw4r::math::VEC3* pPos, f32 value);
extern "C" s32 fn_802A58A8(u8* pObj, f32* pValue, nw4r::math::VEC3* pPos, u16* pType,
                          s32 arg);
extern "C" void* fn_802B82A0(void* pEffect, const char* pName, void* pVec);
extern "C" void* fn_802B81A0(void* pEffect, const char* pName, void* pVec,
                             const nw4r::math::VEC3* pDir);
extern "C" void* fn_802B7FEC(void* pEffect, const char* pName, void* pVec,
                             const nw4r::math::VEC3* pPos, f32 scale, f32 arg6,
                             f32 arg7);
extern "C" void fn_802B7E9C(void* pEffect, s32 flag);
extern u8 lbl_8038E510[];
extern u8* lbl_804BF900;
extern u32 lbl_804C4458;
extern const f32 lbl_804C405C;
extern const f32 lbl_804C4068;
extern const f32 lbl_804C406C;
extern const f32 lbl_804C4070;
extern const f32 lbl_804C4074;
extern const f32 lbl_804C4078;
extern const f32 lbl_804C407C;
extern const f32 lbl_804C4080;
extern const f32 lbl_804C4084;
extern const f32 lbl_804C4088;
extern const f32 lbl_804C408C;
extern const f32 lbl_804C4090;

//! Effect object with setters at the slots used below (fabricated)
struct Unk80297A00Effect {
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28(u16 id, f32 scale);
    virtual void VF_0x2C(f32 value);
    virtual void VF_0x30();
    virtual void VF_0x34(u16 id, f32 scale);
    virtual void VF_0x38(f32 value);
    virtual void VF_0x3C(f32 value);
};

/**
 * @brief Casts the ball's path against the course and updates its velocity
 * and effects from every contact found
 *
 * @param pObj Object
 * @param arg1 Use the strong contact type
 * @param arg2 Whether to force the update
 */
// TODO(fork): 69.08% big: structure follows the retail listing, but register
// allocation and scheduling differ throughout the contact loop.
extern "C" void fn_80297A00(Unk802973F4Ball* pObj, s32 arg1, s32 arg2) {
    u8* pCol = lbl_804BF908;
    s32 contactCount = 0;
    u16 bestType = 0;
    if (arg1 != 0) {
        bestType = 0xE;
    }

    nw4r::math::VEC3 minPos;
    nw4r::math::VEC3 maxPos;
    nw4r::math::VEC3 minScaled;
    nw4r::math::VEC3 maxScaled;
    nw4r::math::VEC3 minNeg;
    nw4r::math::VEC3 maxVec;
    minPos = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    maxPos = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    minScaled = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    maxScaled = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    minNeg = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    maxVec = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    f32 negMin = 0.0f;
    f32 negMax = 0.0f;

    fn_802A599C(pCol, pObj->mpPos, lbl_804C4044);

    f32 sum = 0.0f;
    nw4r::math::VEC3 sumVec;
    sumVec = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    f32 maxNeg = 0.0f;

    f32 value;
    nw4r::math::VEC3 pos;
    u16 type;
    while (fn_802A58A8(pCol, &value, &pos, &type, 1) != 0) {
        if (type != 0) {
            if (((1 << type) & lbl_804C4458) == 0) {
                switch (type) {
                case 7: {
                    if (pObj->unk98 == 0) {
                        pObj->unk98 = 1;
                        if (pObj->unk50 == 0 || arg2 != 0) {
                            u8 effect[0x80];
                            fn_802B82A0(effect,
                                        (const char*)&lbl_8038E510 + 0x3E,
                                        pObj->mpPos);
                            fn_802B7E9C(effect, -1);
                            fn_80297190((u8*)pObj, 7, arg2, pObj->unk84);
                        }
                    }
                    break;
                }
                case 13: {
                    if (pObj->unk98 == 0) {
                        pObj->unk98 = 3;
                        fn_80297190((u8*)pObj, 0xD, arg2, pObj->unk84);
                    }
                    break;
                }
                default:
                    break;
                }
            } else {
                contactCount += 1;
                if (pObj->mVel.y < lbl_804C4058 && type > bestType) {
                    bestType = type;
                }
                nw4r::math::VEC3Maximize(&maxPos, &pos, &maxPos);
                nw4r::math::VEC3Minimize(&minPos, &pos, &minPos);

                nw4r::math::VEC3 scaled;
                nw4r::math::VEC3Scale(&scaled, &pos, value);
                nw4r::math::VEC3Maximize(&maxScaled, &scaled, &maxScaled);
                nw4r::math::VEC3Minimize(&minScaled, &scaled, &minScaled);

                f32 dot = nw4r::math::VEC3Dot(&pObj->mVel, &pos);
                f32 negDot = -dot;
                nw4r::math::VEC3 proj;
                nw4r::math::VEC3Scale(&proj, &pos, dot);
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3Sub(&diff, &pObj->mVel, &proj);

                if (!(negDot < 0.0f)) {
                    if (negDot < negMin) {
                        negMin = negDot;
                    } else if (negDot > negMax) {
                        negMax = negDot;
                    }

                    nw4r::math::VEC3 cross;
                    nw4r::math::VEC3Cross(&cross, &pos, &diff);
                    nw4r::math::VEC3 scaledCross;
                    fn_8029859C(&scaledCross, &cross, negDot);
                    sum += negDot;
                    sumVec.x += scaledCross.x;
                    sumVec.y += scaledCross.y;
                    sumVec.z += scaledCross.z;
                    if (negDot > maxNeg) {
                        maxNeg = negDot;
                    }

                    f32 scale = lbl_804A8AC0[type];
                    f32 scale2 = lbl_804A8B04[type];
                    if (pObj->unk14B == 0 &&
                        *(s32*)(lbl_804BF900 + 0x1C) == 1 &&
                        (type == 6 || type == 9)) {
                        scale = lbl_804C405C;
                        scale2 = lbl_804C4044;
                    }
                    if (negDot * scale < nw4r::math::VEC3Len(&cross)) {
                        nw4r::math::VEC3Scale(&cross, &cross,
                                               negDot * scale /
                                                   nw4r::math::VEC3Len(&cross));
                    }

                    if (type == 0xA) {
                        f32 total = lbl_804C4034 + scale2;
                        nw4r::math::VEC3Scale(&diff, &diff, -total);
                    }
                    nw4r::math::VEC3Maximize(&maxVec, &diff, &maxVec);
                    nw4r::math::VEC3Minimize(&minNeg, &diff, &minNeg);
                    pObj->unk88 = 0.0f;
                    pObj->unk8C = 0.0f;
                }
            }
        }
    }

    {
        f32 range = lbl_804C4058 - lbl_804C4030;
        f32 ratio = lbl_804C4060;
        if (sum > 0.0f) {
            nw4r::math::VEC3Scale(&sumVec, &sumVec, lbl_804C4044 / sum);
            ratio = (lbl_804C4030 == range)
                        ? lbl_804C4060
                        : lbl_804C4060 +
                              (lbl_804C4064 * (maxNeg - lbl_804C4030)) / range;
            if (ratio < lbl_804C4060) {
                ratio = lbl_804C4060;
            } else if (ratio > lbl_804C4034) {
                ratio = lbl_804C4034;
            }
            nw4r::math::VEC3Lerp(&pObj->mField1A0, &pObj->mField1A0, &sumVec,
                                 ratio);
        }
    }

    if (pObj->unk98 == 1) {
        pObj->mVel.x *= lbl_804C4068;
        pObj->mVel.z *= lbl_804C4068;
        pObj->mVel.y *= lbl_804C406C;
    }

    if (contactCount > 0) {
        if (contactCount > 1) {
            nw4r::math::VEC3 avg;
            avg.x = (maxPos.x + minPos.x) * lbl_804C4044;
            avg.y = (maxPos.y + minPos.y) * lbl_804C4044;
            avg.z = (maxPos.z + minPos.z) * lbl_804C4044;
            if (fn_8029605C(&avg, &pos) == 0.0f) {
                pos.x = *(f32*)&lbl_804A89CC[0];
                pos.y = *(f32*)&lbl_804A89CC[1];
                pos.z = *(f32*)&lbl_804A89CC[2];
            }
        }
        pObj->unk14B = 1;
        f32 total = negMin + negMax;
        fn_80297190((u8*)pObj, bestType, arg2, total);
        if ((pObj->unk50 == 0 || arg2 != 0) && total > lbl_804C4040 &&
            pObj->unk98 != 1 && pObj->unk58 >= 0xF) {
            f32 range = lbl_804C4044 - lbl_804C4040;
            f32 ratio = (lbl_804C4040 == range)
                            ? 0.0f
                            : 0.0f + (1.0f * (total - lbl_804C4040)) / range;
            if (ratio < 0.0f) {
                ratio = 0.0f;
            } else if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            switch (bestType) {
            case 12: {
                u8 effect[0x80];
                fn_802B81A0(effect, (const char*)&lbl_8038E510 + 0x4B,
                            pObj->mpPos, &pos);
                fn_802B7E9C(effect, -1);
                break;
            }
            case 1: {
                u8 effect[0x80];
                fn_802B7FEC(effect, (const char*)&lbl_8038E510 + 0x5A,
                            pObj->mpPos, &pos, lbl_804C4044, 0.0f, 0.0f);
                Unk80297A00Effect* pEffect = (Unk80297A00Effect*)effect;
                pEffect->VF_0x28((u16)(s32)(ratio * lbl_804C4074 + lbl_804C4070),
                                 lbl_804C4074);
                pEffect->VF_0x2C(ratio * lbl_804C4074 + lbl_804C4078);
                pEffect->VF_0x3C(ratio * lbl_804C407C + lbl_804C4038);
                pEffect->VF_0x38(ratio * lbl_804C4080 + lbl_804C4080);
                fn_802B7E9C(effect, -1);
                break;
            }
            case 2:
            case 4: {
                u8 effect[0x80];
                fn_802B7FEC(effect, (const char*)&lbl_8038E510 + 0x6C,
                            pObj->mpPos, &pos, lbl_804C4044, 0.0f, 0.0f);
                Unk80297A00Effect* pEffect = (Unk80297A00Effect*)effect;
                pEffect->VF_0x28((u16)(s32)(ratio * lbl_804C4074 + lbl_804C4070),
                                 lbl_804C4074);
                pEffect->VF_0x2C(ratio * lbl_804C4074 + lbl_804C4078);
                pEffect->VF_0x3C(ratio * lbl_804C407C + lbl_804C4038);
                pEffect->VF_0x38(ratio * lbl_804C4080 + lbl_804C4080);
                fn_802B7E9C(effect, -1);
                break;
            }
            case 3:
            case 16: {
                if (pObj->unk98 != 1) {
                    u8 effect[0x80];
                    f32 a = ratio * lbl_804C4088 + lbl_804C4084;
                    f32 b = ratio * lbl_804C4088 + lbl_804C408C;
                    fn_802B7FEC(effect, (const char*)&lbl_8038E510 + 0x7C,
                                pObj->mpPos, &pos, lbl_804C4044, a, b);
                    Unk80297A00Effect* pEffect = (Unk80297A00Effect*)effect;
                    pEffect->VF_0x3C(ratio * lbl_804C4058 + lbl_804C4058);
                    pEffect->VF_0x38(ratio * lbl_804C4080 + lbl_804C4080);
                    pEffect->VF_0x34((u16)(s32)(ratio * lbl_804C4078 + lbl_804C4090),
                                     lbl_804C4078);
                    fn_802B7E9C(effect, -1);
                }
                break;
            }
            default:
                break;
            }
        }
    } else {
        pos = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    }
    if (pObj->unk98 == 0 && pObj->mpPos->y < *(f32*)(pCol + 0x1C) - 100.0f) {
        void* pCtx = ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
        if (*(u8*)((u8*)pCtx + 0x5D) != 0 || *(s32*)((u8*)pCtx + 0x138) == 0) {
            pObj->unk5C = 0;
            pObj->mVel = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
            pObj->unk84 = 0.0f;
            *(f32*)((u8*)&pObj->mField1A0 + 0xC) = 0.0f;
            if (pObj->unk50 == 0) {
                pObj->mpEffect1->fade();
            }
            if (pObj->unk90 == 0xE) {
                *(u8*)((u8*)pObj + 0xB8) = 1;
            }
        }
    }

    {
        u8* pEntry = pObj->mpHistory + pObj->mHistoryIndex * 0x10;
        *(u16*)pEntry = bestType;
        *(nw4r::math::VEC3*)(pEntry + 4) = pos;
        pObj->mHistoryIndex += 1;
        if (pObj->mHistoryIndex >= pObj->mHistoryCount) {
            pObj->mHistoryIndex = 0;
        }
    }

    if (pObj->unk98 == 0) {
        nw4r::math::VEC2 v2;
        Vec hitPos;
        u16 hitType;
        s32 hitFlag;
        fn_802A39E0(&v2, (const Vec*)pObj->mpPos);
        if (fn_802A3DE4(pCol, &v2, &hitPos, 0, &hitType, (s32)&hitFlag) != 0) {
            if ((hitFlag & 0x20) != 0) {
                pObj->unk98 = 2;
            }
            if (hitType != 7 && hitType != 0xC) {
                pObj->mLastPos = *(nw4r::math::VEC3*)&hitPos;
            }
        }
    } else {
        pObj->unk9C += 1;
    }
}

extern "C" s32 fn_802911D0(void* pCtx, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pVec, f32* pOut, f32 scale);

/**
 * @brief Updates the ball's effects and velocity scale from its contact state
 *
 * @param pObj Object
 * @param arg Whether to force the update
 */
extern "C" void fn_80298C98(Unk802973F4Ball* pObj, s32 arg) {
    nw4r::math::VEC3 vec;
    f32 value;
    s32 state =
        fn_802911D0(lbl_804BF868, pObj->mpPos, &vec, &value, lbl_804C4044);
    if (state == 0) {
        return;
    }

    if (state == 1) {
        if ((pObj->unk50 == 0 || arg != 0) && pObj->unk84 > lbl_804C4038) {
            pObj->mpEffect3->VF_0x60(0x38, 0);
        }
        nw4r::math::VEC3 copied = vec;
        fn_80298A44(pObj, &copied, 1, value, lbl_804C4044, lbl_804C4044);
        return;
    }

    if (pObj->unk84 > lbl_804C408C || pObj->unk54 % 60 < 12) {
        if ((pObj->unk50 == 0 || arg != 0) && pObj->unk148 != 0) {
            pObj->mpEffect3->VF_0x60(0x37, 0);
            if (state == 2) {
                u8 effect[0x80];
                fn_802B82A0(effect, (const char*)&lbl_8038E510 + 0x8C,
                            pObj->mpPos);
                fn_802B7E9C(effect, -1);
            }
            if (state == 3) {
                u8 effect[0x80];
                fn_802B82A0(effect, (const char*)&lbl_8038E510 + 0x9A,
                            pObj->mpPos);
                fn_802B7E9C(effect, -1);
            }
            pObj->unk148 = 0;
        }

        nw4r::math::VEC3Scale(&pObj->mVel, &pObj->mVel, lbl_804C409C);
    }
}

extern "C" void fn_80295F3C(nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
extern "C" void fn_8029128C(void* pCtx, f32 value, nw4r::math::VEC3* pOut);
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pVel);
extern "C" void* fn_802A0CA8(void* pLayout);
extern "C" void fn_802C7660(void* pObj, void* pData);
extern "C" void PSVECCrossProduct(const Vec* pA, const Vec* pB, Vec* pOut);
extern const f32 lbl_804C40CC;
extern const f32 lbl_804C40D0;
extern const f32 lbl_804C40D4;
extern const f32 lbl_804C40D8;
extern const f32 lbl_804C40DC;
extern const f32 lbl_804C40E0;
extern const f32 lbl_804C40E4;
extern const f32 lbl_804C40E8;
extern const f32 lbl_804C40EC;
extern u32 lbl_804C4454;

/**
 * @brief Updates the ball's velocity, position and orientation for one frame
 *
 * @param pObj Object
 * @param arg Whether to force the update
 */
// TODO(fork): 82.79% registers: the velocity/reflection math follows the
// retail listing, but the frame is 0xE0 where retail has 0xA0 and the float
// temporaries are allocated differently throughout.
extern "C" void fn_80298E70(Unk802973F4Ball* pObj, s32 arg) {
    pObj->unk54 += 1;
    pObj->unk58 = pObj->unk54 / 4;

    nw4r::math::VEC3 v68;
    fn_80295F3C(&pObj->mVel, &v68);

    f32 scale = pObj->unk84 * (lbl_804C40CC * pObj->unk88);
    nw4r::math::VEC3Scale(&v68, &v68, scale);
    nw4r::math::VEC3Add(&pObj->mVel, &pObj->mVel, &v68);
    pObj->unk88 *= lbl_804C40D0;

    nw4r::math::VEC3 v5C;
    v5C.x = pObj->mVel.z;
    v5C.y = lbl_804C4030;
    v5C.z = -pObj->mVel.x;
    fn_8029605C(&v5C, &v5C);

    f32 scale2 = pObj->unk84 * (lbl_804C40B4 * pObj->unk8C);
    nw4r::math::VEC3Scale(&v5C, &v5C, scale2);
    nw4r::math::VEC3Add(&pObj->mVel, &pObj->mVel, &v5C);
    pObj->unk8C *= lbl_804C40D4;

    s32 flag = 0;
    if ((pObj->unk54 < 8 || pObj->unk90 == 0) && pObj->unk98 != 1) {
        flag = 1;
    }
    if (flag) {
        nw4r::math::VEC3 v50;
        v50.x = pObj->mVel.x;
        v50.y = lbl_804C4030;
        v50.z = pObj->mVel.z;
        if (fn_8029605C(&v50, &v50) != lbl_804C4030) {
            nw4r::math::VEC3 v44;
            fn_8029128C(lbl_804BF868, pObj->mpPos->y, &v44);
            f32 dot = nw4r::math::VEC3Dot(&v44, &v50);
            nw4r::math::VEC3 proj;
            nw4r::math::VEC3Scale(&proj, &v50, dot);
            nw4r::math::VEC3 diff;
            nw4r::math::VEC3Sub(&diff, &v44, &proj);
            pObj->mVel.x +=
                lbl_804C40D8 * (diff.x + lbl_804C4084 * proj.x);
            pObj->mVel.z +=
                lbl_804C40D8 * (diff.z + lbl_804C4084 * proj.z);
        }
    }

    nw4r::math::VEC3 v20;
    v20.x = pObj->unk6C.x * lbl_804C4044;
    v20.y = pObj->unk6C.y * lbl_804C4044 + lbl_804C4044;
    v20.z = pObj->unk6C.z * lbl_804C4044;
    if (fn_80295FE0(&v20, &v20, lbl_804C40DC) == lbl_804C4030) {
        nw4r::math::VEC3Scale(&v20, (const nw4r::math::VEC3*)lbl_804A89CC,
                             lbl_804C40DC);
    }
    nw4r::math::VEC3Add(&pObj->mVel, &pObj->mVel, &v20);
    nw4r::math::VEC3Add(pObj->mpPos, pObj->mpPos, &pObj->mVel);
    nw4r::math::VEC3Scale(&pObj->mVel, &pObj->mVel, lbl_804C40E0);

    if (pObj->unk50 == 0 || arg != 0) {
        nw4r::math::VEC3 v14;
        PSVECCrossProduct((const Vec*)&pObj->mField1A0,
                          (const Vec*)pObj->unk48, (Vec*)&v14);
        nw4r::math::VEC3Add(pObj->unk48, pObj->unk48, &v14);
        fn_8029605C(pObj->unk48, pObj->unk48);

        PSVECCrossProduct((const Vec*)&pObj->mField1A0,
                          (const Vec*)(pObj->unk48 + 1), (Vec*)&v14);
        nw4r::math::VEC3Add(pObj->unk48 + 1, pObj->unk48 + 1, &v14);

        f32 dot = nw4r::math::VEC3Dot(pObj->unk48 + 1, pObj->unk48);
        nw4r::math::VEC3 proj;
        nw4r::math::VEC3Scale(&proj, pObj->unk48, dot);
        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, pObj->unk48 + 1, &proj);
        fn_8029605C(&diff, &diff);
        PSVECCrossProduct((const Vec*)pObj->unk48,
                          (const Vec*)(pObj->unk48 + 1),
                          (Vec*)(pObj->unk48 + 2));
        nw4r::math::VEC3Scale(&pObj->mField1A0, &pObj->mField1A0,
                             lbl_804C40E4);
    }

    f32 f31;
    if (pObj->unk90 == 0xE) {
        f31 = lbl_804C4040;
    } else {
        f31 = lbl_804C40E8;
    }
    s32 near = (pObj->unk54 < 8 || pObj->unk90 == 0) && pObj->unk98 != 1;
    if (!near) {
        nw4r::math::VEC3 v8;
        fn_80296E30(&v8, pObj->mpPos, &pObj->unk60);
        near = nw4r::math::VEC3Dot(&v8, &v8) < f31 * f31;
    }
    if (near) {
        pObj->unk94 += 1;
    } else {
        pObj->unk94 = 0;
    }

    if (pObj->unk94 > 0x14) {
        if (((1 << pObj->unk90) & lbl_804C4454) != 0) {
            u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
            if (*(u8*)(pCtx + 0x5D) == 0 && *(s32*)(pCtx + 0x138) == 0) {
                pObj->unk5C = 0;
                pObj->mVel = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
                pObj->mField1A0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
                if (pObj->unk50 == 0 || arg != 0) {
                    pObj->mpEffect1->fade();
                }
                if (pObj->unk90 == 0xE) {
                    *(u8*)((u8*)pObj + 0xB8) = 1;
                }
            }
        } else {
            pObj->unk94 = 0;
            pObj->mVel.x = pObj->unk6C.x;
            pObj->mVel.y = lbl_804C4030;
            pObj->mVel.z = pObj->unk6C.z;
            fn_80295FE0(&pObj->mVel, &pObj->mVel, lbl_804C40EC);
        }
    }

    if (pObj->unk54 > 0x1C20) {
        u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pCtx + 0x5D) == 0 && *(s32*)(pCtx + 0x138) == 0) {
            pObj->unk5C = 0;
            pObj->mVel = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
            pObj->mField1A0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
            if (pObj->unk50 == 0 || arg != 0) {
                pObj->mpEffect1->fade();
            }
            if (pObj->unk90 == 0xE) {
                *(u8*)((u8*)pObj + 0xB8) = 1;
            }
        }
    }

    if ((pObj->unk50 == 0 || arg != 0) && pObj->unk110 > 0 &&
        pObj->unk58 == pObj->unk110 - 5) {
        fn_802C7660(pObj->unk14C,
                    fn_802A0CA8(((Unk802973F4Scene*)lbl_804BF8D0)->mpLayout));
    }

    pObj->unk60 = *pObj->mpPos;
}

extern "C" f32 PSVECMag(const Vec* pVec);
extern "C" u32 fn_802AA614(u8* pObj, u8* pPos, u32 mode);
extern "C" void fn_80295B24(f32* pMtx);
extern "C" void fn_802904BC(void* pObj);
extern f32 lbl_804C40F0;
extern u32 lbl_804A893C[9];

//! One history entry of the ball's contacts (fabricated)
struct Unk80299528History {
    u16 type; // at 0x0
    u16 pad;
    nw4r::math::VEC3 vec; // at 0x4
};

/**
 * @brief Updates the ball's contact state from its history and the course
 *
 * @param pObj Object
 */
// TODO(fork): 73.65% registers: the five history entries are unrolled like
// retail, but the big position block and the boolean materialisations still
// differ in register allocation and scheduling.
extern "C" void fn_80299528(Unk802973F4Ball* pObj) {
    pObj->unk84 = PSVECMag((const Vec*)&pObj->mVel);
    if (pObj->unk5C != 0) {
        pObj->unk90 = 0;
        pObj->unk6C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        if (((Unk80299528History*)pObj->mpHistory)[0].type > pObj->unk90) {
            pObj->unk90 = ((Unk80299528History*)pObj->mpHistory)[0].type;
        }
        nw4r::math::VEC3Add(&pObj->unk6C, &pObj->unk6C,
                            &((Unk80299528History*)pObj->mpHistory)[0].vec);
        if (((Unk80299528History*)pObj->mpHistory)[1].type > pObj->unk90) {
            pObj->unk90 = ((Unk80299528History*)pObj->mpHistory)[1].type;
        }
        nw4r::math::VEC3Add(&pObj->unk6C, &pObj->unk6C,
                            &((Unk80299528History*)pObj->mpHistory)[1].vec);
        if (((Unk80299528History*)pObj->mpHistory)[2].type > pObj->unk90) {
            pObj->unk90 = ((Unk80299528History*)pObj->mpHistory)[2].type;
        }
        nw4r::math::VEC3Add(&pObj->unk6C, &pObj->unk6C,
                            &((Unk80299528History*)pObj->mpHistory)[2].vec);
        if (((Unk80299528History*)pObj->mpHistory)[3].type > pObj->unk90) {
            pObj->unk90 = ((Unk80299528History*)pObj->mpHistory)[3].type;
        }
        nw4r::math::VEC3Add(&pObj->unk6C, &pObj->unk6C,
                            &((Unk80299528History*)pObj->mpHistory)[3].vec);
        if (((Unk80299528History*)pObj->mpHistory)[4].type > pObj->unk90) {
            pObj->unk90 = ((Unk80299528History*)pObj->mpHistory)[4].type;
        }
        nw4r::math::VEC3Add(&pObj->unk6C, &pObj->unk6C,
                            &((Unk80299528History*)pObj->mpHistory)[4].vec);
        if (fn_8029605C(&pObj->unk6C, &pObj->unk6C) == lbl_804C4030) {
            pObj->unk6C = *(nw4r::math::VEC3*)lbl_804A89CC;
        }
    } else {
        if (((1 << pObj->unk90) & lbl_804C4454) == 0) {
            pObj->unk90 = 4;
        }
        if (pObj->unk50 == 0) {
            pObj->unk90 =
                fn_802AA614(lbl_804BF908, (u8*)pObj->mpPos, pObj->unk90);
        }
        if (pObj->unk50 == 0 && pObj->unk90 == 6) {
            nw4r::math::VEC3 v28 = *pObj->mpPos;
            nw4r::math::VEC3 v1C = *(nw4r::math::VEC3*)lbl_804A89CC;
            nw4r::math::VEC2 v8;
            nw4r::math::MTX33 mtx = *(const nw4r::math::MTX33*)lbl_804A893C;
            fn_802A39E0(&v8, (const Vec*)&v28);
            fn_802A3DE4(lbl_804BF908, &v8, &v28, &v1C, NULL, 0);
            nw4r::math::VEC3 v40 = v1C;
            fn_80295B24((f32*)&mtx);
            *pObj->unk19C = v28;
            *(nw4r::math::MTX33*)pObj->unk198 = mtx;
            pObj->unk18C = lbl_804C40F0;
            pObj->unk190 = lbl_804C4084;
            pObj->unk194 = lbl_804C40F0;
            fn_802904BC((u8*)pObj + 0x150);
            (void)v40;
        }
    }

    s32 flag = 0;
    if ((pObj->unk54 < 8 || pObj->unk90 == 0) && pObj->unk98 != 1) {
        flag = 1;
    }
    if (flag == 0) {
        pObj->unk92 = pObj->unk90;
    }
}

extern "C" s32 fn_80291118(void* pCtx, void* pPos, void* pVec, void* pOut,
                           void* pOut2, void* pA, void* pB, f32 scale);
extern "C" void fn_802AC1C4(void* pVec, void* pArg, void* pArg2);

/**
 * @brief Runs one frame of the ball's update chain
 *
 * @param pObj Object
 * @param arg Whether to force the update
 */
// TODO(fork): 98.76% registers: the copy target takes the low stack slot that
// retail gives v10 (retail v10 0x10, copy 0x1C) and the flag/temp registers of
// both state tests are swapped; six declaration orders, function-scope
// declarations and two inline-helper shapes (by value, by pointer) leave the
// slots where they are, as the mask test in fn_80297088 does.
extern "C" void fn_80299890(Unk802973F4Ball* pObj, s32 arg) {
    s32 flag = 0;
    fn_80298E70(pObj, arg);
    fn_80298C98(pObj, arg);

    s32 test = 0;
    if (((Unk802985B8Scene*)lbl_804BF8C4)->mState == 5 ||
        ((Unk802985B8Scene*)lbl_804BF8C4)->mState == 8) {
        test = 1;
    }
    if (!test) {
        Unk802973F4Layout* pLayout =
            ((Unk802973F4Scene*)lbl_804BF8D0)->mpLayout;
        u32 temp = pLayout->unk6C;
        temp += 0xFFFA;
        s32 inRange = 0;
        if ((u16)temp <= 5 && ((1 << temp) & 0x31)) {
            inRange = 1;
        }
        if (!inRange) {
            if (fn_802985B8(pObj, arg) != 0) {
                pObj->unk5E = 1;
            }
            fn_802988E0(pObj, arg);
        }
    }

    test = 0;
    if (((Unk802985B8Scene*)lbl_804BF8C4)->mState == 5 ||
        ((Unk802985B8Scene*)lbl_804BF8C4)->mState == 8) {
        test = 1;
    }
    if (test) {
        nw4r::math::VEC3 v10;
        f32 v0C;
        void* p08;
        if (fn_80291118(lbl_804BF868, pObj->mpPos, &v10, &v0C, &p08,
                        &pObj->unkBC, &pObj->unkC0, lbl_804C4044) != 0) {
            nw4r::math::VEC3 copied = v10;
            fn_80298A44(pObj, &copied, 0, v0C, lbl_804C4044, lbl_804C4084);
            if (pObj->unk50 == 0 || arg != 0) {
                fn_802AC1C4(pObj->mpPos, p08, pObj->unkBC);
            }
            flag = 1;
        } else {
            flag = 0;
        }
    }

    fn_80297A00(pObj, flag, arg);
    fn_80299528(pObj);

    test = 0;
    if (((Unk802985B8Scene*)lbl_804BF8C4)->mState == 5 ||
        ((Unk802985B8Scene*)lbl_804BF8C4)->mState == 8) {
        test = 1;
    }
    if (test) {
        if (pObj->unk50 == 0 || arg != 0) {
            s32 flag2 = 0;
            if ((pObj->unk54 < 8 || pObj->unk90 == 0) && pObj->unk98 != 1) {
                flag2 = 1;
            }
            if (flag2) {
                if (pObj->unk98 == 0) {
                    return;
                }
            }
            fn_802AC1C4(pObj->mpPos, NULL, NULL);
        }
    }
}
