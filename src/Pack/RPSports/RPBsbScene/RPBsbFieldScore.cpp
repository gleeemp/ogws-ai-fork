#include <types.h>

#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbFieldCloud.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>

#include <egg/gfxe/eggDrawGX.h>

// Extern Data
extern "C" u32 lbl_803C5440[];
extern "C" f32 lbl_804BDED8;
extern "C" f32 lbl_804BDEDC;
extern "C" f32 lbl_804BDEE0;
extern "C" f32 lbl_804BDEE8;
extern "C" const f32 lbl_804BF78C;

// Extern Functions
extern "C" void fn_801C18B0(void* pObj, int flag);
extern "C" void fn_8027384C(void* pObj, f32 value);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* p1, void* p2);
extern "C" void fn_801C1784(void* pObj);
extern "C" RPBsbFieldCloud* fn_80264E68(void* pObj, int index);
extern "C" void fn_802566C8(RPBsbFieldCloud* pObj, RPBsbFieldCloud* pArg);
extern "C" u16 fn_801C1838(void* pObj, const char* pName,
                          const char* pModelName, int arg, int arg2, int arg3);
extern "C" void fn_80258978(nw4r::math::VEC3* pOut, RPBsbFieldCloud* pObj);
extern "C" void fn_8025892C(RPBsbFieldCloud* pObj, nw4r::math::VEC3* pArg);
extern "C" void fn_80259124(RPBsbFieldCloud* pObj, const RPBsbFieldData2* pArg);
extern "C" void fn_80256834(nw4r::math::VEC3* pDst, RPBsbFieldCloud* pSrc)
    __attribute__((never_inline));
