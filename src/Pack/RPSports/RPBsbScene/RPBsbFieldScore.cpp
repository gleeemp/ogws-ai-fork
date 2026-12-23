#include <Pack/RPSports/RPBsbScene/RPBsbFieldCloud.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>

#include <egg/gfxe/eggDrawGX.h>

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
extern "C" u32 lbl_803C5440[];
extern "C" void fn_80258978(nw4r::math::VEC3* pOut, RPBsbFieldCloud* pObj);
extern "C" void fn_8025892C(RPBsbFieldCloud* pObj, nw4r::math::VEC3* pArg);
extern "C" void fn_80259124(RPBsbFieldCloud* pObj, RPBsbFieldData2* pArg);
extern "C" void __register_global_object(void* pObj, void* pDtor,
                                        void* pChain);
extern "C" void* fn_80256850(void* pObj, int flags);
extern "C" void fn_80256834(nw4r::math::VEC3* pDst, RPBsbFieldCloud* pSrc)
    __attribute__((never_inline));
extern "C" f32 lbl_804BDEE8;
extern "C" s8 lbl_804BF790;
extern "C" u8 lbl_804A6980[];
extern "C" RPBsbFieldData2 lbl_804A6990;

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
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256850(void* pObj, int flags) {
    if (pObj && flags > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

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

    if (!lbl_804BF790) {
        lbl_804A6990.mUnk10 = 0xD;
        lbl_804A6990.mUnk14 = 1;
        lbl_804A6990.mUnk15 = 0;
        __register_global_object(&lbl_804A6990, (void*)fn_80256850,
                                 lbl_804A6980);
        lbl_804BF790 = 1;
    }

    lbl_804A6990.mUnk10 = 2;

    if (pObj->TestFieldState(&lbl_804A6990, &pos2, lbl_804BDEE8) != 0) {
        pos.x += lbl_804A6990.mUnk00;
        pos.y += lbl_804A6990.mUnk04;
        pos.z += lbl_804A6990.mUnk08;
        fn_8025892C(pArg, &pos);

        nw4r::math::VEC3 pos3;
        fn_80256834(&pos3, pArg);
        pos3.y = 0.0f;
        pArg->mUnk164[0] = pos3.x;
        pArg->mUnk164[1] = pos3.y;
        pArg->mUnk164[2] = pos3.z;
    }

    fn_80259124(pArg, &lbl_804A6990);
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
