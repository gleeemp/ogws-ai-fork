#include <types.h>

#include <string.h>

#include <nw4r/math.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGol_802B4F2C.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPUtility/RPUtlMapData.h>

#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>

// Declarations of functions defined in other units
extern "C" void fn_802ADB7C(void* pObj);
extern "C" void fn_802ADBA0(void* pObj);
extern "C" void fn_802AE064(void* pObj);
extern "C" void fn_802B8568(void* pObj);
extern "C" void fn_802B8728(void* pObj);
extern "C" void fn_802B8D98(void* pObj);
extern "C" void fn_802B6BD0(void* pObj, void* p5, void* p6);
extern "C" void* fn_802B6F24(void* pObj);
extern "C" void fn_802C6E28(void* pObj);
extern "C" void fn_802A37C8(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" void fn_802A3758(const nw4r::math::VEC2* pIn, Vec* pOut, f32 rad);
extern "C" s32 fn_8029D0E0();
extern "C" s32 fn_8029CB14();
extern "C" void fn_802AE07C(void* pObj);
extern "C" void fn_80290DB0(RPGolFieldManager* pObj);
extern "C" BOOL fn_8029D970();
extern "C" void fn_802AE33C(void* pObj);
extern "C" void fn_802ADD2C(void* pObj, void* pArg, f32 f);
extern "C" void fn_80296C7C(void* pObj, void* pArg);
extern "C" BOOL fn_8028ED9C();
extern "C" s32 fn_8029653C(void* pObj, void* a, void* b, void* c, f32 f);
extern "C" void* fn_80296238(void* pObj);
extern "C" BOOL fn_802B6C40(void* pObj, void* a, void* b, void* c, void* d, void* e, f32 f);
extern "C" void fn_802C6E84(void* pObj, const Vec* pVec, const Mtx mtx);
extern "C" void* fn_802A0CA8(void* pObj);
extern "C" BOOL fn_80294590(void* pObj);
extern "C" BOOL fn_802B5194(void* pObj);
extern "C" RPGolCameraB4F2C* fn_8028ED90();
extern "C" BOOL fn_8028ED30(void* pObj);
extern "C" BOOL fn_8028EAFC();
extern "C" void fn_802AE234(void* pObj);
extern "C" void fn_80296244(void* pObj);
extern "C" void fn_80294390(void* pObj);
extern "C" void fn_80294184(void* pObj);
extern "C" BOOL fn_8029256C(RPGolFieldManager* pObj);
extern "C" void fn_8029D960(RPGolConfig* pObj, s32 idx, s32 value);

//! Global pointers
RPGolFieldManager* lbl_804BF868;
f32 lbl_804BF86C;
extern RPGolConfig* lbl_804BF8C4;
extern RPGolField948* lbl_804BF948;
extern RPGolField8D0* lbl_804BF8D0;
extern RPGolDrawManager* lbl_804BF870;
extern u8* lbl_804BF860;

//! Small-data constants
const f32 lbl_8038E2B0[3] = {45.0f, 45.0f, 45.0f};
extern u8 lbl_804C3ED8;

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
    pObj->mpSun->DrawDone();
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
extern "C" s32 fn_80290FA0(RPGolFieldManager* pObj) {
    return pObj->mpUnk68->mUnk10;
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
 * @brief Updates the field manager's state
 */
extern "C" void fn_8029126C(RPGolFieldManager* pObj) {
    if (!fn_8029256C(pObj)) {
        return;
    }
}

extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const Vec* pFrom,
                            const Vec* pTo);
extern "C" void* fn_80292294(RPGolFieldManager* pObj);
extern "C" void fn_80295520(const void* pMtx, const void* pVec, Mtx mOut);
extern u32 lbl_804BE818;
extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec);

/**
 * @brief Sets up the light matrix of the two shadow materials
 */
// TODO(fork): 99.49% layout/types: splitting GetMaterial into explicit
// GetMaterialIndex + mppMaterials[idx] lifted the match from 99.30% to 99.49%.
// What remains: the 0.0f constant loads into f3 where retail uses f2 (float
// register allocation); the two Mtx locals still pack to r1+0x68/r1+0x38 in
// every declaration order (twelve tried), where retail has lightMtx at r1+0x10.
extern "C" void fn_802914E4(RPGolFieldManager* pObj) {
    if (fn_8029D970()) {
        RPGrpModel* pModelA = pObj->mpUnk70->mpModel;
        u16 idxA = pModelA->GetMaterialIndex((const char*)lbl_804BE818);
        RPGrpModelMaterial* pMatA = pModelA->mppMaterials[idxA];
        RPGrpModel* pModelB = pObj->mpUnk74->mpModel;
        u16 idxB = pModelB->GetMaterialIndex((const char*)lbl_804BE818);
        RPGrpModelMaterial* pMatB = pModelB->mppMaterials[idxB];

        Mtx mtx;
        f32 t = lbl_804BF86C;
        nw4r::math::VEC2 dir;
        Mtx lightMtx;
        Vec cross;
        Vec v1;
        Vec v2;
        C_MTXLightOrtho(mtx, t, -t, t, -t, 1.0f, 1.0f,
                        0.75f, 0.75f);

        fn_802A39BC(&dir, (const Vec*)((u8*)lbl_804BF8D0->mpUnk334 + 0x54),
                    (const Vec*)fn_80292294(pObj));
        if (fn_802A38E0(&dir) == 0.0f) {
            return;
        }

        v1.x = dir.x;
        v1.y = 0.0f;
        v1.z = dir.y;
        v2.x = 0.0f;
        v2.y = 1.0f;
        v2.z = 0.0f;
        PSVECCrossProduct(&v1, &v2, &cross);

        fn_80295520(&cross, (const Vec*)fn_80292294(pObj), lightMtx);
        PSMTXConcat(mtx, lightMtx, *pMatA->mpEffectMtx[0]);
        PSMTXConcat(mtx, lightMtx, *pMatB->mpEffectMtx[0]);
        pMatA->SetSyncFlags(0x200);
        pMatB->SetSyncFlags(0x200);
    }
}

