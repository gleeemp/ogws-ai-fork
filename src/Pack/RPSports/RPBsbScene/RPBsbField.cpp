#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

// Local types
struct VEC3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Data
extern "C" f32 lbl_804BDE98;
extern "C" f32 lbl_804BDE9C;
extern "C" f32 lbl_804BDEA0;
extern "C" f32 lbl_804C3314;
extern "C" const f32 lbl_804C3324;
extern "C" f32 lbl_804C3328;
extern "C" f32 lbl_804C332C;
extern "C" f32 lbl_804BDE94;
extern "C" f32 lbl_804C32B8;
extern "C" f32 lbl_804C3318;
extern "C" f32 lbl_804C3334;
extern "C" u32 lbl_804BDE68;
extern "C" u32 lbl_804BDE6C;
extern "C" const f32 lbl_804C3320;
extern "C" f32 lbl_804C3330;
extern "C" f32 lbl_804BDE90;
extern "C" const f32 lbl_804C3338;
extern "C" const f32 lbl_804C333C;
extern "C" f32 lbl_804C3340;
extern "C" u8 lbl_804A6454[];
extern "C" u8 lbl_804A6448[];
extern "C" char lbl_8038C908[];
extern "C" f32 lbl_804A6460[12];
extern "C" GXColor lbl_804BDEA4;
extern "C" s8 lbl_804BF786;
extern "C" s8 lbl_804BF787;
extern u8* spSoundArchivePlayer__12RPSndUtility;

// Extern Functions
extern "C" void fn_8027357C(void* pObj, int arg1, int arg2, f32 value);
extern "C" void fn_802736DC(void* pObj, s32 arg, f32 value);
extern "C" f32 fn_80273638(void* pObj, int arg, f32 value);
extern "C" void fn_802534E0(u8* pObj);
extern "C" void fn_801BEB18(void* pObj);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_801BEAF4(void* pMtx, void* pVec, f32 angle);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3,
                           s32 arg4, s32 arg5);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* pArg, u32 arg2);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void AddModel__18RPGrpShadowTextureFP10RPGrpModelf(void* pTexture,
                                                              void* pModel,
                                                              f32 value);
extern "C" void fn_80253DBC(u8* pObj, int arg);
extern "C" void fn_80254B24(u8* pObj);
extern "C" void fn_802544BC(u8* pObj, f32 value);
extern "C" void fn_802549C4(u8* pObj, f32 frame);
extern "C" void fn_802548BC(u8* pObj, f32 value, VEC3* pVec);
extern "C" void fn_801BF1CC(VEC3* pOut, VEC3* pA, VEC3* pB);
extern "C" void fn_801BF308(VEC3* pOut, VEC3* pA, VEC3* pB);
extern "C" void fn_801BF3E8(VEC3* pOut, VEC3* pA, VEC3* pB);
extern "C" void fn_801BF088(nw4r::math::QUAT* pOut, nw4r::math::VEC3* pA,
                           nw4r::math::VEC3* pB);
extern "C" void fn_801BEB14(nw4r::math::MTX34* pMtx, nw4r::math::QUAT* pQuat);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_801C18B0(void* pObj, int arg);
extern "C" void* GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
    void* pPlayer);
extern "C" u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
    void* pArchive, const char* pLabel);

/**
 * @brief Copies three floats out of an object
 *
 * @param pOut Destination vector
 * @param pObj Source object
 */
extern "C" void fn_80253060(VEC3* pOut, u8* pObj) DECOMP_DONT_INLINE {
    f32* p = (f32*)(pObj + 0x6C);
    pOut->x = p[0];
    pOut->y = p[1];
    pOut->z = p[2];
}

/**
 * @brief Stores a pointer member
 *
 * @param pObj Object
 * @param pValue Value
 */
extern "C" void fn_80253BB4(u8* pObj, void* pValue) {
    *(void**)(pObj + 0x8C) = pValue;
}

/**
 * @brief Resets some members
 *
 * @param pObj Object
 */
extern "C" void fn_80254AAC(u8* pObj) {
    f32 a = lbl_804C3328;
    f32 b = lbl_804BDE98;
    pObj[0xAC] = 1;
    pObj[0xAD] = 1;
    *(f32*)(pObj + 0x60) = a;
    *(f32*)(pObj + 0x64) = b;
    *(f32*)(pObj + 0x68) = a;
}

/**
 * @brief Copies three strided floats out of a matrix
 *
 * @param pOut Destination vector
 * @param pMtx Source matrix
 */
extern "C" void fn_80254AD0(VEC3* pOut, u8* pMtx) DECOMP_DONT_INLINE {
    f32* p = (f32*)pMtx;
    pOut->x = p[3];
    pOut->y = p[7];
    pOut->z = p[11];
}

/**
 * @brief Copies a vector into strided matrix elements
 *
 * @param pMtx Destination matrix
 * @param pIn Source vector
 */
