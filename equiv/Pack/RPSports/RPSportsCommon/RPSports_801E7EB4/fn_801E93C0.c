// Behaviour-equivalent tier: copies one three-word record into each of the
// two per-index tables of the player-select object (the tables at 0x18 and
// 0x1C), at the index given.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

namespace {

struct Unk801E93C0Vec3 {
    u32 x; // at 0x0
    u32 y; // at 0x4
    u32 z; // at 0x8
};

struct Unk801E93C0Tables {
    char unk00[0x18];
    Unk801E93C0Vec3* mpTableA; // at 0x18
    Unk801E93C0Vec3* mpTableB; // at 0x1C
};

} // namespace

extern "C" void fn_801E93C0(void* pObj, const Unk801E93C0Vec3* pA,
                            const Unk801E93C0Vec3* pB, s32 index) {
    Unk801E93C0Tables* pTables = static_cast<Unk801E93C0Tables*>(pObj);

    Unk801E93C0Vec3* pDstA = &pTables->mpTableA[index];
    pDstA->x = pA->x;
    pDstA->y = pA->y;
    pDstA->z = pA->z;

    Unk801E93C0Vec3* pDstB = &pTables->mpTableB[index];
    pDstB->x = pB->x;
    pDstB->y = pB->y;
    pDstB->z = pB->z;
}
