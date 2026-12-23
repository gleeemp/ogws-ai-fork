#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

extern "C" {
// Extern Functions
void fn_80216DB8(void* pObj);
void fn_80216D5C(void* pObj);
void fn_802437DC(void* pObj);
void fn_80216EA8(void* pObj);
void fn_8022A740(void* pObj, u32 arg);

// Extern Data
u8 lbl_803C4288[];
}

extern "C" UnkVec3 lbl_804A4770;

// Declarations of functions defined in other units
extern "C" void fn_80220B38(void* pObj, s32 arg);
extern "C" void* fn_8021CAB4(void* pObj);
extern "C" void fn_8021BA8C(void* pObj, s32 arg);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80227918(void* pObj, s32 arg);
extern "C" void fn_80243960(Unk803C4D00* pObj, s32 index, u32 value);

// Declarations of data defined in other units
extern "C" Unk80244BF768* lbl_804BF768;
extern "C" Unk802356E4At770* lbl_804BF770;


/**
 * @brief Destructor
 */
Unk80227C3C::~Unk80227C3C() {}

/**
 * @brief Constructs the scene object
 *
 * @param pObj Object
 */
extern "C" void* fn_80228164(void* pObj) {
    fn_80216EA8(pObj);

    *(void**)pObj = lbl_803C4288;

    return pObj;
}

/**
 * @brief Resets the scene object's state
 *
 * @param pObj Object
 */
// TODO(fork): 90.00% scheduling: all 40 instructions are retail's, only the
// prologue order of two independent constants differs (retail materializes the
// address of lbl_804A4770 before `li -1`); no source shape, mwcc build or -O
// flag set tried earlier reorders them.
extern "C" void fn_802280C4(Unk80227C3C* pObj) {
    pObj->field_0x38 = 0;
    pObj->field_0x3C = 0;
    pObj->field_0x40 = 0;
    pObj->field_0x44 = 0;
    pObj->field_0x48 = 0;
    pObj->field_0x4C = 0;
    pObj->field_0x50 = 0;
    pObj->field_0x54 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x5C = 0;
    pObj->field_0x60 = 0;
    pObj->field_0x64 = 0;
    pObj->field_0x68[1] = 0;
    pObj->field_0x68[0] = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = 0;
    pObj->field_0x78 = 0;
    pObj->field_0x7C = 0;
    pObj->field_0x80 = 0;
    pObj->field_0x84 = -1;
    pObj->field_0x88 = 0;
    pObj->field_0xC = 0;
    pObj->field_0x90 = 0;
    pObj->field_0x94 = 0;
    pObj->field_0x98 = 0;
    pObj->field_0x9C = 0;
    pObj->field_0xA0.x = lbl_804A4770.x;
    pObj->field_0xA0.y = lbl_804A4770.y;
    pObj->field_0xA0.z = lbl_804A4770.z;
    pObj->field_0xAC = 0;
    pObj->field_0xB0 = 0x708;
}

/**
 * @brief Ticks the selection timer
 *
 * @param pObj Object
 */
extern "C" void fn_8022808C(Unk80227C3C* pObj) {
    if (pObj->state != 1) {
        return;
    }

    s32 timer = pObj->field_0xB0 - 1;
    pObj->field_0xB0 = timer;
    if (timer >= 0) {
        return;
    }

    pObj->field_0xB0 = 0;
    fn_8022A740(lbl_804BF768->mpUnk3C, 0x34);
}

/**
 * @brief Advances the menu selection
 *
 * @param pObj Object
 */
extern "C" void fn_80227F48(Unk80227C3C* pObj) {
    if (pObj->field_0x84 < 0) {
        if ((u32)(pObj->field_0x88 - 1) <= 1) {
            pObj->field_0x8 ^= 1;
            pObj->field_0xC = 1;

            fn_802437DC(lbl_804BF768->mpUnk30->mpUnk14);
        }

        if (pObj->field_0xC == 0) {
            pObj->field_0xC = 1;
        } else {
            pObj->field_0xC = 0;
        }

        s32 base = (s32)pObj->field_0x8;
        s32 idxA = base;
        s32 idxB = base ^ 2;

        if (pObj->field_0x7C & 2) {
            s32 tmp = idxA;
            idxA = idxB;
            idxB = tmp;
        }

        s32 idxC = base ^ 1;
        s32 idxD = base ^ 3;

        if (((pObj->field_0x68[0] + pObj->field_0x68[1]) & 1) != 0) {
            s32 tmp = idxC;
            idxC = idxD;
            idxD = tmp;
        }

        pObj->field_0x18[idxA] = (s32)pObj->field_0x8;
        pObj->field_0x18[idxB] = (s32)pObj->field_0x8 ^ 2;
        pObj->field_0x18[idxC] = (s32)pObj->field_0x8 ^ 1;
        pObj->field_0x18[idxD] = (s32)pObj->field_0x8 ^ 3;

        fn_80216D5C(pObj);
    }

    pObj->field_0x80 = 0;
    pObj->field_0x88 = 0;
    pObj->state = 1;
    pObj->field_0x10 = pObj->field_0x8;
    pObj->field_0xB0 = 0x708;
}

