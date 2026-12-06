#include <types.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

/**
 * @brief Sub-object allocated by the constructor
 */
class UnkBatAnimSub {
public:
    UnkBatAnimSub();

private:
    u8 mData[0x94];
};

/**
 * @brief Object with virtuals at offsets 0xC and 0x10
 */
class UnkBatAnimVt {
public:
    virtual void vf08();  // at 0x8
    virtual void vf0C();  // at 0xC
    virtual void vf10();  // at 0x10
};

/**
 * @brief Object operated on by this unit
 */
struct UnkBatAnim {
    u8 pad_00[0x40];        // at 0x0
    RPSysKokeshi* mpBody;   // at 0x40
    void* mpUnk44;         // at 0x44
    void* mpUnk48;         // at 0x48
    u8 pad_4C[0xF8];       // at 0x4c
    void* mpUnk144;        // at 0x144
    u8 pad_148[0x160];     // at 0x148
    UnkBatAnimVt* mpUnk2A8; // at 0x2a8
    u32 mUnk2AC;           // at 0x2ac
    void* mpUnk2B0;        // at 0x2b0
};

/**
 * @brief Accessor for the protected animation member of the model
 */
class RPGrpModelAccessor : public RPGrpModel {
public:
    static RPGrpModelAnm* GetModelAnm(RPGrpModel* pModel) {
        return pModel->*(&RPGrpModelAccessor::mpModelAnm);
    }
};

// Extern Data
extern u32 lbl_8038CB50[];
extern u32 lbl_803C5548[];

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_80254340(void* pMem);
extern "C" void fn_80258838(UnkBatAnim* pObj);
extern "C" void fn_802592A4(UnkBatAnim* pObj, RPSysKokeshiGenInfo* pInfo);
extern "C" void fn_802597F4(UnkBatAnim* pObj);
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(void* pObj);
extern "C" void fn_8026EC4C(void* pObj, void* pOther);
extern "C" u32 fn_8026EC18(void* pObj, const void* pName);
extern "C" void fn_80259784(UnkBatAnim* pObj, u32 arg0, u32 arg1);
extern "C" u16 fn_802597B0(UnkBatAnim* pObj);

/**
 * @brief Initializes the model data of the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8025E93C(UnkBatAnim* pObj) {
    pObj->mpUnk2A8->vf10();

    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pObj, (u16*)&info);
    fn_801C14EC(pObj->mpBody, &info);
    fn_801C144C(pObj->mpBody);

    RPGrpModel* pModel = *(RPGrpModel**)((u8*)pObj->mpBody + 0xA8);
    fn_8026EC4C(pObj->mpUnk48, *(void**)((u8*)pModel + 0xA8));
    *(u32*)((u8*)pObj + 0x100) = fn_8026EC18(pObj->mpUnk48, &lbl_8038CB50[0x98 / 4]);
    *(u32*)((u8*)pObj + 0xF8) = fn_8026EC18(pObj->mpUnk48, &lbl_8038CB50[0x9E / 4]);

    RPGrpModelAnm* pAnm = RPGrpModelAccessor::GetModelAnm(pModel);
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 7);

    u16 num = fn_802597B0(pObj);
    for (int i = 0; i < 7; i++) {
        fn_80259784(pObj, i, lbl_803C5548[i]);
    }
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void fn_8025EAD4(UnkBatAnim* pObj) {
    fn_802597F4(pObj);

    RPSysKokeshiGenInfo genInfo;
    fn_802592A4(pObj, &genInfo);

    genInfo.SetBodyType(3);
    genInfo.SetHandType(1);
    genInfo.SetResolution((RFLResolution)0xE0);
    genInfo.SetExpressionFlag(0x21);

    pObj->mpBody = new RPSysKokeshi(&genInfo);
    fn_80258838(pObj);
    pObj->mpUnk2A8->vf0C();

    UnkBatAnimSub* pSub = new UnkBatAnimSub();
    pObj->mpUnk2B0 = pSub;
}
