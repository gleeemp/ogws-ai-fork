#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022EBA4.h>

#include <cstring>

// Extern Data
extern "C" u8 lbl_803C4478[];  // Virtual function table
extern "C" u8 lbl_804A6078[];  // Table of direction vectors
extern "C" RPTnsSndMgr* lbl_804BF768; // Sound manager

// Extern Functions
extern "C" void fn_80218998(Unk803C4478* pObj);
extern "C" void fn_80218C28(Unk803C4478* pObj);
extern "C" void fn_80218AE4(Unk803C4478* pObj);
extern "C" void fn_80218D2C(Unk803C4478* pObj);
extern "C" s32 fn_8021CB1C(RPTnsSndObject* pObj);
extern "C" s32 fn_8021CAD4(RPTnsSndObject* pObj);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, f32* pOut, const f32* pIn);
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
extern "C" nw4r::math::VEC3* fn_8021CB54(RPTnsSndObject* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pStub, int freeFlag);

/**
 * @brief Destroys and optionally frees the object
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk803C4478* fn_8022EE54(Unk803C4478* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk803C4478* fn_8022EE0C(Unk803C4478* pObj) {
    fn_80218D2C(pObj);

    *(void***)pObj = (void**)lbl_803C4478;
    pObj->mpBuffer = (u8*)::operator new[](0xD70);

    return pObj;
}

/**
 * @brief Updates the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022EE08(Unk803C4478* pObj) {
    fn_80218C28(pObj);
}

/**
 * @brief Sets up the direction table of the object
 *
 * @param pObj Object
 */
// TODO(fork): 95.70% registers: retail copies the direction vector into the
// second vector member instead of re-reading the table (that removed all six of
// this body's extra loads); what is left is where mwcc places the index mask
// and the sound-object load around the second call.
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

/**
 * @brief Copies the object into its buffer
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECF8(Unk803C4478* pObj) {
    std::memcpy(pObj->mpBuffer, pObj, 0x35C);
}

/**
 * @brief Copies the object over its buffer
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECEC(Unk803C4478* pObj) {
    std::memcpy(pObj, pObj->mpBuffer, 0x35C);
}

/**
 * @brief Resets a flag of the object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECE0(Unk803C4478* pObj) {
    pObj->mUnk300 = 0;
    fn_80218998(pObj);
}

/**
 * @brief Updates the object with the state of its controller
 *
 * @param pObj Object
 */
extern "C" void fn_8022EBA4(Unk803C4478* pObj) {
    f32 local[3];
    RPTnsSndEntry* pEntry;

    pEntry = fn_8021BD48(pObj->mpSound);
    if (pEntry != NULL) {
        fn_8021D26C(pObj->mpSound, local, &pEntry->mVec08.x);

        if ((s32)lbl_804BF768->mpInfoHolder->mpInfo->mUnk04 == 2) {
            if (fn_8021C480(pObj->mpSound) == 0 ||
                local[2] - fn_8021CB54(pObj->mpSound)->z >= 12.5f) {
                if (fn_8021CAD4(pObj->mpSound) != 0) {
                    pObj->unk4C();
                }
            }
        }
    }

    if (pObj->mUnk2F8 <= 0 && pObj->mUnk304 == 0) {
        if (pObj->mUnk300 != 0) {
            pObj->mUnk2E8 = fn_8021CAD4(pObj->mpSound) != 0 ? 0.25f
                                                           : 0.2f;
        } else {
            pObj->mUnk2E8 = 0.25f;
        }
    } else {
        pObj->mUnk2E8 = 0.0f;
    }

    f32 unk88 = pObj->mpSound->mUnk88;
    f32 scale = 0.5f * pObj->mUnk48 + 0.5f;

    pObj->mUnk2E8 = pObj->mUnk2E8 * (scale * unk88);
}
