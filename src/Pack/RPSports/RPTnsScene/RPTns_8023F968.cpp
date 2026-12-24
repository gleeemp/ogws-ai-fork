#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80247C44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>

// Declarations of functions defined in other units
extern "C" void* fn_80241478(void* pObj);
extern "C" void* fn_802424D8(void* pObj);
extern "C" void* fn_80242FD8(void* pObj);
extern "C" void* fn_80249D6C(void* pObj);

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

        Unk8023F968* pNew14 = new Unk803C4D00();
        mUnk14 = pNew14;
        Append8023F968(mpRing, pNew14);

        Unk8023F968* pNew18 = new Unk80244D28();
        mUnk18 = pNew18;
        Append8023F968(mpRing, pNew18);

        Unk8023F968* pNew24 = new Unk803C4DE8();
        mUnk24 = pNew24;
        Append8023F968(mpRing, pNew24);

        Unk8023F968* pNew2C = new Unk803C4F20();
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
        Unk8023F968* pNew1C = new Unk80244D98();
        mUnk1C = pNew1C;
        Append8023F968(mpRing, pNew1C);
        break;
    }
    case 1: {
        Unk8023F968* pNew20 = new Unk80244DC0();
        mUnk20 = pNew20;
        Append8023F968(mpRing, pNew20);
        break;
    }
    default:
        break;
    }
}