extern "C" void fn_80254AD0(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_80253060(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_80254AEC(RPBsbFieldData* pData, Vec* pIn);
extern "C" void fn_801BF3E8(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pIn, f32 scale);
extern "C" void fn_802548BC(RPBsbFieldData* pObj, f32 scale, Vec* pVec);
extern "C" void fn_8025326C(RPBsbField* pObj);
extern "C" void fn_802532F4(RPBsbField* pObj, s32 arg);
extern "C" void fn_80253DBC(RPBsbField* pObj, s32 arg);
extern "C" s32 fn_8026E62C(void* pObj);

/**
 * @brief View of RPGrpModelAnm's vtable for the one slot the game code calls
 * with a fifth argument
 */
class UnkAnmRegistFromFile {
public:
    char unk00[0x68]; // at 0x0

    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void RegistFromFile(u32 anm, u16 idx, u16 handle, u32 pName,
                                u32 flag); // at 0x10
};

/**
 * @brief Object whose state is rebuilt from the value below
 */
struct Unk80256E68 {
    u8 pad_00[0xC]; // at 0x0
    s32 mUnk0C;     // at 0xC
    u8 pad_10[0x4]; // at 0x10
    u8 mUnk14;      // at 0x14
    u8 mUnk15;      // at 0x15
};

/**
 * @brief Rebuilds the state of the object below
 *
 * @param pObj Object asked for its state
 * @param pState Object to rebuild
 */
extern "C" s32 fn_80256E68(void* pObj, Unk80256E68* pState) {
    if (fn_8026E62C(pObj) != 0) {
        pState->mUnk15 = 1;

        switch (pState->mUnk0C) {
        case 9:
        case 10:
        case 11:
        case 12:
            pState->mUnk14 = 0;
            break;
        default:
            pState->mUnk14 = 1;
            break;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Tests the avatar's position and angle against the hit bound
 *
 * @param pBound Hit bound the avatar is tested against
 * @param pData2 Animation state the test reports to
 * @param pField Field whose position and direction are read
 * @return Whether the test hit and the avatar was not already flagged
 */
extern "C" s32 fn_80256B7C(RPBsbAreaHitBound* pBound, RPBsbFieldData2* pData2,
                           RPBsbField* pField) {
    RPBsbFieldData* pData = pField->mpData;
    Vec pos;
    Vec dir;

    fn_80254AD0(&pos, pData);
    fn_80253060(&dir, pData);

    f32 angle = pField->mUnk14;
    u8 flag = pData->mUnkA9;
    pData2->mUnk10 = 2;
    angle = lbl_804BF78C + angle;
    s32 result = 0;

    if (pBound->unk0C(pData2, (nw4r::math::VEC3*)&pos, angle) != 0) {
        if (flag == 0) {
            result = 1;
        }

        Vec target;
        target.x = pData2->mUnk00;
        target.y = pData2->mUnk04;
        target.z = pData2->mUnk08;

        f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&target,
                                     (const nw4r::math::VEC3*)&dir);
        if (pData2->mUnk14 != 0 && dot < 0.0f) {
            Vec projCopy;
            Vec crossCopy;
            Vec prevProj;
            Vec diff;
            Vec proj;
            Vec cross;
            Vec negProj;
            Vec offset;
            Vec newDir;

            pData->mUnkAB = result;

            fn_801BF308(&diff, &pos, &target);
            fn_80254AEC(pData, &diff);

            PSVECNormalize(&target, &target);
            fn_801BF3E8(&proj, &dir, &target);

            projCopy = proj;
            f32 mag = PSVECMag(&projCopy);

            fn_801BF1CC(&cross, &dir, &projCopy);

            crossCopy = cross;
            f32 scale = 0.998f;
            bool degenerate = crossCopy.x * crossCopy.x +
                                  crossCopy.y * crossCopy.y +
                                  crossCopy.z * crossCopy.z <=
                              0.00000011920929f;
            if (!degenerate) {
                scale = lbl_804BDEE0 / (1.0f + PSVECMag(&crossCopy));
            }
            if (scale > 1.0f) {
                scale = 1.0f;
            } else if (scale < 0.0f) {
                scale = 0.0f;
            }

            fn_801BF32C(&negProj, &projCopy, -1.0f);
            fn_801BF32C(&offset, &negProj, lbl_804BDEDC);

            prevProj = offset;

            crossCopy.x *= scale;
            crossCopy.y *= scale;
            crossCopy.z *= scale;

            fn_801BF308(&newDir, &prevProj, &crossCopy);
            dir = newDir;

            pData->mUnk6C = dir.x;
            pData->mUnk70 = dir.y;
            pData->mUnk74 = dir.z;

            fn_802548BC(pData, 1.0f, &target);

            if (mag > lbl_804BDED8 && flag == 0) {
                fn_8025326C(pField);
                fn_802532F4(pField, pData2->mUnk0C);
            }
        }

        if (pData2->mUnk0C == 9) {
            fn_80253DBC(pField, 0);
        }
    }

    return result;
}

/**
 * @brief Attaches the nine child clouds of the source
 *
 * @param pObj Field cloud that owns the children
 * @param pSource Source object
 */
extern "C" void fn_80256B10(RPBsbFieldCloud* pObj, void* pSource) {
    for (int i = 0; i < 9; i++) {
        RPBsbFieldCloud* pChild = fn_80264E68(pSource, i);
        if (pChild) {
            fn_802566C8(pObj, pChild);
        }
    }
}

/**
 * @brief Calculates the child objects at 0x60 and 0x64
 *
 * @param pObj Field cloud
 */
extern "C" void fn_80256AA8(RPBsbFieldCloud* pObj) {
    fn_801C1794(&pObj->mUnk08, &pObj->mUnk10, &pObj->mUnk1C);
    fn_801C1784(&pObj->mUnk08);
    pObj->mpUnk60->unk18();
    pObj->mpUnk64->unk18();
}

/**
 * @brief Advances the model, the animation and both child objects
 *
 * @param pObj Field cloud
 */
extern "C" void fn_80256A30(RPBsbFieldCloud* pObj) {
    if (pObj->mUnk5C) {
        fn_8027384C(pObj->mpUnk4C, pObj->mUnk58);
    }
    fn_801C178C(&pObj->mUnk08);
    fn_801C177C(&pObj->mUnk08);
    pObj->mpUnk60->unk1C();
    pObj->mpUnk64->unk1C();
}

/**
 * @brief Captures the screen texture of the field cloud
 *
 * @param pObj Field cloud
 */
extern "C" void fn_80256A18(RPBsbFieldCloud* pObj) {
    if (pObj->mpUnk68 != NULL) {
        pObj->mpUnk68->Capture();
    }
}

/**
 * @brief Creates the two Mii icons of the field score
 *
 * @param pObj Field cloud that owns the icons
 */
// TODO(fork): 99.54% registers: the BLACK color word and the constant 1 take
// each other's callee-saved register (r29/r30), the rest of the body matches
extern "C" void fn_80256890(RPBsbFieldCloud* pObj) {
    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiGenInfo info;
    GXColor bgColor = EGG::DrawGX::BLACK;

    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetIconMipMap(true);
    info.SetIconBGType(RFLIconBG_Direct);
    info.SetIconBGColor(bgColor);
    info.SetIconEdgeWidth(3);
    info.SetIconView(RPSysKokeshiManager::IconView_Front);
    info.SetIconEdge(true);

    for (int i = 0; i < 2; i++) {
        if (pObj->mUnk74[i] == 0) {
            info.SetPlayerNo(i);
            info.SetGenType(RPSysKokeshiManager::GenType_Player);
            GXColor edgeColor = EGG::DrawGX::BLACK;
            info.SetIconEdgeColor(edgeColor);
        } else {
            pMiddleDB->SetCurrentIndex(pObj->mUnk6C[i]);

            RPSysKokeshiLocation location;
            location.SetDataSource(RFLDataSource_Middle);
            location.SetMiddleDB(pMiddleDB);

            info.SetGenType(RPSysKokeshiManager::GenType_Friend);
            info.SetLocation(location);
            GXColor edgeColor = EGG::DrawGX::BLACK;
            info.SetIconEdgeColor(edgeColor);
        }

        pObj->mpUnk7C[i] = new RPSysKokeshiIcon(&info);
    }
}

/**
 * @brief Destructor
 */
RPBsbFieldData2::~RPBsbFieldData2() {}

/**
 * @brief Copies the position from the source object
 *
 * @param pDst Destination vector
 * @param pSrc Source object
 */
extern "C" void fn_80256834(nw4r::math::VEC3* pDst, RPBsbFieldCloud* pSrc) {
    pDst->x = pSrc->mUnk164[0];
    pDst->y = pSrc->mUnk164[1];
    pDst->z = pSrc->mUnk164[2];
}

/**
 * @brief Positions and registers one child animation object
 *
 * @param pObj Owner object
 * @param pArg Child object
 */
extern "C" void fn_802566C8(RPBsbFieldCloud* pObj, RPBsbFieldCloud* pArg) {
    if (pArg->mUnk3FC == 0) {
        return;
    }

    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pArg);

    nw4r::math::VEC3 pos2;
    pos2.x = pos.x;
    pos2.z = pos.z;
    pos2.y = pos.y + lbl_804BDEE8;

    static RPBsbFieldData2 sHit;

    sHit.mUnk10 = 2;

    if (pObj->TestFieldState(&sHit, &pos2, lbl_804BDEE8) != 0) {
        pos.x += sHit.mUnk00;
        pos.y += sHit.mUnk04;
        pos.z += sHit.mUnk08;
        fn_8025892C(pArg, &pos);

        nw4r::math::VEC3 pos3;
        fn_80256834(&pos3, pArg);
        pos3.y = 0.0f;
        pArg->mUnk164[0] = pos3.x;
        pArg->mUnk164[1] = pos3.y;
        pArg->mUnk164[2] = pos3.z;
    }

    fn_80259124(pArg, &sHit);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256670(void* pObj, int flags) {
    if (pObj) {
        fn_801C18B0(pObj, 0);
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Creates the model of the field score object and registers the eight
 * texture animations of its scoreboard
 *
 * @param pObj Model debug object the model belongs to
 * @param pName Animation name
 * @param pModelName Model name
 */
extern "C" void fn_8025654C(RPUtlModelDebugObj* pObj, const char* pName,
                            const char* pModelName) {
    u16 handle = fn_801C1838(pObj, pName, pModelName, 2, 0, 0);

    RPGrpModel* pModel = pObj->mpModel;

    pModel->mDrawGroup = 2;
    pModel->unk3 = 4;
    pModel->unk4 = 4;

    RPGrpModelAnm* pAnm = pModel->GetModelAnm();

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 8);

    for (int i = 0; i < 8; i++) {
        // TODO(fork): R13 kept, retail passes a fifth argument (0) to the 0x10
        // slot, whose RegistFromResFile takes four: the game's own declaration
        // of it carried that flag. Widening the header needs the two
        // definitions in RPGrpModelAnmImplement.cpp, outside this unit's Files.
        ((UnkAnmRegistFromFile*)pAnm)
            ->RegistFromFile(RPGrpModelAnm::Anm_TexSrt, (u16)i, handle,
                             lbl_803C5440[i], 0);
        pAnm->Start(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
        pAnm->SetFrame(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
    }
}
