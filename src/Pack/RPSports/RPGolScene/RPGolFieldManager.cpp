#include <types.h>

#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

struct Unk90DB0;

// Declarations of functions defined in other units
extern "C" void fn_802ADB7C(void* pObj);
extern "C" void fn_802ADBA0(void* pObj);
extern "C" void fn_802AE064(void* pObj);
extern "C" void fn_801C1D04(void* pObj);
extern "C" void fn_802B8568(void* pObj);
extern "C" void fn_802B8728(void* pObj);
extern "C" void fn_802B8D98(void* pObj);
extern "C" void fn_802914E4(void* pObj);
extern "C" void fn_802B6BD0(void* pObj, void* p5, void* p6);
extern "C" void* fn_802B6F24(void* pObj);
extern "C" void fn_802C6E28(void* pObj);
extern "C" BOOL fn_8029256C(void* pObj);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" f32 fn_802A37C8(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" void fn_802A3758(const nw4r::math::VEC2* pIn, Vec* pOut, f32 rad);
extern "C" s32 fn_8029D0E0();
extern "C" s32 fn_8029CB14();
extern "C" void fn_802AE07C(void* pObj);
extern "C" void fn_80290A48(void* pObj);
extern "C" void fn_80290DB0(Unk90DB0* pObj);
extern "C" void* fn_80293D74(void* pBlock);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" BOOL fn_8029D970(s32 arg);
extern "C" void fn_802AE33C(void* pObj);
extern "C" void fn_802ADD2C(void* pObj, void* pArg, f32 f);
extern "C" void fn_80296C7C(void* pObj, void* pArg);
extern "C" BOOL fn_8028ED9C();
extern "C" void fn_801C1DCC(void* pObj, void* pArg);
extern "C" s32 fn_8029653C(void* pObj, void* a, void* b, void* c, f32 f);
extern "C" void* fn_80296238(void* pObj);
extern "C" BOOL fn_802B6C40(void* pObj, void* a, void* b, void* c, void* d, void* e, f32 f);
extern "C" void fn_802C6E84(void* pObj, const Vec* pVec, const Mtx mtx);
extern "C" void* fn_802A0CA8(void* pObj);
extern "C" BOOL fn_80294590(void* pObj);
extern "C" BOOL fn_802B5194(void* pObj);
extern "C" void* fn_8028ED90();
extern "C" BOOL fn_8028ED30(void* pObj);
extern "C" BOOL fn_8028EAFC();
extern "C" void fn_802AE234(void* pObj);
extern "C" void fn_80296244(void* pObj);
extern "C" void fn_80294390(void* pObj);
extern "C" void fn_80294184(void* pObj);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pMgr,
                                                            u8 drawScene);
extern "C" u8* spCurrent__17RPGrpModelManager;

//! Data object whose address is stored in an object's first word
extern u32 lbl_803C78D0[4];

//! Global pointers
extern u8* lbl_804BF868;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF948;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF870;
extern u8* lbl_804BF860;

class Unk80293FC4 {
public:
    virtual void v0(int);
};

struct Base80292FA4 {
    u8 pad[0x14];
};

class Unk80292FA4 : public Base80292FA4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

//! Base of the draw-path object the mode helpers notify
struct Base80290CFC {
    u32 field_0x0;
    u32 field_0x4;
};

//! Draw-path object the mode helpers notify
class Unk80290CFC : public Base80290CFC {
public:
    virtual void v0();  // vtable offset 0x8
    virtual void v1();  // vtable offset 0xC
    virtual void v2();  // vtable offset 0x10
};

