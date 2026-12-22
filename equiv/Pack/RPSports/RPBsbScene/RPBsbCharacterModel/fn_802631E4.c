// Behaviour-equivalent tier: resets the state of the character model and
// releases the sub-objects it drives. Zeroes the transform and motion vectors,
// resets the four matrices, the state flags and the counters, then calls
// into the sub-objects that exist.
#include <types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>

// Declarations of functions defined in other units
extern "C" void fn_80259688(void* pObj);
extern "C" void fn_801BEB18(void* pObj);

// Declarations of data defined in other units
extern "C" const f32 lbl_804C3660;
extern "C" f32 lbl_804C3664;
extern "C" f32 lbl_804C366C;

/**
 * @brief Object whose virtual table pointer sits at 0x28, with six slots
 */
struct UnkVirt28Base {
    u8 pad_00[0x28]; // at 0x0
};

class UnkVirt28 : public UnkVirt28Base {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4(void* pObj);
    virtual void V5();
};

/**
 * @brief Resets the character model's state and the sub-objects it drives
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802631E4(Unk80260314Obj* pObj) {
    fn_80259688(pObj);

    pObj->mUnk164.z = lbl_804C3660;
    pObj->mUnk164.y = lbl_804C3660;
    pObj->mUnk164.x = lbl_804C3660;
    pObj->mUnk170.z = lbl_804C3660;
    pObj->mUnk170.y = lbl_804C3660;
    pObj->mUnk170.x = lbl_804C3660;
    pObj->mUnk17C.z = lbl_804C3660;
    pObj->mUnk17C.y = lbl_804C3660;
    pObj->mUnk17C.x = lbl_804C3660;
    *(f32*)&pObj->unk188[8] = lbl_804C3660;
    *(f32*)&pObj->unk188[4] = lbl_804C3660;
    *(f32*)&pObj->unk188[0] = lbl_804C3660;
    pObj->mUnk194.x = lbl_804C366C;
    pObj->mUnk194.y = lbl_804C3660;
    pObj->mUnk194.z = lbl_804C366C;
    pObj->mUnk1A0.x = lbl_804C3660;
    pObj->mUnk1A0.y = lbl_804C3664;
    pObj->mUnk1A0.z = lbl_804C3660;
    *(f32*)&pObj->unk1AC[0] = lbl_804C3660;
    *(f32*)&pObj->unk1AC[4] = lbl_804C3664;
    *(f32*)&pObj->unk1AC[8] = lbl_804C3660;
    pObj->mUnk1C4.z = lbl_804C3660;
    pObj->mUnk1C4.y = lbl_804C3660;
    pObj->mUnk1C4.x = lbl_804C3660;
    pObj->mUnk1D0.z = lbl_804C3660;
    pObj->mUnk1D0.y = lbl_804C3660;
    pObj->mUnk1D0.x = lbl_804C3660;

    fn_801BEB18(&pObj->mMtx1DC);

    pObj->mUnk3FD = 0;
    pObj->mUnk224 = lbl_804C3660;
    pObj->mUnk228 = lbl_804C3660;
    pObj->mUnk22C = lbl_804C3660;
    pObj->mUnk3FE = 0;
    pObj->mUnk3FF = 0;
    pObj->mUnk400 = -1;
    *(s32*)&pObj->unk404[0] = -1;
    pObj->mUnk248 = 0;
    pObj->mUnk24C = -1;

    fn_801BEB18(&pObj->mMtx25C);
    fn_801BEB18(&pObj->mMtx294[0]);
    fn_801BEB18(&pObj->mMtx294[1]);
    fn_801BEB18(&pObj->mMtx294[2]);
    fn_801BEB18(&pObj->mMtx324[0]);
    fn_801BEB18(&pObj->mMtx324[1]);
    fn_801BEB18(&pObj->mMtx324[2]);

    pObj->mUnk3E0 = 0;
    pObj->mUnk3C8 = lbl_804C3660;
    pObj->mUnk3C4 = lbl_804C3660;
    pObj->mUnk3C0 = lbl_804C3660;
    pObj->mUnk3CC.z = lbl_804C3660;
    pObj->mUnk3CC.y = lbl_804C3660;
    pObj->mUnk3CC.x = lbl_804C3660;
    pObj->mUnk3BC = lbl_804C3660;
    pObj->mUnk3B8 = lbl_804C3660;
    pObj->mUnk3B4 = lbl_804C3660;
    *(f32*)&pObj->unk218[8] = lbl_804C3660;
    *(f32*)&pObj->unk218[4] = lbl_804C3660;
    *(f32*)&pObj->unk218[0] = lbl_804C3660;
    pObj->mUnk3E1 = 0;
    pObj->unk404[4] = 0;
    pObj->mUnk409 = 0;
    pObj->mUnk3E4 = lbl_804C3660;
    pObj->mUnk3E8 = lbl_804C3660;
    *(f32*)&pObj->unk3EC[12] = lbl_804C3660;
    *(s32*)&pObj->unk3EC[4] = 0;
    *(s32*)&pObj->unk3EC[8] = 0;
    pObj->mUnk40C = 0;
    pObj->mUnk410 = 0;

    if (pObj->mpMtx258 != NULL) {
        pObj->mpMtx258->unk14();
    }
    if (pObj->mpMtx28C != NULL) {
        pObj->mpMtx28C->unk14();
    }
    if (pObj->mpMtx290 != NULL) {
        pObj->mpMtx290->unk14();
    }
    if (pObj->mpUnk238 != NULL) {
        pObj->mpUnk238->forceKill();
    }
    if (pObj->mpUnk23C != NULL) {
        pObj->mpUnk23C->forceKill();
    }
    if (pObj->mpUnk230 != NULL) {
        ((UnkVirt28*)pObj->mpUnk230)->V5();
    }
}
