// Behaviour-equivalent tier: links a position source into a sound object.
#include <Pack/RPAudio/RPTnsSndObject.h>

/**
 * @brief Unknown object operated on by this unit
 */
struct Unk80220994 {
    u8 unk00[0x4];                      // at 0x0
    RPTnsSndObject* children[4];        // at 0x4
    void* field_14;                    // at 0x14
    void* field_18[4][18];              // at 0x18
    RPTnsSndPosSource* field_138[4][3]; // at 0x138
};

extern "C" void fn_8021BCB4(RPTnsSndObject* pObj, RPTnsSndPosSource* pNode);

/**
 * @brief Stores a source index in a child and links that source into it
 *
 * @param pObj Object owning the children and the source table
 * @param index Child index
 * @param index2 Source index
 */
extern "C" void fn_80220BDC(Unk80220994* pObj, s32 index, s32 index2) {
    RPTnsSndObject* pChild = pObj->children[index];

    pChild->mUnk30 = index2;
    fn_8021BCB4(pChild, pObj->field_138[index][index2]);
}
