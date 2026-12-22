#include <Pack/types_pack.h>

extern "C" void* fn_802FE3A0(void* pSub, s32 flag, s32 arg2, void* p6, void* p7, void* p8, void* p9);
extern "C" void* fn_801BB57C(void* p, s32 size);

extern u32 lbl_803C904C[];
extern u32 lbl_803C9040[];
extern u32 lbl_803C90A0[];
extern u32 lbl_803C8E38[];
extern u32 lbl_803C8ED4[];
extern u32 lbl_803C8EC8[];
extern u32 lbl_803C8EBC[];
extern u32 lbl_803C8EB0[];
extern const f32 lbl_804C4E10;

/**
 * @brief Object constructed by fn_802D4E64: a header of vtable and timer pairs, a sub-object at 0x2D0
 *        and two heap blocks at 0x684 and 0x688
 *
 * fabricated: the class has no symbol; only the fields this constructor writes are named.
 */
struct Unk802D4E64 {
    u32 mVtbl00;             // at 0x00
    s32 mTimer04;            // at 0x04
    s32 mTimer08;            // at 0x08
    s32 mTimer0C;            // at 0x0C
    s32 mTimer10;            // at 0x10
    f32 mF14;                // at 0x14
    f32 mF18;                // at 0x18
    s32 mI1C;                // at 0x1C
    u32 mVtbl20;             // at 0x20
    s32 mTimer24;            // at 0x24
    s32 mTimer28;            // at 0x28
    s32 mTimer2C;            // at 0x2C
    s32 mTimer30;            // at 0x30
    f32 mF34;                // at 0x34
    f32 mF38;                // at 0x38
    s32 mI3C;                // at 0x3C
    u32 mVtbl40;             // at 0x40
    u8 pad44[0xF8 - 0x44];   // at 0x44
    u32 mVtblF8;             // at 0xF8
    u8 padFC[0x140 - 0xFC];  // at 0xFC
    s32 mI140;               // at 0x140
    u32 mVtbl144;            // at 0x144
    u32 mArg148;             // at 0x148
    u8 pad14C[0x2B0 - 0x14C]; // at 0x14C
    s32 mTimer2B0;           // at 0x2B0
    s32 mTimer2B4;           // at 0x2B4
    s32 mTimer2B8;           // at 0x2B8
    s32 mTimer2BC;           // at 0x2BC
    f32 mF2C0;               // at 0x2C0
    f32 mF2C4;               // at 0x2C4
    s32 mI2C8;               // at 0x2C8
    u32 mVtbl2CC;            // at 0x2CC
    u8 pad2D0[0x4D4 - 0x2D0]; // at 0x2D0
    s32 mTimer4D4;           // at 0x4D4
    s32 mTimer4D8;           // at 0x4D8
    s32 mTimer4DC;           // at 0x4DC
    s32 mTimer4E0;           // at 0x4E0
    f32 mF4E4;               // at 0x4E4
    f32 mF4E8;               // at 0x4E8
    s32 mI4EC;               // at 0x4EC
    u32 mVtbl4F0;            // at 0x4F0
    s32 mTimer4F4;           // at 0x4F4
    s32 mTimer4F8;           // at 0x4F8
    s32 mTimer4FC;           // at 0x4FC
    s32 mTimer500;           // at 0x500
    f32 mF504;               // at 0x504
    f32 mF508;               // at 0x508
    s32 mI50C;               // at 0x50C
    u32 mVtbl510;            // at 0x510
    s32 mTimer514;           // at 0x514
    s32 mTimer518;           // at 0x518
    s32 mTimer51C;           // at 0x51C
    s32 mTimer520;           // at 0x520
    f32 mF524;               // at 0x524
    f32 mF528;               // at 0x528
    s32 mI52C;               // at 0x52C
    u32 mVtbl530;            // at 0x530
    u8 pad534[0x538 - 0x534]; // at 0x534
    s32 mI538;               // at 0x538
    s32 mI53C;               // at 0x53C
    u8 pad540[0x5D8 - 0x540]; // at 0x540
    u32 mVtbl5D8;            // at 0x5D8
    u8 pad5DC[0x674 - 0x5DC]; // at 0x5DC
    u32 mVtbl674;            // at 0x674
    u8 pad678[0x684 - 0x678]; // at 0x678
    void* mpBlock684;        // at 0x684
    void* mpBlock688;        // at 0x688
};

