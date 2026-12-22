// Behaviour-equivalent tier: poses the glove's tracked matrix from the model node the sub-object reports
// for the next entry of its id table, then slides the matrix along its own Y axis. UNTESTED: the unit
// builds this function with paired-single code, so no emulator trial can run it.
#include <types.h>

#include <nw4r/math.h>

#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

//! Sub-object with the pose interface (mwcc puts its vtable pointer after the data)
struct UnkGloveSub {
    u8 pad_00[0x44]; // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(u16 arg);
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void* v40(u16 arg);
    virtual void* v44(u16 arg);
};

//! Object the glove drives: its sub-object is reached at 0xC
struct GloveObj {
    u8 pad_00[0xC];      // at 0x0
    UnkGloveSub* mpSub;  // at 0xC
};

// Extern Functions
extern "C" void fn_802E2A84(u32 arg0, void* pMtx, void* pSrc, u32 arg3);

// Extern Data
extern u8 lbl_804A97A8[];
extern f32 lbl_804C4FF0;

/**
 * @brief Poses the tracked matrix of the glove's current hand
 */
extern "C" void fn_802E42C8(GloveObj* pObj, f32* pMtx) {
    nw4r::math::VEC3 axis;
    u16 index = *(u16*)(lbl_804A97A8 + 0x12) + 1;
    const nw4r::math::MTX34* pWorldMtx = (const nw4r::math::MTX34*)pObj->mpSub->v40(index);
    f32 scale = lbl_804C4FF0;

    fn_802E2A84(1, pMtx, (void*)pWorldMtx, 1);

    axis.x = pMtx[1];
    axis.y = pMtx[5];
    axis.z = pMtx[9];
    pMtx[3] = axis.x * scale + pMtx[3];
    pMtx[7] = axis.y * scale + pMtx[7];
    pMtx[11] = axis.z * scale + pMtx[11];
}
