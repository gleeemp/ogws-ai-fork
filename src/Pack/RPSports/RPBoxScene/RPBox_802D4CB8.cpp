#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>

/**
 * @brief Object whose position at 0x8 is added to the holder's vector
 *
 * fn_802D5268 is slot 0x1C of the vtable at lbl_803C8F30, which the constructor
 * at 0x802D6DEC stores at 0x5C of the objects it allocates (size 0x60), so the
 * vtable pointer sits after the members.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk802D5268Obj {
    char unk00[0x8];       // at 0x0
    nw4r::math::VEC3 mPos; // at 0x8
};

/**
 * @brief Object holding the vector position added at 0x1C
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk802D5268Holder {
    char unk00[0x1C];        // at 0x0
    nw4r::math::VEC3* mpVec; // at 0x1C
};

// Extern Functions
extern "C" void* fn_801BB57C(void* pObj, u32 size);
extern "C" void fn_802FE3A0(void* pObj, s32 flag, s32 arg, void* a, void* b,
                            void* c, void* d);

// Extern Data
extern f32 lbl_804C4E10;
extern u32 lbl_803C904C[];
extern u32 lbl_803C9040[];
extern u32 lbl_803C90A0[];
extern u32 lbl_803C8ED4[];
extern u32 lbl_803C8E38[];
extern u32 lbl_803C8EB0[];
extern u32 lbl_803C8EBC[];
extern u32 lbl_803C8EC8[];

/**
 * @brief Object constructed by fn_802D4E64
 */
