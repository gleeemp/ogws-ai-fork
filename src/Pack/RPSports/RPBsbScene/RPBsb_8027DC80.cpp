#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027DC80.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" int fn_80256EDC(void* pObj, void* pArg, f32 value);
extern "C" int fn_80257074(void* pObj, void* pArg);
extern "C" int fn_80264F58(void* pObj, void* pArg);
extern "C" int fn_80265008(void* pObj);
extern "C" int fn_80265074(void* pObj, void* pArg);
extern "C" void fn_80271170(void* pObj, s32 arg);

// Extern Data
extern f32 lbl_804C3CD0;
extern f32 lbl_804C3CD4;
extern f32 lbl_804C3CD8;
extern f32 lbl_804C3CDC;
extern f32 lbl_804C3CE0;
extern f32 lbl_804BE560;
extern f32 lbl_804BE564;
extern "C" u8 lbl_803C6BE8[];
extern "C" void fn_801BFE4C(void* pObj);
extern "C" RPUtlVec3 fn_801BF32C(const RPUtlVec3& rVec, f32 scale);
extern "C" RPUtlVec3 fn_801BF308(const RPUtlVec3& rA, const RPUtlVec3& rB);
extern "C" RPUtlVec3 fn_801BF1CC(const RPUtlVec3& rA, const RPUtlVec3& rB);
extern "C" void fn_8027D3EC(Unk803C6BE8Entry* pEntry);
extern "C" void* fn_8027DFF8(void* pObj, s32 freeFlag);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

// Static vectors of the unit
static RPUtlVec3 sVec8794(0.0f, -1.0f, 0.0f);
static RPUtlVec3 sVec87AC(1.0f, 0.0f, 0.0f);

/**
 * @brief Constructs the runner object
 */
// TODO(fork): 99.991% scheduling: the base vector's y and z stores (0x15c and 0x160) are swapped; every other instruction matches.
Unk803C6BE8::Unk803C6BE8()
    : mpVtbl((fn_801BFE4C(this), (void*)lbl_803C6BE8)), mUnk14(0),
      mpEntries(NULL), mpLyt(NULL) {
    RPUtlVec3 base;
    base.z = 0.0f;
    base.x = lbl_804BE560;
    base.y = lbl_804BE564;
    f32 scale = 1.0f;

    mUnk1C[0] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale));
    mUnk1C[1] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale));
    mUnk1C[2] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale));
    mUnk1C[3] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale));
    mUnk4C[0] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale), 0.85f));
    mUnk4C[1] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale), 0.85f));
    mUnk4C[2] = fn_801BF308(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec8794, 35.0f), scale), 0.85f));
    mUnk4C[3] = fn_801BF1CC(
        base, fn_801BF32C(fn_801BF32C(fn_801BF32C(sVec87AC, 35.0f), scale), 0.85f));

    mpEntries = (Unk803C6BE8Entry*)__construct_new_array(
        ::operator new[](0xB8), (void*)fn_8027D3EC, (void*)fn_8027DFF8, 0x1C,
        6);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E418() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E414() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027E3BC : public Unk803C17F8 {
public:
    virtual ~Unk8027E3BC(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027E3BC::~Unk8027E3BC() {}

/**
 * @brief Runs one step of the batting character state machine
 *
 * @param pObj Object
 * @return 0
 */
extern "C" int fn_8027E0B8(RPBsbRangeBoardLine* pObj) {
    u32 flags = 0;
    RPBsbRangeBoard* pBoard = (RPBsbRangeBoard*)pObj->mpUnk24;

    if (pBoard != NULL) {
        RPBsbRangeBoardObj118* pScore = pBoard->mpUnk118;
        if (pScore != NULL) {
            flags = pScore->mUnk188;
        }
    }

    switch (pObj->mUnk18) {
    case 0:
        if (pObj->mUnk1C > lbl_804C3CD4) {
            if (fn_80256EDC(pObj->mpUnk2C, pObj->mpUnk30, lbl_804C3CD8) != 0) {
                fn_80271170(pObj->mpUnk24, 0x34);
            }
            fn_801BFD20(pObj);
        }
        break;
    case 1: {
        nw4r::math::VEC3 pos;
        fn_80254AD0(&pos, ((RPBsbField*)pObj->mpUnk30)->mpData);
        if (fn_80257074(pObj->mpUnk2C, &pos) != 0) {
            fn_80271170(pObj->mpUnk24, 0x33);
            fn_801BFD20(pObj);
        } else if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        }
        break;
    }
    case 2:
        if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        } else {
            switch (pObj->mUnk14) {
            case 0: {
                nw4r::math::VEC3 pos;
                fn_80254AD0(&pos, ((RPBsbField*)pObj->mpUnk30)->mpData);
                if (fn_80257074(pObj->mpUnk2C, &pos) != 0) {
                    if (((RPBsbField*)pObj->mpUnk30)->mpData->mUnkAB != 0) {
                        fn_801BFD20(pObj);
                    } else {
                        pObj->mUnk14 += 1;
                    }
                }
                break;
            }
            case 1: {
                RPBsbField* pField = (RPBsbField*)pObj->mpUnk30;
                if (pField->mpData->mUnkAA != 0) {
                    if (pField->mpData2->mUnk0C == 6) {
                        fn_80271170(pObj->mpUnk24, 0x33);
                    }
                    fn_801BFD20(pObj);
                }
                break;
            }
            }
        }
        break;
    case 3:
        switch (pObj->mUnk14) {
        case 0:
            if (fn_80265008(pObj->mpUnk28) != 0) {
                pObj->mUnk1C = lbl_804C3CD0;
                pObj->mUnk14 += 1;
            }
            break;
        case 1:
            if (pObj->mUnk1C > lbl_804C3CDC) {
                if ((flags & 0x800) == 0) {
                    fn_80271170(pObj->mpUnk24, 0x35);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    case 4:
        switch (pObj->mUnk14) {
        case 0:
            if (fn_80264F58(pObj->mpUnk28, &pObj->mUnk20) != 0) {
                pObj->mUnk14 += 1;
            }
            break;
        case 1: {
            s32 value;
            if (fn_80265074(pObj->mpUnk28, &value) != 0) {
                if (pObj->mUnk20 == value) {
                    fn_80271170(pObj->mpUnk24, 0x36);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        case 2:
            if (pObj->mUnk1C > lbl_804C3CDC) {
                fn_80271170(pObj->mpUnk24, 0x36);
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    }

    pObj->mUnk1C += lbl_804C3CE0;
    return 0;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027DFF8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}