/**
 * @brief Tail call into the common render helper
 */
extern "C" void fn_80291690(void* pObj) {
    fn_802914E4((RPGolFieldManager*)pObj);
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
    lbl_804BF86C = 18.288f;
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
    RPGolMapObjTee* pSub = pObj->mpSelectedTee;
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
 * @brief Tests whether the field is in a paused mode
 */
static inline BOOL IsPausedMode() {
    RPGolConfig* pConfig = lbl_804BF8C4;
    BOOL flag = FALSE;
    if (pConfig->field_94 == 5 || pConfig->field_94 == 8) {
        flag = TRUE;
    }
    return flag;
}

/**
 * @brief Tests whether the mode is one of the two special ones (4 or 7)
 */
static inline BOOL IsSpecialMode() {
    RPGolConfig* pConfig = lbl_804BF8C4;
    BOOL flag = FALSE;
    if (pConfig->field_94 == 4 || pConfig->field_94 == 7) {
        flag = TRUE;
    }
    return flag;
}

extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_8029661C(void* pObj);
extern "C" void fn_80296EA8(void* pObj);
extern "C" void fn_802B701C(void* pObj, BOOL flag);
extern "C" void fn_802C6E70(void* pObj);
extern "C" void fn_802AE148(void* pObj);
extern "C" void fn_802B7690(void* pObj);
extern "C" void fn_802B888C(void* pObj);

/**
 * @brief Releases the field manager's resources
 */
// TODO(fork): 99.62% registers: the paused flag's register is swapped with the
// lbl_804BF8C4 base inside IsPausedMode(); the rest of the body matches.
extern "C" void fn_802922F8(RPGolFieldManager* pObj) {
    s32 mode = lbl_804BF8C4->field_B4;

    fn_802902CC(pObj->mpUnk70);
    if (!fn_8029256C(pObj)) {
        fn_802902CC(pObj->mpUnk74);
        if (pObj->mpUnk78 != NULL) {
            fn_802902CC(pObj->mpUnk78);
        }
    }
    if (pObj->mpUnk2C != NULL) {
        fn_802902CC(pObj->mpUnk2C);
    }
    if (mode != 6 && pObj->mpUnk38 != NULL) {
        fn_802902CC(pObj->mpUnk38);
    }
    if (mode != 4 && mode != 6) {
        for (s32 i = 0; i < pObj->mUnk1C; i++) {
            fn_8029661C(&pObj->mpTrees[i]);
        }
        for (s32 i = 0; i < pObj->mUnk24; i++) {
            fn_80296EA8(&pObj->mpWaterTrees[i]);
        }
    }
    if (IsPausedMode()) {
        for (s32 i = 0; i < pObj->mUnk30; i++) {
            fn_802B701C(&pObj->mpMatos[i], fn_8029256C(pObj));
        }
        for (s32 i = 0; i < 10; i++) {
            fn_802C6E70(&pObj->mpMatoPins[i]);
        }
    }
    if (!IsPausedMode()) {
        fn_802AE148(pObj->mpSelectedPin);
    }
    fn_802B7690(pObj->mpUnk54);

    BOOL flag;
    if (fn_80294590(lbl_804BF870) != 0) {
        flag = TRUE;
    } else if (fn_8028ED30(lbl_804BF860) != 0) {
        flag = TRUE;
    } else if (fn_8028EAFC() != 0) {
        flag = TRUE;
    } else {
        BOOL nonzero = 0.0f != lbl_804BF8D0->mpUnk334->mUnk74;
        if (nonzero) {
            flag = TRUE;
        } else {
            flag = !pObj->mUnk6C;
        }
    }
    if (!flag) {
        fn_802B888C(pObj->mpUnk68);
    }

    if (pObj->mUnk10 > 0) {
        pObj->mUnk10 -= 1;
    } else {
        pObj->mpShadows[1]->SHORT_0x70 &= ~0x10;
    }
}

/**
 * @brief Returns the current 0x54-sized map entry's field at 0x4C
 */
extern "C" void* fn_80290F78() {
    s32 index = lbl_804BF8C4->field_1144;
    return lbl_804BF868->mpTees[index].mpUnk4C;
}

/**
 * @brief Returns the sub-object's field at 0x48 when idle
 */
extern "C" void* fn_802922C8(RPGolFieldManager* pObj) {
    RPGolMapObjTee* pSub = pObj->mpSelectedTee;
    if (pSub->mUnk50 == 0) {
        return pSub->mpUnk48 + 6;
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
    RPGolMapObjMato* pEntry = &pObj->mpMatos[indexB];
    if (pEntry->mModelNum == 2) {
        Mtx* pMtx = (Mtx*)&pEntry->mMtx;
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
    lbl_804BF868 = new RPGolFieldManager();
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
 * @brief Adds a model to the shadow texture at the given index
 */
extern "C" void fn_80291720(s32 index, RPGrpModel* pModel, BOOL useMaterial) {
    if (fn_8029D970()) {
        RPGrpShadowTexture* pShadow = lbl_804BF868->mpShadows[index];
        if (useMaterial) {
            pShadow->AddModelUseMaterial(pModel, 1.0f);
        } else {
            pShadow->AddModel(pModel, 1.0f);
        }
    }
}

/**
 * @brief Handles the selected pin unless the scene is paused or finished
 */
extern "C" void fn_802917A0(RPGolFieldManager* pObj) {
    if (!IsPausedMode()) {
        fn_802AE07C(pObj->mpSelectedPin);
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
        pObj->mUnk80 = 0.0f;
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
 * @brief Toggles the sub-object's flag and updates it
 */
// TODO(fork): 99.29% registers: the special-state flag lands in r4 where retail
// keeps it in r3, and the lbl_804BF8C4 base the other way round
extern "C" void fn_80292F18(RPGolFieldManager* pObj) {
    if (fn_8028ED9C() != 0 || IsSpecialMode()) {
        pObj->mpSun->GetNode(0)->mEnable = false;
    } else {
        pObj->mpSun->GetNode(0)->mEnable = true;
    }
    pObj->mpSun->Calc(pObj->mUnk5C);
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
    f32 minDist = 3.4028235e+38f;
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

// TODO(fork): 99.89% registers: retail forms the address of dir before the
// address of v2 for the call; nine spellings and the permuter give ours.
/**
 * @brief Updates the light vectors and the light angle of the field
 *
 * @param pObj Object holding the lights and the result vector
 */
extern "C" void fn_80290DB0(RPGolFieldManager* pObj) {
    EGG::LightObject* pLight = RPGrpModelManager::GetCurrent()
                                   ->GetModelScene(0)
                                   ->mpLightManager->GetLightSet(0);
    nw4r::math::VEC2 v2;
    nw4r::math::VEC3 dir = pLight->GetDir();
    fn_802A37C8(&v2, dir);

    for (s32 i = 0; i < 3; i++) {
        f32 f = -lbl_8038E2B0[i];
        if (0.0f != f) {
            Vec v;
            fn_802A3758(&v2, &v, 0.017453292f * f);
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

    pObj->mUnk5C.x = 0.0f;
    u8* p38 = (u8*)pObj->mpUnk38;
    pObj->mUnk5C.y = 0.0f;
    f32 a = 3000.0f;
    pObj->mUnk5C.z = 0.0f;
    f32 b = 1500.0f;
    s32 cfg = lbl_804BF8C4->field_98;
    if (cfg == 8) {
        a = 2500.0f;
        b = 1050.0f;
    }
    if (cfg == 9) {
        a = 1000.0f;
        b = 2000.0f;
    }
    a = -a;

    a = a * (*(f32*)(p38 + 0x3C));
    pObj->mUnk5C.x = v2.x * a + pObj->mUnk5C.x;
    pObj->mUnk5C.z = v2.y * a + pObj->mUnk5C.z;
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
// TODO(fork): registers: only the mProj/rows/mLght stack slots differ; retail
// puts mLight below rows while the VEC3 initializer that fuses the rows loads
// into lwzu has to follow the C_MTXLightOrtho call.
extern "C" void fn_802937C8(RPGolFieldManager* pObj) {
    s32 entry = lbl_804BF8C4->field_144[lbl_804BF8C4->field_BC]
                                    [lbl_804BF8C4->field_C0];
    pObj->mpSelectedTee = &pObj->mpTees[entry];
    pObj->mpSelectedTee->mUnk50 = lbl_804BF8C4->field_944[lbl_804BF8C4->field_BC]
                                   [lbl_804BF8C4->field_C0];
    RPGolMapObjPin* pPin =
        &pObj->mpPins[lbl_804BF8C4->field_C4[lbl_804BF8C4->field_BC]];
    pObj->mpSelectedPin = pPin;

    fn_802B7670((u8*)pObj->mpUnk54, pPin->mpUnk4C);
    if (fn_8029D970()) {
        RPGrpModelMaterial* pMat =
            pObj->mpUnk70->mpModel->GetMaterial((const char*)lbl_804BE818);

        f32 f = 32.5f * fn_802B7450() / 1.5f;
        Mtx mProj;
        Mtx mLight;
        C_MTXLightOrtho(mLight, f, -f, f, -f, 1.0f, 1.0f,
                        0.05f, 0.95f);

        nw4r::math::VEC3 rows[3] = {*(nw4r::math::VEC3*)&lbl_804A89E4,
                                   *(nw4r::math::VEC3*)&lbl_804A89B4,
                                   *(nw4r::math::VEC3*)&lbl_804A89CC};

        fn_80295520(rows, pObj->mpUnk54->mpUnk4C, mProj);
        PSMTXConcat(mLight, mProj, *pMat->mpEffectMtx[2]);
        pMat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_EffectMtx);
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

/**
 * @brief Writes the three colour bytes into the material's texture
 */
static inline void SetEntryColor(u8* pMat, const s32* c) {
    Unk802937C8* pSub = *(Unk802937C8**)(pMat + 4);
    u16 index = pSub->v23(lbl_804BE818);
    u8** ppTable = *(u8***)((u8*)pSub + 0x30);
    u8* pTex = ppTable[index];
    pTex[0x28] = c[0];
    pTex[0x29] = c[1];
    pTex[0x2A] = c[2];
    pTex[0x2B] = 0xFF;
    *(u32*)pTex |= 0x10;
}

/**
 * @brief Updates the field entry colors and the field state
 *
 * @param pObj Object
 */
// TODO(fork): 98.95% registers: the two material blocks are one inline helper;
// what is left is the counter, offset and material registers of the three loops.
extern "C" void fn_80292C7C(void* pObj) {
    u8* p = (u8*)pObj;

    fn_80290580(*(void**)(p + 0x70));
    if (*(void**)(p + 0x38) != NULL) {
        fn_80290580(*(void**)(p + 0x38));
    }
    if (fn_8029D970()) {
        if (*(u8*)(p + 0x7C) != 0) {
            f32 v = *(f32*)(p + 0x80) + lbl_804C3F24;
            *(f32*)(p + 0x80) = (v > 1.0f) ? 1.0f : v;
        } else {
            f32 v = *(f32*)(p + 0x80) - lbl_804C3F24;
            *(f32*)(p + 0x80) = (v < 0.0f) ? 0.0f : v;
        }

        const f32 k = 255.0f;
        f32 scale = *(f32*)(p + 0x80);
        s32 c[3];
        for (s32 i = 0; i < 3; i++) {
            c[i] = (s32)(((f32)*((u8*)&lbl_804C3EDC + i) - k) * scale + k);
        }

        SetEntryColor(*(u8**)(p + 0x70), c);
        SetEntryColor(*(u8**)(p + 0x74), c);
    }

    u8* pOther = *(u8**)((u8*)lbl_804BF860 + 0xC);
    for (s32 i = 0; i < *(s32*)(p + 0x1C); i++) {
        fn_802966B4((u8*)*(void**)(p + 0x20) + i * 0x54, pOther);
    }
    fn_802AE444(*(void**)(p + 0x44));

    s32 state = lbl_804BF8C4->field_94;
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

/**
 * @brief Updates the field entries and resets the camera state
 *
 * @param pObj Object
 */
// TODO(fork): 99.91% layout/types: every register and instruction matches; the
// projection block's three stack locals still sit in other slots than retail's.
extern "C" void fn_80293978(RPGolFieldManager* pObj) {
    for (s32 i = 0; i < pObj->mUnk48; i++) {
        fn_80296F50(&pObj->mpTees[i]);
    }

    s32 entry = lbl_804BF8C4->field_144[lbl_804BF8C4->field_BC]
                                    [lbl_804BF8C4->field_C0];
    pObj->mpSelectedTee = &pObj->mpTees[entry];
    pObj->mpSelectedTee->mUnk50 = lbl_804BF8C4->field_944[lbl_804BF8C4->field_BC]
                                   [lbl_804BF8C4->field_C0];
    RPGolMapObjPin* pPin =
        &pObj->mpPins[lbl_804BF8C4->field_C4[lbl_804BF8C4->field_BC]];
    pObj->mpSelectedPin = pPin;

    fn_802B7670((u8*)pObj->mpUnk54, pPin->mpUnk4C);
    if (fn_8029D970()) {
        RPGrpModelMaterial* pMat =
            pObj->mpUnk70->mpModel->GetMaterial((const char*)lbl_804BE818);

        f32 f = 32.5f * fn_802B7450() / 1.5f;
        Mtx mProj;
        Mtx mLight;
        C_MTXLightOrtho(mLight, f, -f, f, -f, 1.0f, 1.0f,
                        0.05f, 0.95f);

        nw4r::math::VEC3 rows[3] = {*(nw4r::math::VEC3*)&lbl_804A89E4,
                                   *(nw4r::math::VEC3*)&lbl_804A89B4,
                                   *(nw4r::math::VEC3*)&lbl_804A89CC};

        fn_80295520(rows, pObj->mpUnk54->mpUnk4C, mProj);
        PSMTXConcat(mLight, mProj, *pMat->mpEffectMtx[2]);
        pMat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_EffectMtx);
    }

    pObj->mUnk7C = false;
    pObj->mUnk80 = 0.0f;
    for (s32 i = 0; i < 10; i++) {
        fn_802C71A4((u8*)pObj->mpMatoPins + i * 0x70);
    }
    pObj->mpSun->Reset();
}

extern "C" char* fn_8029D978();
extern "C" char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...);
extern "C" u16 createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_802908E8(void* pObj, u16 id, const char* pName, int a,
                           int b, int c, int d, int e, int f);
extern "C" void fn_80290588(void* pObj, u16 id, int a, const char* pName,
                           int b);
extern "C" void fn_8028EEC4(void* pObj, u16 id, const char* pName, u16 n);
extern "C" void fn_801B284C(RPGrpModelMaterial* pMat, u32 mapMode);
extern "C" BOOL checkFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" BOOL hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_80295994(f32* pMtx, const f32* pVec);
extern "C" f32 fn_802A98D8();
extern "C" void fn_801DAABC(void* pObj, void* arg);
extern "C" void fn_802328F4(void* pObj, void* arg);
extern "C" void fn_801DABE8(void* pObj, void* arg);
extern "C" void fn_802A7248(void* pObj, void* pFile);
extern "C" void fn_802B8CCC(void* pObj);
extern "C" void fn_802B76D4(void* pObj);
extern "C" void fn_802C7234(void* pObj);
extern "C" void* fn_801BF658(void* pChunk, u16 field4, void* pHeap);
extern void* lbl_804BF908;
extern void* sCurrentHeap__Q23EGG4Heap;
extern u8* spCurrent__20RPGrpModelResManager;
extern char lbl_8038E2BC[];
extern u8* lbl_804BF918;
extern u8 lbl_804C3F74;
const char* lbl_803C77F8[3] = {
    "projection_1",
    "projection_2",
    "projection_3",
};
const char* lbl_804BE81C = "Environment/scene_Light.plight";
const char* lbl_804BE820 = "Environment/scene_Lm.plmap";
const char* lbl_804BE824 = "Environment/scene_Bloom.pblm";

/**
 * @brief Counts the field's map entries into their buckets
 *
 * @param pObj Object
 */
// TODO(fork): 99.68% registers: the paused flag lands in r4 where retail keeps
// it in r3, the lbl_804BF8C4 base the other way round; all else matches.
extern "C" void fn_80291F34(RPGolFieldManager* pObj) {
    u16 count = ((RPUtlMapData*)pObj->mpUnk18)->count();

    pObj->mUnk1C = 0;
    pObj->mUnk24 = 0;
    pObj->mUnk48 = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk3C = 0;

    for (s32 i = 0; i < count; i++) {
        RPUtlMapDataEntry* pEntry = ((RPUtlMapData*)pObj->mpUnk18)->find((u16)i);

        switch (pEntry->unk0) {
        case 0x10002:
        case 0x10003:
        case 0x10006:
        case 0x1000B:
        case 0x1000D:
            pObj->mUnk1C += 1;
            break;
        case 0x10004:
        case 0x10005:
        case 0x10007:
        case 0x1000C:
        case 0x1000E:
            pObj->mUnk24 += 1;
            break;
        case 0x10011:
        case 0x10012:
        case 0x10013:
        case 0x10014:
            if (IsPausedMode()) {
                pObj->mUnk30 += 1;
            }
            break;
        case 0x10001:
            fn_8029D960(lbl_804BF8C4, pEntry->unk48, pObj->mUnk3C);
            pObj->mUnk3C += 1;
            break;
        case 0x10000:
            pObj->mUnk48 += 1;
            break;
        }
    }
}

extern "C" void fn_8029685C(RPGolMapObjTree* pObj, RPUtlMapDataEntry* pEntry,
                            s32 index, s32 kind);
extern "C" void fn_80296EAC(RPGolMapObjBase* pObj, void* pArg1, s32 arg2, int index);
extern "C" void fn_802B56B8(RPGolMapObjBase* pObj, void* pArg1, s32 arg2);
extern "C" void fn_802B5638(RPGolMapObjBase* pObj, void* pArg1, s32 arg2);
extern "C" void fn_802B7094(RPGolMapObjMato* pObj, void* pArg1, s32 arg2, int modelNum);
extern "C" void fn_802AE6C0(RPGolMapObjPin* pObj, void* pArg1, s32 arg2);
extern "C" void fn_80296F54(RPGolMapObjTee* pObj, void* pArg1);
extern "C" void fn_8029D86C(RPGolConfig* pObj, s32 idx, s32 value, s32 group, s32 mode);

/**
 * @brief Creates the field's map objects from its map data
 *
 * @param pObj Field manager
 */
extern "C" void fn_802917D4(RPGolFieldManager* pObj) {
    u16 count = ((RPUtlMapData*)pObj->mpUnk18)->count();

    RPGolMapObjTree* pTree = pObj->mpTrees = new RPGolMapObjTree[pObj->mUnk1C];
    RPGolMapObjTreeWater* pWaterTree = pObj->mpWaterTrees =
        new RPGolMapObjTreeWater[pObj->mUnk24];
    RPGolMapObjTee* pTee = pObj->mpTees = new RPGolMapObjTee[pObj->mUnk48];
    RPGolMapObjMato* pMato = pObj->mpMatos = new RPGolMapObjMato[pObj->mUnk30];
    RPGolMapObjPin* pPin = pObj->mpPins = new RPGolMapObjPin[pObj->mUnk3C];
    pObj->mpMatoPins = new RPGolMapObjMatoPin[10];

    for (s32 i = 0; i < count; i++) {
        RPUtlMapDataEntry* pEntry = ((RPUtlMapData*)pObj->mpUnk18)->find((u16)i);

        switch (pEntry->unk0) {
        case 0x10002:
            fn_8029685C(pTree, pEntry, i, 1);
            pTree++;
            break;
        case 0x10003:
            fn_8029685C(pTree, pEntry, i, 2);
            pTree++;
            break;
        case 0x10006:
            fn_8029685C(pTree, pEntry, i, 3);
            pTree++;
            break;
        case 0x1000B:
            fn_8029685C(pTree, pEntry, i, 4);
            pTree++;
            break;
        case 0x1000D:
            fn_8029685C(pTree, pEntry, i, 5);
            pTree++;
            break;
        case 0x10004:
            fn_80296EAC(pWaterTree, pEntry, i, 1);
            pWaterTree++;
            break;
        case 0x10005:
            fn_80296EAC(pWaterTree, pEntry, i, 2);
            pWaterTree++;
            break;
        case 0x10007:
            fn_80296EAC(pWaterTree, pEntry, i, 3);
            pWaterTree++;
            break;
        case 0x1000C:
            fn_80296EAC(pWaterTree, pEntry, i, 4);
            pWaterTree++;
            break;
        case 0x1000E:
            fn_80296EAC(pWaterTree, pEntry, i, 5);
            pWaterTree++;
            break;
        case 0x10008:
            pObj->mpUnk38 = new RPGolFieldModel38();
            fn_802B56B8(pObj->mpUnk38, pEntry, i);
            break;
        case 0x10014: {
            bool isMato = lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8;
            if (isMato && IsPausedMode()) {
                fn_802B7094(pMato, pEntry, i, 3);
                pMato++;
            }
            break;
        }
        case 0x10013:
            if (IsPausedMode()) {
                fn_802B7094(pMato, pEntry, i, 2);
                pMato++;
            }
            break;
        case 0x10012:
            if (IsPausedMode()) {
                fn_802B7094(pMato, pEntry, i, 1);
                pMato++;
            }
            break;
        case 0x10011:
            if (IsPausedMode()) {
                fn_802B7094(pMato, pEntry, i, 0);
                pMato++;
            }
            break;
        case 0x10001:
            fn_802AE6C0(pPin, pEntry, i);
            pPin++;
            break;
        case 0x10000:
            fn_80296F54(pTee, pEntry);
            fn_8029D86C(lbl_804BF8C4, pEntry->unk48, pTee - pObj->mpTees, pEntry->unk4A, 0);
            pTee++;
            break;
        case 0x1000A:
            pObj->mpUnk2C = new RPGolFieldModel2C();
            fn_802B5638(pObj->mpUnk2C, pEntry, i);
            break;
        }
    }
}

extern "C" void fn_802946C4(void* pObj, s32 index, RPGrpShadowTexture* pTex);
extern "C" void fn_80290028(void* pObj, s32 count, void* pData);
extern u16 lbl_804C3EE0[4];
extern u8 lbl_804C3EE8[8];
extern u32 lbl_804C3EF0;
extern u32 lbl_804C3EF4;
extern u32 lbl_804C3EF8;
extern u32 lbl_804C3EFC;

/**
 * @brief Creates the field's shadow textures
 *
 * @param pObj Object
 */
// TODO(fork): 99.86% scheduling: only the order of the loop's `li`
// initialisers differs (retail loads the counter before the colour pointer).
extern "C" void fn_80292068(RPGolFieldManager* pObj) {
    u8* p = (u8*)pObj;

    if (fn_8029D970()) {
        RPGrpShadowTexture** pTexs = (RPGrpShadowTexture**)(p + 4);
        u16* pColor = lbl_804C3EE0;
        u8* pFlag = lbl_804C3EE8;
        const char** ppName = lbl_803C77F8;
        for (s32 i = 0; i < 3; i++) {
            *pTexs = new RPGrpShadowTexture(*pColor, 1, 0x80);
            (*pTexs)->InitList();
            if (*pFlag != 0) {
                (*pTexs)->SHORT_0x70 |= 2;
            } else {
                (*pTexs)->SHORT_0x70 &= ~2;
            }
            fn_802946C4(lbl_804BF870, i, *pTexs);
            (*pTexs)->Replace((RPGrpModel*)*(u32*)(*(u8**)(p + 0x70) + 4),
                              *ppName);
            pTexs++;
            pColor++;
            pFlag++;
            ppName++;
        }

        if (fn_8029D970()) {
            fn_80290028(*(void**)(p + 0x70), 3, &lbl_804C3ED8);

            u8 density = *(&lbl_804C3ED8 + 3);
            u32 words[4];
            pObj->mpShadows[0]->BYTE_0x72 = density;
            words[0] = lbl_804C3EF0;
            words[1] = lbl_804C3EF4;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[0];
                pTex->mBlurParam[0].radius = *(f32*)&words[0];
                pTex->mBlurParam[0].alpha = *(u8*)&words[1];
            }
            words[2] = lbl_804C3EF8;
            words[3] = lbl_804C3EFC;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[0];
                pTex->mBlurParam[1].radius = *(f32*)&words[2];
                pTex->mBlurParam[1].alpha = *(u8*)&words[3];
            }
            pObj->mpShadows[1]->BYTE_0x72 = density;
            words[0] = lbl_804C3EF0;
            words[1] = lbl_804C3EF4;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[1];
                pTex->mBlurParam[0].radius = *(f32*)&words[0];
                pTex->mBlurParam[0].alpha = *(u8*)&words[1];
            }
            words[2] = lbl_804C3EF8;
            words[3] = lbl_804C3EFC;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[1];
                pTex->mBlurParam[1].radius = *(f32*)&words[2];
                pTex->mBlurParam[1].alpha = *(u8*)&words[3];
            }
            pObj->mpShadows[2]->BYTE_0x72 = density;
            words[0] = lbl_804C3EF0;
            words[1] = lbl_804C3EF4;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[2];
                pTex->mBlurParam[0].radius = *(f32*)&words[0];
                pTex->mBlurParam[0].alpha = *(u8*)&words[1];
            }
            words[2] = lbl_804C3EF8;
            words[3] = lbl_804C3EFC;
            {
                RPGrpShadowTexture* pTex = pObj->mpShadows[2];
                pTex->mBlurParam[1].radius = *(f32*)&words[2];
                pTex->mBlurParam[1].alpha = *(u8*)&words[3];
            }
        }

        fn_80290DB0(pObj);
    }
}

/**
 * @brief Rotation basis and translation of the field, copied together
 */
// fabricated: name and grouping; retail copies both onto the frame as one
// 0x30 block before the draw helper reads them back
struct FieldXform {
    nw4r::math::MTX33 rot;
    nw4r::math::_VEC3 pos;

    FieldXform(const nw4r::math::MTX33& r, const nw4r::math::_VEC3& p) : rot(r), pos(p) {}
};

/**
 * @brief Builds the field matrix and draws and updates the field's effects
 *
 * @param p Field manager
 * @param vec2 Particle scale of the outer effects
 * @param vec2b Particle scale of the shadow effect
 * @param x Rotation basis and translation of the field
 */
// fabricated: name; retail keeps the matrix in this helper's own frame below
// the copied basis, so the helper owns the matrix and the whole draw tail
static inline void DrawFieldEffects(RPGolFieldManager* p, nw4r::math::VEC2& vec2,
                                    nw4r::math::VEC2& vec2b, const FieldXform& x) {
    nw4r::math::MTX34 mtxT;
    mtxT._00 = x.rot._00;
    mtxT._01 = x.rot._10;
    mtxT._02 = x.rot._20;
    mtxT._03 = x.pos.x;
    mtxT._10 = x.rot._01;
    mtxT._11 = x.rot._11;
    mtxT._12 = x.rot._21;
    mtxT._13 = x.pos.y;
    mtxT._20 = x.rot._02;
    mtxT._21 = x.rot._12;
    mtxT._22 = x.rot._22;
    mtxT._23 = x.pos.z;

    if (!IsPausedMode() && IsRemoteSoundState()) {
        nw4r::math::VEC2 vec21(2.1f, 2.1f);
        p->mpEffects[1]->create();
        p->mpEffects[1]->setPos(*p->mpUnk54->mpUnk4C);
        p->mpEffects[1]->setParticleScale(vec21);
        p->mpEffects[1]->update();
    }

    f32 scale = fn_802A98D8() / 2000.0f;
    mtxT._02 *= scale;
    mtxT._12 *= scale;
    mtxT._22 *= scale;
    p->mpEffects[3]->create();
    p->mpEffects[3]->setMtx(mtxT);
    nw4r::math::VEC2 vec2s(0.7f * vec2.x, vec2.y);
    p->mpEffects[3]->setParticleScale(vec2s);
    p->mpEffects[3]->update();

    if (!IsPausedMode() && !IsRemoteSoundState()) {
        p->mpEffects[0]->create();
        p->mpEffects[0]->setPos(*p->mpUnk54->mpUnk4C);
        p->mpEffects[0]->setParticleScale(vec2);
        p->mpEffects[0]->update();
    }

    if (p->mUnkA4 != 0) {
        p->mUnkA4 = 0;
        p->mpEffects[5]->forceKill();
    }

    p->mpEffects[4]->create();
    p->mpEffects[5]->create();
    p->mpEffects[2]->create();
    p->mpEffects[4]->setMtx(mtxT);
    p->mpEffects[5]->setMtx(mtxT);
    p->mpEffects[2]->setMtx(mtxT);
    p->mpEffects[4]->setParticleScale(vec2b);
    p->mpEffects[5]->setParticleScale(vec2);
    p->mpEffects[2]->setParticleScale(vec2);
    p->mpEffects[4]->update();
    p->mpEffects[5]->update();
    p->mpEffects[2]->update();
}

/**
 * @brief Draws and updates the field's render objects and effects
 *
 * @param pObj Object
 */
// TODO(fork): 99.76% registers: the frame and the copy block now agree (the
// basis and translation are copied as one 0x30 block above the matrix, which
// sits in the draw helper's own frame; was 99.39% with the matrix in this
// function's frame). Left: retail colours the scene pointer r27 and the pause
// flag r3 across the copy block (ours r28/r27) and slots the helper's two
// scale VEC2s vec2s@0x08 below vec21@0x10 (ours the other way round).
extern "C" void fn_802926EC(void* pObj) {
    RPGolFieldManager* p = (RPGolFieldManager*)pObj;

    fn_80294390(lbl_804BF870);
    RPGolCameraB4F2C* pCam = fn_8028ED90();
    f32 fovScale;
    if (pCam->mUnk48 == 0) {
        fovScale = 1.0f;
    } else {
        f32 v54, v58, v50;
        v58 = pCam->mUnk58;
        v54 = pCam->mUnk54;
        v50 = pCam->mUnk50;
        fovScale = ((((2.0f * v50) - 3.0f) * (v50 * (v50 * (v54 - v58)))) +
                    v54) /
                   v58;
    }

    fn_80290580(p->mpUnk74);
    if (fn_8029256C(p)) {
        p->mpEffects[1]->forceKill();
        p->mpEffects[3]->forceKill();
        p->mpEffects[4]->forceKill();
        p->mpEffects[5]->forceKill();
        p->mpEffects[2]->forceKill();
        p->mpEffects[0]->forceKill();
        return;
    }

    RPGolDrawManager* pMgr = lbl_804BF870;
    f32 screenScale = pMgr->mpUnk0C->GetScale().x;
    f32 f1 = (0.04f * screenScale) / fovScale;
    f32 f0 = (0.05f * screenScale) / fovScale;
    nw4r::math::VEC2 vec2(f1, f1);
    nw4r::math::VEC2 vec2b(f0, f0);

    nw4r::math::MTX33 rot;
    fn_80295994(rot.a, lbl_804BF8D0->mpUnk334->mUnk40);
    DrawFieldEffects(p, vec2, vec2b, FieldXform(rot, lbl_804BF8D0->mpUnk334->mPos));
}

/**
 * @brief Loads the models, lights and draw paths of the field
 *
 * @param pObj Object
 */
// TODO(fork): 87.85% registers: retail saves r26-r31, reloads the string base in every
// name section and keeps the offset pointer in a callee-saved register across the
// language lookup (addi r26, base, N before the call, then mr r6, r26). This body keeps
// one base pointer live for the whole function, so it needs a seventh saved register
// (frame 0x50) and recomputes every offset instead. Measured: a base local per section
// (an earlier body) merges back into that one live base and scores 87.64; the name build
// as an inline helper costs 167 differing instructions against 125; the offset
// assigned after the lookup, declared at its use or passed without a local all compile
// to the same allocation. Three GetData temporaries also sit 4-8 bytes from retail's
// stack slots.
extern "C" void fn_80293008(void* pObj) {
    RPGolFieldManager* p = (RPGolFieldManager*)pObj;
    RPGrpModelResManager* pModelRes = RPGrpModelResManager::GetCurrent();
    char* pBase = lbl_8038E2BC;
    char* pArg;
    char* pSuffix;
    char* pExt;
    const char* pLang;
    RPGrpHandle model;
    const char* pName;

    pArg = pBase + 0xCA;
    pSuffix = pBase + 0xD9;
    pExt = pBase + 0xDD;
    pLang = fn_8029D978();
    if (pExt != NULL) {
        if (pSuffix != NULL) {
            pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xA3, pSuffix, pArg,
                                pLang, pExt);
        } else {
            pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xB3, pArg, pLang,
                                pExt);
        }
    } else {
        pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    }
    model = RPGolResourceManager::createModel(
        pName, RPGolResourceManager::EArchive_GameStage);
    pArg = pBase + 0xCA;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    fn_802908E8(p->mpUnk70, model, pName, 0, 0, 1, 0, 0, 1);
    p->mpUnk70->mpModel->unk3 = lbl_804C3F74;
    if (pModelRes
            ->GetData<RPGrpModelResManager::Type_ResAnmTexSrt>(model, pName)
            .IsValid()) {
        fn_80290588(p->mpUnk70, model, 3, pName, 1);
    }
    pArg = pBase + 0xE3;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    if (pModelRes->GetData<RPGrpModelResManager::Type_ResAnmScn>(model, pName)
            .IsValid()) {
        nw4r::g3d::ResAnmScn pScn =
            pModelRes->GetData<RPGrpModelResManager::Type_ResAnmScn>(model,
                                                                     pName);
        fn_8028EEC4(lbl_804BF860, model, pName, pScn.ref().info.numFrame);
    }
    if (fn_8029D970()) {
        fn_801B284C(p->mpUnk70->mpModel->GetMaterial((const char*)lbl_804BE818),
                    0);
        fn_801B284C(p->mpUnk70->mpModel->GetMaterial((const char*)lbl_804BE818),
                    2);
    }

    pArg = pBase + 0xE7;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    RPGrpLightManager* pLightMgr =
        RPGrpModelManager::GetCurrent()->GetModelScene(0)->mpLightManager;
    pLightMgr->LoadScnLight(model, pName, 0.0f, -1);
    RPGrpModelManager::GetCurrent()
        ->GetModelScene(0)
        ->mpFogManager->LoadScnFog(model, pName, 0.0f);

    RPGrpDrawPathLightMap* pLightMap =
        RPGrpModelManager::GetCurrent()
            ->GetDrawPathManager(0)
            ->GetDrawPathLightMap();
    pArg = pBase + 0xED;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0x86, pLang, pLang, pArg);
    void* pData;
    if (RPGolResourceManager::checkFile(
            pName, RPGolResourceManager::EArchive_GameStage)) {
        pData = RPGolResourceManager::hasFile(
            pName, RPGolResourceManager::EArchive_GameStage);
    } else {
        pData = RPGolResourceManager::hasFile(
            lbl_804BE820, RPGolResourceManager::EArchive_GameCommon);
    }
    fn_801DAABC(pLightMap->GetLightTextureManager(), pData);

    RPGrpDrawPathBloom* pBloom =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathBloom();
    pArg = pBase + 0xF3;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0x86, pLang, pLang, pArg);
    if (RPGolResourceManager::checkFile(
            pName, RPGolResourceManager::EArchive_GameStage)) {
        pData = RPGolResourceManager::hasFile(
            pName, RPGolResourceManager::EArchive_GameStage);
    } else {
        pData = RPGolResourceManager::hasFile(
            lbl_804BE824, RPGolResourceManager::EArchive_GameCommon);
    }
    fn_802328F4((u8*)pBloom->GetBloom() + 0x7C, pData);

    pArg = pBase + 0xF8;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0x86, pLang, pLang, pArg);
    if (RPGolResourceManager::checkFile(
            pName, RPGolResourceManager::EArchive_GameStage)) {
        pData = RPGolResourceManager::hasFile(
            pName, RPGolResourceManager::EArchive_GameStage);
    } else {
        pData = RPGolResourceManager::hasFile(
            lbl_804BE81C, RPGolResourceManager::EArchive_GameCommon);
    }
    fn_801DABE8(pLightMgr, pData);

    pArg = pBase + 0xFF;
    pSuffix = pBase + 0xD9;
    pExt = pBase + 0xDD;
    pLang = fn_8029D978();
    if (pExt != NULL) {
        if (pSuffix != NULL) {
            pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xA3, pSuffix,
                                pBase + 0xFF, pLang, pExt);
        } else {
            pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xB3, pBase + 0xFF,
                                pLang, pExt);
        }
    } else {
        pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pBase + 0xFF,
                            pLang);
    }
    model = RPGolResourceManager::createModel(
        pName, RPGolResourceManager::EArchive_GameStage);
    pArg = pBase + 0xFF;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    fn_802908E8(p->mpUnk74, model, pName, 1, 1, 1, 0, 0, 1);
    if (pModelRes
            ->GetData<RPGrpModelResManager::Type_ResAnmTexSrt>(model, pName)
            .IsValid()) {
        fn_80290588(p->mpUnk74, model, 3, pName, 1);
    }

    pArg = pBase + 0x103;
    pLang = fn_8029D978();
    pName = fn_802AAD34(lbl_804BF918, 0, pBase + 0xC0, pArg, pLang);
    if (pModelRes->GetData<RPGrpModelResManager::Type_ResMdl>(model, pName)
            .IsValid()) {
        fn_802908E8(p->mpUnk78, model, pName, 1, 1, 1, 0, 0, 1);
    } else {
        p->mpUnk78 = NULL;
    }

    if (fn_8029D970()) {
        fn_801B284C(p->mpUnk74->mpModel->GetMaterial((const char*)lbl_804BE818),
                    0);
        fn_801B284C(p->mpUnk74->mpModel->GetMaterial((const char*)lbl_804BE818),
                    2);
    }
}