//! Small-data constants
extern const f32 lbl_804C3F6C;
extern const f32 lbl_804C3F04;
extern const f32 lbl_804C3F08;
extern const f32 lbl_804C3F0C;
extern const f32 lbl_804C3F10;
extern const f32 lbl_804C3F14;
extern const f32 lbl_804C3F18;
extern const f32 lbl_804C3F1C;
extern const f32 lbl_8038E2B0[];
extern char lbl_803979AC[];
extern char lbl_80397998[];
extern const f32 lbl_804C3F28;
extern const f32 lbl_804C3F20;
extern const f32 lbl_804C3F00;
extern u8 lbl_804C3ED8[];
extern f32 lbl_804BF86C;

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290B44(void* pObj) {
    fn_802ADB7C(*(void**)((u8*)pObj + 0x44));
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290BA4(void* pObj) {
    fn_801C1D04(*(void**)((u8*)pObj + 0x58));
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290C30(void* pObj) {
    fn_802B8568(*(void**)((u8*)pObj + 0x68));
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290F98(void* pObj) {
    fn_802B8D98(*(void**)((u8*)pObj + 0x68));
}

/**
 * @brief Returns the sub-object's field at 0x10
 */
extern "C" void* fn_80290FA0(void* pObj) {
    return *(void**)((u8*)*(void**)((u8*)pObj + 0x68) + 0x10);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_802911C0(void* pObj) {
    fn_802ADBA0(*(void**)((u8*)pObj + 0x44));
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_802911C8(void* pObj) {
    fn_802AE064(*(void**)((u8*)pObj + 0x44));
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_8029128C(void* pObj) {
    fn_802B8728(*(void**)((u8*)pObj + 0x68));
}

/**
 * @brief Empty function
 */
extern "C" void fn_80291268() {}

/**
 * @brief Tail call into the common render helper
 */
extern "C" void fn_80291690(void* pObj) {
    fn_802914E4(pObj);
}

/**
 * @brief Returns the sub-object's field at 0x4C
 */
extern "C" void* fn_802922EC(void* pObj) {
    return *(void**)((u8*)*(void**)((u8*)pObj + 0x50) + 0x4C);
}

/**
 * @brief Writes a small-data constant to a global
 */
extern "C" void fn_80294178() {
    lbl_804BF86C = lbl_804C3F6C;
}

/**
 * @brief Sets the object's flag at 0xA4
 */
extern "C" void fn_80290DA4(void* pObj) {
    *(u8*)((u8*)pObj + 0xA4) = 1;
}

/**
 * @brief Tests whether the sub-object's field at 0x50 is null
 */
extern "C" BOOL fn_802922B4(void* pObj) {
    void* pSub = *(void**)((u8*)pObj + 0x50);
    return *(void**)((u8*)pSub + 0x50) == NULL;
}

/**
 * @brief Clears the object's flag and the sound manager's flag
 */
extern "C" void fn_80291294(void* pObj) {
    *(u8*)((u8*)pObj + 0x7C) = 0;
    *(u8*)((u8*)*(void**)((u8*)lbl_804BF948 + 0xBC) + 0xC5) = 0;
}

/**
 * @brief Forwards one element of the array at 0x34
 */
extern "C" void fn_80291044(void* pObj, s32 index, void* p5, void* p6) {
    fn_802B6BD0((u8*)*(void**)((u8*)pObj + 0x34) + index * 0x50, p5, p6);
}

/**
 * @brief Returns the current element or the fallback sub-object's data
 */
extern "C" void* fn_80292294(void* pObj) {
    if (*(s32*)((u8*)pObj + 0x30) > 0) {
        return fn_802B6F24(*(void**)((u8*)pObj + 0x34));
    }
    return *(void**)((u8*)*(void**)((u8*)pObj + 0x44) + 0x4C);
}



/**
 * @brief Returns the current 0x54-sized map entry's field at 0x4C
 */
extern "C" void* fn_80290F78() {
    s32 index = *(s32*)((u8*)lbl_804BF8C4 + 0x1144);
    return *(void**)((u8*)*(void**)((u8*)lbl_804BF868 + 0x4C) + index * 0x54 + 0x4C);
}

/**
 * @brief Returns the sub-object's field at 0x48 when idle
 */
extern "C" void* fn_802922C8(void* pObj) {
    void* pSub = *(void**)((u8*)pObj + 0x50);
    if (*(s32*)((u8*)pSub + 0x50) == 0) {
        return (u8*)*(void**)((u8*)pSub + 0x48) + 0x18;
    }
    return NULL;
}

/**
 * @brief Forwards one element of the array at 0x84
 */
extern "C" void fn_80290C38(void* pObj, s32 index) {
    fn_802C6E28((u8*)*(void**)((u8*)pObj + 0x84) + index * 0x70);
}

/**
 * @brief Transforms a point into an element's space and forwards it
 */
extern "C" void fn_80290C48(void* pObj, s32 indexA, const Vec* pVec,
                            s32 indexB) {
    u8* pEntry = (u8*)*(void**)((u8*)pObj + 0x34) + indexB * 0x50;
    if (*(s32*)(pEntry + 0x18) == 2) {
        Mtx* pMtx = (Mtx*)(pEntry + 0x20);
        Mtx inv;
        Vec out;
        PSMTXInverse(*pMtx, inv);
        PSMTXMultVec(inv, pVec, &out);
        fn_802C6E84((u8*)*(void**)((u8*)pObj + 0x84) + indexA * 0x70, &out,
                    *pMtx);
    } else {
        fn_802C6E84((u8*)*(void**)((u8*)pObj + 0x84) + indexA * 0x70, pVec,
                    NULL);
    }
}

/**
 * @brief Puts the object in the given mode and notifies the draw path
 */
extern "C" void fn_80290CFC(void* pObj) {
    u8* pModel = *(u8**)((u8*)pObj + 0x8);

    *(s32*)((u8*)pObj + 0x10) = 2;
    *(u16*)(pModel + 0x70) |= 0x10;

    u8* pMgr = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);
    (*(Unk80290CFC**)(pMgr + 0x24))->v1();
}

/**
 * @brief Puts the object in the given mode and notifies the draw path
 */
extern "C" void fn_80290D50(void* pObj) {
    u8* pModel = *(u8**)((u8*)pObj + 0x8);

    *(s32*)((u8*)pObj + 0x10) = 2;
    *(u16*)(pModel + 0x70) |= 0x10;

    u8* pMgr = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);
    (*(Unk80290CFC**)(pMgr + 0x24))->v2();
}

/**
 * @brief Allocates and constructs the global object at 0xA8
 */
extern "C" void fn_80294008() {
    u8* pObj = (u8*)::operator new(0xA8);
    if (pObj != NULL) {
        pObj = (u8*)fn_80293D74(pObj);
    }
    lbl_804BF868 = pObj;
}



/**
 * @brief Constructor: sets the object's vtable
 */
extern "C" void* fn_80291E9C(void* pObj) {
    fn_80290A48(pObj);
    *(void**)pObj = &lbl_803C78D0;
    return pObj;
}

/**
 * @brief Tears down the global object
 */
extern "C" void fn_80293FC4() {
    if (lbl_804BF868 != NULL) {
        ((Unk80293FC4*)lbl_804BF868)->v0(1);
    }
    lbl_804BF868 = NULL;
}

/**
 * @brief Adds a vector to the object's vector at 0x5C
 */
extern "C" void fn_80290B4C(Unk90DB0* pObj, const f32* pVec) {
    fn_80290DB0(pObj);
    nw4r::math::VEC3* pDst = (nw4r::math::VEC3*)((u8*)pObj + 0x5C);
    *pDst += *(const nw4r::math::VEC3*)pVec;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80293D18(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80291ED8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80291D80(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8029409C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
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

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8029403C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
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

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80291E3C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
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

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80291DDC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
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

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_80291CA4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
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

/**
 * @brief Destroys the sub-object at 0x64, the object itself and optionally frees it
 */
extern "C" void* fn_80291D04(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if ((u8*)pObj + 0x64 != NULL) {
            if ((u8*)pObj + 0x64 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x64, 0);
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

/**
 * @brief Calls the update handler of every 0xEC-sized entry
 */
extern "C" void fn_80293764(void* pObj) {
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x3C); i++) {
        fn_802AE33C((u8*)*(void**)((u8*)pObj + 0x40) + i * 0xEC);
    }
}

/**
 * @brief Calls the virtual handler of three sub-objects
 */
extern "C" void fn_80292FA4(void* pObj) {
    if (fn_8029D970((s32)pObj)) {
        u8* p = (u8*)pObj;
        for (s32 i = 0; i < 3; i++) {
            (*(Unk80292FA4**)(p + 4))->v5();
            p += 4;
        }
    }
}

/**
 * @brief Calls the handler of every 0x54-sized entry with the given argument
 */
extern "C" void fn_80292678(void* pObj, void* pArg) {
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x1C); i++) {
        fn_80296C7C((u8*)*(void**)((u8*)pObj + 0x20) + i * 0x54, pArg);
    }
}

/**
 * @brief Destroys the sub-object at 0x50, the object itself and optionally frees it
 */
extern "C" void* fn_802940FC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if ((u8*)pObj + 0x50 != NULL) {
            if ((u8*)pObj + 0x50 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x50, 0);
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

/**
 * @brief Adds a model to the shadow texture at the given index
 */
extern "C" void fn_80291720(s32 index, RPGrpModel* pModel, BOOL useMaterial) {
    if (fn_8029D970(index)) {
        RPGrpShadowTexture* pShadow =
            *(RPGrpShadowTexture**)((u8*)lbl_804BF868 + index * 4 + 4);
        if (useMaterial) {
            pShadow->AddModelUseMaterial(pModel, lbl_804C3F28);
        } else {
            pShadow->AddModel(pModel, lbl_804C3F28);
        }
    }
}





/**
 * @brief Finds a matching entry, stopping at an entry that returns 1
 */
extern "C" s32 fn_802911D0(void* pObj, void* a, void* b, void* c, f32 f) {
    s32 result = 0;
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x1C); i++) {
        s32 r = fn_8029653C((u8*)*(void**)((u8*)pObj + 0x20) + i * 0x54, a, b, c, f);
        if (r != 0) {
            result = r;
        }
        if (r == 1) {
            break;
        }
    }
    return result;
}

/**
 * @brief Counts the entries within the given radius of the point
 */
extern "C" s32 fn_80290FAC(void* pObj, const void* pPoint, f32 radius) {
    f32 limit = radius * radius;
    s32 count = 0;
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x1C); i++) {
        f32 dist = PSVECSquareDistance(
            (const Vec*)fn_80296238((u8*)*(void**)((u8*)pObj + 0x20) + i * 0x54),
            (const Vec*)pPoint);
        BOOL within = dist < limit;
        if (within) {
            count++;
        }
    }
    return count;
}

/**
 * @brief Updates the field manager's state
 *
 * @param pObj Object
 * @param arg Update mode
 */
extern "C" void fn_802936A0(void* pObj, u32 arg) {
    if (arg == 0) {
        *(u8*)((u8*)pObj + 0x7C) = 0;
        *(f32*)((u8*)pObj + 0x80) = lbl_804C3F00;
    }
    fn_802AE234(*(void**)((u8*)pObj + 0x44));
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x1C); i++) {
        fn_80296244((u8*)*(void**)((u8*)pObj + 0x20) + i * 0x54);
    }
    if (arg == 0) {
        *(u8*)((u8*)pObj + 0x88) = 0;
        *(u8*)((u8*)pObj + 0x89) = 0;
        fn_80294390(lbl_804BF870);
    }
    if (arg == 0) {
        *(u8*)((u8*)pObj + 0x6C) = 0;
        fn_80294184(lbl_804BF870);
    }
}

