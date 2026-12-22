#include <Pack/types_pack.h>

/**
 * @brief Player state referenced by this unit
 */
struct Unk8026D574 {
    u8 unk00[0x4]; // at 0x0
    s32 channel;   // at 0x4
    void* pMotion; // at 0x8
    s32 count;     // at 0xC
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8026D570 {
    void* vtbl;           // at 0x0
    u8 unk04[0x44 - 0x4]; // at 0x4
    Unk8026D574* pUnk44;  // at 0x44
};

/**
 * @brief Signature of the object's table entry at 0x2C
 */
typedef void (*Unk8026D774Fn)(void* pObj, void* pSelf, s32 idx);

/**
 * @brief Clamps an index computed from the count and calls the table entry
 *
 * @param pObj Object passed to the table entry
 * @param pArg Object holding the count and the table
 * @param f Scale applied to the count
 */
extern "C" void fn_8026D774(void* pObj, Unk8026D570* pArg, f32 f) {
    s32 n = pArg->pUnk44->count;
    s32 idx = n - (s32)((f32)n * f) - 1;

    if (idx < 0) {
        idx = 0;
    } else if (idx > n - 1) {
        idx = n - 1;
    }

    // TODO(fork): retail passes pObj where a member call would pass pArg, so no virtual
    // declaration reaches this entry; the class is unnamed (R7).
    Unk8026D774Fn entry = *(Unk8026D774Fn*)((void**)pArg->vtbl + 0x2C / 4);
    entry(pObj, pArg, idx);
}
