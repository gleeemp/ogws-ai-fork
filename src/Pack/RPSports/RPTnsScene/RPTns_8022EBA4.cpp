#include <Pack/RPSports/RPTnsScene.h>

#include <cstring>

// Extern Data
extern "C" u8 lbl_803C4478[];  // Virtual function table
extern "C" u8 lbl_804A6078[];  // Table of direction vectors
extern "C" u8* lbl_804BF768;   // Message holder
extern "C" f32 lbl_804C29A0;   // 0.0
extern "C" f32 lbl_804C29C0;   // 12.5
extern "C" f32 lbl_804C29C4;   // 0.25
extern "C" f32 lbl_804C29C8;   // 0.2
extern "C" f32 lbl_804C29CC;   // 0.5

/**
 * @brief Object operated on by this unit
 */
struct Unk8022EBA4 {
    virtual void v08();           // at 0x8
    virtual void v0C();           // at 0xC
    virtual void v10();           // at 0x10
    virtual void v14();           // at 0x14
    virtual void v18();           // at 0x18
    virtual void v1C();           // at 0x1C
    virtual void v20();           // at 0x20
    virtual void v24();           // at 0x24
    virtual void v28();           // at 0x28
    virtual void v2C();           // at 0x2C
    virtual void v30();           // at 0x30
    virtual void v34();           // at 0x34
    virtual void v38();           // at 0x38
    virtual void v3C();           // at 0x3C
    virtual void v40();           // at 0x40
    virtual void v44();           // at 0x44
    virtual void v48();           // at 0x48
    virtual void v4C();           // at 0x4C
    void* pUnk04;     // at 0x4
    f32 field_0x8;    // at 0x8
    f32 field_0xC;    // at 0xC
    f32 field_0x10;   // at 0x10
    f32 field_0x14;   // at 0x14
    u32 field_0x18;   // at 0x18
    u8* pUnk1C;       // at 0x1C
    u8* pUnk20;       // at 0x20
    u8 pad_24[0x24];
    f32 field_0x48;   // at 0x48
    f32 field_0x4C;   // at 0x4C
    f32 field_0x50;   // at 0x50
    f32 field_0x54;   // at 0x54
    u8 pad_58[0x280];
    u8* pField2D8;    // at 0x2D8
    u8 pad_2DC[0xC];
    f32 field_0x2E8;  // at 0x2E8
    u8 pad_2EC[0xC];
    s32 field_0x2F8;  // at 0x2F8
    u8 pad_2FC[0x4];
    u32 field_0x300;  // at 0x300
    u32 field_0x304;  // at 0x304
    u8 pad_308[0x50];
    u8* pBuffer;      // at 0x358
};

/**
 * @brief Entry of the direction table of the object
 */
struct Unk8022ED08Entry {
    f32 x;    // at 0x0
    f32 y;    // at 0x4
    f32 z;    // at 0x8
    f32 w;    // at 0xC
    u32 kind; // at 0x10

    Unk8022ED08Entry() {}

    Unk8022ED08Entry(f32 fx, f32 fy, f32 fz) {
        x = fx;
        y = fy;
        z = fz;
        w = 0.0f;
        kind = 3;
    }
};

// Extern Functions
extern "C" void fn_80218998(Unk8022EBA4* pObj);
extern "C" void fn_80218C28(Unk8022EBA4* pObj);
extern "C" void fn_80218AE4(Unk8022EBA4* pObj);
extern "C" void fn_80218D2C(Unk8022EBA4* pObj);
extern "C" s32 fn_8021CB1C(void* pUnk);
extern "C" s32 fn_8021CAD4(void* pUnk);
extern "C" s32 fn_8021BD48(void* pUnk);
extern "C" void fn_8021D26C(void* pUnk, void* pOut, void* pIn);
extern "C" s32 fn_8021C480(void* pUnk);
extern "C" u8* fn_8021CB54(void* pUnk);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pStub, int freeFlag);

/**
 * @brief Updates the object with the state of its controller
 *
 * @param pObj Object
 */
