#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <nw4r/lyt.h>

/**
 * @brief Cursor screen object, the fields fn_801F9BA0 reads and writes
 */
struct Unk801FA014Obj {
    u8 pad_00[0x6C];                  // at 0x0
    RPSysLytAnmObj* mpAnims[4];       // at 0x6C
    u8 pad_7C[0x98 - 0x7C];           // at 0x7C
    void* mpUnk98;                    // at 0x98
    Unk801CBB00* mpUnk9C[7];          // at 0x9C
    u8 pad_B8[0x5AC - 0xB8];          // at 0xB8
    RPSysLytResAccessor* mpAccessor;  // at 0x5AC
};

/**
 * @brief Cursor pane and animation names
 */
struct Unk803C2E68 {
    const char* mItemPaneNames[7][3]; // at 0x0
    const char* mMenuAnmNames[3][3];  // at 0x54
    const char* mCursorAnmNames[4];   // at 0x78
};

extern "C" const Unk803C2E68 lbl_803C2E68;

extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" void fn_801CB51C(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB524(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB57C(Unk801CBB00* pObj, s32 index,
                            RPSysLytAnmObj* pAnm);

/**
 * @brief Creates the cursor items and their animation objects
 *
 * @param pObj Cursor object
 * @param pLayout Layout the cursor belongs to
 * @param frame First frame of the cursor animation (unused)
 * @param pAnm Cursor animation (unused)
 */
extern "C" void fn_801F9BA0(Unk801FA014Obj* pObj, RPSysLayout* pLayout,
                            s16 frame, RPSysLytAnmObj* pAnm) {
    void* p;

    (void)frame;
    (void)pAnm;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->mpUnk98 = p;

    for (s32 i = 0; i < 7; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->mpUnk9C[i] = (Unk801CBB00*)p;

        if (i < 5) {
            fn_801CB57C(pObj->mpUnk9C[i], 2,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              lbl_803C2E68.mMenuAnmNames[0][0]));
            fn_801CB57C(pObj->mpUnk9C[i], 1,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              lbl_803C2E68.mMenuAnmNames[0][1]));
            fn_801CB57C(pObj->mpUnk9C[i], 3,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              lbl_803C2E68.mMenuAnmNames[0][2]));

            fn_801CB524(pObj->mpUnk9C[i], 1, 2);
            fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

            pObj->mpUnk9C[i]->mUnkB6 = 1;
        } else if (i < 7) {
            if (i == 5) {
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[1][0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[1][1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[1][2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
                pObj->mpUnk9C[i]->mUnkB6 = 1;
            } else {
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[2][0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[2][1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          lbl_803C2E68.mMenuAnmNames[2][2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mpAnims[i] = pLayout->createAnmObj(
            NULL, pObj->mpAccessor, lbl_803C2E68.mCursorAnmNames[i]);
    }
}