extern "C" void fn_80254AEC(u8* pMtx, VEC3* pIn) {
    f32* p = (f32*)(pMtx + 0xC);
    f32 z, y, x;
    x = pIn->x;
    y = pIn->y;
    z = pIn->z;
    p[0] = x;
    p[4] = y;
    p[8] = z;
}

/**
 * @brief Copies a matrix into an object member
 *
 * @param pObj Object
 * @param pMtx Source matrix
 */
extern "C" void fn_80253D34(u8* pObj, f32* pMtx) {
    f32* p = (f32*)(*(u8**)(pObj + 8) + 0x6C);
    f32 a = pMtx[0];
    f32 b = pMtx[1];
    p[0] = a;
    a = pMtx[2];
    p[1] = b;
    b = pMtx[3];
    p[2] = a;
    a = pMtx[4];
    p[3] = b;
    b = pMtx[5];
    p[4] = a;
    a = pMtx[6];
    p[5] = b;
    b = pMtx[7];
    p[6] = a;
    a = pMtx[8];
    p[7] = b;
    b = pMtx[9];
    p[8] = a;
    a = pMtx[10];
    p[9] = b;
    b = pMtx[11];
    p[10] = a;
    a = pMtx[12];
    p[11] = b;
    b = pMtx[13];
    p[12] = a;
    a = pMtx[14];
    p[13] = b;
    b = pMtx[15];
    p[14] = a;
    p[20] = b;
}

/**
 * @brief Gets a flag member when an id matches
 *
 * @param pObj Object
 * @param id Id to test
 * @return Flag, or zero when the id does not match
 */
extern "C" u32 fn_80254B08(u8* pObj, s32 id) {
    if (id == *(s32*)(pObj + 0xC0)) {
        return pObj[0xA8];
    }
    return 0;
}

extern "C" void fn_802549C4(u8* pObj, f32 frame) {
    f32 delta = frame;
    pObj[0xAC] = 0;
    if (*(f32*)(pObj + 0xB0) > 0.0f) {
        f32 timer = *(f32*)(pObj + 0xB0) - frame;
        *(f32*)(pObj + 0xB0) = timer;
        delta = frame * *(f32*)(pObj + 0xB4);
    }
    if (pObj[0xA8] == 0) {
        fn_802544BC(pObj, delta);
    }
    f32 limit = lbl_804BDEA0;
    f32 value = *(f32*)(pObj + 0xB8);
    value += delta;
    *(f32*)(pObj + 0xB8) = value;
    if (value > limit) {
        *(f32*)(pObj + 0xB8) = limit;
    }
}
/**
 * @brief Gets a float member
 *
 * @param pObj Object
 * @return Member value
 */
extern "C" f32 fn_80254D38(void* pObj) {
    return *(f32*)((u8*)pObj + 0x34);
}

/**
 * @brief Gets a normalized magnitude of a vector member, clamped to [0, 1]
 *
 * @param pObj Object
 * @return Clamped magnitude
 */
extern "C" f32 fn_80254A5C(u8* pObj) {
    f32 mag = PSVECMag((const Vec*)(pObj + 0x6C)) / lbl_804BDE9C;
    if (mag > lbl_804C3324) {
        mag = lbl_804C3324;
    } else if (mag < lbl_804C3328) {
        mag = lbl_804C3328;
    }
    return mag;
}

/**
 * @brief Applies a clamped vector magnitude to a member
 *
 * @param pObj Object
 */
extern "C" void fn_80253400(u8* pObj) {
    f32 mag = PSVECMag((const Vec*)(*(u8**)(pObj + 8) + 0x6C)) / lbl_804BDE9C;
    if (mag > lbl_804C3324) {
        mag = lbl_804C3324;
    } else if (mag < lbl_804C3328) {
        mag = lbl_804C3328;
    }
    fn_8027357C(*(void**)(pObj + 0x84), 0x11, 0, mag);
}

/**
 * @brief Applies a clamped vector magnitude to a member
 *
 * @param pObj Object
 */
extern "C" void fn_80253470(u8* pObj) {
    f32 mag = PSVECMag((const Vec*)(*(u8**)(pObj + 8) + 0x6C)) / lbl_804BDE9C;
    if (mag > lbl_804C3324) {
        mag = lbl_804C3324;
    } else if (mag < lbl_804C3328) {
        mag = lbl_804C3328;
    }
    fn_8027357C(*(void**)(pObj + 0x84), 0x10, 0, mag);
}

/**
 * @brief Applies a clamped vector magnitude to an audio handle
 *
 * @param pObj Object
 */
