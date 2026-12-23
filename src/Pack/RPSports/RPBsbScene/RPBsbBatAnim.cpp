#include <types.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPUtility/RPUtlKokeshi.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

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
 * @brief Leading part of the object, up to the model callback base
 *
 * TODO(fork): placeholder view of an unnamed class; only the members this
 * unit reaches are declared.
 */
class UnkBatAnimHead {
public:
    char unk00[0x40];           // at 0x0
    RPSysKokeshi* mpBody;       // at 0x40
    void* mpUnk44;             // at 0x44
    void* mpUnk48;             // at 0x48
    char unk4C[0xF8 - 0x4C];    // at 0x4c
    u32 mUnkF8;                // at 0xf8
    char unkFC[0x100 - 0xFC];   // at 0xfc
    u32 mUnk100;               // at 0x100
    char unk104[0x144 - 0x104]; // at 0x104
    void* mpUnk144;            // at 0x144
    char unk148[0x164 - 0x148]; // at 0x148
};

/**
 * @brief Object operated on by this unit
 *
 * The model callback base sits at 0x164: retail adjusts the object pointer by
 * that offset, with a null check, before passing it to RPGrpModel::SetCallback.
 */
class UnkBatAnim : public UnkBatAnimHead, public IRPGrpModelCallback {
public:
    char unk168[0x2A8 - 0x168]; // at 0x168
    UnkBatAnimVt* mpUnk2A8;     // at 0x2a8
    u32 mUnk2AC;               // at 0x2ac
    void* mpUnk2B0;            // at 0x2b0
};

// Extern Data
extern char lbl_8038CB50[];
extern const char* lbl_803C5548[];

// Extern Functions
extern "C" void* fn_80254340(void* pObj);
extern "C" void fn_80258838(UnkBatAnim* pObj);
extern "C" void fn_802592A4(UnkBatAnim* pObj, RPSysKokeshiGenInfo* pInfo);
extern "C" void fn_802597F4(UnkBatAnim* pObj);
extern "C" void fn_802587FC(UnkBatAnim* pObj,
                            RPSysKokeshiOverloadInfo* pInfo);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(void* pObj);
extern "C" void fn_8026EC4C(void* pObj, void* pOther);
extern "C" u32 fn_8026EC18(void* pObj, const char* pName);
extern "C" void fn_80259784(UnkBatAnim* pObj, u16 idx, const char* pName,
                            u16 handle);
extern "C" u16 fn_802597B0(UnkBatAnim* pObj);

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

    pObj->mpBody = new Unk803C1848(&genInfo);
    fn_80258838(pObj);
    pObj->mpUnk2A8->vf0C();

    void* pSub = ::operator new(0x94);
    if (pSub != NULL) {
        pSub = fn_80254340(pSub);
    }
    pObj->mpUnk2B0 = pSub;
}

/**
 * @brief Initializes the model data of the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8025E93C(UnkBatAnim* pObj) {
    pObj->mpUnk2A8->vf10();

    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pObj, &info);
    fn_801C14EC(pObj->mpBody, &info);
    fn_801C144C(pObj->mpBody);

    fn_8026EC4C(pObj->mpUnk48, pObj->mpBody->GetBodyModel());
    pObj->mUnk100 = fn_8026EC18(pObj->mpUnk48, lbl_8038CB50 + 0x98);
    pObj->mUnkF8 = fn_8026EC18(pObj->mpUnk48, lbl_8038CB50 + 0x9E);

    pObj->mpBody->GetBodyModel()->GetModelAnm()->CreateBuffer(
        RPGrpModelAnm::Anm_Chr, 7);

    u16 num = fn_802597B0(pObj);
    fn_80259784(pObj, 0, lbl_803C5548[0], num);
    fn_80259784(pObj, 1, lbl_803C5548[1], num);
    fn_80259784(pObj, 2, lbl_803C5548[2], num);
    fn_80259784(pObj, 3, lbl_803C5548[3], num);
    fn_80259784(pObj, 4, lbl_803C5548[4], num);
    fn_80259784(pObj, 5, lbl_803C5548[5], num);
    fn_80259784(pObj, 6, lbl_803C5548[6], num);

    pObj->mpBody->GetBodyModel()->SetCallback(pObj);
}
