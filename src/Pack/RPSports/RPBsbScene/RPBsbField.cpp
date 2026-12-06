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
extern "C" f32 lbl_804C3324;
extern "C" f32 lbl_804C3328;
extern "C" f32 lbl_804C332C;
extern "C" f32 lbl_804BDE94;
extern "C" f32 lbl_804C32B8;
extern "C" f32 lbl_804C3318;
extern "C" f32 lbl_804C3334;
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
extern "C" void fn_801BEB18(void* pObj);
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
extern "C" void __dl__FPv(void* pMem);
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
            __dl__FPv(pObj);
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
