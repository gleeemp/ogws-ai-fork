#include <Pack/RPUtility.h>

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
    u32 mWord0; // at 0x0
    u32 mWord1; // at 0x4
    u32 mWord2; // at 0x8
    u32 mWord3; // at 0xC
    u8 mByte10; // at 0x10
    u8 mByte11; // at 0x11
    u8 mByte12; // at 0x12
    u8 mByte13; // at 0x13
    u8 mByte14; // at 0x14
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

extern RPUtlObjectData* lbl_804BF690;
extern RPUtlObjectData* lbl_804BF694;
extern RPUtlObjectDefault lbl_804A4830;
extern void* lbl_803C17F8[];

extern "C" void fn_801BFAE4() {
    lbl_804BF690 = NULL;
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

extern "C" void fn_801BFCB0(RPUtlObjectDefault* pDefault) {
    u32 w0 = pDefault->mWord0;
    u32 w1 = pDefault->mWord1;
    u32 w2 = pDefault->mWord2;
    u32 w3 = pDefault->mWord3;
    u8 b0 = pDefault->mByte10;
    u8 b1 = pDefault->mByte11;
    u8 b2 = pDefault->mByte12;
    u8 b3 = pDefault->mByte13;
    u8 b4 = pDefault->mByte14;

    lbl_804A4830.mWord0 = w0;
    lbl_804A4830.mWord1 = w1;
    lbl_804A4830.mWord2 = w2;
    lbl_804A4830.mWord3 = w3;
    lbl_804A4830.mByte10 = b0;
    lbl_804A4830.mByte11 = b1;
    lbl_804A4830.mByte12 = b2;
    lbl_804A4830.mByte13 = b3;
    lbl_804A4830.mByte14 = b4;
}

extern "C" void fn_801BFD00(RPUtlObjectData* pRoot, RPUtlObjectData* pArg) {
    lbl_804BF690 = pArg;
    lbl_804BF694 = pRoot;
}

extern "C" int fn_801BFD0C(RPUtlObjectData* pNode) {
    return pNode->mState != 0;
}

extern "C" int fn_801BFD20(RPUtlObjectData* pNode) {
    if (pNode->mState == 1) {
        pNode->mState = 2;
        return 1;
    }

    return 0;
}

extern "C" void fn_801BFD44() {}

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

extern "C" void fn_801BFDE4() {}

extern "C" int fn_801BFDE8() {
    return 0;
}

extern "C" int fn_801BFDF0() {
    return 0;
}

extern "C" int fn_801BFDF8() {
    return 0;
}

extern "C" void fn_801BFE00() {}

extern "C" void fn_801BFE04() {}

extern "C" void fn_801BFE08() {}

extern "C" void* fn_801BFE0C(void* pMem, int flags) {
    if (pMem != NULL && flags > 0) {
        ::operator delete(pMem);
    }

    return pMem;
}

extern "C" void fn_801BFE4C(RPUtlObjectData* pNode) {
    pNode->mVtable = lbl_803C17F8;
    pNode->mPrev = NULL;
    pNode->mNext = NULL;
    pNode->mKey = -1;
    pNode->mState = 0;
}

extern "C" void fn_801BFE74() {
    lbl_804A4830.mWord0 = 0;
    lbl_804A4830.mByte14 = 0;
    lbl_804A4830.mWord2 = 0;
    lbl_804A4830.mByte10 = 0;
    lbl_804A4830.mByte12 = 0;
    lbl_804A4830.mWord1 = 0;
    lbl_804A4830.mWord3 = 0;
    lbl_804A4830.mByte11 = 0;
    lbl_804A4830.mByte13 = 0;
}
