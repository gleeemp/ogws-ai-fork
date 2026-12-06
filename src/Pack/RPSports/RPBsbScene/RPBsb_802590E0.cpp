#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_8026EB8C(void* pObj);
extern "C" void fn_801F8E7C(void* pObj, void* pArg);
extern "C" int fn_801F8DC4();
extern "C" int fn_801F8DD4();
extern "C" void* fn_801C15D4(void* pArg0, void* pArg1, u32 arg2);
extern "C" void fn_801BEB18(void* pObj);
extern "C" u8* fn_801C141C(void* pObj, u8 arg);
extern "C" u8* fn_801C1444(void* pObj);
extern "C" u8* fn_801C143C(void* pObj);
extern "C" int fn_801F8D70();
extern "C" u32 fn_801F8DEC();

// Extern Data
extern u8* lbl_804BF698;
extern u8* lbl_804BDEF0;
extern u8* lbl_804BF730;
extern f32 lbl_804C3418;
extern f32 lbl_804C3408;

/**
 * @brief Object handled by this unit
 */
struct Unk802590E0 {
    u8 pad_00[0x38];   // at 0x0
    u8* pObj_0x38;     // at 0x38
    u8 pad_3C[0x4];    // at 0x3C
    u8* pObj_0x40;     // at 0x40
    u8 pad_44[0x4];    // at 0x44
    u8* pObj_0x48;     // at 0x48
    u8 pad_4C[0x18];   // at 0x4C
    u8* pObj_0x64;     // at 0x64
};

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
 * @brief Target of the animation call in fn_80259784
 */
struct AnmPrefix {
    u8 pad_00[0x68];
};

class AnmVirtual : public AnmPrefix {
public:
    virtual void v0();                                  // at 0x8
    virtual void v1();                                  // at 0xC
    virtual void v2(int, u16, u32, const char*, u32);   // at 0x10
};

/**
 * @brief Updates and calculates the model of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802590E0(Unk802590E0* pObj) {
    RPGrpModel* pModel = *(RPGrpModel**)(pObj->pObj_0x40 + 0xA8);

    fn_8026EB8C(pObj->pObj_0x48);
    pModel->UpdateFrame();
    pModel->Calc();
}

/**
 * @brief Copies the data into the object at offset 0x64
 *
 * @param pObj Object
 * @param pSrc Source data
 */
extern "C" void fn_80259124(Unk802590E0* pObj, Unk80259124* pSrc) {
    *(Unk80259124*)pObj->pObj_0x64 = *pSrc;
}

/**
 * @brief Sets the transform of the model
 *
 * @param pObj Object
 * @param pPos Position
 */
extern "C" void fn_80259164(Unk802590E0* pObj, const f32* pScale, const nw4r::math::MTX34* pMtx) {
    RPGrpModel* pModel = *(RPGrpModel**)(pObj->pObj_0x40 + 0xA8);
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
    }

    nw4r::math::VEC3* pBaseScale = (nw4r::math::VEC3*)((u8*)pModel + 0x20);
    pBaseScale->x = pScale[0];
    pBaseScale->y = pScale[1];
    pBaseScale->z = pScale[2];
}

/**
 * @brief Sets the value and the shift mask
 *
 * @param pObj Object
 * @param value Value
 * @param shift Shift amount
 */
