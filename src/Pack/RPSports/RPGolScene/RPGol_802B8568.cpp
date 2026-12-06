#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_802908E8(u32 a, RPGrpHandle model, const char* pName, u32 b,
                            u32 c, u32 d, u32 e, u32 f, u32 g);
extern "C" void fn_80290588(u32 a, RPGrpHandle model, u32 b,
                            const char* pName, u32 c);

// Extern Data
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C4998;
extern char* lbl_804BE8B8;
extern char* lbl_804BE8BC;
extern char* lbl_804BE8C0;

/**
 * @brief Object whose virtual functions this unit calls
 */
struct Unk802B8568Obj {
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40
    virtual void VF_0x44(); // at 0x44
    virtual void VF_0x48(); // at 0x48
    virtual void VF_0x4C(u32 arg); // at 0x4C
};

/**
 * @brief Updates the object owned by this unit and calls its virtual function
 *
 * @param pObj Object
 */
extern "C" void fn_802B8568(u8* pObj) {
    u8* pCtx = *(u8**)(lbl_804BF8D0 + 0x334);
    u8* pUnk = *(u8**)(pObj + 0xB8);

    *(u32*)(pUnk + 0x70) = 1 << *(u32*)(pCtx + 0x84);

    (*(Unk802B8568Obj**)(pObj + 0xB8))->VF_0x4C(0x41);
}

/**
 * @brief Creates the object's models and configures them
 *
 * @param pObj Object
 */
extern "C" void fn_802B8CCC(u8* pObj) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE8B8, RPGolResourceManager::EArchive_GameCommon);

    fn_802908E8((u32)(pObj + 0x14), model, lbl_804BE8BC, 1, 3, 1, 0, 0, 1);
    fn_802908E8((u32)(pObj + 0x64), model, lbl_804BE8C0, 1, 3, 1, 0, 0, 1);
    fn_80290588((u32)(pObj + 0x64), model, 3, lbl_804BE8C0, 1);
    fn_80290588((u32)(pObj + 0x64), model, 1, lbl_804BE8C0, 0);
}

/**
 * @brief Tears down the object's sub-objects unless the scene is in a special state
 *
 * @param pObj Object
 */
extern "C" void fn_802B888C(u8* pObj) {
    u16 state = *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C);
    BOOL skip = state == 6 || state == 10 || state == 11;

    if (!skip) {
        if (*(s32*)(pObj + 0x10) != 0) {
            fn_802904BC(pObj + 0x64);
            fn_802902CC(pObj + 0x64);
        }
        fn_802904BC(pObj + 0x14);
        fn_802902CC(pObj + 0x14);
    }
}

/**
 * @brief Generates a random index in the range [11, 15]
 */
extern "C" u32 fn_802B859C() {
    return (u32)(lbl_804C4998 * RPUtlRandom::getF32()) + 11;
}

/**
 * @brief Generates a random index in the range [6, 10]
 */
extern "C" u32 fn_802B8620() {
    return (u32)(lbl_804C4998 * RPUtlRandom::getF32()) + 6;
}

/**
 * @brief Generates a random index in the range [1, 5]
 */
extern "C" u32 fn_802B86A4() {
    return (u32)(lbl_804C4998 * RPUtlRandom::getF32()) + 1;
}

// Extern Functions
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" void fn_802A3894(nw4r::math::VEC2* pOut, f32 rad);

// Extern Data
extern "C" f32 lbl_804C499C;
extern "C" f32 lbl_804C49A0;
extern "C" f32 lbl_804C49A4;
extern "C" f32 lbl_804C49A8;
extern "C" f32 lbl_804C49AC;
extern "C" f32 lbl_804C49B0;
extern "C" f32 lbl_804C49B4;

// TODO(fork): 95.39% registers: retail keeps the scaled vec.y in f1 for pOut->z (no stack reload) and
// sets the hidden flag with `li r4, 1` where we move through r3; both are allocation, not source shape.
/**
 * @brief Computes a player-relative vector on the ground plane
 *
 * @param pObj Object
 * @param pOut Destination vector
 * @param pos Position along the player's axis
 */
extern "C" void fn_802B8728(u8* pObj, nw4r::math::VEC3* pOut, f32 pos) {
    f32 v = fn_802A3CF4(
        lbl_804C49A4,
        ((f32) * (s32*)(pObj + 0x10) - lbl_804C499C) / lbl_804C49A0);
    f32 scale = lbl_804C49A0 * v + lbl_804C499C;

    f32 range = lbl_804C49A8 - lbl_804C499C;
    pos -= *(f32*)(*(u8**)((u8*)lbl_804BF8D0 + 0x334) + 0x58);

    f32 t;
    if (lbl_804C499C == range) {
        t = lbl_804C49AC;
    } else {
        t = lbl_804C49AC + lbl_804C49B0 * (pos - lbl_804C499C) / range;
    }

    scale *= fn_8029683C(t, lbl_804C49AC, lbl_804C49B4);

    s32 mode = *(u16*)(*(u8**)((u8*)lbl_804BF8D0 + 0x334) + 0x6C) + 0xFFFA;
    BOOL bHidden = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;
    if (bHidden) {
        scale = 0.0f;
    }

    nw4r::math::VEC2 vec;
    fn_802A3894(&vec, *(f32*)(pObj + 0x8));
    vec.x *= scale;
    vec.y *= scale;

    pOut->x = vec.x;
    pOut->y = 0.0f;
    pOut->z = vec.y;
}