/**
 * @brief Constructor: allocates the field's sub-objects and effects
 */
RPGolFieldManager::RPGolFieldManager() {
    mpUnk70 = new RPGolMapObjBase();
    mpUnk74 = new RPGolMapObjBase();
    mpUnk78 = new RPGolMapObjBase();
    mpUnk68 = new RPGolWindStubObj();

    mpUnk2C = NULL;
    mpMatos = NULL;
    mpUnk38 = NULL;

    mpUnk54 = new RPGolFieldPair();

    mpEffects[0] = new RPSysEffect(lbl_8038E2BC + 0x108, 1, 0);
    mpEffects[1] = new RPSysEffect(lbl_8038E2BC + 0x118, 1, 0);
    mpEffects[2] = new RPSysEffect(lbl_8038E2BC + 0x12E, 1, 0);
    mpEffects[3] = new RPSysEffect(lbl_8038E2BC + 0x140, 1, 0);
    mpEffects[4] = new RPSysEffect(lbl_8038E2BC + 0x14F, 1, 0);
    mpEffects[5] = new RPSysEffect(lbl_8038E2BC + 0x163, 1, 0);

    mUnkA4 = 0;
    mpMatoPins = NULL;

    mpSun = new RPUtlDohGraphSun(1);
    mpSun->mConeScale = 0.001f;
    mpSun->mScreenRadius = 220.0f;
    mpSun->mFlareScale = 0.08f;
    mpSun->SetFlareScaleRange(0.85f, 1.0f);
}

/**
 * @brief Loads the field's models, map data and entries
 *
 * @param pObj Object
 */
// TODO(fork): 99.74% registers: everything but the entry loop's counter matches;
// retail keeps it in r31 with the byte offset in r29, this compiler gives the
// counter r30 in every spelling tried (declaration order, comma increment, the
// multiply form, the loop in an inline helper).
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
    fn_80291F34((RPGolFieldManager*)pObj);
    fn_802917D4((RPGolFieldManager*)pObj);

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
    fn_80292068((RPGolFieldManager*)pObj);
    fn_802B8CCC(*(void**)(p + 0x68));
    fn_802B76D4(*(void**)(p + 0x54));

    s32 offset = 0;
    for (s32 i = 0; i < 10; i++) {
        fn_802C7234((u8*)*(void**)(p + 0x84) + offset);
        offset += 0x70;
    }

    (*(RPUtlDohGraphSun**)(p + 0x58))->LoadResource();
    (*(RPUtlDohGraphSun**)(p + 0x58))->GetNode(0)->mViewNo = 0;
}
