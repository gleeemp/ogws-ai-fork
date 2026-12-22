#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <egg/math/eggMatrix.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_80259A50(void* pObj, int arg);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern const f32 lbl_804C3660;
extern "C" void fn_801C1908(void* pObj);
extern "C" s32 fn_801C1838(void* pObj, int a, int b, int c, int d, int e);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int arg);

// Extern Data
extern u32 lbl_803C5C10[];
extern "C" void fn_801C1794(void* pObj, void* pMtx, void* pOut);
extern "C" void fn_801C1784(void* pObj);

// File-scope vector constants
static RPUtlVec3 sVec70D4(2.6f, 0.0f, 0.0f);
static RPUtlVec3 sVec70E0(0.0f, 10.0f, 0.0f);
static RPUtlVec3 sVec70EC(3.5f, 3.5f, 3.5f);
RPUtlVec3 lbl_804A711C(-12.0f, -1.0f, 0.0f);
RPUtlVec3 lbl_804A7134(-4.0f, -1.0f, 0.0f);
RPUtlVec3 lbl_804A714C(2.0f, 2.0f, 0.0f);
static RPUtlVec3 sVec7104(-0.5f, -0.5f, 1.0f);
RPUtlVec3 lbl_804A717C(2.6f, 0.03f, 0.7f);
static RPUtlVec3 sVec711C(3.0f, 0.0f, 2.0f);
static RPUtlVec3 sVec7128(2.0f, 0.0f, 0.0f);
EGG::Matrix34f lbl_804A71B8;
RPUtlVec3 lbl_804A71F4(0.0f, -0.1f, 0.0f);
// TODO(fork): untyped bytes at 0x138 between the registered statics
u8 lbl_804A7200[0x60];
static RPUtlVec3 sVec7238;
static RPUtlVec3 sVec7244;
static RPUtlVec3 sVec7250;
// TODO(fork): untyped bytes at 0x1E0 between the registered statics
u8 lbl_804A72A8[0x60];
static RPUtlVec3 sVec72E8;
s8 lbl_804BF7CC;
s8 lbl_804BF7CD;
extern const f32 lbl_804C3664;

/**
 * @brief Object of the functions of this unit
 */
