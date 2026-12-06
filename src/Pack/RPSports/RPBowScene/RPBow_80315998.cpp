#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPUtility/RPUtlRandom.h>

// Declarations of data defined in other units
extern u8 lbl_804BF9A4;
extern f32 lbl_804BF9A0;
extern f32 lbl_804C5B00;
extern f32 lbl_804C5B04;
extern f32 lbl_804C5B0C;
extern f32 lbl_804C5B10;
extern f32 lbl_804C5B08;
extern f32 lbl_804C5B14;
extern f32 lbl_804C5B28;
extern f32 lbl_804C5B2C;
extern f32 lbl_804C5B30;
extern f32 lbl_804C5B34;
extern f32 lbl_804C5B38;
extern f32 lbl_804C5B3C;
extern f32 lbl_804C5B40;

/**
 * @brief Virtual object held by the node the selector returns
 */
class Unk80316070Vtbl {
public:
    virtual void VF_0x00();  // at 0x0
    virtual void VF_0x04();  // at 0x4
    virtual void VF_0x08();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20
    virtual void VF_0x24();  // at 0x24
    virtual void VF_0x28();  // at 0x28
    virtual void VF_0x2C();  // at 0x2C
    virtual void VF_0x38(int arg, f32 alpha);  // at 0x38
    virtual void VF_0x3C(f32 arg);             // at 0x3C
};

/**
 * @brief Node returned by the selector
 */
struct Unk80316070Node {
    // total size: 0x4
    Unk80316070Vtbl* pUnk_0x0;  // offset 0x0, size 0x4
};

/**
 * @brief Selector reached through the object's field at 0x78
 */
struct Unk80316070Selector {
    // total size: 0x64
    u8 pad_00[0x5C];  // offset 0x0, size 0x5C
    Unk80316070Node* (*pGetNode_0x5C)(void* pObj, void* arg,
                                      u32 index);  // offset 0x5C, size 0x4
    Unk80316070Node* (*pGetNode_0x60)(void* pObj, u32 node,
                                      u32 arg);  // offset 0x60, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
/**
 * @brief Polymorphic part of the object, its selector table sits at 0x78
 */
struct Unk8031630CVtBase {
    u8 pad_00[0x78]; // at 0x0
};

struct Unk8031630CVt : public Unk8031630CVtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual Unk80316070Node* v21(void* pArg, u32 index);
    virtual Unk80316070Node* v22(u32 node, u32 arg);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual Unk80316070Node* v30(u32 node, u32 arg);
};

struct Unk8031630C {
    // total size: 0x7C
    u8 pad_00[0x78];               // offset 0x0, size 0x78
    Unk80316070Selector* pSel_0x78;  // offset 0x78, size 0x4
};

/**
 * @brief Writes a scaled blend factor into the node the selector returns
 *
 * @param pObj Object operated on
 * @param arg2 Passed on to the selector
 * @param count Number of items, clamped to 20
 * @param value Blend input
 */
extern "C" void fn_80315998(Unk8031630C* pObj, void* arg2, int count,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    Unk80316070Node* pNode = ((Unk8031630CVt*)pObj)->v21(arg2, 0);

    if (pNode == NULL) {
        return;
    }

    if (count > 0x14) {
        count = 0x14;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;
    f32 scale = lbl_804C5B14 * (f32)count + lbl_804C5B10;
    f32 result = alpha * scale + lbl_804C5B08;

    if (result > lbl_804C5B10) {
        result = lbl_804C5B10;
    }

    if (result < lbl_804C5B00) {
        result = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, result);
    }
}

/**
 * @brief Writes a scaled blend factor taken from item 0x5C into the node
 *
 * @param pObj Object operated on
 * @param node Item index passed to the selector
 * @param mode Chooses the upper clamp bound, 0 for the lower one
 * @param value Blend input
 */
extern "C" void fn_80315A88(Unk8031630C* pObj, u32 node, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    Unk80316070Node* pNode = ((Unk8031630CVt*)pObj)->v21((void*)node, 0);

    if (pNode == NULL) {
        return;
    }

    if (mode == 0) {
        if (node == 2) {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            if (pNode->pUnk_0x0 != NULL) {
                pNode->pUnk_0x0->VF_0x38(0, alpha);
            }
        } else {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            if (pNode->pUnk_0x0 != NULL) {
                pNode->pUnk_0x0->VF_0x38(0, alpha);
            }
        }
    } else {
        if (node == 2) {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B10) {
                alpha = lbl_804C5B10;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            if (pNode->pUnk_0x0 != NULL) {
                pNode->pUnk_0x0->VF_0x38(0, alpha);
            }
        } else {
            f32 alpha = lbl_804C5B2C * value + lbl_804C5B28;

            if (alpha > lbl_804C5B30) {
                alpha = lbl_804C5B30;
            }

            if (alpha < lbl_804C5B00) {
                alpha = lbl_804C5B00;
            }

            if (pNode->pUnk_0x0 != NULL) {
                pNode->pUnk_0x0->VF_0x38(0, alpha);
            }
        }
    }
}

