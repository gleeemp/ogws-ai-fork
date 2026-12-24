#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel.h>
#include <string.h>
#include <types.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

// Declarations of data defined in this unit

// Declarations of functions defined in other units
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* pArg1, void* pArg2);
extern "C" u32 fn_801C1838(void* pObj0, void* pObj1, int value0, int value1,
                           int value2, int value3);
extern "C" void fn_801C18B0(void* pObj, int arg);

/**
 * @brief Scene driven by this unit
 */
class Unk802831B8Scene {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(); // at 0x18
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(); // at 0x20
    virtual void mUnk24(); // at 0x24
    virtual void mUnk28(); // at 0x28

    u8 pad_04[0x14];       // at 0x4
    RPSysLayout* mpLayout; // at 0x18
    u8 pad_1C[0x1C];       // at 0x1C
    u8 mUnk38;             // at 0x38
};

/**
 * @brief Object holding the model animation
 */
struct Unk8028370CInner {
    u8 pad_00[0x2C];     // at 0x0
    RPGrpModelAnm* pAnm; // at 0x2C
};

/**
 * @brief Scene with the object above at 0x4
 */
struct Unk8028370CScene {
    u8 pad_00[0x4];              // at 0x0
    Unk8028370CInner* pInner;   // at 0x4
};

/**
 * @brief Destroys this scene
 *
 * @param pObj Scene to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802838BC(Unk802831B8Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Sets up the three-screen panes of this scene
 */
extern "C" void fn_802838AC(void* pObj0, void* pObj1, int value) {
    fn_801C1838(pObj0, pObj1, value, 0, 0, 0);
}

/**
 * @brief Sets up the shape animations of this scene
 *
 * @param pObj Scene to set up
 * @param pArg1 First argument of the layout helper
 * @param pArg2 Second argument of the layout helper
 */
extern "C" void fn_802837DC(Unk802831B8Scene* pObj, void* pArg1, void* pArg2) {
    u32 idx = fn_801C1838((void*)pObj, pArg1, (int)pArg2, 0, 1, 0x7000);

    RPGrpModelAnm* pAnm = ((Unk8028370CScene*)pObj)->pInner->pAnm;
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Shp, 1);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Shp, 0, idx, (const char*)pArg2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_Shp, 0, 0.0f);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, 0.0f);
}

/**
 * @brief Sets up the texture-srt animations of this scene
 *
 * @param pObj Scene to set up
 * @param pArg1 First argument of the layout helper
 * @param pArg2 Second argument of the layout helper
 */
extern "C" void fn_8028370C(Unk802831B8Scene* pObj, void* pArg1, void* pArg2) {
    u32 idx = fn_801C1838((void*)pObj, pArg1, (int)pArg2, 0, 0, 0);

    RPGrpModelAnm* pAnm = ((Unk8028370CScene*)pObj)->pInner->pAnm;
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, idx, (const char*)pArg2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt, 0, 1.0f);
}

/**
 * @brief Toggles the flag at 0x38 and updates the object at +8
 */
extern "C" void fn_802836FC(Unk802831B8Scene* pObj) {
    pObj->mUnk38 = 0;

    fn_801BEB18(&pObj->pad_04[4]);
}

/**
 * @brief Registers the global object of this unit and sets up the scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283678(Unk802831B8Scene* pObj) {
    static RPUtlVec3 sVec87C4(1.0f, 1.0f, 1.0f);

    fn_801C1794(pObj, (f32*)&sVec87C4, &pObj->pad_04[4]);
    fn_801C1784(pObj);
}

/**
 * @brief Steps the blinking of this scene
 */
extern "C" void fn_80283638(Unk802831B8Scene* pObj) {
    fn_801C178C(pObj);

    if (pObj->mUnk38 != 0) {
        fn_801C177C(pObj);
    }
}

/**
 * @brief Constructor
 */
RPBsbGameAreaHit::RPBsbGameAreaHit()
    : mpUnk204(NULL), mpUnk208(NULL), mpUnk20C(NULL), mpUnk210(NULL), mUnk254(0), mUnk258(-1), mUnk25C(0), mUnk270(0), mUnk274(0), mUnk278(0.0f) {
    for (int i = 0; i < 5; i++) {
        mpPanels[i] = NULL;
    }

    mState6.set(this, &RPBsbGameAreaHit::VF_0x94, &RPBsbGameAreaHit::VF_0x98);
    mState7.set(this, &RPBsbGameAreaHit::VF_0x9C, &RPBsbGameAreaHit::VF_0xA0);
    mState8.set(this, &RPBsbGameAreaHit::VF_0xA4, &RPBsbGameAreaHit::VF_0xA8);
    mState9.set(this, &RPBsbGameAreaHit::VF_0xAC, &RPBsbGameAreaHit::VF_0xB0);
    mState10.set(this, &RPBsbGameAreaHit::VF_0xB4, &RPBsbGameAreaHit::VF_0xB8);
    mState11.set(this, &RPBsbGameAreaHit::VF_0xBC, &RPBsbGameAreaHit::VF_0xC0);
}

/**
 * @brief Destructor
 */
RPBsbGameAreaHit::~RPBsbGameAreaHit() {}
