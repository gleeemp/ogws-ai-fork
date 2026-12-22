#include <Pack/types_pack.h>

extern "C" void fn_802D0C84(void* pActor, s32 arg);
extern "C" s32 fn_801C0FF4(void* pSub, u32 id, f32 a);
extern "C" f32 lbl_804C5438;

/**
 * @brief Entry of the array at 0x20 of the object walked by fn_802F9260
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9404Entry {
    u8 pad00[0x2C]; // at 0x00
    s32 unk2C;      // at 0x2C
    u8 pad30[0x58]; // at 0x30
    void* unk88;    // at 0x88
};

/**
 * @brief Object whose four entries at 0x20 are walked by fn_802F9260
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9404 {
    u8 pad00[0x20];             // at 0x00
    Unk802F9404Entry* unk20[4]; // at 0x20
};

/**
 * @brief Actor operated on by fn_802F9260: its vtable pointer sits at 0x144, and the
 *        virtual slots called here are V12 (slot 14) and V13 (slot 15)
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9260Actor {
    u8 pad00[0x144];       // at 0x000
    void** vtbl144;        // at 0x144
    u8 pad148[0x154 - 0x148]; // at 0x148
    u32 unk154;            // at 0x154
};

/**
 * @brief Owner of the two actors at 0xE8
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk802F9260Owner {
    u8 pad00[0xE8];             // at 0x00
    Unk802F9260Actor* unkE8[2]; // at 0xE8
};

/**
 * @brief For each active entry of the four at 0x20, and each of the two actors at 0xE8:
 *        calls fn_802D0C84 on the actor, then, if its V13 is nonzero, calls V12(0x400)
 *        four times over, each time fn_801C0FF4 reports nonzero
 */
extern "C" void fn_802F9260(Unk802F9404* pObj, Unk802F9260Owner* pOwner) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        if (pEntry->unk2C != 0 && pEntry->unk2C != 1) {
            for (s32 j = 0; j < 2; j++) {
                Unk802F9260Actor* pActor = pOwner->unkE8[j];
                fn_802D0C84(pActor, 0);
                s32 (*v13)(void*) = (s32 (*)(void*))pActor->vtbl144[15];
                if (v13(pActor) != 0) {
                    for (s32 k = 0; k < 4; k++) {
                        if (fn_801C0FF4(pEntry->unk88, pActor->unk154, lbl_804C5438) != 0) {
                            void (*v12)(void*, s32) = (void (*)(void*, s32))pActor->vtbl144[14];
                            v12(pActor, 0x400);
                        }
                    }
                }
            }
        }
    }
}