extern "C" void fn_8025326C(u8* pObj) {
    if (*(void**)(pObj + 0x84) != NULL) {
        s32 value = *(s32*)(*(u8**)(pObj + 0x7C) + 0xC);
        f32 mag =
            PSVECMag((const Vec*)(*(u8**)(pObj + 8) + 0x6C)) / lbl_804BDE9C;
        if (mag > lbl_804C3324) {
            mag = lbl_804C3324;
        } else if (mag < lbl_804C3328) {
            mag = lbl_804C3328;
        }
        fn_802736DC(*(void**)(pObj + 0x84), value, mag);
    }
}

/**
 * @brief Draws the shadow of a field
 *
 * @param pObj Object
 */
extern "C" void fn_8025307C(u8* pObj) {
    if (pObj[0xD] == 0) {
        return;
    }
    if (*(u8*)(*(u8**)(pObj + 8) + 0xA8) != 0) {
        return;
    }
    RPUtlShadowDrawer drawer;
    drawer.unk30 = 2;
    f32* pSrc = lbl_804A6460;
    f32* pDst = drawer.mLocalMtx.a;
    for (s32 i = 0; i < 12; i++) {
        pDst[i] = pSrc[i];
    }
    VEC3 vec;
    fn_80254AD0(&vec, *(u8**)(pObj + 8));
    vec.y = lbl_804C3328;
    drawer.mLocalMtx.m[0][3] = vec.x;
    drawer.mLocalMtx.m[1][3] = vec.y;
    drawer.mLocalMtx.m[2][3] = vec.z;
    drawer.mColor = lbl_804BDEA4;
    EGG::DrawGX::BeginDrawShadowVolume(0);
    EGG::DrawGX::SetVtxState(EGG::DrawGX::VTXTYPE_CYLINDER);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_BACK);
    drawer.drawShadow();
    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_FRONT);
    drawer.drawShadow();
}

/**
 * @brief Spawns a hit effect for a field
 *
 * @param pObj Object
 * @param arg Effect selection
 */
extern "C" void fn_802532F4(u8* pObj, s32 arg) {
    if (*(void**)(pObj + 0x6C) == NULL) {
        return;
    }
    VEC3 pos;
    fn_80254AD0(&pos, *(u8**)(pObj + 8));
    pos.y -= *(f32*)(pObj + 0x14);
    switch (arg) {
    case 1:
    case 2:
    case 3:
    case 4: {
        RPSysEffect effect(lbl_8038C908 + 0x22, 0, 0);
        effect.create();
        effect.setPos(*(nw4r::math::VEC3*)&pos);
        effect.update();
        break;
    }
    case 6:
    case 7: {
        RPSysEffect effect(lbl_8038C908 + 0x34, 0, 0);
        effect.create();
        effect.setPos(*(nw4r::math::VEC3*)&pos);
        effect.update();
        break;
    }
    }
}

/**
 * @brief Handle with a virtual table
 */
class Unk80253EB4Handle {
public:
    virtual void m08(); // at 0x8
    virtual void m0C(); // at 0xC
    virtual void m10(); // at 0x10
    virtual void m14(); // at 0x14
    virtual void m18(); // at 0x18
};

/**
 * @brief Releases two handles once
 *
 * @param pObj Object
 */
extern "C" void fn_80253EB4(u8* pObj) {
    if (pObj[0xD] != 0) {
        return;
    }
    pObj[0xD] = 1;
    Unk80253EB4Handle* pHandle = *(Unk80253EB4Handle**)(pObj + 0x70);
    if (pHandle != NULL) {
        pHandle->m0C();
    }
    pHandle = *(Unk80253EB4Handle**)(pObj + 0x74);
    if (pHandle != NULL) {
        pHandle->m0C();
    }
}

/**
 * @brief Static initializer for a global object
 */
extern "C" void fn_80252E48() {
    *(f32*)(lbl_804A6454 + 0) = lbl_804C3314;
    *(f32*)(lbl_804A6454 + 4) = lbl_804C32B8;
    *(f32*)(lbl_804A6454 + 8) = lbl_804C3318;
    __register_global_object(lbl_804A6454, (void*)fn_801BEA7C, lbl_804A6448);
}

/**
 * @brief Tests two fields for a close-range overlap and resolves it
 *
 * @param pObj Object
 * @param pOther Other object
 */

/**
 * @brief Updates the shadow origin and direction of a field
 *
 * @param pObj Object
 */

#pragma dont_inline on
/**
 * @brief Updates the field timer and handles
 *
 * @param pObj Object
 * @param frame Frame delta
 */
extern "C" void fn_802538F0(u8* pObj, f32 frame) {
    if (pObj[0xD] != 0) {
        fn_802549C4(*(u8**)(pObj + 8), frame);
    }
    f32 timer = *(f32*)(pObj + 0x78);
    f32 zero = lbl_804C3328;
    if (timer >= zero) {
        timer -= frame;
        *(f32*)(pObj + 0x78) = timer;
        if (timer < zero) {
            *(f32*)(pObj + 0x78) = lbl_804C332C;
            if (*(Unk80253EB4Handle**)(pObj + 0x74) != NULL) {
                (*(Unk80253EB4Handle**)(pObj + 0x74))->m18();
            }
            if (*(Unk80253EB4Handle**)(pObj + 0x6C) != NULL) {
                (*(Unk80253EB4Handle**)(pObj + 0x6C))->m18();
            }
            (*(Unk80253EB4Handle**)(pObj + 0x70))->m18();
        }
    }
}
#pragma dont_inline off

