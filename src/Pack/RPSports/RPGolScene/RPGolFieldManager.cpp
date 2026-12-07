#include <types.h>

#include <string.h>

#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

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
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" f32 fn_802A37C8(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" void fn_802A3758(const nw4r::math::VEC2* pIn, Vec* pOut, f32 rad);
extern "C" s32 fn_8029D0E0();
extern "C" s32 fn_8029CB14();
extern "C" void fn_802AE07C(void* pObj);
extern "C" void* fn_80290A48(void* pObj);
extern "C" void fn_80290DB0(RPGolFieldManager* pObj);
extern "C" void* fn_80293D74(void* pBlock);
extern "C" u8* spCurrent__17RPGrpModelManager;
// TODO(fork): R13 mangled-call kept: `p->~T()` passes freeFlag -1 where retail
// passes 0 (fn_80291ED8 100% -> 84.30%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" BOOL fn_8029D970();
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
extern "C" RPGolFieldAudioObj* fn_8028ED90();
extern "C" BOOL fn_8028ED30(void* pObj);
extern "C" BOOL fn_8028EAFC();
extern "C" void fn_802AE234(void* pObj);
extern "C" void fn_80296244(void* pObj);
extern "C" void fn_80294390(void* pObj);
extern "C" void fn_80294184(void* pObj);


// Array helpers and the entry constructors/destructors of the field's arrays

//! Data object whose address is stored in an object's first word
extern u32 lbl_803C78D0[4];

