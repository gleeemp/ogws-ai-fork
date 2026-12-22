#include <Pack/types_pack.h>

extern "C" int fn_802D98BC(void* pObj, int arg);
extern "C" void fn_802DA574(void* pObj);
extern "C" void fn_80302C38(void* pObj);
extern "C" void fn_803053C8(void* p1, void* p2, void* p3, void* p4, int p5);
extern "C" void PSMTXMultVec(const void* m, const void* src, void* dst);

extern f32 lbl_8038FBFC[3];
extern const f32 lbl_804C4E10;

/**
 * @brief Object driven by the boxing scene's update, with a vtable after a
 *        0x144 data prefix (MWCC places the vtable pointer there)
 *
 * fabricated: the class has no symbol; only the slots this function calls
 * are named, in vtable order.
 */
class Unk802DC27CPlayer {
public:
    char unk00[0x144];  // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(f32 value);
    virtual void v28();
    virtual void v2C();
    virtual void v30();
};

/**
 * @brief Scene object at 0xD0, its first word is a state and 0x10 a timer
 */
struct Unk802DC27CState {
    s32 mState;     // at 0x00
    char unk04[0xC];  // at 0x04
    f32 mTimer;     // at 0x10
    char unk14[0x38]; // at 0x14
    u8 mFlag;       // at 0x4C
};

/**
 * @brief Scene object driven by this unit
 */
struct Unk802DC27CObj {
    char unk00[0xC4];                 // at 0x00
    void* mpC4;                       // at 0xC4
    char unkC8[0x8];                  // at 0xC8
    Unk802DC27CState* mpD0;           // at 0xD0
    char unkD4[0xC];                  // at 0xD4
    Unk802DC27CPlayer* mpE0;          // at 0xE0
    Unk802DC27CPlayer* mpE4;          // at 0xE4
    Unk802DC27CPlayer* mpE8[2];       // at 0xE8
    Unk802DC27CPlayer* mpF0[2];       // at 0xF0
    char unkF8[0x4];                  // at 0xF8
    void* mpFC;                       // at 0xFC
    char unk100[0x2E2];               // at 0x100
    u8 mFlag3E2;                      // at 0x3E2
};

/**
 * @brief Updates the scene object of this unit
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC27C(Unk802DC27CObj* pObj) {
    u8 flag = fn_802D98BC(pObj, 5);
    pObj->mpD0->mFlag = flag;

    if (pObj->mpFC != 0) {
        f32 vec[3];
        PSMTXMultVec((u8*)pObj->mpE0 + 0x108, lbl_8038FBFC, vec);
        fn_803053C8(pObj->mpD0, vec, (u8*)pObj + 0x11C, (u8*)pObj + 0x14C,
                    fn_802D98BC(pObj->mpFC, 0xE));

        int hit = 0;
        if (pObj->mpD0->mState == 3 && pObj->mpD0->mTimer == lbl_804C4E10) {
            hit = 1;
        }
        pObj->mFlag3E2 = (pObj->mFlag3E2 | hit) != 0;
    }

    fn_802DA574(pObj);
    fn_80302C38(pObj->mpC4);

    for (int i = 0; i < 2; i++) {
        pObj->mpE8[i]->v30();
    }
    pObj->mpE4->v30();
    pObj->mpE0->v30();
    for (int i = 0; i < 2; i++) {
        pObj->mpF0[i]->v30();
    }

    for (int i = 0; i < 2; i++) {
        pObj->mpE8[i]->v2C();
    }
    pObj->mpE4->v2C();
    pObj->mpE0->v2C();
    for (int i = 0; i < 2; i++) {
        pObj->mpF0[i]->v2C();
    }
}