/**
 * @brief Releases the handles of the field
 *
 * @param pObj Object
 * @param flag Whether to destroy instead of detach
 */
extern "C" void fn_80253DBC(u8* pObj, int flag) {
    if (pObj[0xD] != 0) {
        pObj[0xD] = 0;
        if (*(Unk80253EB4Handle**)(pObj + 0x70) != NULL) {
            if (flag != 0) {
                (*(Unk80253EB4Handle**)(pObj + 0x70))->m18();
            } else {
                (*(Unk80253EB4Handle**)(pObj + 0x70))->m10();
            }
        }
        if (*(Unk80253EB4Handle**)(pObj + 0x74) != NULL) {
            if (flag != 0) {
                (*(Unk80253EB4Handle**)(pObj + 0x74))->m18();
            } else {
                (*(Unk80253EB4Handle**)(pObj + 0x74))->m10();
            }
        }
        if (*(Unk80253EB4Handle**)(pObj + 0x6C) != NULL) {
            if (flag != 0) {
                (*(Unk80253EB4Handle**)(pObj + 0x6C))->m18();
            } else {
                (*(Unk80253EB4Handle**)(pObj + 0x6C))->m10();
            }
        }
    }
}

/**
 * @brief Plays or stops two handles
 *
 * @param pObj Object
 * @param flag Whether to stop
 */
extern "C" void fn_802531C8(u8* pObj, int flag) {
    if (flag != 0) {
        if (*(Unk80253EB4Handle**)(pObj + 0x74) != NULL) {
            (*(Unk80253EB4Handle**)(pObj + 0x74))->m0C();
        }
        if (*(Unk80253EB4Handle**)(pObj + 0x6C) != NULL) {
            (*(Unk80253EB4Handle**)(pObj + 0x6C))->m0C();
        }
    } else {
        if (*(Unk80253EB4Handle**)(pObj + 0x74) != NULL) {
            (*(Unk80253EB4Handle**)(pObj + 0x74))->m18();
        }
        if (*(Unk80253EB4Handle**)(pObj + 0x6C) != NULL) {
            (*(Unk80253EB4Handle**)(pObj + 0x6C))->m18();
        }
    }
}

/**
 * @brief Resets the field state
 *
 * @param pObj Object
 */
extern "C" void fn_80253F2C(u8* pObj) {
    fn_80253DBC(pObj, 0);
    fn_80254B24(*(u8**)(pObj + 8));
    if (*(Unk80253EB4Handle**)(pObj + 0x74) != NULL) {
        (*(Unk80253EB4Handle**)(pObj + 0x74))->m18();
    }
    if (*(Unk80253EB4Handle**)(pObj + 0x6C) != NULL) {
        (*(Unk80253EB4Handle**)(pObj + 0x6C))->m18();
    }
    *(f32*)(pObj + 0x78) = lbl_804C332C;
    pObj[0xC] = 1;
    pObj[0xE] = 0;
    *(u32*)(pObj + 0x90) = (u32)-1;
}


/**
 * @brief Sound set, as seen by this unit
 */
class IRPSoundSet {
public:
    virtual BOOL isSoundReady(); // at 0x8
};

/**
 * @brief Object holding an array of sound handles
 */
struct Unk80254BD8 {
    u8 pad_00[0x20];                  // at 0x0
    IRPSoundSet mSoundSet;            // at 0x20
    u8 pad_24[0x10];                  // at 0x24
    f32 mVolume;                      // at 0x34
    u8 pad_38[0x8];                   // at 0x38
    s32 mCount;                       // at 0x40
    u8 pad_44[0x4];                   // at 0x44
    nw4r::snd::SoundHandle handles[]; // at 0x48
};

/**
 * @brief Initializes the field members
 *
 * @param pObj Object
 */