//! Global pointers
extern RPGolFieldManager* lbl_804BF868;
extern RPGolField8C4* lbl_804BF8C4;
extern RPGolField948* lbl_804BF948;
extern RPGolField8D0* lbl_804BF8D0;
extern u8* lbl_804BF870;
extern u8* lbl_804BF860;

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
extern u8 lbl_804C3ED8;
extern f32 lbl_804BF86C;

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290B44(RPGolFieldManager* pObj) {
    fn_802ADB7C(pObj->mpSelectedPin);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290BA4(RPGolFieldManager* pObj) {
    fn_801C1D04(pObj->mpUnk58);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290C30(RPGolFieldManager* pObj) {
    fn_802B8568(pObj->mpUnk68);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_80290F98(RPGolFieldManager* pObj) {
    fn_802B8D98(pObj->mpUnk68);
}

/**
 * @brief Returns the sub-object's field at 0x10
 */
extern "C" void* fn_80290FA0(RPGolFieldManager* pObj) {
    return pObj->mpUnk68->mpUnk10;
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_802911C0(RPGolFieldManager* pObj) {
    fn_802ADBA0(pObj->mpSelectedPin);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_802911C8(RPGolFieldManager* pObj) {
    fn_802AE064(pObj->mpSelectedPin);
}

/**
 * @brief Forwards a sub-object to a handler
 */
extern "C" void fn_8029128C(RPGolFieldManager* pObj) {
    fn_802B8728(pObj->mpUnk68);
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
extern "C" void* fn_802922EC(RPGolFieldManager* pObj) {
    return pObj->mpSelectedTee->mpUnk4C;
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
extern "C" void fn_80290DA4(RPGolFieldManager* pObj) {
    pObj->mUnkA4 = 1;
}

/**
 * @brief Tests whether the sub-object's field at 0x50 is null
 */
extern "C" BOOL fn_802922B4(RPGolFieldManager* pObj) {
    RPGolFieldTeeEntry* pSub = pObj->mpSelectedTee;
    return pSub->mUnk50 == 0;
}

/**
 * @brief Clears the object's flag and the sound manager's flag
 */
extern "C" void fn_80291294(RPGolFieldManager* pObj) {
    pObj->mUnk7C = 0;
    lbl_804BF948->mpUnkBC->mUnkC5 = 0;
}

/**
 * @brief Forwards one element of the array at 0x34
 */
extern "C" void fn_80291044(RPGolFieldManager* pObj, s32 index, void* p5, void* p6) {
    fn_802B6BD0(&pObj->mpMatos[index], p5, p6);
}

/**
 * @brief Returns the current element or the fallback sub-object's data
 */
extern "C" void* fn_80292294(RPGolFieldManager* pObj) {
    if (pObj->mUnk30 > 0) {
        return fn_802B6F24(pObj->mpMatos);
    }
    return pObj->mpSelectedPin->mpUnk4C;
}



/**
 * @brief Returns the current 0x54-sized map entry's field at 0x4C
 */
extern "C" void* fn_80290F78() {
    s32 index = lbl_804BF8C4->mUnk1144;
    return lbl_804BF868->mpTees[index].mpUnk4C;
}

/**
 * @brief Returns the sub-object's field at 0x48 when idle
 */
extern "C" void* fn_802922C8(RPGolFieldManager* pObj) {
    RPGolFieldTeeEntry* pSub = pObj->mpSelectedTee;
    if (pSub->mUnk50 == 0) {
        return (u8*)pSub->mpUnk48 + 0x18;
    }
    return NULL;
}

/**
 * @brief Forwards one element of the array at 0x84
 */
extern "C" void fn_80290C38(RPGolFieldManager* pObj, s32 index) {
    fn_802C6E28(&pObj->mpMatoPins[index]);
}

/**
 * @brief Transforms a point into an element's space and forwards it
 */
extern "C" void fn_80290C48(RPGolFieldManager* pObj, s32 indexA, const Vec* pVec,
                            s32 indexB) {
    RPGolFieldMatoEntry* pEntry = &pObj->mpMatos[indexB];
    if (pEntry->mUnk18 == 2) {
        Mtx* pMtx = (Mtx*)pEntry->mMtx20;
        Mtx inv;
        Vec out;
        PSMTXInverse(*pMtx, inv);
        PSMTXMultVec(inv, pVec, &out);
        fn_802C6E84(&pObj->mpMatoPins[indexA], &out, *pMtx);
    } else {
        fn_802C6E84(&pObj->mpMatoPins[indexA], pVec, NULL);
    }
}

/**
 * @brief Puts the object in the given mode and notifies the draw path
 */
extern "C" void fn_80290CFC(RPGolFieldManager* pObj) {
    RPGrpShadowTexture* pShadow = pObj->mpShadows[1];

    pObj->mUnk10 = 2;
    pShadow->SHORT_0x70 |= 0x10;

    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathSV()->On();
}

/**
 * @brief Puts the object in the given mode and notifies the draw path
 */
extern "C" void fn_80290D50(RPGolFieldManager* pObj) {
    RPGrpShadowTexture* pShadow = pObj->mpShadows[1];

    pObj->mUnk10 = 2;
    pShadow->SHORT_0x70 |= 0x10;

    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathSV()->Off();
}

/**
 * @brief Allocates and constructs the global object at 0xA8
 */
extern "C" void fn_80294008() {
    u8* pObj = (u8*)::operator new(0xA8);
    if (pObj != NULL) {
        pObj = (u8*)fn_80293D74(pObj);
    }
    lbl_804BF868 = (RPGolFieldManager*)pObj;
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
    delete lbl_804BF868;
    lbl_804BF868 = NULL;
}

/**
 * @brief Adds a vector to the object's vector at 0x5C
 */
extern "C" void fn_80290B4C(RPGolFieldManager* pObj, const f32* pVec) {
    fn_80290DB0(pObj);
    pObj->mUnk5C += *(const nw4r::math::VEC3*)pVec;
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
extern "C" void* fn_80291D04(RPGolFieldObj64* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (&pObj->mUnk64 != NULL) {
            if (&pObj->mUnk64 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(&pObj->mUnk64, 0);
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
extern "C" void fn_80293764(RPGolFieldManager* pObj) {
    for (s32 i = 0; i < pObj->mUnk3C; i++) {
        fn_802AE33C(&pObj->mpPins[i]);
    }
}

/**
 * @brief Calls the virtual handler of three sub-objects
 */
extern "C" void fn_80292FA4(RPGolFieldManager* pObj) {
    if (fn_8029D970()) {
        for (s32 i = 0; i < 3; i++) {
            pObj->mpShadows[i]->ResetList();
        }
    }
}

/**
 * @brief Calls the handler of every 0x54-sized entry with the given argument
 */
extern "C" void fn_80292678(RPGolFieldManager* pObj, void* pArg) {
    for (s32 i = 0; i < pObj->mUnk1C; i++) {
        fn_80296C7C(&pObj->mpTrees[i], pArg);
    }
}

/**
 * @brief Destroys the sub-object at 0x50, the object itself and optionally frees it
 */
extern "C" void* fn_802940FC(RPGolFieldPair* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (&pObj->mUnk50 != NULL) {
            if (&pObj->mUnk50 != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(&pObj->mUnk50, 0);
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
    if (fn_8029D970()) {
        RPGrpShadowTexture* pShadow = lbl_804BF868->mpShadows[index];
        if (useMaterial) {
            pShadow->AddModelUseMaterial(pModel, lbl_804C3F28);
        } else {
            pShadow->AddModel(pModel, lbl_804C3F28);
        }
    }
}





/**
 * @brief Scales the shadow texture's density at the given index
 */
extern "C" void fn_80291694(s32 index, f32 value) {
    if (fn_8029D970()) {
        RPGrpShadowTexture* pShadow = lbl_804BF868->mpShadows[index];
        pShadow->UNK_0x72[0] = (u8)(*(&lbl_804C3ED8 + 3) * value);
    }
}



/**
 * @brief Finds a matching entry, stopping at an entry that returns 1
 */
extern "C" s32 fn_802911D0(RPGolFieldManager* pObj, void* a, void* b, void* c, f32 f) {
    s32 result = 0;
    for (s32 i = 0; i < pObj->mUnk1C; i++) {
        s32 r = fn_8029653C(&pObj->mpTrees[i], a, b, c, f);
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
extern "C" s32 fn_80290FAC(RPGolFieldManager* pObj, const void* pPoint, f32 radius) {
    f32 limit = radius * radius;
    s32 count = 0;
    for (s32 i = 0; i < pObj->mUnk1C; i++) {
        f32 dist = PSVECSquareDistance(
            (const Vec*)fn_80296238(&pObj->mpTrees[i]),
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
extern "C" void fn_802936A0(RPGolFieldManager* pObj, u32 arg) {
    if (arg == 0) {
        pObj->mUnk7C = 0;
        pObj->mUnk80 = lbl_804C3F00;
    }
    fn_802AE234(pObj->mpSelectedPin);
    for (s32 i = 0; i < pObj->mUnk1C; i++) {
        fn_80296244(&pObj->mpTrees[i]);
    }
    if (arg == 0) {
        pObj->mUnk88 = 0;
        pObj->mUnk89 = 0;
        fn_80294390(lbl_804BF870);
    }
    if (arg == 0) {
        pObj->mUnk6C = 0;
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
// TODO(fork): 99.29% registers: the special-state flag lands in r4 where retail
// keeps it in r3, and the lbl_804BF8C4 base the other way round
extern "C" void fn_80292F18(RPGolFieldManager* pObj) {
    if (fn_8028ED9C() != 0 ||
        IsSpecialState(*(s32*)((u8*)lbl_804BF8C4 + 0x94))) {
        *(u8*)((u8*)pObj->mpUnk58->mpUnk8 + 0x34) = 0;
    } else {
        *(u8*)((u8*)pObj->mpUnk58->mpUnk8 + 0x34) = 1;
    }
    fn_801C1DCC(pObj->mpUnk58, &pObj->mUnk5C);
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
extern "C" void* fn_80291060(RPGolFieldManager* pObj, const Vec* pPoint) {
    f32 minDist = lbl_804C3F20;
    s32 best = 0;
    for (s32 i = 0; i < pObj->mUnk30; i++) {
        f32 dist = PSVECSquareDistance(
            pPoint,
            (const Vec*)fn_802B6F24(&pObj->mpMatos[i]));
        if (KeepSmaller(dist, &minDist)) {
            best = i;
        }
    }
    return fn_802B6F24(&pObj->mpMatos[best]);
}

/**
 * @brief Finds the first element accepted by the handler
 */
extern "C" BOOL fn_80291118(RPGolFieldManager* pObj, void* a, void* b, void* c, void* d,
                            s32* pOut, void* e, f32 f) {
    for (s32 i = 0; i < pObj->mUnk30; i++) {
        if (fn_802B6C40(&pObj->mpMatos[i], a, b, c, d,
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
extern "C" void fn_80290BAC(RPGolFieldManager* pObj, void* pArg, f32 f) {
    for (s32 i = 0; i < pObj->mUnk3C; i++) {
        fn_802ADD2C(&pObj->mpPins[i], pArg, f);
    }
}

/**
 * @brief Tests whether the scene is in a state that suppresses updates
 */
extern "C" BOOL fn_8029256C(RPGolFieldManager* pObj) {
    if (lbl_804BF8D0->mUnk4F0 != 0) {
        pObj->mUnk89 = 1;
    } else if ((((RPGolField8D0Ref*)fn_802A0CA8(lbl_804BF8D0->mpUnk334))->mUnk14 &
               0x800) == 0) {
        pObj->mUnk89 = 0;
    }
    if (pObj->mUnk89 != 0) {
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
    BOOL nonzero = lbl_804BF8D0->mpUnk334->mUnk74 != 0.0f;
    if (nonzero) {
        return TRUE;
    }
    return !pObj->mUnk88;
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
    return lbl_804BF8D0->mpUnk334->mUnk6C;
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
    return 1 << lbl_804BF8D0->mpUnk334->mUnk84;
}

/**
 * @brief Updates the remote speaker output of the system sound effects
 *
 * @param pObj Object holding the remote flag at 0x7C
 */
extern "C" void fn_802912AC(RPGolFieldManager* pObj) {
    if (fn_8028ED90()->mUnk48 == 0 && !IsState3()) {
        return;
    }

    if (fn_8029CB14() == 0 || IsRemoteSoundState()) {
        if (pObj->mUnk7C) {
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

    pObj->mUnk7C = !pObj->mUnk7C;

    if (IsRemoteSoundState()) {
        lbl_804BF948->mpUnkBC->mUnkC5 = pObj->mUnk7C;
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

/**
 * @brief Updates the light vectors and the light angle of the field
 *
 * @param pObj Object holding the lights and the result vector
 */
extern "C" void fn_80290DB0(RPGolFieldManager* pObj) {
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
            u8* p = (u8*)pObj->mpShadows[i];
            *(f32*)(p + 0x78) = v.x;
            *(f32*)(p + 0x7C) = v.y;
            *(f32*)(p + 0x80) = v.z;
        } else {
            u8* p = (u8*)pObj->mpShadows[i];
            *(f32*)(p + 0x78) = dir.x;
            *(f32*)(p + 0x7C) = dir.y;
            *(f32*)(p + 0x80) = dir.z;
        }
    }

    pObj->mUnk5C.x = lbl_804C3F00;
    u8* p38 = (u8*)pObj->mpUnk38;
    pObj->mUnk5C.y = lbl_804C3F00;
    f32 a = lbl_804C3F08;
    pObj->mUnk5C.z = lbl_804C3F00;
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
    pObj->mUnk5C.x = v2.x * k + pObj->mUnk5C.x;
    pObj->mUnk5C.z = v2.y * k + pObj->mUnk5C.z;
    pObj->mUnk5C.y = b * *(f32*)(p38 + 0x40) + pObj->mUnk5C.y;
}

// ---------------------------------------------------------------------------
// Camera and projection updates
// ---------------------------------------------------------------------------

extern "C" void fn_802B7670(u8* pObj, const nw4r::math::VEC3* pSrc);
extern "C" f32 fn_802B7450();
extern "C" void fn_80295520(const void* pMtx, const void* pVec, Mtx mOut);

//! Twelve-byte row copied by word
struct UnkRows {
    u32 w0;
    u32 w1;
    u32 w2;
};

extern UnkRows lbl_804A89E4;
extern UnkRows lbl_804A89B4;
extern UnkRows lbl_804A89CC;
extern u32 lbl_804BE818;
extern const f32 lbl_804C3F3C;
extern const f32 lbl_804C3F40;
extern const f32 lbl_804C3F44;
extern const f32 lbl_804C3F48;

//! Base of the model-manager sub-object called through its vtable
struct Base802937C8 {
    u8 pad_00[0x44]; // at 0x0
};

//! Sub-object whose virtual at 0x64 returns a table index
class Unk802937C8 : public Base802937C8 {
public:
    virtual u16 v0(u32);
    virtual u16 v1(u32);
    virtual u16 v2(u32);
    virtual u16 v3(u32);
    virtual u16 v4(u32);
    virtual u16 v5(u32);
    virtual u16 v6(u32);
    virtual u16 v7(u32);
    virtual u16 v8(u32);
    virtual u16 v9(u32);
    virtual u16 v10(u32);
    virtual u16 v11(u32);
    virtual u16 v12(u32);
    virtual u16 v13(u32);
    virtual u16 v14(u32);
    virtual u16 v15(u32);
    virtual u16 v16(u32);
    virtual u16 v17(u32);
    virtual u16 v18(u32);
    virtual u16 v19(u32);
    virtual u16 v20(u32);
    virtual u16 v21(u32);
    virtual u16 v22(u32);
    virtual u16 v23(u32);
};

/**
 * @brief Updates the selected entries and the projection of the field camera
 *
 * @param pObj Object
 */
extern "C" void fn_802937C8(void* pObj) {
    s32 entry = *(s32*)((u8*)lbl_804BF8C4 +
                       *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 0x80 +
                       *(s32*)((u8*)lbl_804BF8C4 + 0xC0) * 4 + 0x144);
    u8* pSel = *(u8**)((u8*)pObj + 0x4C) + entry * 0x54;
    *(u8**)((u8*)pObj + 0x50) = pSel;
    *(s32*)(pSel + 0x50) = *(s32*)((u8*)lbl_804BF8C4 +
                                  *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 0x80 +
                                  *(s32*)((u8*)lbl_804BF8C4 + 0xC0) * 4 + 0x944);
    u8* pPlayer = *(u8**)((u8*)pObj + 0x40) +
                  *(s32*)((u8*)lbl_804BF8C4 +
                          *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 4 + 0xC4) *
                      0xEC;
    *(u8**)((u8*)pObj + 0x44) = pPlayer;

    fn_802B7670(*(u8**)((u8*)pObj + 0x54),
                *(nw4r::math::VEC3**)(pPlayer + 0x4C));
    if (fn_8029D970()) {
        Unk802937C8* pSub = *(Unk802937C8**)(*(u8**)((u8*)pObj + 0x70) + 4);
        u16 index = pSub->v23(lbl_804BE818);
        u8* pTex = *(u8**)(*(u8**)((u8*)pSub + 0x30) + index * 4);

        f32 f = lbl_804C3F3C * fn_802B7450() / lbl_804C3F40;
        Mtx mProj;
        UnkRows rows[3];
        Mtx mLight;
        C_MTXLightOrtho(mLight, f, -f, f, -f, lbl_804C3F28, lbl_804C3F28,
                        lbl_804C3F44, lbl_804C3F48);

        rows[0] = lbl_804A89E4;
        rows[1] = lbl_804A89B4;
        rows[2] = lbl_804A89CC;

        fn_80295520(rows, *(void**)(*(u8**)((u8*)pObj + 0x54) + 0x4C), mProj);
        Mtx* pMtx = *(Mtx**)(pTex + 0x60);
        PSMTXConcat(mLight, mProj, *pMtx);
        *(u32*)(pTex + 0x0) |= 0x200;
    }
}

extern "C" void fn_80290580(void* pObj);
extern "C" void fn_802926EC(void* pObj);
extern "C" void fn_802966B4(void* pObj, void* pArg);
extern "C" void fn_802AE444(void* pObj);
extern "C" void fn_802B6F30(void* pObj);
extern "C" void fn_802C6F64(void* pObj);
extern "C" void fn_802B8920(void* pObj);
extern u8 lbl_804C3EDC;
extern const f32 lbl_804C3F24;
extern const f32 lbl_804C3F2C;
extern const f32 lbl_804C3F30;

/**
 * @brief Updates the field entry colors and the field state
 *
 * @param pObj Object
 */
extern "C" void fn_80292C7C(void* pObj) {
    u8* p = (u8*)pObj;

    fn_80290580(*(void**)(p + 0x70));
    if (*(void**)(p + 0x38) != NULL) {
        fn_80290580(*(void**)(p + 0x38));
    }
    if (fn_8029D970()) {
        if (*(u8*)(p + 0x7C) != 0) {
            f32 v = *(f32*)(p + 0x80) + lbl_804C3F24;
            *(f32*)(p + 0x80) = (v > lbl_804C3F28) ? lbl_804C3F28 : v;
        } else {
            f32 v = *(f32*)(p + 0x80) - lbl_804C3F24;
            *(f32*)(p + 0x80) = (v < lbl_804C3F00) ? lbl_804C3F00 : v;
        }

        f32 k = lbl_804C3F2C;
        f32 scale = *(f32*)(p + 0x80);
        s32 c[3];
        for (s32 i = 0; i < 3; i++) {
            c[i] = (s32)(((f32)*((u8*)&lbl_804C3EDC + i) - k) * scale + k);
        }

        Unk802937C8* pSub = *(Unk802937C8**)(*(u8**)(p + 0x70) + 4);
        u16 index = pSub->v23(lbl_804BE818);
        u8** ppTable = *(u8***)((u8*)pSub + 0x30);
        u8* pTex = ppTable[index];
        pTex[0x28] = c[0];
        pTex[0x29] = c[1];
        pTex[0x2A] = c[2];
        pTex[0x2B] = 0xFF;
        *(u32*)pTex |= 0x10;

        Unk802937C8* pSub2 = *(Unk802937C8**)(*(u8**)(p + 0x74) + 4);
        u16 index2 = pSub2->v23(lbl_804BE818);
        u8** ppTable2 = *(u8***)((u8*)pSub2 + 0x30);
        u8* pTex2 = ppTable2[index2];
        pTex2[0x28] = c[0];
        pTex2[0x29] = c[1];
        pTex2[0x2A] = c[2];
        pTex2[0x2B] = 0xFF;
        *(u32*)pTex2 |= 0x10;
    }

    u8* pOther = *(u8**)((u8*)lbl_804BF860 + 0xC);
    for (s32 i = 0; i < *(s32*)(p + 0x1C); i++) {
        fn_802966B4((u8*)*(void**)(p + 0x20) + i * 0x54, pOther);
    }
    fn_802AE444(*(void**)(p + 0x44));

    s32 state = *(s32*)((u8*)lbl_804BF8C4 + 0x94);
    BOOL flag = FALSE;
    if (state == 5 || state == 8) {
        flag = TRUE;
    }
    if (flag) {
        for (s32 i = 0; i < *(s32*)(p + 0x30); i++) {
            fn_802B6F30((u8*)*(void**)(p + 0x34) + i * 0x50);
        }
        for (s32 i = 0; i < 10; i++) {
            fn_802C6F64((u8*)*(void**)(p + 0x84) + i * 0x70);
        }
    }
    fn_802926EC(pObj);
    fn_80294184(lbl_804BF870);
    fn_802B8920(*(void**)(p + 0x68));
}

extern "C" void fn_80296F50(void* pObj);
extern "C" void fn_802C71A4(void* pObj);
extern "C" void fn_801C2368(void* pObj);

/**
 * @brief Updates the field entries and resets the camera state
 *
 * @param pObj Object
 */
extern "C" void fn_80293978(void* pObj) {
    for (s32 i = 0; i < *(s32*)((u8*)pObj + 0x48); i++) {
        fn_80296F50((u8*)*(void**)((u8*)pObj + 0x4C) + i * 0x54);
    }

    s32 entry = *(s32*)((u8*)lbl_804BF8C4 +
                       *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 0x80 +
                       *(s32*)((u8*)lbl_804BF8C4 + 0xC0) * 4 + 0x144);
    u8* pSel = *(u8**)((u8*)pObj + 0x4C) + entry * 0x54;
    *(u8**)((u8*)pObj + 0x50) = pSel;
    *(s32*)(pSel + 0x50) = *(s32*)((u8*)lbl_804BF8C4 +
                                  *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 0x80 +
                                  *(s32*)((u8*)lbl_804BF8C4 + 0xC0) * 4 + 0x944);
    u8* pPlayer = *(u8**)((u8*)pObj + 0x40) +
                  *(s32*)((u8*)lbl_804BF8C4 +
                          *(s32*)((u8*)lbl_804BF8C4 + 0xBC) * 4 + 0xC4) *
                      0xEC;
    *(u8**)((u8*)pObj + 0x44) = pPlayer;

    fn_802B7670(*(u8**)((u8*)pObj + 0x54), *(nw4r::math::VEC3**)(pPlayer + 0x4C));
    if (fn_8029D970()) {
        Unk802937C8* pSub = *(Unk802937C8**)(*(u8**)((u8*)pObj + 0x70) + 4);
        u16 index = pSub->v23(lbl_804BE818);
        u8* pTex = *(u8**)(*(u8**)((u8*)pSub + 0x30) + index * 4);

        f32 f = lbl_804C3F3C * fn_802B7450() / lbl_804C3F40;
        Mtx mProj;
        UnkRows rows[3];
        Mtx mLight;
        C_MTXLightOrtho(mLight, f, -f, f, -f, lbl_804C3F28, lbl_804C3F28,
                        lbl_804C3F44, lbl_804C3F48);

        rows[0] = lbl_804A89E4;
        rows[1] = lbl_804A89B4;
        rows[2] = lbl_804A89CC;

        fn_80295520(rows, *(void**)(*(u8**)((u8*)pObj + 0x54) + 0x4C), mProj);
        Mtx* pMtx = *(Mtx**)(pTex + 0x60);
        PSMTXConcat(mLight, mProj, *pMtx);
        *(u32*)(pTex + 0x0) |= 0x200;
    }

    *(u8*)((u8*)pObj + 0x7C) = 0;
    *(f32*)((u8*)pObj + 0x80) = lbl_804C3F00;
    for (s32 i = 0; i < 10; i++) {
        fn_802C71A4((u8*)*(void**)((u8*)pObj + 0x84) + i * 0x70);
    }
    fn_801C2368(*(void**)((u8*)pObj + 0x58));
}

extern "C" char* fn_8029D978();
extern "C" char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...);
extern "C" u16 createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_802908E8(void* pObj, u16 id, const char* pName, int a,
                           int b, int c, int d, int e, int f);
extern "C" void* GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(void* pResFile,
                                                          const char* pName);
extern "C" void* GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(void* pResFile,
                                                        const char* pName);
extern "C" void* GetResMdl__Q34nw4r3g3d7ResFileCFPCc(void* pResFile,
                                                    const char* pName);
extern "C" void fn_80290588(void* pObj, u16 id, int a, const char* pName,
                           int b);
extern "C" void fn_8028EEC4(void* pObj, u16 id, const char* pName, u16 n);
extern "C" void fn_801B284C(void* pTex, int a);
extern "C" void LoadScnLight__17RPGrpLightManagerFUsPCcfUl(void* pObj, u16 id,
                                                          const char* pName,
                                                          f32 f, u32 n);
extern "C" void LoadScnFog__15RPGrpFogManagerFUsPCcf(void* pObj, u16 id,
                                                    const char* pName, f32 f);
extern "C" BOOL checkFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" BOOL hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_801DAABC(void* pObj, u32 arg);
extern "C" void fn_802328F4(void* pObj, u32 arg);
extern "C" void fn_801DABE8(void* pObj, u32 arg);
extern "C" void fn_80291F34(void* pObj);
extern "C" void fn_802917D4(void* pObj);
extern "C" void fn_80292068(void* pObj);
extern "C" void fn_802A7248(void* pObj, void* pFile);
extern "C" void fn_802B8CCC(void* pObj);
extern "C" void fn_802B76D4(void* pObj);
extern "C" void fn_802C7234(void* pObj);
extern "C" void fn_801C2510(void* pObj);
extern "C" void* fn_801BF658(void* pChunk, u16 field4, void* pHeap);
extern "C" void* fn_802B8E18(void* pObj);
extern "C" void* fn_801C26D0(void* pObj, s32 arg);
extern void* lbl_804BF908;
extern void* sCurrentHeap__Q23EGG4Heap;
extern const f32 lbl_804C3F60;
extern const f32 lbl_804C3F64;
extern const f32 lbl_804C3F68;
extern u32 lbl_803C78DC[4];
extern u32 lbl_803C78AC[4];
extern u8* spCurrent__20RPGrpModelResManager;
extern char lbl_8038E2BC[];
extern u8* lbl_804BF918;
extern const f32 lbl_804C3F74;
extern char* lbl_804BE81C;
extern char* lbl_804BE820;
extern char* lbl_804BE824;

/**
 * @brief Loads the models, lights and draw paths of the field
 *
 * @param pObj Object
 */
extern "C" void fn_80293008(void* pObj) {
    u8* p = (u8*)pObj;
    u8* pModelRes = spCurrent__20RPGrpModelResManager;
    const char* pLang = fn_8029D978();
    u16 model;

    if (lbl_8038E2BC + 0xDD != NULL) {
        if (lbl_8038E2BC + 0xD9 != NULL) {
            fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xA3,
                        lbl_8038E2BC + 0xD9, lbl_8038E2BC + 0xCA, pLang,
                        lbl_8038E2BC + 0xDD);
        } else {
            fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xB3,
                        lbl_8038E2BC + 0xCA, pLang, lbl_8038E2BC + 0xDD);
        }
    } else {
        fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0,
                    lbl_8038E2BC + 0xCA, pLang);
    }
    model = createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
        pLang, 2);
    pLang = fn_8029D978();
    fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0,
                lbl_8038E2BC + 0xCA, pLang);
    pLang = fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0,
                        lbl_8038E2BC + 0xCA, pLang);
    fn_802908E8(*(void**)(p + 0x70), model, pLang, 0, 0, 1, 0, 0, 1);
    *(u8*)(*(u8**)(*(u8**)(p + 0x70) + 4) + 3) = lbl_804C3F74;
    u8* pRes = *(u8**)(pModelRes) + ((u32)model << 4);
    u8* pFile = *(u8**)(pRes + 8);
    if (GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(pFile, pLang) != NULL) {
        fn_80290588(*(void**)(p + 0x70), model, 3, pLang, 1);
    }
    pLang = fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0,
                        lbl_8038E2BC + 0xE3);
    if (GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(pFile, pLang) != NULL) {
        void* pScn = GetResAnmScn__Q34nw4r3g3d7ResFileCFPCc(pFile, pLang);
        fn_8028EEC4(lbl_804BF860, model, pLang, *(u16*)((u8*)pScn + 0x30));
    }
    if (fn_8029D970()) {
        Unk802937C8* pSub = *(Unk802937C8**)(*(u8**)(p + 0x70) + 4);
        u16 index = pSub->v23(lbl_804BE818);
        u8** ppTable = *(u8***)((u8*)pSub + 0x30);
        fn_801B284C(ppTable[index], 0);
        Unk802937C8* pSub2 = *(Unk802937C8**)(*(u8**)(p + 0x70) + 4);
        u16 index2 = pSub2->v23(lbl_804BE818);
        u8** ppTable2 = *(u8***)((u8*)pSub2 + 0x30);
        fn_801B284C(ppTable2[index2], 2);
    }
}

/**
 * @brief Constructor: allocates the field's sub-objects and effects
 *
 * @param pObj Object
 * @return Object
 */
// TODO(fork): 97.97% registers: placement-new base ctor adds a null check, and one extra lwz reload of the sub-object at 0x58 before the last float store
extern "C" void* fn_80293D74(void* pObj) {
    u8* p = (u8*)pObj;

    new (pObj) RP_DEBUG_STUB_1;
    *(void**)p = lbl_803C78DC;

    void* pMem = ::operator new(0x50);
    if (pMem != NULL) {
        pMem = fn_80290A48(pMem);
    }
    *(void**)(p + 0x70) = pMem;

    pMem = ::operator new(0x50);
    if (pMem != NULL) {
        pMem = fn_80290A48(pMem);
    }
    *(void**)(p + 0x74) = pMem;

    pMem = ::operator new(0x50);
    if (pMem != NULL) {
        pMem = fn_80290A48(pMem);
    }
    *(void**)(p + 0x78) = pMem;

    pMem = ::operator new(0xBC);
    if (pMem != NULL) {
        pMem = fn_802B8E18(pMem);
    }
    *(void**)(p + 0x68) = pMem;

    *(void**)(p + 0x2C) = NULL;
    *(void**)(p + 0x34) = NULL;
    *(void**)(p + 0x38) = NULL;

    u8* pSub = (u8*)::operator new(0xA4);
    if (pSub != NULL) {
        fn_80290A48(pSub);
        *(void**)pSub = lbl_803C78AC;
        fn_80290A48(pSub + 0x50);
    }
    *(void**)(p + 0x54) = pSub;

    *(void**)(p + 0x8C) = new RPSysEffect(lbl_8038E2BC + 0x108, 1, 0);
    *(void**)(p + 0x90) = new RPSysEffect(lbl_8038E2BC + 0x118, 1, 0);
    *(void**)(p + 0x94) = new RPSysEffect(lbl_8038E2BC + 0x12E, 1, 0);
    *(void**)(p + 0x98) = new RPSysEffect(lbl_8038E2BC + 0x140, 1, 0);
    *(void**)(p + 0x9C) = new RPSysEffect(lbl_8038E2BC + 0x14F, 1, 0);
    *(void**)(p + 0xA0) = new RPSysEffect(lbl_8038E2BC + 0x163, 1, 0);

    *(u8*)(p + 0xA4) = 0;
    *(void**)(p + 0x84) = NULL;

    pMem = ::operator new(0x54);
    if (pMem != NULL) {
        pMem = fn_801C26D0(pMem, 1);
    }
    *(void**)(p + 0x58) = pMem;

    *(f32*)((u8*)*(void**)(p + 0x58) + 0x50) = lbl_804C3F60;
    *(f32*)((u8*)*(void**)(p + 0x58) + 0x20) = lbl_804C3F64;
    *(f32*)((u8*)*(void**)(p + 0x58) + 0x38) = lbl_804C3F24;
    *(f32*)((u8*)*(void**)(p + 0x58) + 0x3C) = lbl_804C3F68;
    *(f32*)((u8*)*(void**)(p + 0x58) + 0x40) = lbl_804C3F28;

    return pObj;
}

/**
 * @brief Loads the field's models, map data and entries
 *
 * @param pObj Object
 */
// TODO(fork): 99.74% registers: the entry loop's counter and the second string block's own
// base load are a register rotation only (i in r30 where retail has r31)
extern "C" void fn_80293B90(void* pObj) {
    u8* p = (u8*)pObj;
    char* pArg = lbl_8038E2BC + 0xCA;
    char* pSuffix = lbl_8038E2BC + 0xD5;
    char* pBase = lbl_8038E2BC;
    const char* pLang = fn_8029D978();
    char* pName;

    if (pSuffix != NULL) {
        pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xB3, pArg, pLang,
                            pSuffix);
    } else {
        pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    }
    *(void**)(p + 0x18) = fn_801BF658(
        (void*)hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
            pName, 2),
        1, sCurrentHeap__Q23EGG4Heap);
    fn_80291F34(pObj);
    fn_802917D4(pObj);

    pArg = lbl_8038E2BC + 0xCA;
    pSuffix = lbl_8038E2BC + 0xD1;
    pLang = fn_8029D978();
    if (pSuffix != NULL) {
        pName = fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xB3, pArg, pLang,
                            pSuffix);
    } else {
        pName = fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0, pArg, pLang);
    }
    fn_802A7248(lbl_804BF908,
                (void*)hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
                    pName, 2));
    fn_80293008(pObj);
    fn_80292068(pObj);
    fn_802B8CCC(*(void**)(p + 0x68));
    fn_802B76D4(*(void**)(p + 0x54));

    s32 offset = 0;
    for (s32 i = 0; i < 10; i++) {
        fn_802C7234((u8*)*(void**)(p + 0x84) + offset);
        offset += 0x70;
    }

    fn_801C2510(*(void**)(p + 0x58));
    *(u8*)(*(u8**)((u8*)*(void**)(p + 0x58) + 8)) = 0;
}
