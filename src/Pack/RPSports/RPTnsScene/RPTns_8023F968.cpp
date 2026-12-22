#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

/**
 * @brief Constructor
 */
Unk8023F968::Unk8023F968() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v4() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v3() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v2() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v1() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v0() {}

/**
 * @brief Calls the first virtual function of the object
 */
extern "C" void fn_80240090(Unk8023F968* pObj) {
    pObj->v0();
}

/**
 * @brief Marks the object as running and calls its second virtual function
 */
extern "C" void fn_80240074(Unk8023F968* pObj) {
    pObj->mState = 1;
    pObj->v1();
}

/**
 * @brief Calls the third virtual function of the object when it is running
 */
extern "C" void fn_80240050(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v2();
    }
}

/**
 * @brief Calls the fourth virtual function of the object when it is running
 */
extern "C" void fn_8024002C(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v3();
    }
}

/**
 * @brief Calls the fifth virtual function of the object when it is running
 */
extern "C" void fn_80240008(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v4();
    }
}

// Declarations of functions defined in other units
extern "C" void* fn_80241478(void* pObj);
extern "C" void* fn_802424D8(void* pObj);
extern "C" void* fn_80242FD8(void* pObj);
extern "C" void* fn_802440E0(void* pObj);
extern "C" void* fn_8024668C(void* pObj);
extern "C" void* fn_802473B0(void* pObj);
extern "C" void* fn_8024792C(void* pObj);
extern "C" void* fn_80247FB0(void* pObj);
extern "C" void* fn_80249D6C(void* pObj);
extern "C" void* fn_8024C3B0(void* pObj);

/**
 * @brief System objects held at lbl_804BF730 and lbl_804BF770, as this
 * unit sees them
 */
struct Unk8023F968SysObj {
    char pad_00[0x8];  // offset 0x0, size 0x8
    s32 field_8;       // offset 0x8, size 0x4
    char pad_C[0x38];  // offset 0xC, size 0x38
    s32 field_44;      // offset 0x44, size 0x4
};

extern "C" Unk8023F968SysObj* lbl_804BF730;
extern "C" Unk8023F968SysObj* lbl_804BF770;

/**
 * @brief Ring of object pointers held by Unk803C4B30
 *
 * fabricated: the class is not named in the binary; the shape is what the
 * constructor of Unk803C4B30 stores into it.
 */
struct Unk8023F968Ring {
    void** mpBegin;   // at 0x0
    void** mpEnd;     // at 0x4
    void** mpFirst;   // at 0x8
    void** mpCursor;  // at 0xC
    void** field_10;  // at 0x10
};

/**
 * @brief Appends an object to the ring while a slot is free
 *
 * fabricated: the retail constructor repeats this sequence at every
 * allocation; one helper is the hypothesis for the inlined original.
 */
static inline void Append8023F968(Unk8023F968Ring* pRing, void* pObj) {
    void** ppNext = pRing->mpCursor + 1;
    if (ppNext > pRing->mpEnd) {
        ppNext = pRing->mpBegin;
    }
    if (ppNext != pRing->mpFirst) {
        *pRing->mpCursor = pObj;
        void** ppNew = pRing->mpCursor + 1;
        if (ppNew > pRing->mpEnd) {
            ppNew = pRing->mpBegin;
        }
        pRing->mpCursor = ppNew;
    }
}

/**
 * @brief Destructor
 */
Unk803C4B30::~Unk803C4B30() {}

/**
 * @brief Constructor
 */
