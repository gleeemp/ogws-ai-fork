// Behaviour-equivalent tier: creates the advice layout and its four animation objects.
// The layout is created first, then each animation object is created from a snapshot of
// the four name pointers in the table, taken before the first animation object is made.
#include <types.h>

extern "C" {

extern u8 lbl_80387510[];
extern u32 lbl_80387500[4];

void fn_801C4034(void* arg, const char* pName, void* pValue);
void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pHeap, void* pAccessor,
                                                                  const char* pName);
void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pLayout, void* pHeap,
                                                                       void* pAccessor,
                                                                       const char* pName);

/**
 * @brief Advice layout object
 */
typedef struct Unk801EB2C0 {
    u8 pad_00[0x4];    // at 0x0
    void* mpAccessor;  // at 0x4
    u8 pad_08[0x8];    // at 0x8
    void* mpLayout;    // at 0x10
    void* mpAnmObj[4]; // at 0x14
} Unk801EB2C0;

/**
 * @brief Creates the layout and the animation objects of the advice screen
 *
 * @param pObj Advice layout object
 * @param arg Owning object
 */
void fn_801EB2C0(Unk801EB2C0* pObj, void* arg) {
    u32 names[4];
    u32* pSrc;
    s32 i;

    fn_801C4034(arg, (const char*)(lbl_80387510 + 0xD2), pObj->mpAccessor);

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pObj->mpAccessor, (const char*)(lbl_80387510 + 0xE1));

    pSrc = lbl_80387500;
    for (i = 0; i < 4; i++) {
        names[i] = pSrc[i];
    }

    for (i = 0; i < 4; i++) {
        pObj->mpAnmObj[i] = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->mpLayout, NULL, pObj->mpAccessor, (const char*)names[i]);
    }
}

}