/**
 * @brief Tests whether the state is one of the special ones
 */
static inline BOOL IsSpecialState(s32 state) {
    BOOL flag = FALSE;
    if (state == 4 || state == 7) {
        flag = TRUE;
    }
    return flag;
}

/**
 * @brief Toggles the sub-object's flag and updates it
 */
extern "C" void fn_80292F18(void* pObj) {
    if (fn_8028ED9C() != 0 ||
        IsSpecialState(*(s32*)((u8*)lbl_804BF8C4 + 0x94))) {
        *(u8*)((u8*)*(void**)((u8*)*(void**)((u8*)pObj + 0x58) + 8) + 0x34) = 0;
    } else {
        *(u8*)((u8*)*(void**)((u8*)*(void**)((u8*)pObj + 0x58) + 8) + 0x34) = 1;
    }
    fn_801C1DCC(*(void**)((u8*)pObj + 0x58), (u8*)pObj + 0x5C);
}

/**
 * @brief Keeps the smaller of the two values
 *
 * @return Whether the stored value was replaced
 */
static inline BOOL KeepSmaller(f32 value, f32* pMin) {
    if (value < *pMin) {
        *pMin = value;
        return TRUE;
    }
    return FALSE;
}



/**
 * @brief Finds the closest element and returns its point
 */
