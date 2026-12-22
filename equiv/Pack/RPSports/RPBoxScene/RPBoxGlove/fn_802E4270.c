// Behaviour-equivalent tier: copies the matrix of the glove's indexed sub-object into the caller's
// matrix. The index is the next entry of the sub-object's id table, read from lbl_804A97A8 + 0x12.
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

// Extern Data
extern u8 lbl_804A97A8[];

/**
 * @brief Copies the matrix of the indexed sub-object
 */
extern "C" void fn_802E4270(GloveObj* pObj, void* pMtx) {
    u16 index = *(u16*)(lbl_804A97A8 + 0x12) + 1;

    PSMTXCopy((const f32 (*)[4])pObj->mpSub->v40(index), (f32 (*)[4])pMtx);
}
