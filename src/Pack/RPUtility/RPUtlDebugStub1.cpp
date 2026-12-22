#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>

// Head and tail of the two lists of this unit
Unk803C18A0* lbl_804BF6A0;
Unk803C18A0* lbl_804BF6A4;
Unk803C18A0* lbl_804BF6A8;
Unk803C18A0* lbl_804BF6AC;

/**
 * @brief Constructs a debug stub and appends it to the other list of this unit
 */
Unk803C18A0::Unk803C18A0() : mpNext(NULL), mpNextUnk(NULL), mFlags(0) {
    if (lbl_804BF6A8 != NULL) {
        lbl_804BF6AC->mpNextUnk = this;
    } else {
        lbl_804BF6A8 = this;
    }

    lbl_804BF6AC = this;
}

/**
 * @brief Appends the specified debug stub to the list of this unit
 *
 * @param pStub Debug stub
 */
extern "C" void fn_801C29F0(Unk803C18A0* pStub) {
    if (lbl_804BF6A0 != NULL) {
        lbl_804BF6A4->mpNext = pStub;
    } else {
        lbl_804BF6A0 = pStub;
    }

    lbl_804BF6A4 = pStub;
    pStub->mFlags |= 1;
}

/**
 * @brief Empties the list of this unit
 */
extern "C" void fn_801C29B4() {
    Unk803C18A0* pStub = lbl_804BF6A0;

    while (pStub != NULL) {
        Unk803C18A0* pNext = pStub->mpNext;

        pStub->mpNext = NULL;
        pStub->mFlags &= ~1;
        pStub = pNext;
    }

    lbl_804BF6A4 = NULL;
    lbl_804BF6A0 = NULL;
}
