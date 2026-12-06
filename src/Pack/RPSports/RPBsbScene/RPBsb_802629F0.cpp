#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_80288C24(void* pObj);
extern "C" void fn_80288C2C(void* pObj);
extern "C" void fn_80288D1C(void* pObj);
extern "C" void fn_80288D88(void* pObj);
extern "C" void fn_802859B8(void* pObj);
extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_801BF308(void* pOut, void* pSrc0, void* pSrc1);
extern "C" void fn_802613E0(void* pObj, f32 value);
extern "C" void fn_801BF32C(void* pOut, void* pSrc, f32 value);
extern "C" void fn_80259164(void* pObj, void* pSrc, void* pDst);
extern "C" void fn_802590E0(void* pObj, f32 value);
extern "C" void __register_global_object(void* pObject, void* pDestructor, void* pTable);
extern "C" void fn_801BEA7C(void* pObject);

/**
 * @brief Prefix of the object whose vptr sits at 0x28
 */
struct Prefix28 {
    u8 pad_00[0x28];
};

/**
 * @brief View of the object with its vptr at 0x28
 */
class VObj28 : public Prefix28 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64(f32 f);
    virtual void vf68(f32 f);
};

/**
 * @brief View of the object at 0x238
 */
class VObj238 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C(void* pArg);
    virtual void vf80(void* pArg);
    virtual void vf84();
    virtual void vf88();
};

/**
 * @brief Prefix of the object whose vptr sits at 0x78
 */
struct Prefix78 {
    u8 pad_00[0x78];
};

/**
 * @brief View of the object with its vptr at 0x78
 */
class VObj5C : public Prefix78 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(void* pArg);
};

/**
 * @brief Copies the object's position into its cached vectors
 *
 * @param pObj Object
 */
