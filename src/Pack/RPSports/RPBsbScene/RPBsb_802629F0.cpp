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
    virtual void vf80();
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

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263138(u8* pObj) {
    fn_80288D1C(*(void**)(pObj + 0x230));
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
extern "C" void fn_80263148(u8* pObj) {
    fn_80288D88(*(void**)(pObj + 0x230));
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