/**
 * @brief Writes a scaled blend factor taken from item 0x80 into the node
 *
 * @param pObj Object operated on
 * @param soundId Selects the item pair, 0x11 or 0x13
 * @param variant Chooses within the pair
 * @param value Blend input
 */
extern "C" void fn_80315C58(Unk8031630C* pObj, u32 soundId, int variant,
                            f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    Unk80316070Node* pNode = NULL;

    if (value < lbl_804C5B04) {
        return;
    }

    if (soundId == 0x11) {
        if (variant == 0) {
            pNode = ((Unk8031630CVt*)pObj)->v30(0x11, 0);
        } else {
            pNode = ((Unk8031630CVt*)pObj)->v30(0x12, 0);
        }
    }

    if (soundId == 0x13) {
        if (variant == 0) {
            pNode = ((Unk8031630CVt*)pObj)->v30(0x13, 0);
        } else {
            pNode = ((Unk8031630CVt*)pObj)->v30(0x14, 0);
        }
    }

    if (pNode == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B34 * value;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, alpha);
    }
}

/**
 * @brief Writes a blend factor taken from one of four nodes into the node
 *
 * @param pObj Object operated on
 * @param mode Chooses the node within the pair, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80315F14(Unk8031630C* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    Unk80316070Node* pNode;

    if (value > lbl_804C5B2C) {
        if (mode == 0) {
            pNode = ((Unk8031630CVt*)pObj)->v22(0x1e, 0);
        } else {
            pNode = ((Unk8031630CVt*)pObj)->v22(0x1f, 0);
        }
    } else {
        if (mode == 0) {
            pNode = ((Unk8031630CVt*)pObj)->v22(0x20, 0);
        } else {
            pNode = ((Unk8031630CVt*)pObj)->v22(0x21, 0);
        }
    }

    if (pNode == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, alpha);
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x3C(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

/**
 * @brief Writes a blend factor taken from one of two nodes into the node
 *
 * @param pObj Object operated on
 * @param mode Chooses the node, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_80316070(Unk8031630C* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    Unk80316070Node* pNode;

    if (mode == 0) {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x1b, 0);
    } else {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x1c, 0);
    }

    if (pNode == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, alpha);
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x3C(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

/**
 * @brief Writes a blend factor from a remembered value into the node
 *
 * @param pObj Object operated on
 * @param mode Chooses the node, 0 for the first
 * @param value Blend input
 */
extern "C" void fn_8031617C(Unk8031630C* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    f32 blend;

    if (lbl_804C5B10 == value && lbl_804C5B10 == lbl_804BF9A0) {
        f32 rnd = RPUtlRandom::getF32();
        rnd = lbl_804C5B40 * rnd;
        blend = value - rnd;
    } else {
        blend = value;
    }

    lbl_804BF9A0 = value;

    Unk80316070Node* pNode;

    if (mode == 0) {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x19, 0);
    } else {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x1a, 0);
    }

    if (pNode == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * blend + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, alpha);
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x3C(lbl_804C5B3C * blend + lbl_804C5B38);
    }
}


extern "C" void fn_8031630C(Unk8031630C* pObj, int mode, f32 value) {
    if (lbl_804BF9A4 == 1) {
        return;
    }

    if (value < lbl_804C5B04) {
        return;
    }

    Unk80316070Node* pNode;

    if (mode == 0) {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x15, 0);
    } else {
        pNode = ((Unk8031630CVt*)pObj)->v22(0x16, 0);
    }

    if (pNode == NULL) {
        return;
    }

    f32 alpha = lbl_804C5B0C * value + lbl_804C5B0C;

    if (alpha > lbl_804C5B10) {
        alpha = lbl_804C5B10;
    }

    if (alpha < lbl_804C5B00) {
        alpha = lbl_804C5B00;
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x38(0, alpha);
    }

    if (pNode->pUnk_0x0 != NULL) {
        pNode->pUnk_0x0->VF_0x3C(lbl_804C5B3C * value + lbl_804C5B38);
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80316418() {}
