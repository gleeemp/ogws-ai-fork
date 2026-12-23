#include <Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

extern "C" const f32 lbl_804C3318;

//! Fabricated class; the angle RPBsb_8024F1FC.cpp reads
RPUtlVec3 lbl_804A6454(5.0f, 0.0f, lbl_804C3318);

// Extern Functions
extern "C" void fn_80272D30(void* pObj, int arg);
extern "C" void fn_80272D70(Unk8024F1FCGame* pObj);

// Extern Data
extern "C" u8 lbl_803C519C[];
extern "C" u8 lbl_803C5288[];

typedef void (Unk8024F1FCGame::*Unk8024F1FCPmf)();
extern "C" Unk8024F1FCPmf __ptmf_null;

// fabricated: bundles the two member function pointers one action block gets
struct Unk8024F1FCPair {
    Unk8024F1FCPmf mpUpdate;
    Unk8024F1FCPmf mpCallback;
};

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk80252D94Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk80252DD4 {
    u32 unk0;                         // at 0x0
    Unk80252D94Obj* mpObj;            // at 0x4
    void (Unk80252D94Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk80252E04 {
    u32 unk0;                         // at 0x0
    Unk80252D94Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk80252D94Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80252E40() {
    return 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80252E3C() {}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80252E34() {
    return 0;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80252E04(Unk80252E04* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80252DD4(Unk80252DD4* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_80252D94(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the game object of one baseball match
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
// TODO(fork): 75.41% layout/types: the compiler puts this unit's member function pointer constant pool at offset 0, while retail reaches the shared pool at the start of another split unit's data (+0x9C), which also shifts the base register and schedule.
extern "C" Unk8024F1FCGame* fn_8025291C(Unk8024F1FCGame* pObj) {
    fn_80272D70(pObj);

    *(void**)((u8*)pObj + 0x28) = lbl_803C519C;

    pObj->mActions[0].mpVTable = lbl_803C5288;
    pObj->mActions[0].mpOwner = NULL;
    pObj->mActions[0].mpCallback = __ptmf_null;
    pObj->mActions[0].mpUpdate = __ptmf_null;

    pObj->mActions[1].mpVTable = lbl_803C5288;
    pObj->mActions[1].mpOwner = NULL;
    pObj->mActions[1].mpCallback = __ptmf_null;
    pObj->mActions[1].mpUpdate = __ptmf_null;

    pObj->mActions[2].mpVTable = lbl_803C5288;
    pObj->mActions[2].mpOwner = NULL;
    pObj->mActions[2].mpCallback = __ptmf_null;
    pObj->mActions[2].mpUpdate = __ptmf_null;

    pObj->mActions[3].mpVTable = lbl_803C5288;
    pObj->mActions[3].mpOwner = NULL;
    pObj->mActions[3].mpCallback = __ptmf_null;
    pObj->mActions[3].mpUpdate = __ptmf_null;

    pObj->mActions[4].mpVTable = lbl_803C5288;
    pObj->mActions[4].mpOwner = NULL;
    pObj->mActions[4].mpCallback = __ptmf_null;
    pObj->mActions[4].mpUpdate = __ptmf_null;

    pObj->mActions[5].mpVTable = lbl_803C5288;
    pObj->mActions[5].mpOwner = NULL;
    pObj->mActions[5].mpCallback = __ptmf_null;
    pObj->mActions[5].mpUpdate = __ptmf_null;

    pObj->mActions[6].mpVTable = lbl_803C5288;
    pObj->mActions[6].mpOwner = NULL;
    pObj->mActions[6].mpCallback = __ptmf_null;
    pObj->mActions[6].mpUpdate = __ptmf_null;

    pObj->mUnk224 = 0;
    pObj->mUnk228 = 0;
    pObj->mUnk274 = 0;
    pObj->mpUnk27C = NULL;
    pObj->mpUnk280 = NULL;
    pObj->mpUnk284 = NULL;
    pObj->mpUnk288 = NULL;
    pObj->mpUnk28C = NULL;
    pObj->mpUnk290 = NULL;
    pObj->mpUnk294 = NULL;
    pObj->mpUnk2A0 = NULL;
    pObj->mpUnk2A4 = NULL;
    pObj->mpUnk2A8 = NULL;
    pObj->mpUnk2AC = NULL;
    pObj->mpUnk2B0 = NULL;
    pObj->mpUnk2B4 = NULL;
    pObj->mpUnk2B8 = NULL;
    pObj->mpUnk2BC = NULL;
    pObj->mpUnk298[0] = NULL;
    pObj->mpUnk298[1] = NULL;

    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unk98;
        pair.mpCallback = &Unk8024F1FCGame::unk94;
        pObj->mActions[0].mpOwner = pObj;
        pObj->mActions[0].mpCallback = pair.mpCallback;
        pObj->mActions[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unkA8;
        pair.mpCallback = &Unk8024F1FCGame::unkA4;
        pObj->mActions[1].mpOwner = pObj;
        pObj->mActions[1].mpCallback = pair.mpCallback;
        pObj->mActions[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unkA0;
        pair.mpCallback = &Unk8024F1FCGame::unk9C;
        pObj->mActions[2].mpOwner = pObj;
        pObj->mActions[2].mpCallback = pair.mpCallback;
        pObj->mActions[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unkB0;
        pair.mpCallback = &Unk8024F1FCGame::unkAC;
        pObj->mActions[3].mpOwner = pObj;
        pObj->mActions[3].mpCallback = pair.mpCallback;
        pObj->mActions[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unkB8;
        pair.mpCallback = &Unk8024F1FCGame::unkB4;
        pObj->mActions[4].mpOwner = pObj;
        pObj->mActions[4].mpCallback = pair.mpCallback;
        pObj->mActions[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unkC0;
        pair.mpCallback = &Unk8024F1FCGame::unkBC;
        pObj->mActions[5].mpOwner = pObj;
        pObj->mActions[5].mpCallback = pair.mpCallback;
        pObj->mActions[5].mpUpdate = pair.mpUpdate;
    }
    {
        Unk8024F1FCPair pair;
        pair.mpUpdate = &Unk8024F1FCGame::unk88;
        pair.mpCallback = &Unk8024F1FCGame::unk84;
        pObj->mActions[6].mpOwner = pObj;
        pObj->mActions[6].mpCallback = pair.mpCallback;
        pObj->mActions[6].mpUpdate = pair.mpUpdate;
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802528C4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
