// Behaviour-equivalent tier: links a position source into a sound object.
#include <types.h>

/**
 * @brief Unknown sub-object operated on by this unit
 */
struct Unk80220994Child {
    u8 pad_00[0x34]; // at 0x0
    s32 field_34;    // at 0x34
};

/**
 * @brief Unknown object operated on by this unit
 */
struct Unk80220994 {
    u8 unk00[0x4];                 // at 0x0
    Unk80220994Child* children[4];  // at 0x4
    void* field_14;                // at 0x14
    void* field_18[4][18];          // at 0x18
    void* field_138[4][3];          // at 0x138
    void* field_168[4][6];          // at 0x168
};

extern "C" void fn_8021BC9C(void* pObj, void* pArg);

/**
 * @brief Stores a source index in a child and links that source into it
 *
 * @param pObj Object owning the children and the source table
 * @param index Child index
 * @param index2 Source index
 */
extern "C" void fn_80220BB0(Unk80220994* pObj, s32 index, s32 index2) {
    Unk80220994Child* pChild = pObj->children[index];

    pChild->field_34 = index2;
    fn_8021BC9C(pChild, pObj->field_168[index][index2]);
}
