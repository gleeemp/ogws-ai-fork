#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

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

// Extern Functions
extern "C" void fn_8027357C(void* pObj, int arg1, int arg2, f32 value);
extern "C" void fn_802736DC(void* pObj, s32 arg, f32 value);
extern "C" f32 fn_80273638(void* pObj, int arg, f32 value);
extern "C" void fn_802534E0(RPBsbField* pObj);
extern "C" void fn_801BEB18(void* pObj);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_801BEAF4(void* pMtx, void* pVec, f32 angle);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3,
                           s32 arg4, s32 arg5);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* pArg, u32 arg2);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_80253DBC(RPBsbField* pObj, int arg);
extern "C" void fn_80254B24(RPBsbFieldData* pObj);
extern "C" void fn_802544BC(RPBsbFieldData* pObj, f32 value);
extern "C" void fn_802549C4(RPBsbFieldData* pObj, f32 frame) DECOMP_DONT_INLINE;
extern "C" void fn_802548BC(RPBsbFieldData* pObj, f32 value,
                            nw4r::math::VEC3* pVec);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);
extern "C" void fn_801BF3E8(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);
extern "C" void fn_801BF088(nw4r::math::QUAT* pOut, nw4r::math::VEC3* pA,
                           nw4r::math::VEC3* pB);
extern "C" void fn_801BEB14(nw4r::math::MTX34* pMtx, nw4r::math::QUAT* pQuat);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_801C18B0(void* pObj, int arg);

/**
 * @brief Copies three floats out of an object
 *
 * @param pOut Destination vector
 * @param pObj Source object
 */
extern "C" void fn_80253060(nw4r::math::VEC3* pOut,
                            RPBsbFieldData* pObj) DECOMP_DONT_INLINE {
    pOut->x = pObj->mUnk6C;
    pOut->y = pObj->mUnk70;
    pOut->z = pObj->mUnk74;
}

/**
 * @brief Stores a pointer member
 *
 * @param pObj Object
 * @param pValue Value
 */
extern "C" void fn_80253BB4(RPBsbField* pObj, s32 value) {
    pObj->mUnk8C = value;
}

/**
 * @brief Resets some members
 *
 * @param pObj Object
 */
extern "C" void fn_80254AAC(RPBsbFieldData* pObj) {
    f32 a = lbl_804C3328;
    f32 b = lbl_804BDE98;
    pObj->mUnkAC = 1;
    pObj->mUnkAD = 1;
    pObj->mUnk60 = a;
    pObj->mUnk64 = b;
    pObj->mUnk68 = a;
}

/**
 * @brief Copies three strided floats out of a matrix
 *
 * @param pOut Destination vector
 * @param pMtx Source matrix
 */
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut,
                            RPBsbFieldData* pData) DECOMP_DONT_INLINE {
    pOut->x = pData->mUnk0C;
    pOut->y = pData->mUnk1C;
    pOut->z = pData->mUnk2C;
}

/**
 * @brief Copies a vector into strided matrix elements
 *
 * @param pMtx Destination matrix
 * @param pIn Source vector
 */
extern "C" void fn_80254AEC(RPBsbFieldData* pData, nw4r::math::VEC3* pIn) {
    f32 z, y, x;
    x = pIn->x;
    y = pIn->y;
    z = pIn->z;
    pData->mUnk0C = x;
    pData->mUnk1C = y;
    pData->mUnk2C = z;
}

/**
 * @brief Copies a matrix into an object member
 *
 * @param pObj Object
 * @param pMtx Source matrix
 */
extern "C" void fn_80253D34(RPBsbField* pObj, f32* pMtx) {
    RPBsbFieldData* pData = pObj->mpData;
    f32 a = pMtx[0];
    f32 b = pMtx[1];
    pData->mUnk6C = a;
    a = pMtx[2];
    pData->mUnk70 = b;
    b = pMtx[3];
    pData->mUnk74 = a;
    a = pMtx[4];
    pData->mUnk78 = b;
    b = pMtx[5];
    pData->mUnk7C = a;
    a = pMtx[6];
    pData->mUnk80 = b;
    b = pMtx[7];
    pData->mUnk84 = a;
    a = pMtx[8];
    pData->mUnk88 = b;
    b = pMtx[9];
    pData->mUnk8C = a;
    a = pMtx[10];
    pData->mUnk90 = b;
    b = pMtx[11];
    pData->mUnk94 = a;
    a = pMtx[12];
    pData->mUnk98 = b;
    b = pMtx[13];
    pData->mUnk9C = a;
    a = pMtx[14];
    pData->mUnkA0 = b;
    b = pMtx[15];
    pData->mUnkA4 = a;
    pData->mUnkBC = b;
}

