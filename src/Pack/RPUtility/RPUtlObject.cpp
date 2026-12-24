#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtlObject.h>

class RPUtlObject;

//! Object node of the global object list
struct RPUtlObjectData {
    void* mVtable;           // at 0x0
    RPUtlObjectData* mPrev;  // at 0x4
    RPUtlObjectData* mNext;  // at 0x8
    s32 mKey;                // at 0xC
    s32 mState;              // at 0x10
};

//! Default object state
struct RPUtlObjectDefault {
    u32 mWords[4]; // at 0x0
    u8 mByte10;    // at 0x10
    u8 mByte11;    // at 0x11
    u8 mByte12;    // at 0x12
    u8 mByte13;    // at 0x13
    u8 mByte14;    // at 0x14
};

//! Virtual interface of the object node
class RPUtlObjectVirtual {
public:
    virtual ~RPUtlObjectVirtual();

    virtual void V04();
    virtual void V00();
    virtual int VF8();
    virtual int VF0();
    virtual int VE8();
    virtual void VE4();
};

RPUtlObjectData* lbl_804BF690;
RPUtlObjectData* lbl_804BF694;
RPUtlObjectDefault lbl_804A4830;

extern "C" void fn_801BFE74() {
    lbl_804A4830.mWords[0] = 0;
    lbl_804A4830.mByte14 = 0;
    lbl_804A4830.mWords[2] = 0;
    lbl_804A4830.mByte10 = 0;
    lbl_804A4830.mByte12 = 0;
    lbl_804A4830.mWords[1] = 0;
    lbl_804A4830.mWords[3] = 0;
    lbl_804A4830.mByte11 = 0;
    lbl_804A4830.mByte13 = 0;
}

Unk803C17F8::Unk803C17F8() : mpPrev(NULL), mpNext(NULL), mKey(-1), mState(0) {}

Unk803C17F8::~Unk803C17F8() {}

void Unk803C17F8::create() {}

void Unk803C17F8::init() {}

void Unk803C17F8::reset() {}

int Unk803C17F8::calc() {
    return 0;
}

int Unk803C17F8::draw() {
    return 0;
}

int Unk803C17F8::VF_0x20() {
    return 0;
}

void Unk803C17F8::VF_0x24() {}

extern "C" int fn_801BFD48(RPUtlObjectData* pNode, s32 key,
                          RPUtlObjectData* pAfter) {
    if (pNode->mState == 0) {
        pNode->mState = 1;
        pNode->mKey = key;

        if (pAfter != NULL) {
            pNode->mPrev = pAfter;
            pNode->mNext = pAfter->mNext;

            if (pAfter->mNext != NULL) {
                pAfter->mNext->mPrev = pNode;
            }

            pAfter->mNext = pNode;
        } else {
            RPUtlObjectData* pPrev = lbl_804BF690;
            RPUtlObjectData* pNext;

            while ((pNext = pPrev->mNext) != NULL) {
                if (pNode->mKey > pNext->mKey) {
                    break;
                }

                pPrev = pNext;
            }

            pNode->mPrev = pPrev;
            pNode->mNext = pPrev->mNext;

            if (pPrev->mNext != NULL) {
                pPrev->mNext->mPrev = pNode;
            }

            pPrev->mNext = pNode;
        }

        return 1;
    }

    return 0;
}

extern "C" void fn_801BFD44() {}

extern "C" int fn_801BFD20(RPUtlObjectData* pNode) {
    if (pNode->mState == 1) {
        pNode->mState = 2;
        return 1;
    }

    return 0;
}

extern "C" int fn_801BFD0C(RPUtlObjectData* pNode) {
    return pNode->mState != 0;
}

extern "C" void fn_801BFD00(RPUtlObjectData* pRoot, RPUtlObjectData* pArg) {
    lbl_804BF690 = pArg;
    lbl_804BF694 = pRoot;
}

extern "C" void fn_801BFCB0(const RPUtlObjectDefault* pDefault) {
    lbl_804A4830 = *pDefault;
}

extern "C" void fn_801BFC5C() {
    RPUtlObjectData* pNext;
    RPUtlObjectData* pLink;
    RPUtlObjectData* pNode = lbl_804BF690->mNext;

    while (pNode != NULL) {
        pNext = pNode->mNext;

        if (pNode->mPrev != NULL) {
            pNode->mPrev->mNext = pNext;
        }

        pLink = pNode->mNext;

        if (pLink != NULL) {
            pLink->mPrev = pNode->mPrev;
        }

        pNode->mNext = NULL;
        pNode->mPrev = NULL;
        pNode->mState = 0;
        pNode = pNext;
    }
}

extern "C" int fn_801BFBA8() {
    RPUtlObjectData* pNode = lbl_804BF690->mNext;

    while (pNode != NULL) {
        RPUtlObjectData* pNext = pNode->mNext;

        switch (pNode->mState) {
        case 0:
            break;

        case 1: {
            reinterpret_cast<RPUtlObjectVirtual*>(pNode)->VF0();
            break;
        }

        case 2: {
            if (pNode->mPrev != NULL) {
                pNode->mPrev->mNext = pNode->mNext;
            }

            if (pNode->mNext != NULL) {
                pNode->mNext->mPrev = pNode->mPrev;
            }

            pNode->mNext = NULL;
            pNode->mPrev = NULL;
            pNode->mState = 0;
            break;
        }

        default:
            break;
        }

        pNode = pNext;
    }

    return 1;
}

extern "C" void fn_801BFB4C() {
    RPUtlObjectData* pNode = lbl_804BF690->mNext;

    while (pNode != NULL) {
        RPUtlObjectData* pNext = pNode->mNext;

        if (pNode->mState == 1) {
            reinterpret_cast<RPUtlObjectVirtual*>(pNode)->VE8();
        }

        pNode = pNext;
    }
}

extern "C" void fn_801BFAF0() {
    RPUtlObjectData* pNode = lbl_804BF690->mNext;

    while (pNode != NULL) {
        RPUtlObjectData* pNext = pNode->mNext;

        if (pNode->mState == 1) {
            reinterpret_cast<RPUtlObjectVirtual*>(pNode)->VE4();
        }

        pNode = pNext;
    }
}

extern "C" void fn_801BFAE4() {
    lbl_804BF690 = NULL;
}