extern "C" void* fn_80291060(void* pObj, const Vec* pPoint) {
    f32 minDist = lbl_804C3F20;
    s32 best = 0;
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x30); i++) {
        f32 dist = PSVECSquareDistance(
            pPoint,
            (const Vec*)fn_802B6F24((u8*)*(void**)((u8*)pObj + 0x34) +
                                   i * 0x50));
        if (KeepSmaller(dist, &minDist)) {
            best = i;
        }
    }
    return fn_802B6F24((u8*)*(void**)((u8*)pObj + 0x34) + best * 0x50);
}

/**
 * @brief Finds the first element accepted by the handler
 */
extern "C" BOOL fn_80291118(void* pObj, void* a, void* b, void* c, void* d,
                            s32* pOut, void* e, f32 f) {
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x30); i++) {
        if (fn_802B6C40((u8*)*(void**)((u8*)pObj + 0x34) + i * 0x50, a, b, c, d,
                        e, f) != 0) {
            *pOut = i;
            return TRUE;
        }
    }
    return FALSE;
}



/**
 * @brief Calls the update handler of every 0xEC-sized entry with the given argument
 */
extern "C" void fn_80290BAC(void* pObj, void* pArg, f32 f) {
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x3C); i++) {
        fn_802ADD2C((u8*)*(void**)((u8*)pObj + 0x40) + i * 0xEC, pArg, f);
    }
}