/**
 * @brief Gets a flag member when an id matches
 *
 * @param pObj Object
 * @param id Id to test
 * @return Flag, or zero when the id does not match
 */
extern "C" u32 fn_80254B08(RPBsbFieldData* pObj, s32 id) {
    if (id == pObj->mUnkC0) {
        return pObj->mUnkA8;
    }
    return 0;
}

extern "C" void fn_802549C4(RPBsbFieldData* pObj, f32 frame) {
    f32 delta = frame;
    pObj->mUnkAC = 0;
    if (pObj->mUnkB0 > 0.0f) {
        f32 timer = pObj->mUnkB0 - frame;
        pObj->mUnkB0 = timer;
        delta = frame * pObj->mUnkB4;
    }
    if (pObj->mUnkA8 == 0) {
        fn_802544BC(pObj, delta);
    }
    f32 limit = lbl_804BDEA0;
    f32 value = pObj->mUnkB8;
    value += delta;
    pObj->mUnkB8 = value;
    if (value > limit) {
        pObj->mUnkB8 = limit;
    }
}
/**
 * @brief Gets a float member
 *
 * @param pObj Object
 * @return Member value
 */
extern "C" f32 fn_80254D38(RPBsbFieldSoundActor* pObj) {
    return pObj->mVolume.getValue();
}

/**
 * @brief Gets a normalized magnitude of a vector member, clamped to [0, 1]
 *
 * @param pObj Object
 * @return Clamped magnitude
 */
