#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

// Extern Functions

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk80268EF0Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk80268EF0 {
    u32 unk0;                         // at 0x0
    Unk80268EF0Obj* mpObj;            // at 0x4
    void (Unk80268EF0Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk80268F20 {
    u32 unk0;                         // at 0x0
    Unk80268EF0Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk80268EF0Obj::*mpFunc)(); // at 0x14
};

extern f32 lbl_804BE1D0;
extern f32 lbl_804BE1D4;
f32 lbl_804BE1D8 = 6.0f;
f32 lbl_804BE1DC = 6.0f;

//! Position the pitcher releases the ball from // fabricated
RPUtlVec3 lbl_804A740C(lbl_804BE1D8, lbl_804BE1D4 - lbl_804BE1D0, lbl_804BE1DC);

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80268F20(Unk80268F20* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80268EF0(Unk80268EF0* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80268EB0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}


// Extern Functions
extern "C" void fn_801C4994(Unk80265870Obj* pObj);
extern "C" RPBsbField* fn_80254340(RPBsbField* pObj);

// Extern Data
extern "C" u8 lbl_803C5CD8[];
extern "C" u8 lbl_803C5CE8[];
extern "C" u8 lbl_803C5D30[];
extern "C" Unk80265870Pmf __ptmf_null;

// fabricated: bundles the two member function pointers one state gets
struct Unk80265870Pair {
    Unk80265870Pmf mpUpdate;
    Unk80265870Pmf mpCallback;
};

/**
 * @brief Constructor of the pitcher animation object
 *
 * @param pObj Object
 */
// TODO(fork): 94.39% registers: the stores and table addresses agree; retail keeps the zero constant in r0 and puts pObj and the table in r30/r31.
extern "C" Unk80265870Obj* fn_80268A30(Unk80265870Obj* pObj) {
    fn_801C4994(pObj);

    pObj->mpVtbl = lbl_803C5CE8;

    for (int i = 0; i < 6; i++) {
        pObj->mStates[i].mpVtbl = lbl_803C5D30;
        pObj->mStates[i].mpOwner = NULL;
        pObj->mStates[i].mpCallback = __ptmf_null;
        pObj->mStates[i].mpUpdate = __ptmf_null;
    }

    pObj->mpContext = NULL;
    pObj->mpJudge = NULL;
    pObj->mUnk170 = 0;
    pObj->mUnk171 = 0;
    pObj->mUnk172 = 0;
    pObj->mUnk174 = 0;
    pObj->mpScore = NULL;
    pObj->mpUnk184 = NULL;
    pObj->mFlags = 0;

    Unk80265870Score* pScore = (Unk80265870Score*)::operator new(0x68);
    if (pScore != NULL) {
        pScore->mpVtbl = lbl_803C5CD8;
        pScore->mUnk10 = 0;
        for (s32 i = 0; i < 8; i++) {
            pScore->mRows[0][i] = 0;
        }
        pScore->mRows[0][9] = 0;
        for (s32 i = 0; i < 8; i++) {
            pScore->mRows[1][i] = 0;
        }
    }
    pObj->mpScore = pScore;

    RPBsbField* pField = (RPBsbField*)::operator new(0x94);
    if (pField != NULL) {
        pField = fn_80254340(pField);
    }
    pObj->mpUnk184 = pField;

    Unk80265870Context* pContext =
        (Unk80265870Context*)::operator new(0x24);
    if (pContext != NULL) {
        pContext->mpGame = NULL;
        pContext->mpPlayer = NULL;
        pContext->mpField = NULL;
        pContext->mpModels = NULL;
        pContext->mpUnk10 = NULL;
        pContext->mUnk14 = 0;
        pContext->mUnk18 = -1;
        pContext->mUnk20 = 0;
    }
    pObj->mpContext = pContext;

    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk1C;
        pair.mpCallback = &Unk80265870ObjVt::unk18;
        pObj->mStates[0].mpOwner = pObj;
        pObj->mStates[0].mpCallback = pair.mpCallback;
        pObj->mStates[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk24;
        pair.mpCallback = &Unk80265870ObjVt::unk20;
        pObj->mStates[1].mpOwner = pObj;
        pObj->mStates[1].mpCallback = pair.mpCallback;
        pObj->mStates[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk2C;
        pair.mpCallback = &Unk80265870ObjVt::unk28;
        pObj->mStates[2].mpOwner = pObj;
        pObj->mStates[2].mpCallback = pair.mpCallback;
        pObj->mStates[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk34;
        pair.mpCallback = &Unk80265870ObjVt::unk30;
        pObj->mStates[3].mpOwner = pObj;
        pObj->mStates[3].mpCallback = pair.mpCallback;
        pObj->mStates[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk3C;
        pair.mpCallback = &Unk80265870ObjVt::unk38;
        pObj->mStates[4].mpOwner = pObj;
        pObj->mStates[4].mpCallback = pair.mpCallback;
        pObj->mStates[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80265870Pair pair;
        pair.mpUpdate = &Unk80265870ObjVt::unk44;
        pair.mpCallback = &Unk80265870ObjVt::unk40;
        pObj->mStates[5].mpOwner = pObj;
        pObj->mStates[5].mpCallback = pair.mpCallback;
        pObj->mStates[5].mpUpdate = pair.mpUpdate;
    }

    return pObj;
}
