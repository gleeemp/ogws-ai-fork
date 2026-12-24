#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_8026EB8C(Unk8026E8ECObj* pObj, f32 value);
extern "C" void* fn_801F8E7C(Unk804BF730DB* pDB, s32 value);
extern "C" u32 fn_801F8DC4(void* pEntry);
extern "C" u32 fn_801F8DD4(void* pEntry);
extern "C" void* fn_801C15D4(void* pArg0, void* pArg1, u32 arg2);
extern "C" void fn_801BEB18(void* pMtx);
extern "C" u8* fn_801C141C(RPSysKokeshi* pObj, u8 arg);
extern "C" u8* fn_801C1444(RPSysKokeshi* pObj);
extern "C" u8* fn_801C143C(RPSysKokeshi* pObj);
extern "C" void* fn_801F8D70(void* pEntry);
extern "C" u32 fn_801F8DEC(void* pEntry);

// Declarations of data defined in other units
extern u8* lbl_804BF698;
extern u8* lbl_804BDEF0;
extern const f32 lbl_804C3418;
extern const f32 lbl_804C3408;

/**
 * @brief Data copied to the object at offset 0x64
 */
struct Unk80259124 {
    f32 field_0x00; // at 0x0
    f32 field_0x04; // at 0x4
    f32 field_0x08; // at 0x8
    u32 field_0x0C; // at 0xC
    u32 field_0x10; // at 0x10
    u8 field_0x14;  // at 0x14
    u8 field_0x15;  // at 0x15
};

/**
 * @brief Does nothing
 */
extern "C" void fn_802597F0() {}

/**
 * @brief Creates the model data of the object
 */
extern "C" void fn_802597B0() {
    void* pData = fn_801C15D4(lbl_804BF698, lbl_804BDEF0, 0);

    RPGrpModelResManager::GetCurrent()->CreateData(
        (RPGrpModelResManager::Type)0xC, pData, 0);
}

/**
 * @brief Forwards the call to the model
 *
 * @param pObj Object
 * @param arg0 First argument
 * @param arg1 Second argument
 * @param arg2 Third argument
 */
extern "C" void fn_80259784(Unk80260314Obj* pObj, u32 arg0, u32 arg1, u16 arg2) {
    RPGrpModelAnm* pAnm = pObj->mpKokeshi->GetBodyModel()->GetModelAnm();

    pAnm->RegistFromResFile(
        RPGrpModelAnm::Anm_Chr, (u16)arg0, arg2, (const char*)arg1, 0);
}

// TODO(fork): 90.38% scheduling: instruction set and size match retail (63 instructions, 0xFC bytes); only
// the position of the two argument loads for fn_801C141C and of the 0x11C store differ.
/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80259688(Unk80260314Obj* pObj) {
    {
        f32 zero = lbl_804C3418;
        pObj->mUnk70.z = zero;
        pObj->mUnk70.y = zero;
        pObj->mUnk70.x = zero;
        pObj->mUnkE8.z = zero;
        pObj->mUnkE8.y = zero;
        pObj->mUnkE8.x = zero;
    }

    fn_801BEB18(&pObj->mMtx7C);
    fn_801BEB18(&pObj->mMtxAC);

    {
        f32 zero = lbl_804C3418;
        f32 one = lbl_804C3408;
        pObj->mUnk11C = 0;
        pObj->mUnk118 = one;
        pObj->mUnk120 = zero;
        pObj->mUnk124 = 0;
        pObj->mUnk128 = zero;
        pObj->mUnk144 = one;
        pObj->mUnk150 = zero;
        pObj->mUnk14C = zero;
        pObj->mUnk148 = zero;
    }

    fn_801C141C(pObj->mpKokeshi, pObj->mUnkF5);
    *(u8*)((u8*)pObj->mpKokeshi->GetBodyModel() + 3) = 0xC;
    *(u8*)((u8*)pObj->mpKokeshi->GetBodyModel() + 4) = 0xC;
    *(u8*)((u8*)pObj->mpKokeshi->GetNigaoeModel() + 3) = 0xC;
    *(u8*)((u8*)pObj->mpKokeshi->GetNigaoeModel() + 4) = 0xC;
    fn_801C1444(pObj->mpKokeshi)[3] = 0xC;
    fn_801C1444(pObj->mpKokeshi)[4] = 0xC;
    fn_801C143C(pObj->mpKokeshi)[3] = 0xC;
    fn_801C143C(pObj->mpKokeshi)[4] = 0xC;
}

