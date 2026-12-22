// Behaviour-equivalent tier: walks an octree node over a range and calls the
// callback on every leaf it contains, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

typedef void (RPGolClub7E88::*RPGolKColFunc)(u8*);

extern "C" void fn_802A6574(RPGolClub7E88* pObj, u8* pNode, s32 offset, RPGolKColFunc pFunc);

/**
 * @brief Lower bound the child in the lower half of an axis sees
 *
 * A bound is doubled into the child's coordinates. Its top bit says which
 * half of the parent it falls in: in the upper half nothing of the lower
 * child is left, and the upper child keeps the doubled bound.
 *
 * @param bound Bound in the parent
 * @return Bound in the lower child
 */
static inline u32 LowerChildBound(u32 bound) {
    u32 v = bound << 1;
    return (v & 0x80000000) ? 0xFFFFFFFF : v;
}

/**
 * @brief Lower bound the child in the upper half of an axis sees
 *
 * @param bound Bound in the parent
 * @return Bound in the upper child
 */
static inline u32 UpperChildBound(u32 bound) {
    u32 v = bound << 1;
    return (v & 0x80000000) ? v : 0;
}

/**
 * @brief Walks an octree node over a range and calls the callback on each leaf
 *
 * @param pObj Object
 * @param pNode Node base
 * @param offset Offset of the entry in the node
 * @param pFunc Callback
 * @param a0 Lower bound of the first axis
 * @param a1 Lower bound of the second axis
 * @param a2 Lower bound of the third axis
 * @param b0 Upper bound of the first axis
 * @param b1 Upper bound of the second axis
 * @param b2 Upper bound of the third axis
 */
extern "C" void fn_802A696C(RPGolClub7E88* pObj, u8* pNode, u32 offset, RPGolKColFunc pFunc,
                           u32 a0, u32 a1, u32 a2, u32 b0, u32 b1, u32 b2) {
    if ((a0 | a1 | a2) == 0 && (b0 & b1 & b2) == 0xFFFFFFFF) {
        fn_802A6574(pObj, pNode, offset, pFunc);
        return;
    }
    if (a0 == 0xFFFFFFFF || a1 == 0xFFFFFFFF || a2 == 0xFFFFFFFF) {
        return;
    }
    if (b0 == 0 || b1 == 0 || b2 == 0) {
        return;
    }

    u32 entry = *(u32*)(pNode + offset);
    if (entry & 0x80000000) {
        (pObj->*pFunc)(pNode + (entry & 0x7FFFFFFF));
        return;
    }
    u8* pChild = pNode + entry;

    u32 lo[3] = {a0, a1, a2};
    u32 hi[3] = {b0, b1, b2};
    u32 loLower[3], loUpper[3], hiLower[3], hiUpper[3];
    for (u32 axis = 0; axis < 3; axis++) {
        loLower[axis] = LowerChildBound(lo[axis]);
        loUpper[axis] = UpperChildBound(lo[axis]);
        hiLower[axis] = LowerChildBound(hi[axis]);
        hiUpper[axis] = UpperChildBound(hi[axis]);
    }

    for (u32 child = 0; child < 8; child++) {
        fn_802A696C(pObj, pChild, child * 4, pFunc,
                    (child & 1) ? loUpper[0] : loLower[0],
                    (child & 2) ? loUpper[1] : loLower[1],
                    (child & 4) ? loUpper[2] : loLower[2],
                    (child & 1) ? hiUpper[0] : hiLower[0],
                    (child & 2) ? hiUpper[1] : hiLower[1],
                    (child & 4) ? hiUpper[2] : hiLower[2]);
    }
}