extern "C" void fn_80254B24(u8* pObj) {
    fn_801BEB18(pObj);
    f32 end;
    f32 zero = lbl_804C3328;
    f32 mid = lbl_804BDE94;
    end = lbl_804C332C;
    u32 neg = (u32)-1;
    *(f32*)(pObj + 0x60) = zero;
    *(f32*)(pObj + 0x64) = mid;
    *(f32*)(pObj + 0x68) = zero;
    *(f32*)(pObj + 0x74) = zero;
    *(f32*)(pObj + 0x70) = zero;
    *(f32*)(pObj + 0x6C) = zero;
    *(f32*)(pObj + 0x80) = zero;
    *(f32*)(pObj + 0x7C) = zero;
    *(f32*)(pObj + 0x78) = zero;
    *(f32*)(pObj + 0x8C) = zero;
    *(f32*)(pObj + 0x88) = zero;
    *(f32*)(pObj + 0x84) = zero;
    *(f32*)(pObj + 0x98) = zero;
    *(f32*)(pObj + 0x94) = zero;
    *(f32*)(pObj + 0x90) = zero;
    *(f32*)(pObj + 0xA4) = zero;
    *(f32*)(pObj + 0xA0) = zero;
    *(f32*)(pObj + 0x9C) = zero;
    pObj[0xAA] = 0;
    pObj[0xAB] = 0;
    pObj[0xAC] = 0;
    pObj[0xAD] = 0;
    pObj[0xA8] = 0;
    pObj[0xA9] = 0;
    *(f32*)(pObj + 0xB8) = zero;
    *(f32*)(pObj + 0xBC) = end;
    *(f32*)(pObj + 0xB0) = zero;
    *(f32*)(pObj + 0xB4) = zero;
    *(u32*)(pObj + 0xC0) = neg;
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_80254BD8(Unk80254BD8* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        for (s32 i = 0; i < pObj->mCount; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume);
            }
        }
    }
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_80254C88(Unk80254BD8* pObj) {
    if (pObj->mSoundSet.isSoundReady()) {
        for (s32 i = 0; i < pObj->mCount; i++) {
            if (pObj->handles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(&pObj->handles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume);
            }
        }
    }
}

/**
 * @brief Moves a member value
 *
 * @param pObj Object
 * @param value Target value
 * @param frame Interpolation frame
 */
extern "C" void fn_80254D40(void* pObj, f32 value, u32 frame) {
    ((RPSndMoveValueF32*)((u8*)pObj + 0x20))->moveValue(value, frame);
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 * @return Object
 */
extern "C" void* fn_802542E8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Handle with a virtual table
 */
class Unk80254DD0Handle {
public:
    virtual void mUnk08();          // at 0x8
    virtual void mUnk0C();          // at 0xC
    virtual void mUnk10();          // at 0x10
    virtual void mUnk14();          // at 0x14
    virtual void mUnk18(void* pArg); // at 0x18

    u8 pad_04[0x74]; // at 0x4
    u32 mId;        // at 0x78
};

/**
 * @brief Object holding an array of handles
 */
struct Unk80254DD0 {
    u8 pad_00[0x40];                   // at 0x0
    s32 mCount;                        // at 0x40
    u8 pad_44[0x4];                    // at 0x44
    Unk80254DD0Handle* mpItems[1];     // at 0x48
};

/**
 * @brief Forwards an argument to every attached handle
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_80254D48(Unk80254DD0* pObj, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk80254DD0Handle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Forwards an argument to the handles matching a sound label
 *
 * @param pObj Object
 * @param pLabel Label string
 * @param pArg Argument
 */
extern "C" void fn_80254DD0(Unk80254DD0* pObj, const char* pLabel,
                            void* pArg) {
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk80254DD0Handle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL && (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Forwards an argument to the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_80254E80(Unk80254DD0* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk80254DD0Handle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL && (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

/**
 * @brief Forwards an argument to the handles matching a sound id
 *
 * @param pObj Object
 * @param id Sound id
 * @param pArg Argument
 */
extern "C" void fn_80254F10(Unk80254DD0* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        Unk80254DD0Handle* pHandle = pObj->mpItems[i];
        if (pHandle != NULL && (pHandle ? pHandle->mId : (u32)-1) == id) {
            if (pHandle != NULL) {
                pHandle->mUnk18(pArg);
            }
        }
    }
}

// Sound list types, as seen by the sound helpers below
class RPBsbFieldSoundHandle {
public:
    virtual void v08();                  // at 0x8
    virtual void v0C();                  // at 0xC
    virtual void v10();                  // at 0x10
    virtual void v14();                  // at 0x14
    virtual void v18(void* pArg);         // at 0x18
    virtual void v1C();                  // at 0x1C
    virtual void v20();                  // at 0x20
    virtual void v24();                  // at 0x24
    virtual void v28();                  // at 0x28
    virtual void v2C();                  // at 0x2C
    virtual void v30();                  // at 0x30
    virtual void v34();                  // at 0x34
    virtual void v38(u32 arg, f32 value); // at 0x38
    virtual void v3C(f32 value);         // at 0x3C

    u8 pad_04[0x74]; // at 0x4
    u32 mId;         // at 0x78
};

class RPBsbFieldStartable {
public:
    virtual f32 v00(); // at 0x8
    virtual f32 v01(); // at 0xC
};

struct RPBsbFieldSoundList {
    u8 pad_00[0x10];               // at 0x0
    u8 mFlag;                      // at 0x10
    u8 pad_11[0x2B];               // at 0x11
    RPBsbFieldStartable mStartable; // at 0x3C
    s32 mCount;                    // at 0x40
    u8 pad_44[0x4];                // at 0x44
    RPBsbFieldSoundHandle* mpItems[1]; // at 0x48
    u8 pad_4C[0x1C];               // at 0x4C
    u32 mField68;                  // at 0x68
};

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C4038[];
extern "C" u8 lbl_803C404C[];
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" const f32 lbl_804C3354;
extern "C" void*
detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" u32 getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
    void* pMgr, void* pArchive, u32 id);
extern "C" void setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 playerFlag, f32 a, f32 b, f32 c);

/**
 * @brief Stops the sound at an index and prepares a new one
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @param index Sound handle index
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbFieldSoundHandle** fn_80254FA0(RPBsbFieldSoundList* p,
                                               u32 id, s32 index) {
    void* pMgr;

    if (p->mFlag != 0) {
        return NULL;
    }
    if (index >= p->mCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }

    RPBsbFieldSoundHandle** ppHandle;
    if (index < p->mCount) {
        ppHandle = &p->mpItems[index];
        RPBsbFieldSoundHandle* pHandle = *ppHandle;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                pHandle->v18(NULL);
            }
        }
    } else {
        ppHandle = NULL;
    }

    if (ppHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v00();
            RPBsbFieldSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v01();
            RPBsbFieldSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v3C(value);
            }
        }

        pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, p->mField68, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}

/**
 * @brief Finds the first free sound list slot
 *
 * @param p Object holding the item list
 * @return The free slot, or NULL
 */
static inline RPBsbFieldSoundHandle**
RPBsbFieldFindFree(RPBsbFieldSoundList* p) {
    for (s32 i = 0; i < p->mCount; i++) {
        if (p->mpItems[i] == NULL) {
            return &p->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Prepares a sound in the first free handle
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbFieldSoundHandle** fn_802551A8(RPBsbFieldSoundList* p,
                                               u32 id) {
    void* pMgr;

    if (p->mFlag != 0) {
        return NULL;
    }

    RPBsbFieldSoundHandle** ppHandle = RPBsbFieldFindFree(p);
    if (ppHandle != NULL) {
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppHandle,
            id, NULL, NULL, NULL);

        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v00();
            RPBsbFieldSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v38(0, value);
            }
        }
        if (ppHandle != NULL) {
            f32 value = lbl_804C3324 * p->mStartable.v01();
            RPBsbFieldSoundHandle* pHandle = *ppHandle;
            if (pHandle != NULL) {
                pHandle->v3C(value);
            }
        }

        pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppHandle, p->mField68, fA, fC,
                fB);
        }

        return ppHandle;
    }
    return NULL;
}


