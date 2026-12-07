#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMatoPin.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

// Extern Functions
extern "C" void fn_802902CC(RPGolMapObjNode* pObj);

/**
 * @brief Starts this object's pin animation if it is enabled
 *
 * @param pObj Object
 */
extern "C" void fn_802C6E70(RPGolMapObjMatoPin* pObj) {
    if (pObj->unk50 != 0) {
        fn_802902CC(pObj);
    }
}

/**
 * @brief Calls a virtual function and converts its result to an integer
 *
 * @param pObj Object
 */
extern "C" int fn_802C6E28(RPGolMapObjMatoPin* pObj) {
    return (int)pObj->mpModel->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Clr,
                                                       0);
}

/**
 * @brief Resets the pin and releases its resources
 *
 * @param pObj Object
 */
// Extern Functions
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a4,
                            int a5, int a6, int a7, int a8, int a9);
extern "C" void fn_80290588(void* pObj, u16 model, int a3, const char* pName,
                            int a5);

// Extern Data
extern "C" const char* lbl_804BE8C8;
extern "C" const char* lbl_804BE8CC;
extern "C" u8 lbl_804C3F7D;

/**
 * @brief Sets up this object's model
 *
 * @param pObj Object
 */
extern "C" void fn_802C7234(RPGolMapObjMatoPin* pObj) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE8C8, RPGolResourceManager::EArchive_GameCommon);
    fn_802908E8(pObj, model, lbl_804BE8CC, 1, 0, 1, 0x108, 0, 1);
    fn_80290588(pObj, model, 1, lbl_804BE8CC, 1);
    // TODO(fork): R4 kept: the byte at 0x4 of RPGrpModel is a protected
    // placeholder member (RPGrpModel.h) with no accessor to reach it through.
    *(u8*)((u8*)pObj->mpModel + 4) = lbl_804C3F7D;
}

// Extern Functions
extern "C" void fn_80290A48(RPGolMapObjMatoPin* pObj);

// Extern Data
extern "C" u32 lbl_803C8928[];
extern "C" char lbl_8038FAA0[];

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
// TODO(fork): R13 kept for the vtable store below: RPGolMapObjNode's
// constructor is called by name (fn_80290A48), so this stays a free function
// and the vptr is stored by hand.
extern "C" u8* fn_802C72C4(RPGolMapObjMatoPin* pObj) {
    fn_80290A48(pObj);
    *(u32*)pObj = (u32)lbl_803C8928;
    pObj->mpEffects[0] = new RPSysEffect(lbl_8038FAA0 + 0x22, 0, 0);
    pObj->mpEffects[1] = new RPSysEffect(lbl_8038FAA0 + 0x37, 0, 0);
    pObj->mpEffects[2] = new RPSysEffect(lbl_8038FAA0 + 0x48, 0, 0);
    return (u8*)pObj;
}

// Extern Functions
extern "C" void fn_80290580(void* pObj);
extern "C" void fn_802904BC(void* pObj);

// Extern Data
extern "C" f32 lbl_804C4C34;

// Object whose virtual functions are called
struct Unk802C6F64 {
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void VF_0x60();
    virtual void VF_0x64();
    virtual void VF_0x68();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void VF_0x74();
    virtual void VF_0x78();
    virtual void VF_0x7C();
    virtual void VF_0x80(void*);
    virtual void VF_0x84();
    virtual void VF_0x88();
    virtual void VF_0x8C();
};
