#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, void* pSource);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" f32 fn_8020634C(f32 value);
extern "C" void fn_8027BB94(void* pObj, u32 arg);
extern "C" void fn_801BFD20(void* pObj);

// Extern Data
extern const f32 lbl_804C38E8;
extern const f32 lbl_804C38EC;
extern f32 lbl_804BE390;

/**
 * @brief Timer sub-object updated by fn_80275110
 *
 * The 0x38-byte object fn_80275384 constructs: a node base, the state machine
 * at 0x18, its timer at 0x1C, the count at 0x24, the timer group manager at
 * 0x28 and the direction at 0x2C.
 *
 * TODO(fork): placeholder name, as in the unit's source.
 */
struct Unk80275384 {
    void* mpVtbl;             // at 0x0
    char unk04[0x14 - 0x04];   // at 0x4
    void* mp14;               // at 0x14
    u32 m18;                  // at 0x18
    f32 m1C;                  // at 0x1C
    f32 m20;                  // at 0x20
    u32 m24;                  // at 0x24
    RPBsbTimerGroupMgr* mp28; // at 0x28
    nw4r::math::VEC3 m2C;     // at 0x2C
};

/**
 * @brief Advances the object's timer and forwards its count
 *
 * @param pObj Object
 * @return Always 0
 */
extern "C" s32 fn_80275110(Unk80275384* pObj) {
    nw4r::math::VEC3 pos;
    f32 time;

    fn_80254AD0(&pos, (void*)pObj->mp28->mUnk08);

    switch (pObj->m18) {
    case 0: {
        pos.y = lbl_804C38E8;

        Vec vec;
        nw4r::math::VEC3 dir;
        fn_801BF1CC(&dir, &pos, &pObj->m2C);

        vec.x = dir.x;
        vec.y = dir.y;
        vec.z = dir.z;

        f32 mag = PSVECMag(&vec);
        f32 value = pObj->m20 * mag;
        s32 count = (s32)value;
        pObj->m24 = count;

        f32 scaled = fn_8020634C((f32)count);
        time = pObj->m1C + lbl_804BE390;
        f32 limit = lbl_804C38EC;
        pObj->m1C = time;
        pObj->m24 = (s32)scaled;

        if (time > limit) {
            pObj->m1C = limit;
        }
        break;
    }
    case 2: {
        time = pObj->m1C - lbl_804BE390;
        pObj->m1C = time;

        if (time < lbl_804C38E8) {
            pObj->m1C = lbl_804C38E8;
            fn_801BFD20(pObj);
        }
        break;
    }
    }

    fn_8027BB94(pObj->mp14, pObj->m24);
    return 0;
}