/**
 * @brief Finds a sound list entry by id
 *
 * @param p Object holding the item list
 * @param id Sound id
 * @return The found entry, or NULL
 */
static inline RPBsbFieldSoundHandle**
RPBsbFieldFindById(RPBsbFieldSoundList* p, u32 id) {
    for (s32 i = 0; i < p->mCount; i++) {
        if (p->mpItems[i] != NULL &&
            (p->mpItems[i] ? p->mpItems[i]->mId : (u32)-1) == id) {
            return &p->mpItems[i];
        }
    }
    return NULL;
}

extern "C" void*
detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);

/**
 * @brief Holds a sound by label and sends its remote parameters
 *
 * @param p Object holding the sound list
 * @param pLabel Label string
 * @param playerFlag Player flag for the remote send
 * @return The sound handle entry, or NULL
 */
extern "C" RPBsbFieldSoundHandle** fn_80255384(u8* pObj,
                                               const char* pLabel,
                                               u32 playerFlag) {
    RPBsbFieldSoundList* p = (RPBsbFieldSoundList*)pObj;
    const char* pStr = pLabel;
    void* pMgr;
    RPBsbFieldSoundHandle** ppHandle;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        pStr);
    if (id != (u32)-1) {
        ppHandle = RPBsbFieldFindById(p, id);
        if (ppHandle == NULL) {
            if (p->mFlag != 0) {
                return NULL;
            }
            ppHandle = RPBsbFieldFindFree(p);
        }

        if (ppHandle != NULL) {
            detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
                (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC),
                ppHandle, id, NULL, NULL, NULL);

            u32 holderId =
                ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
                    GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                        spSoundArchivePlayer__12RPSndUtility),
                    pStr);
            u32 param = 0;
            if (holderId != (u32)-1) {
                pMgr = spInstance__13RPSndAudioMgr;
                param =
                    getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
                        pMgr,
                        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                            spSoundArchivePlayer__12RPSndUtility),
                        holderId);
            }

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C3354;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C3354;
                f32 fC = (f32)(param >> 24) / lbl_804C3354;
                setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                    spInstance__15RPSndSpeakerMgr, ppHandle, playerFlag, fA, fC,
                    fB);
            }

            return ppHandle;
        }
    }
    return NULL;
}