extern "C" void fn_80263158(u8* pObj) {
    struct Vec {
        f32 x, y, z;
    } v;

    fn_80258978(&v, pObj);

    f32 z, y, x;
    x = v.x;
    *(f32*)(pObj + 0x17C) = x;
    y = v.y;
    *(f32*)(pObj + 0x180) = y;
    z = v.z;
    *(f32*)(pObj + 0x184) = z;

    *(f32*)(pObj + 0x1C4) = x;
    *(f32*)(pObj + 0x1C8) = y;
    *(f32*)(pObj + 0x1CC) = z;
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263150(u8* pObj) {
    fn_802859B8(*(void**)(pObj + 0x230));
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263148(u8* pObj) {
    fn_80288D88(*(void**)(pObj + 0x230));
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263140(u8* pObj) {
    fn_80288C2C(*(void**)(pObj + 0x230));
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263138(u8* pObj) {
    fn_80288D1C(*(void**)(pObj + 0x230));
}

/**
 * @brief Sets a parameter and initializes the object on first use
 *
 * @param pObj Object
 * @param value Parameter value
 */
extern "C" void fn_802630E8(u8* pObj, u32 value) {
    s32 prev = *(s32*)(pObj + 0x40C);
    *(u32*)(pObj + 0x410) = value;

    if (prev == 0) {
        fn_8025892C(pObj, pObj + 0xDC);
        *(u8*)(pObj + 0x3FF) = 0;
    }

    fn_80288C24(*(void**)(pObj + 0x230));
}

// Declarations for fn_80262EDC
extern "C" void fn_8025967C(void* pObj);
extern "C" void fn_80258CF8(void* pObj, f32 value);
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);
extern "C" f32 PSVECMag(void* pVec);
extern "C" f32 lbl_804A735C[3];
extern char lbl_804A7350[];
extern "C" s8 lbl_804BF7CE;
extern const f32 lbl_804C3660;
extern const f32 lbl_804C3664;
extern const f32 lbl_804BE190;

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262EDC(u8* pThis, f32 value) {
    struct Vec {
        f32 x, y, z;
    } v44, v38, v2C, v20, v14, v08;

    *(f32*)(pThis + 0x118) = value;
    fn_8025967C(pThis);
    ((VObj28*)*(u8**)(pThis + 0x230))->vf0C();
    fn_80258CF8(pThis, value);

    fn_80258978(&v38, pThis);
    fn_801BF1CC(&v44, &v38, pThis + 0x17C);

    f32 mag = PSVECMag(&v44);
    mag *= lbl_804BE190;
    nw4r::ut::Clamp(mag, lbl_804C3660, lbl_804C3664);

    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, pThis + 0x170, value);

    *(f32*)(pThis + 0x164) += v20.x;
    *(f32*)(pThis + 0x168) += v20.y;
    *(f32*)(pThis + 0x16C) += v20.z;

    fn_801BF32C(&v2C, pThis + 0x164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    *(f32*)(pThis + 0x17C) = x;
    y = v08.y;
    *(f32*)(pThis + 0x180) = y;
    z = v08.z;
    *(f32*)(pThis + 0x184) = z;
    *(f32*)(pThis + 0x1C4) = x;
    *(f32*)(pThis + 0x1C8) = y;
    *(f32*)(pThis + 0x1CC) = z;

    if (!lbl_804BF7CE) {
        lbl_804A735C[0] = lbl_804C3664;
        lbl_804A735C[1] = lbl_804C3664;
        lbl_804A735C[2] = lbl_804C3664;

        __register_global_object(lbl_804A735C, (void*)fn_801BEA7C, lbl_804A7350);
        lbl_804BF7CE = 1;
    }

    fn_80259164(pThis, lbl_804A735C, pThis + 0x7C);
    fn_802590E0(pThis, value);
    ((VObj28*)pThis)->vf64(value);
    ((VObj28*)pThis)->vf68(lbl_804C3664);
}

// Declarations for fn_80262D54
extern "C" f32 lbl_804A7374[3];
extern char lbl_804A7368[];
extern "C" s8 lbl_804BF7CF;
extern const f32 lbl_804C3664;

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262D54(u8* pThis, f32 value) {
    struct Vec {
        f32 x, y, z;
    } v2C, v20, v14, v08;

    *(f32*)(pThis + 0x118) = value;
    ((VObj28*)*(u8**)(pThis + 0x230))->vf0C();
    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, pThis + 0x170, value);

    *(f32*)(pThis + 0x164) += v20.x;
    *(f32*)(pThis + 0x168) += v20.y;
    *(f32*)(pThis + 0x16C) += v20.z;

    fn_801BF32C(&v2C, pThis + 0x164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    *(f32*)(pThis + 0x17C) = x;
    y = v08.y;
    *(f32*)(pThis + 0x180) = y;
    z = v08.z;
    *(f32*)(pThis + 0x184) = z;
    *(f32*)(pThis + 0x1C4) = x;
    *(f32*)(pThis + 0x1C8) = y;
    *(f32*)(pThis + 0x1CC) = z;

    if (!lbl_804BF7CF) {
        lbl_804A7374[0] = lbl_804C3664;
        lbl_804A7374[1] = lbl_804C3664;
        lbl_804A7374[2] = lbl_804C3664;

        __register_global_object(lbl_804A7374, (void*)fn_801BEA7C, lbl_804A7368);
        lbl_804BF7CF = 1;
    }

    fn_80259164(pThis, lbl_804A7374, pThis + 0x7C);
    fn_802590E0(pThis, value);
}

// Declarations for fn_80262A98
extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_801BF308(void* pOut, void* pA, void* pB);

class VObj6 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
};

struct Floats12 {
    f32 f[12];
};

/**
 * @brief Updates the scene object
 *
 * @param pThis Object
 */
extern "C" void fn_80262A98(u8* pThis) {
    struct Vec {
        f32 x, y, z;
    } v20, v14, v08;

    fn_80258A74(pThis);

    ((VObj28*)pThis)->vf3C();
    ((VObj28*)pThis)->vf40();

    u8* p258 = *(u8**)(pThis + 0x258);
    *(f32*)(p258 + 0x08) = *(f32*)(pThis + 0x25C);
    *(f32*)(p258 + 0x0C) = *(f32*)(pThis + 0x260);
    *(f32*)(p258 + 0x10) = *(f32*)(pThis + 0x264);
    *(f32*)(p258 + 0x14) = *(f32*)(pThis + 0x268);
    *(f32*)(p258 + 0x18) = *(f32*)(pThis + 0x26C);
    *(f32*)(p258 + 0x1C) = *(f32*)(pThis + 0x270);
    *(f32*)(p258 + 0x20) = *(f32*)(pThis + 0x274);
    *(f32*)(p258 + 0x24) = *(f32*)(pThis + 0x278);
    *(f32*)(p258 + 0x28) = *(f32*)(pThis + 0x27C);
    *(f32*)(p258 + 0x2C) = *(f32*)(pThis + 0x280);
    *(f32*)(p258 + 0x30) = *(f32*)(pThis + 0x284);
    *(f32*)(p258 + 0x34) = *(f32*)(pThis + 0x288);
    ((VObj6*)*(u8**)(pThis + 0x258))->vf18();

    if (*(u8*)(pThis + 0xF4)) {
        if (*(u8*)(pThis + 0x248)) {
            if (*(s32*)(*(u8**)(pThis + 0x64) + 0xC) != *(s32*)(pThis + 0x24C)) {
                ((VObj238*)*(u8**)(pThis + 0x238))->vf10();
                ((VObj238*)*(u8**)(pThis + 0x23C))->vf10();

                *(u8*)(pThis + 0x248) = 0;
                if (*(u8*)(pThis + 0xF4)) {
                    *(u8*)(pThis + 0x248) = 1;

                    switch (*(s32*)(*(u8**)(pThis + 0x64) + 0xC)) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        ((VObj238*)*(u8**)(pThis + 0x238))->vf0C();
                        break;
                    case 5:
                        break;
                    case 6:
                    case 7:
                        ((VObj238*)*(u8**)(pThis + 0x23C))->vf0C();
                        break;
                    }

                    *(s32*)(pThis + 0x24C) = *(s32*)(*(u8**)(pThis + 0x64) + 0xC);
                }
            }
        }

        ((VObj6*)*(u8**)(pThis + 0x258))->vf1C();

        if (*(u8**)(pThis + 0x28C) != NULL) {
            ((VObj238*)*(u8**)(pThis + 0x28C))->vf1C();
        }
        if (*(u8**)(pThis + 0x290) != NULL) {
            ((VObj238*)*(u8**)(pThis + 0x290))->vf1C();
        }

        fn_802587B8(pThis);
    }

    fn_801BF308(&v14, pThis + 0x1C4, pThis + 0x1D0);
    ((VObj238*)*(u8**)(pThis + 0x238))->vf7C(&v14);
    ((VObj238*)*(u8**)(pThis + 0x238))->vf88();

    fn_801BF308(&v08, pThis + 0x1C4, pThis + 0x1D0);
    ((VObj238*)*(u8**)(pThis + 0x23C))->vf7C(&v08);
    ((VObj238*)*(u8**)(pThis + 0x23C))->vf88();

    ((VObj238*)*(u8**)(pThis + 0x240))->vf80(pThis + 0x1DC);
    ((VObj238*)*(u8**)(pThis + 0x240))->vf88();

    fn_80258978(&v20, pThis);
    ((VObj5C*)*(u8**)(pThis + 0x5C))->vf48(&v20);
}

/**
 * @brief Updates the scene object
 *
 * @param pObj Object
 */
extern "C" void fn_802629F0(u8* pObj) {
    struct Vec {
        f32 x, y, z;
    } v1, v0;

    fn_80258A74(pObj);

    ((VObj28*)pObj)->vf40();

    fn_802587B8(pObj);
    fn_801BF308(&v0, pObj + 0x1C4, pObj + 0x1D0);

    ((VObj238*)*(u8**)(pObj + 0x238))->vf7C(&v0);
    ((VObj238*)*(u8**)(pObj + 0x238))->vf88();

    fn_80258978(&v1, pObj);

    ((VObj5C*)*(u8**)(pObj + 0x5C))->vf48(&v1);
}