/**
 * @brief Marks the object as ready
 *
 * @param pObj Object
 */
extern "C" void fn_8025967C(Unk80260314Obj* pObj) {
    pObj->mUnk154 = 1;
}

/**
 * @brief Tests the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" int fn_80259538(Unk80260314Obj* pObj) {
    RPSysKokeshiGenInfo info = pObj->mpKokeshi->GetGenInfo();
    if (info.GetLocation().GetDataSource() == RFLDataSource_Official) {
        return 1;
    }
    return 0;
}

/**
 * @brief Gets the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" void* fn_802593C8(Unk80260314Obj* pObj) {
    Unk804BF730DB* pSoundDB = lbl_804BF730->mpUnk90;
    RPSysKokeshiGenInfo info = pObj->mpKokeshi->GetGenInfo();

    if (info.GetLocation().GetDataSource() == RFLDataSource_Middle) {
        void* pEntry = fn_801F8E7C(pSoundDB, pObj->mUnk38);
        return fn_801F8D70(pEntry);
    }

    return pObj->mpKokeshi->GetAdditionalInfo();
}

/**
 * @brief Selects the kokeshi location of the object
 *
 * @param pObj Object
 * @param pInfo Generation info output
 */
extern "C" void fn_802592A4(Unk80260314Obj* pObj, RPSysKokeshiGenInfo* pInfo) {
    Unk804BF730DB* pSoundDB = lbl_804BF730->mpUnk90;
    RPSysMiddleDB* pMiddleDB = pSoundDB->mpMiddleDB;
    u8 playerNo = pObj->mUnk104;

    pInfo->SetViewNo(pObj->mUnkF7);

    if (pObj->mUnk34 == 0) {
        pInfo->SetPlayerNo(playerNo);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Player);
        return;
    }

    RPSysKokeshiLocation location;
    if (pObj->mUnk30 == 1 &&
        RPSysKokeshiManager::GetOfficialDBValidNum() != 0) {
        location.SetDataSource(RFLDataSource_Official);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
        pInfo->SetLocation(location);
        return;
    }

    void* pEntry = fn_801F8E7C(pSoundDB, pObj->mUnk38);
    u32 value = fn_801F8DEC(pEntry);
    pObj->mUnk3C = value;
    pMiddleDB->SetCurrentIndex(value);
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
    pInfo->SetLocation(location);
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_8025924C(Unk80260314Obj* pObj) {
    void* pEntry = fn_801F8E7C(lbl_804BF730->mpUnk90, pObj->mUnk38);

    if (fn_801F8DD4(pEntry) == 0) {
        pObj->mUnkF5 = 0;
    } else {
        pObj->mUnkF5 = 1;
    }
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_802591F4(Unk80260314Obj* pObj) {
    void* pEntry = fn_801F8E7C(lbl_804BF730->mpUnk90, pObj->mUnk38);

    if (fn_801F8DC4(pEntry) == 0) {
        pObj->mUnkF5 = 0;
    } else {
        pObj->mUnkF5 = 1;
    }
}

/**
 * @brief Sets the value and the shift mask
 *
 * @param pObj Object
 * @param value Value
 * @param shift Shift amount
 */
extern "C" void fn_802591CC(Unk80260314Obj* pObj, u32 value, s32 shift) {
    pObj->mUnk104 = value;

    if (shift < 0) {
        pObj->mUnk108 = 0;
    } else {
        pObj->mUnk108 = 1 << shift;
    }
}

/**
 * @brief Sets the transform of the model
 *
 * @param pObj Object
 * @param pScale Scale
 * @param pMtx Local matrix
 */
extern "C" void fn_80259164(Unk80260314Obj* pObj, const f32* pScale,
                            const nw4r::math::MTX34* pMtx) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
    }

    pModel->SetBaseScale(pScale[0], pScale[1], pScale[2]);
}

/**
 * @brief Copies the data into the object at offset 0x64
 *
 * @param pObj Object
 * @param pSrc Source data
 */
extern "C" void fn_80259124(Unk80260314Obj* pObj, const Unk80259124* pSrc) {
    *(Unk80259124*)pObj->mpUnk64 = *pSrc;
}

/**
 * @brief Updates and calculates the model of the object
 *
 * @param pObj Object
 * @param value Frame delta forwarded to the shot parameter object
 */
extern "C" void fn_802590E0(Unk80260314Obj* pObj, f32 value) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    fn_8026EB8C(pObj->mpUnk48, value);
    pModel->UpdateFrame();
    pModel->Calc();
}