/**
 * @brief Model handle whose vtable pointer sits at 0x14
 */
class Unk80253FBCModel {
public:
    u8 pad_00[0x14]; // at 0x0
    virtual void v08();  // at 0x14
    virtual void v0C();  // at 0x18
    virtual void v10();  // at 0x1C
    virtual void v14();  // at 0x20
    virtual void v18();  // at 0x24
    virtual void v1C();  // at 0x28

    u8 pad_18[0x5C]; // at 0x18
    f32 unk74;       // at 0x74
};

/**
 * @brief Copied data of a field
 */
struct Unk802539B8Data {
    f32 m00; // at 0x0
    f32 m04; // at 0x4
    f32 m08; // at 0x8
    f32 m0C; // at 0xC
    f32 m10; // at 0x10
    f32 m14; // at 0x14
    f32 m18; // at 0x18
    f32 m1C; // at 0x1C
    f32 m20; // at 0x20
    f32 m24; // at 0x24
    f32 m28; // at 0x28
    f32 m2C; // at 0x2C
    f32 m30; // at 0x30
    f32 m34; // at 0x34
    f32 m38; // at 0x38
    f32 m3C; // at 0x3C
    f32 m40; // at 0x40
    f32 m44; // at 0x44
    f32 m48; // at 0x48
    f32 m4C; // at 0x4C
    f32 m50; // at 0x50
    f32 m54; // at 0x54
    f32 m58; // at 0x58
    f32 m5C; // at 0x5C
    f32 m60; // at 0x60
    f32 m64; // at 0x64
    f32 m68; // at 0x68
    f32 m6C; // at 0x6C
    f32 m70; // at 0x70
    f32 m74; // at 0x74
    f32 m78; // at 0x78
    f32 m7C; // at 0x7C
    f32 m80; // at 0x80
    f32 m84; // at 0x84
    f32 m88; // at 0x88
    f32 m8C; // at 0x8C
    f32 m90; // at 0x90
    f32 m94; // at 0x94
    f32 m98; // at 0x98
    f32 m9C; // at 0x9C
    f32 mA0; // at 0xA0
    f32 mA4; // at 0xA4
    u8 mB0, mB1, mB2, mB3, mB4, mB5; // at 0xA8
    f32 mC0, mC4, mC8, mCC;          // at 0xB0
    u32 mD0;                        // at 0xC0
};

/**
 * @brief Second copied data of a field
 */
struct Unk802539B8Data2 {
    f32 m00, m04, m08; // at 0x0
    u32 m0C, m10;      // at 0xC
    u8 m14, m15;       // at 0x14
};

/**
 * @brief Copies the field data from another object
 *
 * @param pDst Destination object
 * @param pSrc Source object
 */
extern "C" void fn_802539B8(u8* pDst, u8* pSrc) {
    Unk802539B8Data* pDstData = *(Unk802539B8Data**)(pDst + 8);
    Unk802539B8Data* pSrcData = *(Unk802539B8Data**)(pSrc + 8);
    *pDstData = *pSrcData;
    Unk802539B8Data2* pDstData2 = *(Unk802539B8Data2**)(pDst + 0x7C);
    Unk802539B8Data2* pSrcData2 = *(Unk802539B8Data2**)(pSrc + 0x7C);
    *pDstData2 = *pSrcData2;
    pDst[0xD] = pSrc[0xD];
}

/**
 * @brief Handle with a virtual table
 */
class Unk802536C4Handle {
public:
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
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C(void* pArg);
    virtual void v80(void* pArg);
    virtual void v84();
    virtual void v88();
};

/**
 * @brief Handle whose vtable pointer sits at 0x78
 */
class Unk802536C4Handle84 {
public:
    u8 pad_00[0x78]; // at 0x0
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
    virtual void v48(VEC3* pArg);
};

/**
 * @brief Updates the field visuals and sound
 *
 * @param pObj Object
 */
