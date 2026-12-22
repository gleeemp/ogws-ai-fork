#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80248050.h>
#include <nw4r/math.h>

// Behaviour-equivalent tier: per-frame update of the tennis scene object.
// Counts the match timer down; at zero it notifies the sound manager, and while
// negative it advances the position/matrix pair by one (wrapping at five) and
// reloads it; then it sets the three DOF focus fields on the current model
// manager's draw path.

extern "C" void fn_801F5634(void* pMgr, s32 arg1, s32 arg2, u8* pColor);
extern "C" void fn_801BD924(nw4r::math::MTX33* pOut,
                           const nw4r::math::MTX33* pIn);

extern "C" u8 lbl_804C2F40;
extern "C" u8 lbl_804C2F41;
extern "C" u8 lbl_804C2F42;
extern "C" u8 lbl_804C2F43;
extern "C" const f32 lbl_804C2F44;
extern "C" const f32 lbl_804C2F48;
extern "C" const f32 lbl_804C2F4C;

extern "C" void unk1C__11Unk80248050Fv(Unk80248050* pObj) {
    if (--pObj->mTimer == 0) {
        void* pMgr = lbl_804BF730->mpUnk6C;
        u8 color[4];
        color[0] = lbl_804C2F40;
        color[1] = lbl_804C2F41;
        color[2] = lbl_804C2F42;
        color[3] = lbl_804C2F43;
        fn_801F5634(pMgr, 7, 0, color);
    } else if (pObj->mTimer < 0) {
        s32 index = pObj->mIndex + 1;
        pObj->mIndex = index;
        if (index >= 5) {
            pObj->mIndex = index - 5;
        }

        index = pObj->mIndex;
        nw4r::math::VEC3* pPos = &pObj->mpPosArray[index];
        nw4r::math::MTX33* pEntry = &pObj->mpEntryArray[index];
        pObj->mPos.x = pPos->x;
        pObj->mPos.y = pPos->y;
        pObj->mPos.z = pPos->z;

        *(Unk8023E50CMtx*)&pObj->mRot = *(Unk8023E50CMtx*)pEntry;
        fn_801BD924(&pObj->mRot, &pObj->mRot);
        pObj->mTimer = 0x1E0;
    }

    RPGrpDrawPathDOF* pDrawPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    pDrawPath->mpDOF->mFocusDepth = lbl_804C2F44;
    pDrawPath->mpDOF->mFocusRange = lbl_804C2F48;
    pDrawPath->mpDOF->unk90 = lbl_804C2F4C;
}