extern "C" void fn_8022EBA4(Unk8022EBA4* pObj) {
    f32 local[3];
    s32 unk;

    unk = fn_8021BD48(pObj->pUnk04);
    if (unk != 0) {
        fn_8021D26C(pObj->pUnk04, local, (u8*)unk + 8);

        if (*(s32*)(*(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x1A0) + 0x4) == 2) {
            if (fn_8021C480(pObj->pUnk04) == 0 ||
                local[2] - *(f32*)(fn_8021CB54(pObj->pUnk04) + 8) >=
                    lbl_804C29C0) {
                if (fn_8021CAD4(pObj->pUnk04) != 0) {
                    pObj->v4C();
                }
            }
        }
    }

    if (pObj->field_0x2F8 <= 0 && pObj->field_0x304 == 0) {
        if (pObj->field_0x300 != 0) {
            pObj->field_0x2E8 =
                fn_8021CAD4(pObj->pUnk04) != 0 ? lbl_804C29C4 : lbl_804C29C8;
        } else {
            pObj->field_0x2E8 = lbl_804C29C4;
        }
    } else {
        pObj->field_0x2E8 = lbl_804C29A0;
    }

    f32 unk88 = *(f32*)((u8*)pObj->pUnk04 + 0x88);
    f32 scale = lbl_804C29CC * pObj->field_0x48 + lbl_804C29CC;

    pObj->field_0x2E8 = pObj->field_0x2E8 * (scale * unk88);
}

/**
 * @brief Resets a flag of the object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECE0(Unk8022EBA4* pObj) {
    pObj->field_0x300 = 0;
    fn_80218998(pObj);
}

/**
 * @brief Copies the object over its buffer
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECEC(Unk8022EBA4* pObj) {
    std::memcpy(pObj, pObj->pBuffer, 0x35C);
}

/**
 * @brief Copies the object into its buffer
 *
 * @param pObj Object
 */
extern "C" void fn_8022ECF8(Unk8022EBA4* pObj) {
    std::memcpy(pObj->pBuffer, pObj, 0x35C);
}

/**
 * @brief Sets up the direction table of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022ED08(Unk8022EBA4* pObj) {
    fn_80218AE4(pObj);

    u8* pUnk = *(u8**)(lbl_804BF768 + 0x24);
    pUnk = *(u8**)(pUnk + 0x1A0);
    s32 val8 = *(s32*)(pUnk + 0x8);
    s32 valC = *(s32*)(pUnk + 0xC);
    s32 sel = 0;

    if (val8 != fn_8021CB1C(pObj->pUnk04)) {
        sel = 2;
    }

    sel += valC;

    u32 idx = sel & 1;
    if (fn_8021CAD4(pObj->pUnk04) != 0) {
        idx = 3 - idx;
    }

    f32* pVec = (f32*)(lbl_804A6078 + idx * 0xC);

    pObj->field_0x8 = pVec[0];
    pObj->field_0xC = pVec[1];
    pObj->field_0x10 = pVec[2];
    pObj->field_0x4C = pVec[0];
    pObj->field_0x50 = pVec[1];
    pObj->field_0x54 = pVec[2];

    Unk8022ED08Entry* pEntry = (Unk8022ED08Entry*)((u8*)pObj + 0x2C4);
    Unk8022ED08Entry* pEnd = (Unk8022ED08Entry*)((u8*)pObj + 0x58);
    s32 n = 0x1F;

    do {
        pEntry->x = pObj->field_0x8;
        pEntry->y = pObj->field_0xC;
        pEntry->z = pObj->field_0x10;
        pEntry->w = 0.0f;
        pEntry->kind = 3;
        pEntry--;
    } while (--n >= 0);

    pObj->pField2D8 = (u8*)pEnd;
}

/**
 * @brief Updates the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022EE08(Unk8022EBA4* pObj) {
    fn_80218C28(pObj);
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk8022EBA4* fn_8022EE0C(Unk8022EBA4* pObj) {
    fn_80218D2C(pObj);

    *(void***)pObj = (void**)lbl_803C4478;
    pObj->pBuffer = (u8*)::operator new[](0xD70);

    return pObj;
}

/**
 * @brief Destroys and optionally frees the object
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk8022EBA4* fn_8022EE54(Unk8022EBA4* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