extern "C" void fn_802536C4(u8* pObj) {
    VEC3 pos;
    VEC3 vec;
    if (pObj[0xD] == 0) {
        return;
    }
    if (pObj[0xC] != 0) {
        fn_801C1794(pObj, pObj + 0x18, *(u32*)(pObj + 8));
        fn_801C1784(pObj);
        fn_801C177C(pObj);
    }
    fn_802534E0(pObj);
    (*(Unk802536C4Handle**)(pObj + 0x6C))->v80(pObj + 0x30);
    (*(Unk802536C4Handle**)(pObj + 0x6C))->v88();
    (*(Unk802536C4Handle**)(pObj + 0x74))->v7C(pObj + 0x60);
    (*(Unk802536C4Handle**)(pObj + 0x74))->v88();
    (*(Unk802536C4Handle**)(pObj + 0x70))->v7C(pObj + 0x60);
    (*(Unk802536C4Handle**)(pObj + 0x70))->v88();
    if (*(void**)(pObj + 0x84) != NULL &&
        *(u8*)(*(u8**)(pObj + 8) + 0xAA) != 0) {
        fn_80253060(&vec, *(u8**)(pObj + 8));
        if (vec.y < lbl_804C3330) {
            f32 mag = fn_80254A5C(*(u8**)(pObj + 8));
            switch (*(s32*)(*(u8**)(pObj + 0x7C) + 0xC)) {
            case 3:
            case 4:
                fn_80273638(*(void**)(pObj + 0x84), 0x1A, mag);
                break;
            case 6:
            case 7:
                fn_80273638(*(void**)(pObj + 0x84), 0x19, mag);
                break;
            }
        }
    }
    fn_80254AD0(&pos, *(u8**)(pObj + 8));
    (*(Unk802536C4Handle84**)(pObj + 0x84))->v48(&pos);
    if (*(s32*)(pObj + 0x90) < 0 && pos.y > lbl_804BDE90) {
        *(u32*)(pObj + 0x90) = 0;
        f32 mag =
            PSVECMag((const Vec*)(*(u8**)(pObj + 8) + 0x6C)) / lbl_804BDE9C;
        if (mag > lbl_804C3324) {
            mag = lbl_804C3324;
        } else if (mag < lbl_804C3328) {
            mag = lbl_804C3328;
        }
        fn_8027357C(*(void**)(pObj + 0x84), 0, 0, mag);
    }
}

/**
 * @brief Builds a random rotation matrix and copies it into two members
 *
 * @param pObj Object
 */
extern "C" void fn_80253BBC(u8* pObj) {
    f32 x = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    f32 y = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    f32 z = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    VEC3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    PSVECNormalize((Vec*)&v, (Vec*)&v);
    f32 angle = fn_801BEB1C(lbl_804C333C);
    f32 mtx[12];
    fn_801BEB18(mtx);
    fn_801BEAF4(mtx, &v, angle);
    f32* dst = (f32*)(*(u8**)(pObj + 8));
    for (s32 i = 0; i < 12; i++) {
        dst[i] = mtx[i];
    }
    for (s32 i = 0; i < 12; i++) {
        dst[i + 12] = mtx[i];
    }
}

/**
 * @brief Registers a shadow model for the field
 *
 * @param pObj Object
 */
extern "C" void fn_80253FBC(u8* pObj) {
    fn_801C1838(pObj, lbl_804BDE68, lbl_804BDE6C, 0, 0, 0);
    u8* pData = *(u8**)(pObj + 4);
    pData[3] = 12;
    pData[4] = 12;
    fn_801C17F8(pObj);
    if (*(Unk80253FBCModel**)(pObj + 0x80) != NULL) {
        (*(Unk80253FBCModel**)(pObj + 0x80))->v1C();
        Unk80253FBCModel* pModel = *(Unk80253FBCModel**)(pObj + 0x80);
        pModel->unk74 = lbl_804C3340;
        AddModel__18RPGrpShadowTextureFP10RPGrpModelf(
            *(void**)(pObj + 0x80), *(void**)(pObj + 4), lbl_804C3324);
    }
}

/**
 * @brief Projects a position onto a direction and stores a scaled cross product
 *
 * @param pObj Object
 * @param scale Scale factor
 * @param pVec Direction vector
 */
extern "C" void fn_802548BC(u8* pObj, f32 scale, VEC3* pVec) {
    VEC3 v;
    VEC3 tmp;
    VEC3 n;
    VEC3 proj;
    VEC3 diff;
    v.x = *(f32*)(pObj + 0x6C);
    v.y = *(f32*)(pObj + 0x70);
    v.z = *(f32*)(pObj + 0x74);
    fn_801BF3E8(&proj, (VEC3*)(pObj + 0x6C), pVec);
    tmp.x = proj.x;
    tmp.y = proj.y;
    tmp.z = proj.z;
    fn_801BF1CC(&diff, &v, &tmp);
    f32 n2, n1, n0;
    f32 d2, d1, d0;
    d0 = diff.x;
    d1 = diff.y;
    d2 = diff.z;
    n0 = pVec->x;
    n1 = pVec->y;
    n2 = pVec->z;
    tmp.x = d0;
    tmp.y = d1;
    tmp.z = d2;
    n.x = n0;
    n.y = n1;
    n.z = n2;
    PSVECNormalize((Vec*)&n, (Vec*)&n);
    PSVECCrossProduct((Vec*)&n, (Vec*)&tmp, (Vec*)(pObj + 0x78));
    *(f32*)(pObj + 0x78) *= scale;
    *(f32*)(pObj + 0x7C) *= scale;
    *(f32*)(pObj + 0x80) *= scale;
}
