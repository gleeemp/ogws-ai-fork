// Behaviour-equivalent tier: loads the scene resource pointers into the object.
#include <types.h>

struct Unk80220994Child; // forward declaration

struct Unk80220994 {
    u8 unk00[0x4];                  // at 0x0
    Unk80220994Child* children[4];  // at 0x4
    void* field_14;                 // at 0x14
    void* field_18[4][18];          // at 0x18
    void* field_138[4][3];          // at 0x138
    void* field_168[4][6];          // at 0x168
    void* field_1C8[4];             // at 0x1C8
    u8 unk1D8[0x208 - 0x1D8];       // at 0x1D8
    void* field_208[5];             // at 0x208
    void* field_21C[4];             // at 0x21C
    void* field_22C[4];             // at 0x22C
    void* field_23C[5];             // at 0x23C
    void* field_250[5];             // at 0x250
    void* field_264[4];             // at 0x264
    void* field_274[4];             // at 0x274
    void* field_284[5];             // at 0x284
    s32 field_298[5];               // at 0x298
    void* field_2AC[4];             // at 0x2AC
    void* field_2BC[4];             // at 0x2BC
    void* field_2CC[5];             // at 0x2CC
};

extern "C" void fn_8021DB78(Unk80220994Child* pChild);
extern "C" void* fn_8024C450(void* pLayout, s32 index);
extern "C" void* fn_8024C474(void* pLayout, s32 index);
extern "C" void* fn_8024C484(void* pLayout, s32 index);
extern "C" void* fn_8024C4A8(void* pLayout, s32 index);
extern "C" void* fn_8024C4B8(void* pLayout, s32 index);
extern "C" void* fn_8024C4DC(void* pLayout, s32 index);
extern "C" void* fn_8024C4EC(void* pLayout, s32 index);
extern "C" void* fn_8024C510(void* pLayout, s32 row, s32 column);
extern "C" void fn_8024C53C(void* pLayout, void** pOut, s32 index);
extern "C" void fn_8024CCA4(void* pLayout);

