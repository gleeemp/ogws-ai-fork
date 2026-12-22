// Behaviour-equivalent tier: fills the object's layout, panes and animation objects from a
// descriptor, then clears the animation slots and the trailing state words.
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon.h>

/**
 * @brief Object operated on by this unit, as far as this function sees it
 */
struct Unk801F14F0 {
    u32 field_0x0;               // offset 0x0
    RPSysLayout* pLayout;        // offset 0x4
    nw4r::lyt::Pane* pPane;      // offset 0x8
    RPSysLytBounding* pBounding; // offset 0xC
    u32 field_0x10;              // offset 0x10
    u32 field_0x14;              // offset 0x14
    u32 field_0x18;              // offset 0x18
    u32 field_0x1C;              // offset 0x1C
    u32 field_0x20;              // offset 0x20
    u32 field_0x24;              // offset 0x24
    RPSysLytAnmObj* anmObjs[3];  // offset 0x28
    s32 state;                   // offset 0x34
    u32 flags;                   // offset 0x38
    u32 field_0x3C;              // offset 0x3C
    void* pSub40;                // offset 0x40
};

/**
 * @brief Descriptor read by fn_801F17D4
 *
 * The fields are named by their offset; the types come from the calls they are passed to.
 */
struct Unk801F17D4Desc {
    u32 field_0x0;                  // at 0x0
    RPSysLayout* pLayout;           // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;          // at 0xC
    const char* pBoundingName;      // at 0x10
    const char* pAnmName0;          // at 0x14
    const char* pAnmName1;          // at 0x18
    const char* pAnmName2;          // at 0x1C
};

/**
 * @brief Sets up the layout, panes and animation objects of the object
 *
 * @param pObj Object
 * @param pDesc Descriptor
 * @return Object
 */
extern "C" Unk801F14F0* fn_801F17D4(Unk801F14F0* pObj,
                                     Unk801F17D4Desc* pDesc) {
    pObj->field_0x0 = pDesc->field_0x0;
    pObj->pLayout = pDesc->pLayout;
    pObj->pPane = pObj->pLayout->findPane(pDesc->pPaneName);
    pObj->pBounding = RPSysLayout::castToBounding(
        pObj->pLayout->findPane(pDesc->pBoundingName));

    pObj->anmObjs[0] =
        pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName0);
    if (pDesc->pAnmName1 == NULL) {
        pObj->field_0x3C = 1;
        pObj->anmObjs[1] =
            pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName0);
    } else {
        pObj->field_0x3C = 0;
        pObj->anmObjs[1] =
            pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName1);
    }
    pObj->anmObjs[2] =
        pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName2);

    for (s32 i = 3; i >= 0; i--) {
        u32* pWord = (u32*)((u8*)pObj + 0x10 + i * 4);
        *pWord = 0;
    }

    pObj->field_0x20 = 0;
    pObj->field_0x24 = 0;
    pObj->pSub40 = NULL;
    return pObj;
}
