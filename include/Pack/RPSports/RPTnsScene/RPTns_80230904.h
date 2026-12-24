#ifndef RP_SPORTS_TNS_80230904_H
#define RP_SPORTS_TNS_80230904_H
#include <revolution/GX.h>
#include <Pack/types_pack.h>

struct Unk8022F1EC;
class Unk803C4564;

/**
 * @brief Flat view of the state object, as RPTns_8022F1EC and RPTns_80230F74
 * pass it
 *
 * TODO(fork): placeholder name and layout; this unit now takes the real class,
 * Unk803C45E0 (RPTns_8022F1EC.h), and the neighbouring units still read the
 * same object through this view.
 */
struct Unk8022F1EC {
    u8 pad_00[0x4];
    s32 field_04;  // at 0x4
    s32 field_08;  // at 0x8
    s32 field_0C;  // at 0xC
    f32 field_10;  // at 0x10
    f32 field_14;  // at 0x14
    f32 field_18;  // at 0x18
    //! Colour of the marker, lerped between the two file colours
    GXColor mColor; // at 0x1C
    f32 field_20;  // at 0x20
    s32 field_24;  // at 0x24
    f32 field_28;  // at 0x28
    TRPSndObject<4, 4>* field_2C; // at 0x2C
    Unk803C4564* field_30; // at 0x30
    void* field_34; // at 0x34
    void* field_38; // at 0x38
    s32 field_3C;   // at 0x3C
    s32 field_40;   // at 0x40
    s32 field_44;   // at 0x44
    s32 field_48;   // at 0x48
    s32 field_4C;   // at 0x4C
    f32 field_50;   // at 0x50
    s32 field_54;   // at 0x54
};

/**
 * @brief The sound entry the handlers take, as RPTns_8022F1EC and
 * RPTns_80230F74 see it
 *
 * TODO(fork): placeholder name and layout; the entry is RPTnsSndEntry
 * (RPAudio/RPTnsSndObject.h), whose sound object sits at 0x1DC and whose state
 * word sits at 0x1C4 as well.
 */
struct Unk80230904Arg {
    u8 pad_00[0x8];              // at 0x0
    nw4r::math::VEC3 mVec08;     // at 0x8
    u8 pad_14[0x1B4 - 0x14];     // at 0x14
    TRPSndObject<4, 4>* mpSound;    // at 0x1B4
    u8 pad_1B8[0x1C4 - 0x1B8];   // at 0x1B8
    s32 field_1C4;               // at 0x1C4
    u8 pad_1C8[0x14];            // at 0x1C8
    void* field_1DC;             // at 0x1DC
    u8 pad_1E0[0x4];             // at 0x1E0
    u32 field_1E4;               // at 0x1E4
    u32 field_1E8;               // at 0x1E8
};

struct Unk802314A4Actor {
    char unk00[0x8];
    f32 mUnk08; // at 0x8
    char unk0C[0x10 - 0xC];
    f32 mUnk10; // at 0x10
    char unk14[0x1B8 - 0x14];
    f32 mVelX;  // at 0x1B8
    f32 mVelY;  // at 0x1BC
    f32 mVelZ;  // at 0x1C0
    s32 mState; // at 0x1C4
    char unk1C8[0x1CC - 0x1C8];
    s32 mUnk1CC; // at 0x1CC
};

static Unk802314A4Actor* NextActor802314A4(Unk8022A750Obj* pObj) {
    Unk8022A750Node* pNode;
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }

    pList->mpPrev = pNode;
    pList->mpNext = pNode->mpNext;
    return (Unk802314A4Actor*)*pNode->ppUnk0;
}

#endif
