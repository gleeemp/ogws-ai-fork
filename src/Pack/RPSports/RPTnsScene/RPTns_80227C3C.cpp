#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

extern "C" {
// Extern Functions
void fn_80216DB8(void* pObj);
void fn_80216D5C(void* pObj);
void fn_802437DC(void* pObj);
void fn_80216EA8(void* pObj);
void fn_8022A740(void* pObj, u32 arg);

void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

// Extern Data
void* lbl_804BF768;
u8 lbl_803C4288[];
}

/**
 * @brief Vector of three floats
 */
struct UnkVec3 {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

extern "C" UnkVec3 lbl_804A4770;

/**
 * @brief Object operated on by this unit
 */
struct Unk80227C3C {
    u8 pad_0x00[0x4];   // offset 0x0, size 0x4
    s32 state;          // offset 0x4, size 0x4
    u32 field_0x8;      // offset 0x8, size 0x4
    u32 field_0xC;      // offset 0xC, size 0x4
    u32 field_0x10;     // offset 0x10, size 0x4
    u8 pad_0x14[0x4];   // offset 0x14, size 0x4
    s32 field_0x18[4];  // offset 0x18, size 0x10
    u8 pad_0x28[0x10];  // offset 0x28, size 0x10
    u32 field_0x38;     // offset 0x38, size 0x4
    u32 field_0x3C;     // offset 0x3C, size 0x4
    u32 field_0x40;     // offset 0x40, size 0x4
    u32 field_0x44;     // offset 0x44, size 0x4
    u32 field_0x48;     // offset 0x48, size 0x4
    u32 field_0x4C;     // offset 0x4C, size 0x4
    u32 field_0x50;     // offset 0x50, size 0x4
    u32 field_0x54;     // offset 0x54, size 0x4
    u32 field_0x58;     // offset 0x58, size 0x4
    u32 field_0x5C;     // offset 0x5C, size 0x4
    u32 field_0x60;     // offset 0x60, size 0x4
    u32 field_0x64;     // offset 0x64, size 0x4
    u32 field_0x68;     // offset 0x68, size 0x4
    u32 field_0x6C;     // offset 0x6C, size 0x4
    u32 field_0x70;     // offset 0x70, size 0x4
    u32 field_0x74;     // offset 0x74, size 0x4
    u32 field_0x78;     // offset 0x78, size 0x4
    u32 field_0x7C;     // offset 0x7C, size 0x4
    u32 field_0x80;     // offset 0x80, size 0x4
    s32 field_0x84;     // offset 0x84, size 0x4
    u32 field_0x88;     // offset 0x88, size 0x4
    u32 field_0x8C;     // offset 0x8C, size 0x4
    u32 field_0x90;     // offset 0x90, size 0x4
    u32 field_0x94;     // offset 0x94, size 0x4
    u32 field_0x98;     // offset 0x98, size 0x4
    u32 field_0x9C;     // offset 0x9C, size 0x4
    UnkVec3 field_0xA0; // offset 0xA0, size 0xC
    u32 field_0xAC;     // offset 0xAC, size 0x4
    s32 field_0xB0;     // offset 0xB0, size 0x4
};

/**
 * @brief Resets the menu state
 *
 * @param pObj Object
 */
extern "C" void fn_80227F2C(Unk80227C3C* pObj) {
    pObj->field_0x6C = 0;
    pObj->field_0x68 = 0;

    fn_80216DB8(pObj);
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
 * @brief Advances the menu selection
 *
 * @param pObj Object
 */
extern "C" void fn_80227F48(Unk80227C3C* pObj) {
    if (pObj->field_0x84 < 0) {
        if ((u32)(pObj->field_0x88 - 1) <= 1) {
            pObj->field_0x8 ^= 1;
            pObj->field_0xC = 1;

            fn_802437DC(*(void**)((u8*)(*(void**)((u8*)lbl_804BF768 + 0x30)) +
                                  0x14));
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

        if (((s32)(pObj->field_0x68 + pObj->field_0x6C) & 1) != 0) {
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
    fn_8022A740(*(void**)((u8*)lbl_804BF768 + 0x3C), 0x34);
}

/**
 * @brief Resets the scene object's state
 *
 * @param pObj Object
 */
// TODO(fork): 90.00% scheduling: all 40 instructions are retail's, only the
// prologue order of two independent constants differs (retail materializes the
// address of lbl_804A4770 before `li -1`); no source shape, mwcc build or -O
// flag set tried in T2546 reorders them.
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
    pObj->field_0x6C = 0;
    pObj->field_0x68 = 0;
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
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_2* fn_802281A0(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