/**
 * @brief Sets the state and updates the scene
 *
 * @param pObj Object
 */
extern "C" void fn_80227F3C(Unk80227C3C* pObj) {
    pObj->field_0xC = 1;

    fn_80216DB8(pObj);
}

/**
 * @brief Resets the menu state
 *
 * @param pObj Object
 */
extern "C" void fn_80227F2C(Unk80227C3C* pObj) {
    pObj->field_0x68[1] = 0;
    pObj->field_0x68[0] = 0;

    fn_80216DB8(pObj);
}

// fabricated: accessor to the player table; it reads better than the repeated
// index expression.
static inline Unk80244D94Player* GetPlayer(Unk80227C3C* pObj, s32 i) {
    return lbl_804BF768->mppPlayer[pObj->field_0x28[i] + 1];
}

// TODO(fork): 95.72% registers: the body is complete; the entry pointers are
// recomputed from pObj + index instead of staying in callee-saved registers
// (retail keeps them in r27/r29 across the call).
/**
 * @brief Updates one player entry and the scene selection state
 *
 * @param pObj Object
 * @param pArg Argument object
 * @param arg Player index
 */
extern "C" void fn_80227C3C(Unk80227C3C* pObj, Unk80227C3CArg* pArg, s32 arg) {
    s32 idx = (s32)pObj->field_0x9C;

    if (arg == ((s32)pObj->field_0x14 ^ (pObj->field_0x18[idx] & 1))) {
        pObj->field_0x98 = (u32)idx;
    }

    pObj->field_0xA0 = pArg->vec;

    fn_80220B38(lbl_804BF768->mppPlayer, 1);

    pObj->field_0x94 = (u32)arg;

    s32 other = arg ^ 1;
    Unk80244D94Player* pA = GetPlayer(pObj, other);
    void* valA = fn_8021CAB4(pA);
    Unk80244D94Player* pB = GetPlayer(pObj, arg);
    void* valB = fn_8021CAB4(pB);

    fn_8021BA8C(pA, 0);
    fn_8021BA8C(valA, 0);
    fn_8021BA8C(pB, 1);
    fn_8021BA8C(valB, 1);

    pObj->field_0x84 = -1;

    fn_80216C9C(pObj, pArg, 6);

    s32 state = pObj->field_0x68[arg] + 1;
    pObj->field_0x68[arg] = state;

    if (state == 4) {
        if (pObj->field_0x68[other] == 4) {
            pObj->field_0x68[arg] = 3;
            pObj->field_0x68[other] = 3;
        } else if (pObj->field_0x68[other] < 3) {
            pObj->field_0x88 = 1;
            pObj->field_0x7C++;
            fn_80220B38(lbl_804BF768->mppPlayer, 0);
            fn_80227918(pObj, arg);
        }
    } else if (state == 5) {
        pObj->field_0x88 = 1;
        pObj->field_0x7C++;
        fn_80220B38(lbl_804BF768->mppPlayer, 0);
        fn_80227918(pObj, arg);
    }

    if (pObj->field_0x68[arg] == 3 && pObj->field_0x68[other] == 3) {
        pObj->field_0x90++;
    }

    s32 prev = (s32)pObj->field_0xAC;
    s32 max = lbl_804BF770->mUnk0C;

    pObj->field_0x70 = 0;

    s32 i = 1;
    do {
        s32 a = pObj->field_0x68[i];
        s32 b = pObj->field_0x68[i ^ 1];

        if ((a == 3 && b < 3) || (a == 4 && b == 3)) {
            s32* pArr = (s32*)((u8*)pObj + 0x38 + i * 0x14) + pObj->field_0x78;
            s32 val = *pArr;

            if (prev == val + 1 && (s32)pObj->field_0x78 + 1 == max) {
                pObj->field_0x70 = 2;
            } else {
                s32 sel = 4;
                if (i == (s32)pObj->field_0x8) {
                    sel = 3;
                }
                pObj->field_0x70 = sel;
            }
            break;
        }
    } while (--i >= 0);

    for (s32 i = 1; i >= 0; i--) {
        s32 id = pObj->field_0x68[i];

        if ((u32)(pObj->field_0x88 - 1) <= 2) {
            id = 5;
        }

        fn_80243960(lbl_804BF768->mpUnk30->mpUnk14, i, (u32)id);
    }
}