/**
 * @brief Constructs the object at pObj: fills the header, calls the sub-object initialiser at 0x2D0 with the
 *        flag as a boolean, then allocates two 0x14-byte blocks and initialises each one
 *
 * @param pObj Object to construct
 * @param arg1 Vtable word stored at 0x00
 * @param arg2 Flag, also stored at 0x148
 * @return Object
 */
extern "C" Unk802D4E64* fn_802D4E64(Unk802D4E64* pObj, u32 arg1, s32 arg2) {
    pObj->mVtbl00 = arg1;
    pObj->mVtbl20 = (u32)lbl_803C904C;
    pObj->mTimer08 = -1;
    pObj->mTimer10 = -1;
    pObj->mTimer0C = -1;
    pObj->mTimer04 = -1;
    pObj->mF18 = lbl_804C4E10;
    pObj->mF14 = lbl_804C4E10;
    pObj->mI1C = 0;
    pObj->mVtbl40 = (u32)lbl_803C9040;
    pObj->mTimer28 = -1;
    pObj->mTimer30 = -1;
    pObj->mTimer2C = -1;
    pObj->mTimer24 = -1;
    pObj->mF38 = lbl_804C4E10;
    pObj->mF34 = lbl_804C4E10;
    pObj->mI3C = 0;
    pObj->mVtblF8 = (u32)lbl_803C90A0;
    pObj->mI140 = 0;
    pObj->mVtbl144 = (u32)lbl_803C8E38;
    pObj->mArg148 = arg2;
    pObj->mVtbl2CC = (u32)lbl_803C8ED4;
    pObj->mTimer2B4 = -1;
    pObj->mTimer2BC = -1;
    pObj->mTimer2B8 = -1;
    pObj->mTimer2B0 = -1;
    pObj->mF2C4 = lbl_804C4E10;
    pObj->mF2C0 = lbl_804C4E10;
    pObj->mI2C8 = 0;
    fn_802FE3A0((u8*)pObj + 0x2D0, arg2 != 0, arg2, lbl_803C8ED4, lbl_803C8E38, lbl_803C9040, lbl_803C904C);
    pObj->mTimer4D8 = -1;
    pObj->mVtbl4F0 = (u32)lbl_803C8EC8;
    pObj->mTimer4E0 = -1;
    pObj->mTimer4DC = -1;
    pObj->mTimer4D4 = -1;
    pObj->mF4E8 = lbl_804C4E10;
    pObj->mF4E4 = lbl_804C4E10;
    pObj->mI4EC = 0;
    pObj->mVtbl510 = (u32)lbl_803C8EBC;
    pObj->mTimer4F8 = -1;
    pObj->mTimer500 = -1;
    pObj->mTimer4FC = -1;
    pObj->mTimer4F4 = -1;
    pObj->mF508 = lbl_804C4E10;
    pObj->mF504 = lbl_804C4E10;
    pObj->mI50C = 0;
    pObj->mVtbl530 = (u32)lbl_803C8EB0;
    pObj->mTimer518 = -1;
    pObj->mTimer520 = -1;
    pObj->mTimer51C = -1;
    pObj->mTimer514 = -1;
    pObj->mF528 = lbl_804C4E10;
    pObj->mF524 = lbl_804C4E10;
    pObj->mI52C = 0;
    pObj->mI538 = 0;
    pObj->mI53C = 0;
    pObj->mVtbl5D8 = (u32)lbl_803C90A0;
    pObj->mVtbl674 = (u32)lbl_803C90A0;

    void* p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->mpBlock684 = p;

    p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->mpBlock688 = p;

    return pObj;
}