/**
 * @brief Loads the pointers of the scene resource into the object
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_802210D0(Unk80220994* pObj) {
    for (s32 i = 3; i >= 0; i--) {
        fn_8021DB78(pObj->children[i]);
    }

    fn_8024CCA4(pObj->field_14);

    for (s32 i = 3; i >= 0; i--) {
        void** pGrid = pObj->field_18[i];
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];

        pGrid[0] = fn_8024C510(pObj->field_14, 4, i);
        pGrid[1] = fn_8024C510(pObj->field_14, 0, i);
        pGrid[2] = fn_8024C510(pObj->field_14, 1, i);
        pGrid[3] = fn_8024C510(pObj->field_14, 2, i);
        pGrid[4] = fn_8024C510(pObj->field_14, 3, i);
        pGrid[5] = fn_8024C4EC(pObj->field_14, 0);
        pGrid[6] = fn_8024C4EC(pObj->field_14, 1);
        pGrid[7] = fn_8024C4EC(pObj->field_14, 2);
        pGrid[8] = fn_8024C4EC(pObj->field_14, 3);

        fn_8024C53C(pObj->field_14, t0, 0);
        pGrid[9] = t0[0];
        fn_8024C53C(pObj->field_14, t1, 1);
        pGrid[10] = t1[0];
        fn_8024C53C(pObj->field_14, t2, 2);
        pGrid[11] = t2[0];
        fn_8024C53C(pObj->field_14, t3, 3);
        pGrid[12] = t3[0];

        pGrid[13] = fn_8024C4EC(pObj->field_14, 4);
        pGrid[14] = fn_8024C4EC(pObj->field_14, 5);
        pGrid[15] = fn_8024C4EC(pObj->field_14, 6);
        pGrid[16] = fn_8024C4EC(pObj->field_14, 7);
        pGrid[17] = fn_8024C4EC(pObj->field_14, 8);
    }

    pObj->field_298[0] = (s32)fn_8024C4DC(pObj->field_14, 4);
    pObj->field_298[1] = (s32)fn_8024C4DC(pObj->field_14, 0);
    pObj->field_298[2] = (s32)fn_8024C4DC(pObj->field_14, 1);
    pObj->field_298[3] = (s32)fn_8024C4DC(pObj->field_14, 2);
    pObj->field_298[4] = (s32)fn_8024C4DC(pObj->field_14, 3);

    pObj->field_2AC[0] = fn_8024C4B8(pObj->field_14, 0);
    pObj->field_2AC[1] = fn_8024C4B8(pObj->field_14, 1);
    pObj->field_2AC[2] = fn_8024C4B8(pObj->field_14, 2);
    pObj->field_2AC[3] = fn_8024C4B8(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];
        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_2BC[0] = t0[1];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_2BC[1] = t1[1];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_2BC[2] = t2[1];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_2BC[3] = t3[1];
    }

    pObj->field_2CC[0] = fn_8024C4B8(pObj->field_14, 4);
    pObj->field_2CC[1] = fn_8024C4B8(pObj->field_14, 5);
    pObj->field_2CC[2] = fn_8024C4B8(pObj->field_14, 6);
    pObj->field_2CC[3] = fn_8024C4B8(pObj->field_14, 7);
    pObj->field_2CC[4] = fn_8024C4B8(pObj->field_14, 8);

    pObj->field_208[0] = fn_8024C4A8(pObj->field_14, 4);
    pObj->field_208[1] = fn_8024C4A8(pObj->field_14, 0);
    pObj->field_208[2] = fn_8024C4A8(pObj->field_14, 1);
    pObj->field_208[3] = fn_8024C4A8(pObj->field_14, 2);
    pObj->field_208[4] = fn_8024C4A8(pObj->field_14, 3);

    pObj->field_21C[0] = fn_8024C484(pObj->field_14, 0);
    pObj->field_21C[1] = fn_8024C484(pObj->field_14, 1);
    pObj->field_21C[2] = fn_8024C484(pObj->field_14, 2);
    pObj->field_21C[3] = fn_8024C484(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];
        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_22C[0] = t0[2];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_22C[1] = t1[2];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_22C[2] = t2[2];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_22C[3] = t3[2];
    }

    pObj->field_23C[0] = fn_8024C484(pObj->field_14, 4);
    pObj->field_23C[1] = fn_8024C484(pObj->field_14, 5);
    pObj->field_23C[2] = fn_8024C484(pObj->field_14, 6);
    pObj->field_23C[3] = fn_8024C484(pObj->field_14, 7);
    pObj->field_23C[4] = fn_8024C484(pObj->field_14, 8);

    pObj->field_250[0] = fn_8024C474(pObj->field_14, 4);
    pObj->field_250[1] = fn_8024C474(pObj->field_14, 0);
    pObj->field_250[2] = fn_8024C474(pObj->field_14, 1);
    pObj->field_250[3] = fn_8024C474(pObj->field_14, 2);
    pObj->field_250[4] = fn_8024C474(pObj->field_14, 3);

    pObj->field_264[0] = fn_8024C450(pObj->field_14, 0);
    pObj->field_264[1] = fn_8024C450(pObj->field_14, 1);
    pObj->field_264[2] = fn_8024C450(pObj->field_14, 2);
    pObj->field_264[3] = fn_8024C450(pObj->field_14, 3);

    {
        void* t0[4];
        void* t1[4];
        void* t2[4];
        void* t3[4];
        fn_8024C53C(pObj->field_14, t0, 0);
        pObj->field_274[0] = t0[3];
        fn_8024C53C(pObj->field_14, t1, 1);
        pObj->field_274[1] = t1[3];
        fn_8024C53C(pObj->field_14, t2, 2);
        pObj->field_274[2] = t2[3];
        fn_8024C53C(pObj->field_14, t3, 3);
        pObj->field_274[3] = t3[3];
    }

    pObj->field_284[0] = fn_8024C450(pObj->field_14, 4);
    pObj->field_284[1] = fn_8024C450(pObj->field_14, 5);
    pObj->field_284[2] = fn_8024C450(pObj->field_14, 6);
    pObj->field_284[3] = fn_8024C450(pObj->field_14, 7);
    pObj->field_284[4] = fn_8024C450(pObj->field_14, 8);
}