extern "C" void fn_802591CC(Unk802590E0* pObj, u32 value, s32 shift) {
    *(u32*)((u8*)pObj + 0x104) = value;

    if (shift < 0) {
        *(u32*)((u8*)pObj + 0x108) = 0;
    } else {
        *(u32*)((u8*)pObj + 0x108) = 1 << shift;
    }
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_802591F4(Unk802590E0* pObj) {
    fn_801F8E7C(*(void**)(lbl_804BF730 + 0x90), pObj->pObj_0x38);

    if (fn_801F8DC4() == 0) {
        *(u8*)((u8*)pObj + 0xF5) = 0;
    } else {
        *(u8*)((u8*)pObj + 0xF5) = 1;
    }
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_8025924C(Unk802590E0* pObj) {
    fn_801F8E7C(*(void**)(lbl_804BF730 + 0x90), pObj->pObj_0x38);

    if (fn_801F8DD4() == 0) {
        *(u8*)((u8*)pObj + 0xF5) = 0;
    } else {
        *(u8*)((u8*)pObj + 0xF5) = 1;
    }
}

/**
 * @brief Selects the kokeshi location of the object
 *
 * @param pObj Object
 * @param pLocation Location output
 */
extern "C" void fn_802592A4(Unk802590E0* pObj, RPSysKokeshiGenInfo* pInfo) {
    u8* pSoundHandle = *(u8**)(lbl_804BF730 + 0x90);
    RPSysMiddleDB* pMiddleDB = *(RPSysMiddleDB**)(pSoundHandle + 0x8);

    u8 playerNo = *(u32*)((u8*)pObj + 0x104);
    pInfo->SetViewNo(*(u8*)((u8*)pObj + 0xF7));

    if (*(u32*)((u8*)pObj + 0x34) == 0) {
        pInfo->SetPlayerNo(playerNo);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Player);
        return;
    }

    RPSysKokeshiLocation location;
    if (*(s32*)((u8*)pObj + 0x30) == 1 && RPSysKokeshiManager::GetOfficialDBValidNum() != 0) {
        location.SetDataSource(RFLDataSource_Official);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
        pInfo->SetLocation(location);
        return;
    }

    fn_801F8E7C(pSoundHandle, pObj->pObj_0x38);
    u32 value = fn_801F8DEC();
    *(u32*)((u8*)pObj + 0x3C) = value;
    *(u16*)((u8*)pMiddleDB + 0xC) = value;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
    pInfo->SetLocation(location);
}

/**
 * @brief Gets the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" void* fn_802593C8(Unk802590E0* pObj) {
    void* pSoundHandle = *(void**)(lbl_804BF730 + 0x90);
    RPSysKokeshiGenInfo info = ((RPSysKokeshi*)pObj->pObj_0x40)->GetGenInfo();

    if (info.GetLocation().GetDataSource() == RFLDataSource_Middle) {
        fn_801F8E7C(pSoundHandle, pObj->pObj_0x38);
        return (void*)fn_801F8D70();
    }

    return pObj->pObj_0x40 + 0x68;
}

/**
 * @brief Tests the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" int fn_80259538(Unk802590E0* pObj) {
    RPSysKokeshiGenInfo info = ((RPSysKokeshi*)pObj->pObj_0x40)->GetGenInfo();
    if (info.GetLocation().GetDataSource() == RFLDataSource_Official) {
        return 1;
    }
    return 0;
}

/**
 * @brief Marks the object as ready
 *
 * @param pObj Object
 */
extern "C" void fn_8025967C(Unk802590E0* pObj) {
    *(u8*)((u8*)pObj + 0x154) = 1;
}

// TODO(fork): 90.38% scheduling: instruction set and size match retail (63 instructions, 0xFC bytes); only
// the position of the two argument loads for fn_801C141C and of the 0x11C store differ.
/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80259688(Unk802590E0* pObj) {
    {
        f32 zero = lbl_804C3418;
        *(f32*)((u8*)pObj + 0x78) = zero;
        *(f32*)((u8*)pObj + 0x74) = zero;
        *(f32*)((u8*)pObj + 0x70) = zero;
        *(f32*)((u8*)pObj + 0xF0) = zero;
        *(f32*)((u8*)pObj + 0xEC) = zero;
        *(f32*)((u8*)pObj + 0xE8) = zero;
    }

    fn_801BEB18((u8*)pObj + 0x7C);
    fn_801BEB18((u8*)pObj + 0xAC);

    {
        f32 zero = lbl_804C3418;
        f32 one = lbl_804C3408;
        *(u32*)((u8*)pObj + 0x11C) = 0;
        *(f32*)((u8*)pObj + 0x118) = one;
        *(f32*)((u8*)pObj + 0x120) = zero;
        *(u8*)((u8*)pObj + 0x124) = 0;
        *(f32*)((u8*)pObj + 0x128) = zero;
        *(f32*)((u8*)pObj + 0x144) = one;
        *(f32*)((u8*)pObj + 0x150) = zero;
        *(f32*)((u8*)pObj + 0x14C) = zero;
        *(f32*)((u8*)pObj + 0x148) = zero;
    }

    fn_801C141C(pObj->pObj_0x40, *(u8*)((u8*)pObj + 0xF5));
    *(u8*)(*(u8**)(pObj->pObj_0x40 + 0xA8) + 3) = 0xC;
    *(u8*)(*(u8**)(pObj->pObj_0x40 + 0xA8) + 4) = 0xC;
    *(u8*)(*(u8**)(pObj->pObj_0x40 + 0xA4) + 3) = 0xC;
    *(u8*)(*(u8**)(pObj->pObj_0x40 + 0xA4) + 4) = 0xC;
    fn_801C1444(pObj->pObj_0x40)[3] = 0xC;
    fn_801C1444(pObj->pObj_0x40)[4] = 0xC;
    fn_801C143C(pObj->pObj_0x40)[3] = 0xC;
    fn_801C143C(pObj->pObj_0x40)[4] = 0xC;
}

/**
 * @brief Forwards the call to the model
 *
 * @param pObj Object
 * @param arg0 First argument
 * @param arg1 Second argument
 */
extern "C" void fn_80259784(Unk802590E0* pObj, u32 arg0, u32 arg1, u16 arg2) {
    u8* pModel = *(u8**)(pObj->pObj_0x40 + 0xA8);
    ((AnmVirtual*)(*(u8**)(pModel + 0x2C)))->v2(0, (u16)arg0, arg2, (const char*)arg1, 0);
}

/**
 * @brief Creates the model data of the object
 */
extern "C" void fn_802597B0() {
    void* pData = fn_801C15D4(lbl_804BF698, lbl_804BDEF0, 0);

    RPGrpModelResManager::GetCurrent()->CreateData(
        (RPGrpModelResManager::Type)0xC, pData, 0);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802597F0() {}
