#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022EBA4.h>

// Extern Data
extern "C" u8 lbl_804A6078[];  // Table of direction vectors
extern "C" RPTnsSndMgr* lbl_804BF768; // Sound manager

// Extern Functions
extern "C" void fn_80218AE4(Unk803C4478* pObj);
extern "C" s32 fn_8021CB1C(RPTnsSndObject* pObj);
extern "C" s32 fn_8021CAD4(RPTnsSndObject* pObj);

/**
 * @brief Sets up the direction table of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022ED08(Unk803C4478* pObj) {
    fn_80218AE4(pObj);

    RPTnsSndInfoArray* pInfo = lbl_804BF768->mpInfoHolder->mpInfo;
    s32 val8 = pInfo->mUnk08;
    s32 valC = pInfo->mUnk0C;
    s32 sel = 0;

    if (val8 != fn_8021CB1C(pObj->mpSound)) {
        sel = 2;
    }

    sel += valC;

    u32 idx = sel & 1;
    if (fn_8021CAD4(pObj->mpSound) != 0) {
        idx = 3 - idx;
    }

    const nw4r::math::_VEC3* pDir =
        (const nw4r::math::_VEC3*)(lbl_804A6078 + idx * 0xC);

    pObj->mPos = *pDir;
    pObj->mUnk4C = pObj->mPos;

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = 0.0f;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mpTrail = pObj->mTrail;
}
