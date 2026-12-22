// Behaviour-equivalent tier: resets the batting scene's sub-objects. It
// resets the avatar bodies in two rows of nine, the two pairs of score
// objects, the scene's layout and sound objects, then the three
// fixed-function objects at the end.
#include <types.h>

#include <revolution/GX/GXTypes.h>

extern "C" void fn_80272908(void* pObj);
extern "C" void fn_80265498(void* pObj);
extern "C" void fn_80289FCC(void* pObj);
extern "C" void fn_8028A21C(void* pObj);

/**
 * @brief Object with a virtual table at the start
 */
struct UnkA {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
};

/**
 * @brief Object whose virtual table sits at 0x28
 */
struct UnkBBase {
    u8 pad_00[0x28]; // at 0x0
};

struct UnkB : UnkBBase {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C
};

/**
 * @brief Object handled by this unit
 */
struct Unk802519F4 {
    u8 pad_000[0x128];  // at 0x0
    void* mp128;        // at 0x128
    u8 pad_12C[0x14C];  // at 0x12C
    void* mp278;        // at 0x278
    void* mp27C;        // at 0x27C
    void* mp280;        // at 0x280
    void* mp284;        // at 0x284
    void* mp288;        // at 0x288
    void* mp28C;        // at 0x28C
    void* mp290;        // at 0x290
    void* mp294;        // at 0x294
    void* mp298[2];     // at 0x298
    void* mp2A0;        // at 0x2A0
    void* mp2A4;        // at 0x2A4
    void* mp2A8;        // at 0x2A8
    void* mp2AC;        // at 0x2AC
    void* mp2B0;        // at 0x2B0
    void* mp2B4;        // at 0x2B4
    void* mp2B8;        // at 0x2B8
    void* mp2BC;        // at 0x2BC
};

/**
 * @brief Calls VF_2C on each of the nine objects of one row, stepping by stride
 *
 * @param pFirst First object of the row
 * @param stride Byte distance from one object to the next
 */
static inline void ResetRow(void* pFirst, u32 stride) {
    UnkB* pB = (UnkB*)pFirst;

    for (int j = 0; j < 9; j++) {
        pB->VF_2C();
        pB = (UnkB*)((u8*)pB + stride);
    }
}

/**
 * @brief Resets the objects handled by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_802519F4(Unk802519F4* pObj) {
    fn_80272908(pObj);

    ((UnkA*)pObj->mp128)->VF_14();

    ResetRow(pObj->mp2A0, 0x4F0);
    ResetRow(pObj->mp2A4, 0x4F0);

    ((UnkB*)pObj->mp298[0])->VF_2C();
    ((UnkB*)pObj->mp298[1])->VF_2C();

    ((UnkA*)pObj->mp280)->VF_14();
    ((UnkA*)pObj->mp284)->VF_14();
    ((UnkA*)pObj->mp27C)->VF_14();
    ((UnkA*)pObj->mp290)->VF_14();
    ((UnkA*)pObj->mp288)->VF_14();
    ((UnkA*)pObj->mp28C)->VF_14();
    ((UnkA*)pObj->mp294)->VF_14();
    ((UnkA*)pObj->mp2BC)->VF_14();

    ResetRow(pObj->mp2A8, 0x414);
    ResetRow(pObj->mp2AC, 0x414);

    fn_80265498(pObj->mp2B0);
    fn_80289FCC(pObj->mp2B4);
    fn_8028A21C(pObj->mp2B8);
}
