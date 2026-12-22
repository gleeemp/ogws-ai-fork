// Behaviour-equivalent tier (plan 96): reseeds the sound handle and reads its three values, as the unit's own C writes it.
#include <Pack/RPUtility/RPUtlRandom.h>

#include <types.h>

/**
 * @brief Object initialised by fn_8020F120: only the fields this body touches
 */
struct Unk8020F120Obj {
    u8 unk00;                     // at 0x0
    u8 pad01[3];                  // at 0x1
    u32 unk04;                    // at 0x4
    u32 unk08;                    // at 0x8
    u32 unk0C;                    // at 0xC
    u8 pad10[0x34 - 0x10];        // at 0x10
    u8 unk34;                     // at 0x34
    u8 pad35[3];                  // at 0x35
    u32 unk38;                    // at 0x38
    u32 unk3C;                    // at 0x3C
    u32 unk40;                    // at 0x40
    u8 pad44[0x1988 - 0x44];      // at 0x44
    u16 unk1988;                  // at 0x1988
    s32 unk198C;                  // at 0x198C
    u8 pad1990[0x19E0 - 0x1990];  // at 0x1990
    u8 unk19E0;                   // at 0x19E0
};

// Extern Functions
extern "C" u16 fn_80209380();
extern "C" u16 fn_80209320();
extern "C" u16 fn_802090F4(u32 arg);
extern "C" u16 fn_802091B0(u32 arg);
extern "C" void fn_802095D0(s32 arg);
extern "C" void fn_802096D4(u16 arg1, int arg2, u16* pOut);
extern "C" u32 fn_8020E994(void* pObj);
extern "C" const f32 lbl_804C22C8;

/**
 * @brief Reseeds the sound handle and reads its three values
 *
 * @param pObj Object
 * @param arg Sound argument forwarded to the update helper
 */
extern "C" void fn_8020EB6C(Unk8020F120Obj* pObj, s32 arg) {
    u16 valueA[0x40];
    u16 valueB[0x40];
    int sum;

    if (pObj->unk198C == 0) {
        pObj->unk1988 = fn_80209380();
    } else {
        if ((u32)(lbl_804C22C8 * RPUtlRandom::getF32()) == 9) {
            pObj->unk19E0 = 1;
        } else if (pObj->unk19E0 != 1) {
            pObj->unk19E0 = 0;
        }
        pObj->unk1988 = fn_80209320();
    }

    if (pObj->unk198C == 0) {
        fn_802096D4(pObj->unk1988, 0, valueA);
        sum = valueA[0];
        fn_802096D4(pObj->unk1988, 1, valueA);
        sum += valueA[0];
        fn_802096D4(pObj->unk1988, 2, valueA);
        sum += valueA[0];
        if (sum != 0) {
            pObj->unk00 = 1;
            pObj->unk04 = fn_802090F4(1);
            pObj->unk08 = fn_802090F4(0);
            pObj->unk0C = fn_802090F4(2);
        }
    } else {
        u8 flag = 1;
        pObj->unk00 = flag;
        pObj->unk04 = fn_802091B0(1);
        pObj->unk08 = fn_802091B0(0);
        pObj->unk0C = fn_802091B0(2);
        fn_802096D4(pObj->unk1988, 0, valueB);
        sum = valueB[0];
        fn_802096D4(pObj->unk1988, 1, valueB);
        sum += valueB[0];
        fn_802096D4(pObj->unk1988, 2, valueB);
        sum += valueB[0];
        if (sum != 0) {
            pObj->unk34 = flag;
            pObj->unk38 = fn_802090F4(1);
            pObj->unk3C = fn_802090F4(0);
            pObj->unk40 = fn_802090F4(2);
        }
    }

    if (pObj->unk198C != 0) {
        fn_802095D0(arg);
    }

    fn_8020E994(pObj);
}
