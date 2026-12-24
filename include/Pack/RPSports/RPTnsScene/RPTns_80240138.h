#ifndef RP_TNS_SCENE_80240138_H
#define RP_TNS_SCENE_80240138_H
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis scene actor that watches the ball, vtable lbl_803C4B78
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * scene allocates 0xB8 bytes for it and keeps it at 0x5C.
 */
class Unk803C4B78 : public Unk803C42A8 {
public:
    Unk803C4B78();
    virtual ~Unk803C4B78(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C

public:
    u8* mpUnk60;                 // at 0x60
    nw4r::math::MTX33 mBasis;     // at 0x64
    f32 mUnk88;                  // at 0x88
    f32 mUnk8C;                  // at 0x8C
    nw4r::math::VEC2 mVec90;      // at 0x90
    nw4r::math::VEC3 mUnk98;      // at 0x98
    nw4r::math::VEC3 mUnkA4;      // at 0xA4
    f32 mUnkB0;                  // at 0xB0
    BOOL mUnkB4;                 // at 0xB4
};

struct Unk80241C34;
struct Unk8024169C_List;
struct Unk80242600_Holder;

// Builds one entry of the holder's array (this unit's body).
extern "C" Unk80241C34* fn_80241C34(Unk80241C34* pObj);

// Builds a node list of the given node count (this unit's body).
extern "C" Unk8024169C_List* fn_8024169C(Unk8024169C_List* pObj, s32 numNodes);

// Resets both node lists of the holder and refills the second one (this unit).
extern "C" void fn_802415A0(Unk80242600_Holder* pObject);

/**
 * @brief Holder of the four entries and the two node lists, vtable lbl_803C4BE0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * scene's constructor fn_80241478 allocates 0x14 bytes for it and keeps it at
 * 0x8 of its object.
 */
class Unk80241478_Holder : public RP_DEBUG_STUB_2 {
public:
    Unk80241478_Holder();

    virtual ~Unk80241478_Holder(); // at 0x8

public:
    void** mpObjects;            // at 0x4
    s32 mNumObject;              // at 0x8
    Unk8024169C_List* mpList[2]; // at 0xC
};

/**
 * @brief Builds the four entries and the two node lists
 *
 * Defined here rather than beside the class: retail inlines it into
 * fn_80241478, and only this header knows the types it builds.
 */
inline Unk80241478_Holder::Unk80241478_Holder() {
    mNumObject = 4;
    mpObjects = (void**)::operator new[](0x10);

    s32 i = mNumObject - 1;
    do {
        Unk80241C34* pEntry = (Unk80241C34*)::operator new(0x3C);

        if (pEntry != NULL) {
            pEntry = fn_80241C34(pEntry);
        }

        mpObjects[i] = pEntry;
    } while (--i >= 0);

    Unk8024169C_List* pList = (Unk8024169C_List*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8024169C(pList, mNumObject);
    }

    mpList[0] = pList;

    pList = (Unk8024169C_List*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8024169C(pList, mNumObject);
    }

    mpList[1] = pList;

    fn_802415A0((Unk80242600_Holder*)this);
}

//! @}

#endif
