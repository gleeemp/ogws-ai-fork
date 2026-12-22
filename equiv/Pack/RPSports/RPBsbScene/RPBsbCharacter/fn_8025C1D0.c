// Behaviour-equivalent tier: reads a vector through the object's 0x30 vtable slot
// and writes the transformed value into pOut; falls back to a default vector when
// the 0x54 slot rejects it.
#include <types.h>

#include <egg/math.h>

extern "C" Vec lbl_804A6EF4;
extern "C" u8 lbl_804BF798;
extern "C" f32 lbl_804C3448;

typedef void (*Unk8025C1D0GetVecFn)(Vec* pOut, void* pObj);
typedef bool (*Unk8025C1D0HasVecFn)(void* pObj);

// Object reached through the pointer at 0x50 of the character; its first word is
// the vtable pointer whose 0x30 and 0x54 slots the function calls.
struct Unk8025C1D0Vtbl {
    u8 pad_00[0x30]; // at 0x0

    Unk8025C1D0GetVecFn getVec; // at 0x30
    u8 pad_34[0x54 - 0x34];     // at 0x34
    Unk8025C1D0HasVecFn hasVec; // at 0x54
};

struct Unk8025C1D0Source {
    Unk8025C1D0Vtbl* mpVtbl; // at 0x0
};

struct Unk8025C1D0 {
    u8 pad_00[0x50];             // at 0x0
    Unk8025C1D0Source* mpSource; // at 0x50
    u8 pad_54[0xF5 - 0x54];      // at 0x54
    u8 field_0xF5;               // at 0xf5
};

/**
 * @brief Reads a vector from the object and transforms it
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025C1D0(Vec* pOut, Unk8025C1D0* pObj) {
    Vec v;
    Unk8025C1D0Source* pSource = pObj->mpSource;
    pSource->mpVtbl->getVec(&v, pSource);

    if (lbl_804BF798) {
        pOut->y = lbl_804C3448 * v.x;
        pOut->x = v.y;
        pOut->z = v.z;
    } else if (pSource->mpVtbl->hasVec(pSource)) {
        *pOut = v;
    } else {
        pOut->x = lbl_804A6EF4.x;
        pOut->y = lbl_804A6EF4.y;
        pOut->z = lbl_804A6EF4.z;
        if (pObj->field_0xF5) {
            pOut->x = lbl_804A6EF4.x * lbl_804C3448;
        }
    }
}