/**
 * @brief Tests whether the scene is in a state that suppresses updates
 */
extern "C" BOOL fn_8029256C(void* pObj) {
    if (*(u8*)((u8*)lbl_804BF8D0 + 0x4F0) != 0) {
        *(u8*)((u8*)pObj + 0x89) = 1;
    } else if ((*(u32*)((u8*)fn_802A0CA8(*(void**)((u8*)lbl_804BF8D0 + 0x334)) +
                      0x14) &
                0x800) == 0) {
        *(u8*)((u8*)pObj + 0x89) = 0;
    }
    if (*(u8*)((u8*)pObj + 0x89) != 0) {
        return TRUE;
    }
    if (fn_80294590(lbl_804BF870) != 0) {
        return TRUE;
    }
    if (fn_802B5194(fn_8028ED90()) == 0) {
        return TRUE;
    }
    if (fn_8028ED30(lbl_804BF860) != 0) {
        return TRUE;
    }
    if (fn_8028EAFC() != 0) {
        return TRUE;
    }
    BOOL nonzero = *(f32*)((u8*)*(void**)((u8*)lbl_804BF8D0 + 0x334) + 0x74) !=
                   0.0f;
    if (nonzero) {
        return TRUE;
    }
    return !*(u8*)((u8*)pObj + 0x88);
}

/**
 * @brief Tests whether the golf config is in state 3
 */
static inline BOOL IsState3() {
    return fn_8029D0E0() == 3;
}

/**
 * @brief Returns the current golf state from the global config
 */
static inline u16 GetRemoteSoundState() {
    return *(u16*)(*(u8**)((u8*)lbl_804BF8D0 + 0x334) + 0x6C);
}

/**
 * @brief Tests whether the current state uses the remote speaker
 */
static inline BOOL IsRemoteSoundState() {
    u16 state = GetRemoteSoundState();
    return state == 6 || state == 10 || state == 11;
}

/**
 * @brief Returns the bit of the current player in the remote output flags
 */
static inline u32 GetRemotePlayerBit() {
    return 1 << *(u32*)(*(u8**)((u8*)lbl_804BF8D0 + 0x334) + 0x84);
}

/**
 * @brief Updates the remote speaker output of the system sound effects
 *
 * @param pObj Object holding the remote flag at 0x7C
 */