struct Unk802D4E64 {
    u32 unk00;               // at 0x00
    s32 unk04;               // at 0x04
    s32 unk08;               // at 0x08
    s32 unk0C;               // at 0x0C
    s32 unk10;               // at 0x10
    f32 unk14;               // at 0x14
    f32 unk18;               // at 0x18
    s32 unk1C;               // at 0x1C
    u32 unk20;               // at 0x20
    s32 unk24;               // at 0x24
    s32 unk28;               // at 0x28
    s32 unk2C;               // at 0x2C
    s32 unk30;               // at 0x30
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
    s32 unk3C;               // at 0x3C
    u32 unk40;               // at 0x40
    u8 pad44[0xF8 - 0x44];    // at 0x44
    u32 unkF8;               // at 0xF8
    u8 padFC[0x140 - 0xFC];   // at 0xFC
    s32 unk140;              // at 0x140
    u32 unk144;              // at 0x144
    u32 unk148;              // at 0x148
    u8 pad14C[0x2B0 - 0x14C]; // at 0x14C
    s32 unk2B0;              // at 0x2B0
    s32 unk2B4;              // at 0x2B4
    s32 unk2B8;              // at 0x2B8
    s32 unk2BC;              // at 0x2BC
    f32 unk2C0;              // at 0x2C0
    f32 unk2C4;              // at 0x2C4
    s32 unk2C8;              // at 0x2C8
    u32 unk2CC;              // at 0x2CC
    u8 pad2D0[0x4D4 - 0x2D0]; // at 0x2D0
    s32 unk4D4;              // at 0x4D4
    s32 unk4D8;              // at 0x4D8
    s32 unk4DC;              // at 0x4DC
    s32 unk4E0;              // at 0x4E0
    f32 unk4E4;              // at 0x4E4
    f32 unk4E8;              // at 0x4E8
    s32 unk4EC;              // at 0x4EC
    u32 unk4F0;              // at 0x4F0
    s32 unk4F4;              // at 0x4F4
    s32 unk4F8;              // at 0x4F8
    s32 unk4FC;              // at 0x4FC
    s32 unk500;              // at 0x500
    f32 unk504;              // at 0x504
    f32 unk508;              // at 0x508
    s32 unk50C;              // at 0x50C
    u32 unk510;              // at 0x510
    s32 unk514;              // at 0x514
    s32 unk518;              // at 0x518
    s32 unk51C;              // at 0x51C
    s32 unk520;              // at 0x520
    f32 unk524;              // at 0x524
    f32 unk528;              // at 0x528
    s32 unk52C;              // at 0x52C
    u32 unk530;              // at 0x530
    u8 pad534[0x538 - 0x534]; // at 0x534
    s32 unk538;              // at 0x538
    s32 unk53C;              // at 0x53C
    u8 pad540[0x5D8 - 0x540]; // at 0x540
    u32 unk5D8;              // at 0x5D8
    u8 pad5DC[0x674 - 0x5DC]; // at 0x5DC
    u32 unk674;              // at 0x674
    u8 pad678[0x684 - 0x678]; // at 0x678
    void* unk684;            // at 0x684
    void* unk688;            // at 0x688
};

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pUnused Unused
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_802D5268(Unk802D5268Obj* pObj, void*,
                            Unk802D5268Holder* pHolder) {
    nw4r::math::VEC3 v;

    nw4r::math::VEC3Add(&v, &pObj->mPos, pHolder->mpVec);
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5228(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5168(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5128(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5068(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5028(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" Unk802D4E64* fn_802D4E64(Unk802D4E64* pObj, u32 arg1, s32 arg2) {
    pObj->unk00 = arg1;
    pObj->unk20 = (u32)lbl_803C904C;
    pObj->unk08 = -1;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk04 = -1;
    pObj->unk18 = 0.0f;
    pObj->unk14 = 0.0f;
    pObj->unk1C = 0;
    pObj->unk40 = (u32)lbl_803C9040;
    pObj->unk28 = -1;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk24 = -1;
    pObj->unk38 = 0.0f;
    pObj->unk34 = 0.0f;
    pObj->unk3C = 0;
    pObj->unkF8 = (u32)lbl_803C90A0;
    pObj->unk140 = 0;
    pObj->unk144 = (u32)lbl_803C8E38;
    pObj->unk148 = arg2;
    pObj->unk2CC = (u32)lbl_803C8ED4;
    pObj->unk2B4 = -1;
    pObj->unk2BC = -1;
    pObj->unk2B8 = -1;
    pObj->unk2B0 = -1;
    pObj->unk2C4 = 0.0f;
    pObj->unk2C0 = 0.0f;
    pObj->unk2C8 = 0;
    fn_802FE3A0((u8*)pObj + 0x2D0, arg2 != 0, arg2, lbl_803C8ED4,
                lbl_803C8E38, lbl_803C9040, lbl_803C904C);
    pObj->unk4D8 = -1;
    pObj->unk4F0 = (u32)lbl_803C8EC8;
    pObj->unk4E0 = -1;
    pObj->unk4DC = -1;
    pObj->unk4D4 = -1;
    pObj->unk4E8 = 0.0f;
    pObj->unk4E4 = 0.0f;
    pObj->unk4EC = 0;
    pObj->unk510 = (u32)lbl_803C8EBC;
    pObj->unk4F8 = -1;
    pObj->unk500 = -1;
    pObj->unk4FC = -1;
    pObj->unk4F4 = -1;
    pObj->unk508 = 0.0f;
    pObj->unk504 = 0.0f;
    pObj->unk50C = 0;
    pObj->unk530 = (u32)lbl_803C8EB0;
    pObj->unk518 = -1;
    pObj->unk520 = -1;
    pObj->unk51C = -1;
    pObj->unk514 = -1;
    pObj->unk528 = 0.0f;
    pObj->unk524 = 0.0f;
    pObj->unk52C = 0;
    pObj->unk538 = 0;
    pObj->unk53C = 0;
    pObj->unk5D8 = (u32)lbl_803C90A0;
    pObj->unk674 = (u32)lbl_803C90A0;

    void* p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->unk684 = p;

    p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->unk688 = p;

    return pObj;
}

// Extern Functions

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D4E24(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

// Extern Functions
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB);
extern "C" void* fn_80300010(void* pObj);
extern "C" void* fn_802FFF90(void* pObj);

/**
 * @brief Element at 0x154 of Unk802CF94C, built on the collision-shape base
 *
 * TODO(fork): placeholder view; RPBox_802CF94C.h declares the same object as
 * Unk802D3758Sub without its base class.
 */
class Unk802D3758SubInit : public Unk803C9080 {
public:
    Unk802D3758SubInit(Unk802CF94C* pOwner) : mpOwner(pOwner) {}

    virtual void unk0C(); // at 0xC

    Unk802CF94C* mpOwner; // at 0x60
    f32 mUnk64;           // at 0x64
};

/**
 * @brief Creates the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802D4CB8(Unk802CF94C* pObj) {
    pObj->mpUnk140 = new RPBoxBallBody;
    pObj->mpUnk140->unk0C();

    Unk802D3758SubInit* pSub = new Unk802D3758SubInit(pObj);
    pObj->mpUnk154 = (Unk802D3758Sub*)pSub;
    pSub->unk0C();

    void* p = ::operator new(0x3C);
    if (p != NULL) {
        p = fn_80300010(p);
    }
    pObj->mpUnk538 = (Unk802CF94CPosed*)p;
    pObj->mpUnk538->vf01();

    if (pObj->mpUnk0->mUnk14 == 2) {
        p = ::operator new(0x3C);
        if (p != NULL) {
            p = fn_802FFF90(p);
        }
        pObj->mpUnk53C = (Unk802CF94CPosed*)p;
        pObj->mpUnk53C->vf01();
    }

    p = ::operator new(0x64);
    if (p != NULL) {
        p = fn_802FD228((RPBoxBallUnk64*)p, pObj->mpUnk140,
                        pObj->mpUnk0->mpE4->mpBody);
    }
    pObj->mpUnk150 = (RPBoxBallUnk64*)p;
}