struct Unk80263878 {
    u8 pad00[0x4];       // at 0x00
    RPGrpModel* mpModel; // at 0x04
};

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263878(void* pObj, int size) {
    if (pObj != NULL) {
        fn_80259A50(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Sets two of the bytes the model draws with
 *
 * @param pObj Object whose model to update
 */
extern "C" void fn_80263AC8(Unk80263878* pObj) {
    pObj->mpModel->unk3 = 12;
    pObj->mpModel->unk4 = 12;
}

/**
 * @brief Initializes the two bases of the object
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80263A10(void* pObj) {
    fn_801C178C(pObj);
    fn_801C177C(pObj);
}

/**
 * @brief Sets the transform of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80263A44(void* pObj) {
    static RPUtlVec3 sVec(1.0f, 1.0f, 1.0f);

    fn_801C1794(pObj, &sVec, (char*)pObj + 8);
    fn_801C1784(pObj);
}

/**
 * @brief Sets up the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a First argument
 * @param b Second argument
 */
extern "C" void fn_80263BFC(void* pObj, int a, int b) {
    fn_801C1838(pObj, a, b, 0, 0, 0);
    fn_801C17F8(pObj);
}

/**
 * @brief Empty virtual function
 */
extern "C" void fn_80263CD0() {}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263C3C(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_80263C94(void* pObj) {
    fn_801C1908(pObj);
    *(u32*)pObj = (u32)lbl_803C5C10;
    return pObj;
}

/**
 * @brief The animation object's vtable, as far as its registration slot
 * @details The object is an RPGrpModelAnm, whose vtable pointer sits after its
 * 0x68 bytes of data. Configure and Regist are declared only to reach slot
 * 0x10, the registration call this unit makes.
 */
class Unk80263AE0Anm {
public:
    u8 unk00[0x68]; // at 0x0

    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC

    // TODO(fork): R13 kept, retail passes a fifth (zero) word to this slot,
    // whose function - RegistFromResFile(...UsUsPCc) at vtable +0x10 - takes
    // four: widening the declaration needs its definitions in
    // RPGrpModelAnmImplement.cpp, outside this unit's files.
    virtual void VF_0x10(s32 anm, s32 idx, u16 handle, s32 pName,
                         s32 flag); // at 0x10
};

/**
 * @brief Sets up the animation of the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a1 First argument
 * @param a2 Second argument
 * @param a3 Unused fourth argument
 * @param a4 Frame of the animation
 */
extern "C" void fn_80263AE0(Unk80263878* pObj, s32 a1, s32 a2, s32, s32 a4) {
    RPGrpModelAnm* pAnm;
    s32 idx;

    idx = fn_801C1838(pObj, a1, a2, 0, 0, 0);
    fn_801C17F8(pObj);
    pAnm = pObj->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 1);
    ((Unk80263AE0Anm*)pAnm)->VF_0x10(2, 0, (u16)idx, a2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexPat, 0, lbl_804C3660);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexPat, 0, lbl_804C3660);
    pAnm->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, (f32)a4);
}

/**
 * @brief Object constructed by fn_802638D0
 */
struct Unk802638D0 {
    u8 pad0[0x28];            // at 0x0
    u32 mVtbl28;              // at 0x28
    u32 mVtbl2C;              // at 0x2C
    u8 pad30[0x230 - 0x30];   // at 0x30
    s32 m230;                 // at 0x230
    s32 m234;                 // at 0x234
    s32 m238;                 // at 0x238
    s32 m23C;                 // at 0x23C
    s32 m240;                 // at 0x240
    s32 m244;                 // at 0x244
    u8 m248;                  // at 0x248
    u8 pad249[0x24C - 0x249]; // at 0x249
    s32 m24C;                 // at 0x24C
    s32 m250;                 // at 0x250
    s32 m254;                 // at 0x254
    s32 m258;                 // at 0x258
    u8 pad25C[0x28C - 0x25C]; // at 0x25C
    s32 m28C;                 // at 0x28C
    s32 m290;                 // at 0x290
    u8 pad294[0x3E0 - 0x294]; // at 0x294
    u8 m3E0;                  // at 0x3E0
    u8 pad3E1[0x3E4 - 0x3E1]; // at 0x3E1
    f32 m3E4;                 // at 0x3E4
    f32 m3E8;                 // at 0x3E8
    u8 pad3EC[0x3F8 - 0x3EC]; // at 0x3EC
    f32 m3F8;                 // at 0x3F8
    u8 m3FC;                  // at 0x3FC
    u8 pad3FD[0x3FE - 0x3FD]; // at 0x3FD
    u8 m3FE;                  // at 0x3FE
    u8 m3FF;                  // at 0x3FF
    s32 m400;                 // at 0x400
    s32 m404;                 // at 0x404
    u8 m408;                  // at 0x408
    u8 m409;                  // at 0x409
};

extern u32 lbl_803C5B7C[];
extern const f32 lbl_804C367C;
extern const f32 lbl_804C3684;
extern const f32 lbl_804C3688;
extern "C" u8* fn_80259AAC(void* pObj, int arg);
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 x, f32 y, f32 z);

/**
 * @brief Constructs the object and sets up its transform
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_802638D0(Unk802638D0* pObj) {
    EGG::Matrix34f mtx;

    fn_80259AAC(pObj, 7);
    pObj->mVtbl28 = (u32)lbl_803C5B7C;
    pObj->mVtbl2C = (u32)lbl_803C5B7C + 0x18;
    pObj->m230 = 0;
    pObj->m234 = 0;
    pObj->m238 = 0;
    pObj->m23C = 0;
    pObj->m240 = 0;
    pObj->m244 = 0;
    pObj->m248 = 0;
    pObj->m24C = -1;
    pObj->m250 = 0;
    pObj->m254 = 0;
    pObj->m258 = 0;
    pObj->m28C = 0;
    pObj->m290 = 0;

    f32 fzero = lbl_804C3660;

    pObj->m3E0 = 0;
    pObj->m3E4 = fzero;
    pObj->m3E8 = fzero;
    pObj->m3F8 = fzero;
    pObj->m3FC = 1;
    pObj->m3FE = 0;
    pObj->m3FF = 0;
    pObj->m400 = -1;
    pObj->m404 = -1;
    pObj->m408 = 0;
    pObj->m409 = 0;
    fn_801BEB18(&lbl_804A71B8);
    fn_801BEB00(&lbl_804A71B8, lbl_804C3684, lbl_804C3660, lbl_804C3660);

    static RPUtlVec3 sVec(2.2f, 5.0f, 2.2f);

    mtx.makeS(sVec);
    PSMTXConcat(mtx, lbl_804A71B8, lbl_804A71B8);
    return pObj;
}