extern "C" void fn_802912AC(void* pObj) {
    if (*(u8*)((u8*)fn_8028ED90() + 0x48) == 0 && !IsState3()) {
        return;
    }

    if (fn_8029CB14() == 0 || IsRemoteSoundState()) {
        if (*(u8*)((u8*)pObj + 0x7C)) {
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x25, GetRemotePlayerBit());
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x26, GetRemotePlayerBit());
        } else {
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x23, GetRemotePlayerBit());
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x24, GetRemotePlayerBit());
        }
    }

    *(bool*)((u8*)pObj + 0x7C) = !*(bool*)((u8*)pObj + 0x7C);

    if (IsRemoteSoundState()) {
        *(u8*)((u8*)*(void**)((u8*)lbl_804BF948 + 0xBC) + 0xC5) =
            *(u8*)((u8*)pObj + 0x7C);
    }
}

//! Mirror of the light manager fields this unit reads
struct UnkLightMgr {
    u8 pad_00[0x4];  // at 0x0
    u16 numLight;    // at 0x4
    u8 pad_06[0x6];  // at 0x6
    u8** ppLightSet; // at 0xc
};

//! Mirror of the light object the direction is read from
struct UnkLightObj {
    u8 pad_00[0x20]; // at 0x0
    Vec dir;         // at 0x20
};

//! Mirror of the object whose lights and angles are updated
struct Unk90DB0 {
    u8 pad_00[0x4];             // at 0x0
    u8* ppLights[3];            // at 0x4
    u8 pad_10[0x28];            // at 0x10
    u8* field_0x38;             // at 0x38
    u8 pad_3C[0x20];            // at 0x3c
    nw4r::math::VEC3 field_0x5C; // at 0x5c
};

/**
 * @brief Updates the light vectors and the light angle of the field
 *
 * @param pObj Object holding the lights and the result vector
 */
extern "C" void fn_80290DB0(Unk90DB0* pObj) {
    u8* pMgr = *(u8**)spCurrent__17RPGrpModelManager;
    UnkLightMgr* pLightMgr = *(UnkLightMgr**)(pMgr + 0xC);
    if (pLightMgr->numLight == 0) {
        system_halt(lbl_803979AC, 0xA6, lbl_80397998);
    }

    UnkLightObj* pLight = (UnkLightObj*)pLightMgr->ppLightSet[0];
    nw4r::math::VEC2 v2;
    Vec dir = pLight->dir;
    fn_802A37C8(&v2, &dir);

    for (s32 i = 0; i < 3; i++) {
        f32 f = -lbl_8038E2B0[i];
        if (lbl_804C3F00 != f) {
            Vec v;
            fn_802A3758(&v2, &v, lbl_804C3F04 * f);
            u8* p = pObj->ppLights[i];
            *(f32*)(p + 0x78) = v.x;
            *(f32*)(p + 0x7C) = v.y;
            *(f32*)(p + 0x80) = v.z;
        } else {
            u8* p = pObj->ppLights[i];
            *(f32*)(p + 0x78) = dir.x;
            *(f32*)(p + 0x7C) = dir.y;
            *(f32*)(p + 0x80) = dir.z;
        }
    }

    pObj->field_0x5C.x = lbl_804C3F00;
    u8* p38 = pObj->field_0x38;
    pObj->field_0x5C.y = lbl_804C3F00;
    f32 a = lbl_804C3F08;
    pObj->field_0x5C.z = lbl_804C3F00;
    f32 b = lbl_804C3F0C;
    s32 cfg = *(s32*)((u8*)lbl_804BF8C4 + 0x98);
    if (cfg == 8) {
        a = lbl_804C3F10;
        b = lbl_804C3F14;
    }
    if (cfg == 9) {
        a = lbl_804C3F18;
        b = lbl_804C3F1C;
    }
    a = -a;

    f32 k = a * *(f32*)(p38 + 0x3C);
    pObj->field_0x5C.x = v2.x * k + pObj->field_0x5C.x;
    pObj->field_0x5C.z = v2.y * k + pObj->field_0x5C.z;
    pObj->field_0x5C.y = b * *(f32*)(p38 + 0x40) + pObj->field_0x5C.y;
}