Unk803C4B30::Unk803C4B30() : mUnkC(NULL) {
    mUnk8 = NULL;
    mUnk10 = NULL;
    mUnk14 = NULL;
    mUnk18 = NULL;
    mUnk1C = NULL;
    mUnk20 = NULL;
    mUnk24 = NULL;
    mUnk28 = NULL;
    mUnk2C = NULL;

    Unk8023F968Ring* pRing =
        (Unk8023F968Ring*)::operator new(sizeof(Unk8023F968Ring));
    if (pRing != NULL) {
        void** ppBuffer = (void**)::operator new[](0x2C);
        pRing->mpBegin = ppBuffer;
        pRing->mpEnd = ppBuffer + 10;
        pRing->mpFirst = ppBuffer;
        pRing->mpCursor = ppBuffer;
        pRing->field_10 = ppBuffer;
    }
    mpRing = pRing;

    switch (lbl_804BF770->field_8) {
    case 0: {
        void* pNew28 = ::operator new(0x20);
        if (pNew28 != NULL) {
            pNew28 = fn_80249D6C(pNew28);
        }
        mUnk28 = pNew28;
        Append8023F968(mpRing, pNew28);

        void* pNew8 = ::operator new(0xC);
        if (pNew8 != NULL) {
            pNew8 = fn_80241478(pNew8);
        }
        mUnk8 = pNew8;
        Append8023F968(mpRing, pNew8);

        void* pNewC = ::operator new(0xC);
        if (pNewC != NULL) {
            pNewC = fn_802424D8(pNewC);
        }
        mUnkC = pNewC;
        Append8023F968(mpRing, pNewC);

        void* pNew10 = ::operator new(0x14);
        if (pNew10 != NULL) {
            pNew10 = fn_80242FD8(pNew10);
        }
        mUnk10 = pNew10;
        Append8023F968(mpRing, pNew10);

        void* pNew14 = ::operator new(0x6C);
        if (pNew14 != NULL) {
            pNew14 = fn_802440E0(pNew14);
        }
        mUnk14 = pNew14;
        Append8023F968(mpRing, pNew14);

        void* pNew18 = ::operator new(0x2D8);
        if (pNew18 != NULL) {
            pNew18 = fn_8024668C(pNew18);
        }
        mUnk18 = pNew18;
        Append8023F968(mpRing, pNew18);

        void* pNew24 = ::operator new(0x30);
        if (pNew24 != NULL) {
            pNew24 = fn_80247FB0(pNew24);
        }
        mUnk24 = pNew24;
        Append8023F968(mpRing, pNew24);

        void* pNew2C = ::operator new(0x1C);
        if (pNew2C != NULL) {
            pNew2C = fn_8024C3B0(pNew2C);
        }
        mUnk2C = pNew2C;
        Append8023F968(mpRing, pNew2C);
        break;
    }
    case 1: {
        void* pNewC = ::operator new(0xC);
        if (pNewC != NULL) {
            pNewC = fn_802424D8(pNewC);
        }
        mUnkC = pNewC;
        Append8023F968(mpRing, pNewC);
        break;
    }
    case 2: {
        void* pNewC = ::operator new(0xC);
        if (pNewC != NULL) {
            pNewC = fn_802424D8(pNewC);
        }
        mUnkC = pNewC;
        Append8023F968(mpRing, pNewC);
        break;
    }
    case 3: {
        void* pNew8 = ::operator new(0xC);
        if (pNew8 != NULL) {
            pNew8 = fn_80241478(pNew8);
        }
        mUnk8 = pNew8;
        Append8023F968(mpRing, pNew8);

        void* pNewC = ::operator new(0xC);
        if (pNewC != NULL) {
            pNewC = fn_802424D8(pNewC);
        }
        mUnkC = pNewC;
        Append8023F968(mpRing, pNewC);
        break;
    }
    default:
        break;
    }

    switch (lbl_804BF730->field_44) {
    case 0: {
        void* pNew1C = ::operator new(0x134);
        if (pNew1C != NULL) {
            pNew1C = fn_802473B0(pNew1C);
        }
        mUnk1C = pNew1C;
        Append8023F968(mpRing, pNew1C);
        break;
    }
    case 1: {
        void* pNew20 = ::operator new(0x138);
        if (pNew20 != NULL) {
            pNew20 = fn_8024792C(pNew20);
        }
        mUnk20 = pNew20;
        Append8023F968(mpRing, pNew20);
        break;
    }
    default:
        break;
    }
}