extern "C" f32 fn_80254A5C(RPBsbFieldData* pObj) {
    f32 mag = PSVECMag((const Vec*)&pObj->mUnk6C) / lbl_804BDE9C;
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
extern "C" void fn_80253400(RPBsbField* pObj) {
    f32 mag = PSVECMag((const Vec*)&pObj->mpData->mUnk6C) / lbl_804BDE9C;
    if (mag > lbl_804C3324) {
        mag = lbl_804C3324;
    } else if (mag < lbl_804C3328) {
        mag = lbl_804C3328;
    }
    fn_8027357C(pObj->mpSound84, 0x11, 0, mag);
}

/**
 * @brief Applies a clamped vector magnitude to a member
 *
 * @param pObj Object
 */
extern "C" void fn_80253470(RPBsbField* pObj) {
    f32 mag = PSVECMag((const Vec*)&pObj->mpData->mUnk6C) / lbl_804BDE9C;
    if (mag > lbl_804C3324) {
        mag = lbl_804C3324;
    } else if (mag < lbl_804C3328) {
        mag = lbl_804C3328;
    }
    fn_8027357C(pObj->mpSound84, 0x10, 0, mag);
}

/**
 * @brief Applies a clamped vector magnitude to an audio handle
 *
 * @param pObj Object
 */
extern "C" void fn_8025326C(RPBsbField* pObj) {
    if (pObj->mpSound84 != NULL) {
        s32 value = pObj->mpData2->mUnk0C;
        f32 mag = PSVECMag((const Vec*)&pObj->mpData->mUnk6C) / lbl_804BDE9C;
        if (mag > lbl_804C3324) {
            mag = lbl_804C3324;
        } else if (mag < lbl_804C3328) {
            mag = lbl_804C3328;
        }
        fn_802736DC(pObj->mpSound84, value, mag);
    }
}

/**
 * @brief Draws the shadow of a field
 *
 * @param pObj Object
 */
extern "C" void fn_8025307C(RPBsbField* pObj) {
    if (pObj->mUnk0D == 0) {
        return;
    }
    if (pObj->mpData->mUnkA8 != 0) {
        return;
    }
    RPUtlShadowDrawer drawer;
    drawer.unk30 = 2;
    f32* pSrc = lbl_804A6460;
    f32* pDst = drawer.mLocalMtx.a;
    for (s32 i = 0; i < 12; i++) {
        pDst[i] = pSrc[i];
    }
    nw4r::math::VEC3 vec;
    fn_80254AD0(&vec, pObj->mpData);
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
extern "C" void fn_802532F4(RPBsbField* pObj, s32 arg) {
    if (pObj->mpEffect6C == NULL) {
        return;
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pObj->mpData);
    pos.y -= pObj->mUnk14;
    switch (arg) {
    case 1:
    case 2:
    case 3:
    case 4: {
        RPSysEffect effect(lbl_8038C908 + 0x22, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    case 6:
    case 7: {
        RPSysEffect effect(lbl_8038C908 + 0x34, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    }
}

/**
 * @brief Releases two handles once
 *
 * @param pObj Object
 */
extern "C" void fn_80253EB4(RPBsbField* pObj) {
    if (pObj->mUnk0D != 0) {
        return;
    }
    pObj->mUnk0D = 1;
    RPSysEffect* pEffect = pObj->mpEffect70;
    if (pEffect != NULL) {
        pEffect->create();
    }
    pEffect = pObj->mpEffect74;
    if (pEffect != NULL) {
        pEffect->create();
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

/**
 * @brief Updates the field timer and handles
 *
 * @param pObj Object
 * @param frame Frame delta
 */
extern "C" void fn_802538F0(RPBsbField* pObj, f32 frame) {
    if (pObj->mUnk0D != 0) {
        fn_802549C4(pObj->mpData, frame);
    }
    f32 timer = pObj->mUnk78;
    f32 zero = lbl_804C3328;
    if (timer >= zero) {
        timer -= frame;
        pObj->mUnk78 = timer;
        if (timer < zero) {
            pObj->mUnk78 = lbl_804C332C;
            if (pObj->mpEffect74 != NULL) {
                pObj->mpEffect74->forceKill();
            }
            if (pObj->mpEffect6C != NULL) {
                pObj->mpEffect6C->forceKill();
            }
            pObj->mpEffect70->forceKill();
        }
    }
}

/**
 * @brief Releases the handles of the field
 *
 * @param pObj Object
 * @param flag Whether to destroy instead of detach
 */
extern "C" void fn_80253DBC(RPBsbField* pObj, int flag) {
    if (pObj->mUnk0D != 0) {
        pObj->mUnk0D = 0;
        if (pObj->mpEffect70 != NULL) {
            if (flag != 0) {
                pObj->mpEffect70->forceKill();
            } else {
                pObj->mpEffect70->fade();
            }
        }
        if (pObj->mpEffect74 != NULL) {
            if (flag != 0) {
                pObj->mpEffect74->forceKill();
            } else {
                pObj->mpEffect74->fade();
            }
        }
        if (pObj->mpEffect6C != NULL) {
            if (flag != 0) {
                pObj->mpEffect6C->forceKill();
            } else {
                pObj->mpEffect6C->fade();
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
extern "C" void fn_802531C8(RPBsbField* pObj, int flag) {
    if (flag != 0) {
        if (pObj->mpEffect74 != NULL) {
            pObj->mpEffect74->create();
        }
        if (pObj->mpEffect6C != NULL) {
            pObj->mpEffect6C->create();
        }
    } else {
        if (pObj->mpEffect74 != NULL) {
            pObj->mpEffect74->forceKill();
        }
        if (pObj->mpEffect6C != NULL) {
            pObj->mpEffect6C->forceKill();
        }
    }
}

/**
 * @brief Resets the field state
 *
 * @param pObj Object
 */
extern "C" void fn_80253F2C(RPBsbField* pObj) {
    fn_80253DBC(pObj, 0);
    fn_80254B24(pObj->mpData);
    if (pObj->mpEffect74 != NULL) {
        pObj->mpEffect74->forceKill();
    }
    if (pObj->mpEffect6C != NULL) {
        pObj->mpEffect6C->forceKill();
    }
    pObj->mUnk78 = lbl_804C332C;
    pObj->mUnk0C = 1;
    pObj->mUnk0E = 0;
    pObj->mUnk90 = (s32)-1;
}


/**
 * @brief Initializes the field members
 *
 * @param pObj Object
 */
extern "C" void fn_80254B24(RPBsbFieldData* pObj) {
    fn_801BEB18(pObj);
    f32 end;
    f32 zero = lbl_804C3328;
    f32 mid = lbl_804BDE94;
    end = lbl_804C332C;
    s32 neg = (s32)-1;
    pObj->mUnk60 = zero;
    pObj->mUnk64 = mid;
    pObj->mUnk68 = zero;
    pObj->mUnk74 = zero;
    pObj->mUnk70 = zero;
    pObj->mUnk6C = zero;
    pObj->mUnk80 = zero;
    pObj->mUnk7C = zero;
    pObj->mUnk78 = zero;
    pObj->mUnk8C = zero;
    pObj->mUnk88 = zero;
    pObj->mUnk84 = zero;
    pObj->mUnk98 = zero;
    pObj->mUnk94 = zero;
    pObj->mUnk90 = zero;
    pObj->mUnkA4 = zero;
    pObj->mUnkA0 = zero;
    pObj->mUnk9C = zero;
    pObj->mUnkAA = 0;
    pObj->mUnkAB = 0;
    pObj->mUnkAC = 0;
    pObj->mUnkAD = 0;
    pObj->mUnkA8 = 0;
    pObj->mUnkA9 = 0;
    pObj->mUnkB8 = zero;
    pObj->mUnkBC = end;
    pObj->mUnkB0 = zero;
    pObj->mUnkB4 = zero;
    pObj->mUnkC0 = neg;
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_80254BD8(RPBsbFieldSoundActor* pObj) {
    if (pObj->mVolume.update()) {
        for (s32 i = 0; i < pObj->mHandleCount; i++) {
            if (pObj->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(
                    &pObj->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume.getValue());
            }
        }
    }
}

/**
 * @brief Applies the object volume to all of its sound handles
 *
 * @param pObj Object
 */
extern "C" void fn_80254C88(RPBsbFieldSoundActor* pObj) {
    if (pObj->mVolume.update()) {
        for (s32 i = 0; i < pObj->mHandleCount; i++) {
            if (pObj->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seqHandle(
                    &pObj->mSoundHandles[i]);

                seqHandle.SetTrackVolume(0xFFFF, pObj->mVolume.getValue());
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
extern "C" void fn_80254D40(RPBsbFieldSoundActor* pObj, f32 value, u32 frame) {
    pObj->mVolume.moveValue(value, frame);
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
 * @brief Forwards an argument to every attached handle
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_80254D48(RPBsbFieldSoundActor* pObj, void* pArg) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop((s32)pArg);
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
extern "C" void fn_80254DD0(RPBsbFieldSoundActor* pObj, const char* pLabel,
                            void* pArg) {
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pLabel);
    if (id == (u32)-1) {
        return;
    }
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
            if (pSound != NULL) {
                pSound->Stop((s32)pArg);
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
extern "C" void fn_80254E80(RPBsbFieldSoundActor* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
            if (pSound != NULL) {
                pSound->Stop((s32)pArg);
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
extern "C" void fn_80254F10(RPBsbFieldSoundActor* pObj, u32 id, void* pArg) {
    for (s32 i = 0; i < pObj->mHandleCount; i++) {
        nw4r::snd::detail::BasicSound* pSound =
            pObj->mSoundHandles[i].detail_GetAttachedSound();
        if (pSound != NULL && (pSound ? pSound->GetId() : (u32)-1) == id) {
            if (pSound != NULL) {
                pSound->Stop((s32)pArg);
            }
        }
    }
}

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" u8 lbl_803C4038[];
extern "C" u8 lbl_803C404C[];
extern "C" const f32 lbl_804C3354;
/**
 * @brief Stops the sound at an index and prepares a new one
 *
 * @param p Object holding the sound list
 * @param id Sound id
 * @param index Sound handle index
 * @return The sound handle entry, or NULL
 */
extern "C" nw4r::snd::SoundHandle*
fn_80254FA0(RPBsbFieldSoundActor* p, u32 id, s32 index) {
    RPSndAudioMgr* pMgr;

    if (p->mIsSilenced) {
        return NULL;
    }
    if (index >= p->mHandleCount) {
        system_halt((char*)lbl_803C404C, 0x9F, (char*)lbl_803C4038);
    }

    nw4r::snd::SoundHandle* pHandle;
    if (index < p->mHandleCount) {
        pHandle = &p->mSoundHandles[index];
        nw4r::snd::detail::BasicSound* pSound =
            pHandle->detail_GetAttachedSound();
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->Stop(0);
            }
        }
    } else {
        pHandle = NULL;
    }

    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(pHandle, id);

        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, p->mRemoteFlag, fA, fC, fB);
        }

        return pHandle;
    }
    return NULL;
}

/**
 * @brief Finds the first free sound list slot
 *
 * @param p Object holding the item list
 * @return The free slot, or NULL
 */
static inline nw4r::snd::SoundHandle*
RPBsbFieldFindFree(RPBsbFieldSoundActor* p) {
    for (s32 i = 0; i < p->mHandleCount; i++) {
        if (!p->mSoundHandles[i].IsAttachedSound()) {
            return &p->mSoundHandles[i];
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
extern "C" nw4r::snd::SoundHandle*
fn_802551A8(RPBsbFieldSoundActor* p, u32 id) {
    RPSndAudioMgr* pMgr;

    if (p->mIsSilenced) {
        return NULL;
    }

    nw4r::snd::SoundHandle* pHandle = RPBsbFieldFindFree(p);
    if (pHandle != NULL) {
        RPSndUtility::getPlayer()->PrepareSound(pHandle, id);

        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterVolume();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetVolume(value, 0);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C3324 * p->getOuterPitch();
            nw4r::snd::detail::BasicSound* pSound =
                pHandle->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->SetPitch(value);
            }
        }

        pMgr = RPSndAudioMgr::instance();
        u32 param = pMgr->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            RPSndSpeakerMgr::instance()->setRemoteSend(
                pHandle, p->mRemoteFlag, fA, fC, fB);
        }

        return pHandle;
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
static inline nw4r::snd::SoundHandle*
RPBsbFieldFindById(RPBsbFieldSoundActor* p, u32 id) {
    for (s32 i = 0; i < p->mHandleCount; i++) {
        if (p->mSoundHandles[i].detail_GetAttachedSound() != NULL &&
            (p->mSoundHandles[i].detail_GetAttachedSound()
                 ? p->mSoundHandles[i].detail_GetAttachedSound()->GetId()
                 : (u32)-1) == id) {
            return &p->mSoundHandles[i];
        }
    }
    return NULL;
}

/**
 * @brief Holds a sound by label and sends its remote parameters
 *
 * @param p Object holding the sound list
 * @param pLabel Label string
 * @param playerFlag Player flag for the remote send
 * @return The sound handle entry, or NULL
 */
extern "C" nw4r::snd::SoundHandle*
fn_80255384(void* pObj, const char* pLabel, u32 playerFlag) {
    RPBsbFieldSoundActor* p = (RPBsbFieldSoundActor*)pObj;
    const char* pStr = pLabel;
    void* pMgr;
    nw4r::snd::SoundHandle* pHandle;
    u32 id = RPSndUtility::getPlayer()
                 ->GetSoundArchive()
                 .ConvertLabelStringToSoundId(pStr);
    if (id != (u32)-1) {
        pHandle = RPBsbFieldFindById(p, id);
        if (pHandle == NULL) {
            if (p->mIsSilenced) {
                return NULL;
            }
            pHandle = RPBsbFieldFindFree(p);
        }

        if (pHandle != NULL) {
            RPSndUtility::getPlayer()->HoldSound(pHandle, id);

            u32 holderId = RPSndUtility::getPlayer()
                               ->GetSoundArchive()
                               .ConvertLabelStringToSoundId(pStr);
            u32 param = 0;
            if (holderId != (u32)-1) {
                pMgr = RPSndAudioMgr::instance();
                param = ((RPSndAudioMgr*)pMgr)->getUserParam(
                    RPSndUtility::getPlayer()->GetSoundArchive(), holderId);
            }

            if ((param & 0xFFFF0000) != 0) {
                f32 fA = (f32)((param >> 16) & 0x7F) / lbl_804C3354;
                f32 fB = (f32)((param >> 8) & 0x7F) / lbl_804C3354;
                f32 fC = (f32)(param >> 24) / lbl_804C3354;
                RPSndSpeakerMgr::instance()->setRemoteSend(
                    pHandle, playerFlag, fA, fC, fB);
            }

            return pHandle;
        }
    }
    return NULL;
}

/**
 * @brief Copies the field data from another object
 *
 * @param pDst Destination object
 * @param pSrc Source object
 */
extern "C" void fn_802539B8(RPBsbField* pDst, RPBsbField* pSrc) {
    RPBsbFieldData* pDstData = pDst->mpData;
    RPBsbFieldData* pSrcData = pSrc->mpData;
    *pDstData = *pSrcData;
    RPBsbFieldData2* pDstData2 = pDst->mpData2;
    RPBsbFieldData2* pSrcData2 = pSrc->mpData2;
    *pDstData2 = *pSrcData2;
    pDst->mUnk0D = pSrc->mUnk0D;
}

/**
 * @brief Updates the field visuals and sound
 *
 * @param pObj Object
 */
extern "C" void fn_802536C4(RPBsbField* pObj) {
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 vec;
    if (pObj->mUnk0D == 0) {
        return;
    }
    if (pObj->mUnk0C != 0) {
        fn_801C1794(pObj, &pObj->mUnk18, (u32)pObj->mpData);
        fn_801C1784(pObj);
        fn_801C177C(pObj);
    }
    fn_802534E0(pObj);
    pObj->mpEffect6C->setMtx(pObj->mUnk30);
    pObj->mpEffect6C->update();
    pObj->mpEffect74->setPos(pObj->mUnk60);
    pObj->mpEffect74->update();
    pObj->mpEffect70->setPos(pObj->mUnk60);
    pObj->mpEffect70->update();
    if (pObj->mpSound84 != NULL && pObj->mpData->mUnkAA != 0) {
        fn_80253060(&vec, pObj->mpData);
        if (vec.y < lbl_804C3330) {
            f32 mag = fn_80254A5C(pObj->mpData);
            switch (pObj->mpData2->mUnk0C) {
            case 3:
            case 4:
                fn_80273638(pObj->mpSound84, 0x1A, mag);
                break;
            case 6:
            case 7:
                fn_80273638(pObj->mpSound84, 0x19, mag);
                break;
            }
        }
    }
    fn_80254AD0(&pos, pObj->mpData);
    pObj->mpSound84->unk48(&pos);
    if (pObj->mUnk90 < 0 && pos.y > lbl_804BDE90) {
        pObj->mUnk90 = 0;
        f32 mag = PSVECMag((const Vec*)&pObj->mpData->mUnk6C) / lbl_804BDE9C;
        if (mag > lbl_804C3324) {
            mag = lbl_804C3324;
        } else if (mag < lbl_804C3328) {
            mag = lbl_804C3328;
        }
        fn_8027357C(pObj->mpSound84, 0, 0, mag);
    }
}

/**
 * @brief Builds a random rotation matrix and copies it into two members
 *
 * @param pObj Object
 */
extern "C" void fn_80253BBC(RPBsbField* pObj) {
    f32 x = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    f32 y = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    f32 z = fn_801BEB1C(lbl_804C3338) - lbl_804C3320;
    nw4r::math::VEC3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    PSVECNormalize((Vec*)&v, (Vec*)&v);
    f32 angle = fn_801BEB1C(lbl_804C333C);
    f32 mtx[12];
    fn_801BEB18(mtx);
    fn_801BEAF4(mtx, &v, angle);
    f32* dst = (f32*)pObj->mpData;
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
extern "C" void fn_80253FBC(RPBsbField* pObj) {
    fn_801C1838(pObj, lbl_804BDE68, lbl_804BDE6C, 0, 0, 0);
    // TODO(fork): R4 kept for RPGrpModel's protected bytes at 0x3/0x4,
    // which have no public member spelling in RPGrpModel.h.
    u8* pData = (u8*)pObj->mpModel;
    pData[3] = 12;
    pData[4] = 12;
    fn_801C17F8(pObj);
    if (pObj->mpShadowTexture != NULL) {
        pObj->mpShadowTexture->ResetList();
        pObj->mpShadowTexture->mUnk74 = lbl_804C3340;
        pObj->mpShadowTexture->AddModel(pObj->mpModel, lbl_804C3324);
    }
}

/**
 * @brief Projects a position onto a direction and stores a scaled cross product
 *
 * @param pObj Object
 * @param scale Scale factor
 * @param pVec Direction vector
 */
extern "C" void fn_802548BC(RPBsbFieldData* pObj, f32 scale,
                            nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC3 n;
    nw4r::math::VEC3 proj;
    nw4r::math::VEC3 diff;
    v.x = pObj->mUnk6C;
    v.y = pObj->mUnk70;
    v.z = pObj->mUnk74;
    fn_801BF3E8(&proj, (nw4r::math::VEC3*)&pObj->mUnk6C, pVec);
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
    PSVECCrossProduct((Vec*)&n, (Vec*)&tmp, (Vec*)&pObj->mUnk78);
    pObj->mUnk78 *= scale;
    pObj->mUnk7C *= scale;
    pObj->mUnk80 *= scale;
}
