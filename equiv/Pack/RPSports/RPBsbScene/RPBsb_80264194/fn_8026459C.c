// Behaviour-equivalent tier: ranks the nine models by distance to a point and fills the
// slot table at 0x4C with the nearest free model ids, one rank per model.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

#include <revolution/MTX.h>

extern "C" void fn_80258978(Vec* pOut, const Unk80260314Obj* pObj);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);

// Object the unit's update passes in (the layout of RPBsb_80264194.cpp)
struct Unk80264194 {
    void* mpVtbl;                // at 0x0
    char unk04[0x20 - 0x4];      // at 0x4
    Unk80260314Obj* mpModels[9]; // at 0x20
    char unk44[0x4C - 0x44];     // at 0x44
    // Slots at 0x4C. The rank index can run past the nine words: the table
    // continues into the words that follow it in the object (0x70 and 0x94 in the unit).
    s32 mSlots[27];              // at 0x4C
};

/**
 * @brief Fills the slot table with the nearest model ids, ordered by distance
 */
extern "C" void fn_8026459C(Unk80264194* pObj, const Vec* pVec) {
    f32 lengths[9];

    for (s32 i = 0; i < 9; i++) {
        Vec pos;
        Vec sub;
        fn_80258978(&pos, pObj->mpModels[i]);
        fn_801BF1CC(&sub, pVec, &pos);
        lengths[i] = PSVECMag(&sub);
        pObj->mSlots[i] = 0;
    }

    for (s32 i = 0; i < 9; i++) {
        f32 w = lengths[i];
        s32 rank = 0;

        for (s32 k = 0; k < 9; k++) {
            if (lengths[k] < w) {
                rank++;
            }
        }

        Unk80260314Obj* pModel = pObj->mpModels[i];
        for (s32 j = 0; j < 9; j++) {
            if (pObj->mSlots[rank] == 0) {
                pObj->mSlots[rank] = pModel->mUnk114;
                break;
            }
            rank++;
        }
    }
}
