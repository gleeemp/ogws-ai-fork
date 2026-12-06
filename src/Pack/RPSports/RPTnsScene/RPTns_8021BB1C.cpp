#include <Pack/types_pack.h>

// Extern Data
extern "C" u8* lbl_804BF768;
extern "C" u8 lbl_804A4770[];

// Extern Functions
extern "C" void fn_802191E0(void* pObj, void* pArg, BOOL flag);
extern "C" void fn_80222088(void* pObj);
extern "C" void fn_8022209C(void* pObj);

//! Stand-in for the objects whose virtuals are called
class RPTnsDummy {
public:
    virtual void v0();  // at 0x08
    virtual void v1();  // at 0x0C
    virtual void v2();  // at 0x10
    virtual void v3();  // at 0x14
    virtual void v4();  // at 0x18
    virtual void v5();  // at 0x1C
    virtual void v6();  // at 0x20
    virtual void v7();  // at 0x24
    virtual void v8();  // at 0x28
    virtual void v9();  // at 0x2C
    virtual void v10(); // at 0x30
    virtual void v11(); // at 0x34
    virtual void v12(); // at 0x38
    virtual void v13(); // at 0x3C
    virtual void v14(); // at 0x40
    virtual void v15(); // at 0x44
};

//! Stand-in for the objects whose virtuals take one argument
class RPTnsDummyArg {
public:
    virtual void v0(void* pArg);  // at 0x08
    virtual void v1(void* pArg);  // at 0x0C
    virtual void v2(void* pArg);  // at 0x10
    virtual void v3(void* pArg);  // at 0x14
    virtual void v4(void* pArg);  // at 0x18
    virtual void v5(void* pArg);  // at 0x1C
    virtual void v6(void* pArg);  // at 0x20
    virtual void v7(void* pArg);  // at 0x24
    virtual void v8(void* pArg);  // at 0x28
    virtual void v9(void* pArg);  // at 0x2C
    virtual void v10(void* pArg); // at 0x30
    virtual void v11(void* pArg); // at 0x34
    virtual void v12(void* pArg); // at 0x38
    virtual void v13(void* pArg); // at 0x3C
    virtual void v14(void* pArg); // at 0x40
    virtual void v15(void* pArg); // at 0x44
};

/**
 * @brief Links a node at this+0xC
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BC9C(u8* pObj, u8* pNode) {
    *(u8**)(pObj + 0xC) = pNode;
    *(u8**)(pNode + 4) = pObj;
}

/**
 * @brief Links a node at this+0x14
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCA8(u8* pObj, u8* pNode) {
    *(u8**)(pObj + 0x14) = pNode;
    *(u8**)(pNode + 4) = pObj;
}

/**
 * @brief Links a node at this+0x10
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCB4(u8* pObj, u8* pNode) {
    *(u8**)(pObj + 0x10) = pNode;
    *(u8**)(pNode + 4) = pObj;
}

/**
 * @brief Links a node at this+0x8 and calls its virtual at 0x28
 *
 * @param pObj Object
 * @param pNode Node
 */
extern "C" void fn_8021BCC0(u8* pObj, u8* pNode) {
    *(u8**)(pObj + 8) = pNode;
    *(u8**)(pNode + 4) = pObj;
    ((RPTnsDummy*)*(void**)(pObj + 8))->v8();
}

/**
 * @brief Compares the selected slot's flag with the current entries
 *
 * @param pObj Object
 */
extern "C" u32 fn_8021C480(u8* pObj) {
    u8* pMgr = lbl_804BF768;
    u8* pBase = *(u8**)(pMgr + 0x24);
    u8* pArray = *(u8**)(pBase + 0x1A0);
    u8* pSlot = pArray + *(u32*)(pObj + 0x40) * 4;

    return (*(u32*)(pArray + 0x14) ^ (*(u32*)(pSlot + 0x18) & 1)) ==
           *(u32*)(pArray + 0x10);
}


/**
 * @brief Gets the current entry, if any
 *
 * @param pObj Object
 */
extern "C" u8* fn_8021BD48(u8* pObj) {
    u8* pEntry = *(u8**)(pObj + 0xC8);

    if (pEntry != NULL) {
        return pEntry;
    }

    u8* pList = *(u8**)(pObj + 0xC4);
    u8* pIt = *(u8**)(pList + 8);

    if (pIt == *(u8**)(pList + 0xC)) {
        pEntry = NULL;
    } else {
        pEntry = *(u8**)pIt;
    }
    if (pEntry != NULL) {
        return pEntry;
    }

    pEntry = *(u8**)(pObj + 0xCC);
    if (pEntry != NULL) {
        return pEntry;
    }
    return NULL;
}

/**
 * @brief Calls the virtual at 0x40 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDA0(u8* pObj) {
    ((RPTnsDummy*)*(void**)(pObj + 0xC))->v14();
}

/**
 * @brief Calls the virtual at 0x24 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDB4(u8* pObj) {
    ((RPTnsDummy*)*(void**)(pObj + 0xC))->v7();
}

/**
 * @brief Calls the virtual at 0x44 on this+0xC
 *
 * @param pObj Object
 */
extern "C" void fn_8021C0DC(u8* pObj) {
    ((RPTnsDummy*)*(void**)(pObj + 0xC))->v15();
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BDC8(u8* pObj) {
    ((RPTnsDummy*)*(void**)(pObj + 0xC))->v10();
    fn_80222088(*(void**)(pObj + 0x14));
}

/**
 * @brief Resets this object's animation
 *
 * @param pObj Object
 */
extern "C" void fn_8021BE0C(u8* pObj) {
    ((RPTnsDummy*)*(void**)(pObj + 0xC))->v9();
    fn_8022209C(*(void**)(pObj + 0x14));
}

/**
 * @brief Advances this object's two animation tracks and the slot's two entries
 *
 * @param pObj Object
 * @param pArg Object the calls are forwarded to
 */
extern "C" void fn_8021C0F0(u8* pObj, u8* pArg) {
    u8* pArray = *(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0);
    u8* pSlot = pArray + *(u32*)(pObj + 0x40) * 4;

    fn_802191E0(*(void**)(pArg + 0x1E0), pArg, !(*(u32*)(pSlot + 0x18) & 1));
    ((RPTnsDummyArg*)*(void**)(pObj + 0xC))->v13(pArg);
    ((RPTnsDummyArg*)*(u8**)(*(u8**)(*(u8**)(lbl_804BF768 + 0x18) +
                                ((*(u32*)(pObj + 0x40) ^ 1) << 2) + 4) +
                          0xC))
        ->v12(pArg);
    ((RPTnsDummyArg*)*(u8**)(*(u8**)(*(u8**)(lbl_804BF768 + 0x18) +
                                ((*(u32*)(pObj + 0x40) ^ 3) << 2) + 4) +
                          0xC))
        ->v12(pArg);
}
