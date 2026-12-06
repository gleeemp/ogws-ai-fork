#include <Pack/RPSports/RPBsbScene.h>

// Extern Functions
extern "C" void __dl__FPv(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int flag);
extern "C" void fn_8027384C(void* pObj, f32 value);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* p1, void* p2);
extern "C" void fn_801C1784(void* pObj);
extern "C" void* fn_80264E68(void* pObj, int index);
extern "C" void fn_802566C8(void* pObj, void* pArg);
extern "C" void Capture__19RPGrpCaptureTextureFi(void* pObj, int arg);
extern "C" u16 fn_801C1838(void* pObj, const char* pName,
                          const char* pModelName, int arg, int arg2, int arg3);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, int anm, u16 num);
extern "C" u32 lbl_803C5440[];
extern "C" f32 lbl_804C3360;
extern "C" void fn_80258978(f32* pOut, void* pObj);
extern "C" void fn_8025892C(void* pObj, f32* pArg);
extern "C" void fn_80259124(void* pObj, void* pArg);
extern "C" void __register_global_object(void* pObj, void* pDtor,
                                        void* pChain);
extern "C" void* fn_80256850(void* pObj, int flags);
extern "C" void fn_80256834(f32* pDst, void* pSrc);
extern "C" f32 lbl_804BDEE8;
extern "C" s8 lbl_804BF790;
extern "C" u8 lbl_804A6980[];
extern "C" u8 lbl_804A6990[];

/**
 * @brief Owner object with a virtual table at the front
 */
class UnkFieldScoreOwner {
public:
    virtual void v08();
    virtual int v0C(void* pArg, f32* pVec, f32 value);
    virtual void v10();
};

/**
 * @brief Animation interface of the model at offset 0x68
 */
class UnkFieldScoreAnm {
public:
    u8 pad_00[0x68]; // at 0x68

    virtual void v08();
    virtual void v0C();
    virtual void v10(int, u16, u16, u32, u32);
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40(int, u16, f32);
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54(int, u16, f32);
    virtual void v58();
    virtual void v5C(int, u16, f32);
};

/**
 * @brief Registers the eight child animations of the model
 *
 * @param pObj Object
 * @param pName Animation name
 * @param pModelName Model name
 */
extern "C" void fn_8025654C(void* pObj, const char* pName,
                            const char* pModelName) {
    u16 handle = fn_801C1838(pObj, pName, pModelName, 2, 0, 0);
    u8* pData = *(u8**)((u8*)pObj + 4);

    pData[2] = 2;
    pData[3] = 4;
    pData[4] = 4;

    UnkFieldScoreAnm* pAnm = *(UnkFieldScoreAnm**)(pData + 0x2C);

    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 3, 8);

    for (int i = 0; i < 8; i++) {
        pAnm->v10(3, i, handle, lbl_803C5440[i], 0);
        pAnm->v40(3, i, lbl_804C3360);
        pAnm->v5C(3, i, lbl_804C3360);
        pAnm->v54(3, i, lbl_804C3360);
    }
}

/**
 * @brief Positions and registers one child animation object
 *
 * @param pObj Owner object
 * @param pArg Child object
 */
extern "C" void fn_802566C8(void* pObj, void* pArg) {
    if (*(u8*)((u8*)pArg + 0x3FC) == 0) {
        return;
    }

    f32 pos[3];
    fn_80258978(pos, pArg);

    f32 pos2[3];
    pos2[0] = pos[0];
    pos2[2] = pos[2];
    pos2[1] = pos[1] + lbl_804BDEE8;

    if (!lbl_804BF790) {
        *(u32*)(lbl_804A6990 + 0x10) = 0xD;
        lbl_804A6990[0x14] = 1;
        lbl_804A6990[0x15] = 0;
        __register_global_object(lbl_804A6990, (void*)fn_80256850,
                                 lbl_804A6980);
        lbl_804BF790 = 1;
    }

    *(u32*)(lbl_804A6990 + 0x10) = 2;

    if (((UnkFieldScoreOwner*)pObj)->v0C(lbl_804A6990, pos2,
                                        lbl_804BDEE8) != 0) {
        pos[0] += *(f32*)(lbl_804A6990 + 0x0);
        pos[1] += *(f32*)(lbl_804A6990 + 0x4);
        pos[2] += *(f32*)(lbl_804A6990 + 0x8);
        fn_8025892C(pArg, pos);

        f32 pos3[3];
        ((void (*)(f32*, void*))fn_80256834)(pos3, pArg);
        pos3[1] = lbl_804C3360;
        *(f32*)((u8*)pArg + 0x164) = pos3[0];
        *(f32*)((u8*)pArg + 0x168) = pos3[1];
        *(f32*)((u8*)pArg + 0x16C) = pos3[2];
    }

    fn_80259124(pArg, lbl_804A6990);
}

/**
 * @brief Interface of the virtual objects at offset 0x60
 */
class Unk80256A30Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80256A30 {
    u8 pad_00[0x8];             // offset 0x0, size 0x8
    u8 sub_08[0x44];            // offset 0x8, size 0x44
    void* field_0x4C;           // offset 0x4C, size 0x4
    u8 pad_50[0x8];             // offset 0x50, size 0x8
    f32 field_0x58;             // offset 0x58, size 0x4
    u8 field_0x5C;              // offset 0x5C, size 0x1
    u8 pad_5D[0x3];             // offset 0x5D, size 0x3
    Unk80256A30Iface* p60;      // offset 0x60, size 0x4
    Unk80256A30Iface* p64;      // offset 0x64, size 0x4
};

/**
 * @brief Copies the position from the source object
 *
 * @param pDst Destination vector
 * @param pSrc Source object
 */
extern "C" void fn_80256834(f32* pDst, void* pSrc) {
    pDst[0] = *(f32*)((char*)pSrc + 0x164);
    pDst[1] = *(f32*)((char*)pSrc + 0x168);
    pDst[2] = *(f32*)((char*)pSrc + 0x16C);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256850(void* pObj, int flags) {
    if (pObj && flags > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Captures the texture at offset 0x68
 *
 * @param pObj Object
 */
extern "C" void fn_80256A18(void* pObj) {
    void* pTexture = *(void**)((char*)pObj + 0x68);
    if (pTexture) {
        Capture__19RPGrpCaptureTextureFi(pTexture, -1);
    }
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_80256670(void* pObj, int flags) {
    if (pObj) {
        fn_801C18B0(pObj, 0);
        if (flags > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_80256A30(Unk80256A30* pObj) {
    if (pObj->field_0x5C) {
        fn_8027384C(pObj->field_0x4C, pObj->field_0x58);
    }
    fn_801C178C(pObj->sub_08);
    fn_801C177C(pObj->sub_08);
    pObj->p60->unk1C();
    pObj->p64->unk1C();
}

/**
 * @brief Updates the sub object and both virtual objects at offset 0x60
 *
 * @param pObj Object
 */
extern "C" void fn_80256AA8(Unk80256A30* pObj) {
    fn_801C1794(pObj->sub_08, (char*)pObj + 0x10, (char*)pObj + 0x1C);
    fn_801C1784(pObj->sub_08);
    pObj->p60->unk18();
    pObj->p64->unk18();
}

/**
 * @brief Attaches the nine child objects
 *
 * @param pObj Object
 * @param pSource Source object
 */
extern "C" void fn_80256B10(void* pObj, void* pSource) {
    for (int i = 0; i < 9; i++) {
        void* pChild = fn_80264E68(pSource, i);
        if (pChild) {
            fn_802566C8(pObj, pChild);
        }
    }
}
