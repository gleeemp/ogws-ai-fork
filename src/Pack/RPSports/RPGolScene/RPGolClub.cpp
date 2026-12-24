#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

#include <nw4r/math/math_arithmetic.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

extern "C" {
// Extern Functions
void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
void* fn_802AA714(void* pObj);
RPGolClubSide* fn_802A7A40(RPGolClubItem* pItem);

// Extern Data
RPGolClub* lbl_804BF900;
RPGolClub7E88* lbl_804BF908;
RPGolClub7E98* lbl_804BF910;
RPGolClub7EA8* lbl_804BF918;
RPGolWind8D0* lbl_804BF8D0;
RPGolWind948* lbl_804BF948;
u32 lbl_803C7E88[];
u32 lbl_803C7E98[];
u32 lbl_803C7EA8[];
}

extern "C" {
// Extern Data (continued)
f32 lbl_804C43A4;
f32 lbl_804C43B0;
f32 lbl_804C43B8;
f32 lbl_804C43F8;
f32 lbl_804C44AC;
}

// Extern Functions (club update)
extern "C" f32 fn_8029E6D8(RPGolWind334* pSub);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);

// Extern Data (club update)
extern f32 lbl_804C43A8;
extern f32 lbl_804C43C4;
extern f32 lbl_804C43CC;
extern f32 lbl_804C43D4;

extern "C" {
// Extern Functions (continued)
void fn_802B7770(RPSportsSndObject* pSound, int id, f32 value);

// Extern Data (continued)
f32 lbl_804C44A0;
f32 lbl_804C44A4;
}

extern "C" {
// Extern Functions (continued)
void fn_802A58F4(void* pObj, void* pArg, f32 value, int a, int b);
void fn_802A58CC(void* pObj, void* pArg, f32 value);
u32 fn_802A6528(void* pObj);
// Extern Functions (club curve)
extern "C" void fn_8029A5EC(RPGolSimulateManagerObj* pObj, RPGolSimulateManagerObj* pSrc, void* pOther);
extern "C" void fn_8029A1D0(RPGolSimulateManagerObj* pObj, const nw4r::math::VEC3* pVec, f32 speed, f32 spin);
extern "C" s32 fn_802A8280(RPGolClub* pClub);
}

// Extern Functions (club sample update)
extern "C" s32 fn_80297124(void* pObj);
extern "C" s32 fn_802974B0(RPGolClubState* pState, f32* pDst, s32 arg);
extern "C" void fn_802977C8(void* pObj);
extern "C" void fn_80299890(RPGolClubState* pState, s32 arg);
extern "C" RPGolWindVec3* fn_80292294(void* pArg);

// Extern Data (club sample update)
extern void* lbl_804BF868;
extern f32 lbl_804C43F8;

// Extern Functions (club selection)
extern "C" f32 fn_8029E760(RPGolWind334* pSub);
extern "C" void fn_802A2798(void* pClub);

// Extern Data (club selection)
extern void* lbl_804BF8C4;

// ---- retry: fn_802AA044 ----

extern "C" {
const char* lbl_804BE858;
const char* lbl_804BE85C;
const char* lbl_803C7E50[];
const char* lbl_803C7E60[];
void fn_802908E8(void* pObj, u16 model, const char* pName, int mode, u8 drawScene,
                 u32 viewNo, u32 arg7, u32 arg8, u32 unused);
void fn_802C7678(RPGolClub795C* pObj, const char* pSrc, s32 value,
                 RPGolClub7E70* pObj2, const char* pSrc2, s32 value2);
char lbl_8038E698[];
}

// ---- retry: fn_802AA380 ----
extern "C" {
void* fn_802B6058(void* pObj);
void* fn_802B5B64(void* pObj);
void* fn_802AFCE8(void* pObj);
void* fn_802B0120(void* pObj);
void fn_802A8170(RPGolClub* pClub);
char lbl_8038E698[];
}

// ---- retry: fn_802AA714 ----
extern "C" {
char lbl_8038E928[];
char* lbl_804A8CE0[17];
GXColor lbl_804A8D24[17];
extern const GXColor lbl_804C445C;
extern const GXColor lbl_804C4460;
extern const GXColor lbl_804C4464;
extern const GXColor lbl_804C4468;
extern const GXColor lbl_804C446C;
extern const GXColor lbl_804C4470;
extern const GXColor lbl_804C4474;
extern const GXColor lbl_804C4478;
extern const GXColor lbl_804C447C;
extern const GXColor lbl_804C4480;
extern const GXColor lbl_804C4484;
extern const GXColor lbl_804C4488;
extern const GXColor lbl_804C448C;
extern const GXColor lbl_804C4490;
extern const GXColor lbl_804C4494;
extern const GXColor lbl_804C4498;
extern const GXColor lbl_804C449C;
}

static inline void PlayClubSe(u32 id, u32 playerFlag);
extern "C" void fn_802A8E34(RPGolClub* pClub);

/**
 * @brief Creates the singleton
 */
// TODO(fork): R13 kept, see fn_802AA2A4: placement new would add a null check retail
// does not have, so the mangled base-ctor name stays.
extern "C" void fn_802AACE8() {
    RPGolClub7E98* pObj = (RPGolClub7E98*)::operator new(0x4);
    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        *(u32**)pObj = lbl_803C7E98;
    }
    lbl_804BF910 = pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AACA4() {
    delete lbl_804BF910;
    lbl_804BF910 = NULL;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AAC48(RPGolClub7E88* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The inlined destructor checks the pointer it receives a second time
        pObj->RPGolClub7E88::~RPGolClub7E88();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802AAC44() {}

/**
 * @brief Creates the singleton
 */
extern "C" void fn_802AAC10() {
    RPGolClub7E88* pObj = (RPGolClub7E88*)::operator new(0x2A4);
    if (pObj != NULL) {
        pObj = (RPGolClub7E88*)fn_802AA714(pObj);
    }
    lbl_804BF908 = pObj;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AABCC() {
    delete lbl_804BF908;
    lbl_804BF908 = NULL;
}

// TODO(fork): 77.76% scheduling: the names array is not what retail staged. Seventeen
// `char* pNameN` locals and seventeen direct `lbl_804A8CE0[N] = pNameN` stores
// give retail's frame (0xe0), retail's 302 instructions and retail's seventeen colour
// temporaries in slots 0xc..0x4f, but they score 40.01%: MWCC moves the first colour byte
// load up to instruction 10 where retail has it at 26 and breaks the name stores apart.
// Same multiset, other order - a scheduling wall: retail forwards ten of the seventeen
// staged name pointers into the table stores and spills seven, ours spills all seventeen
// (+10 stw, -7 lwz), because retail hoists the colour byte loads above the table stores.
// Writing the statements in retail's own order scores 40.00%: MWCC reorders this block
// itself, so the spelling cannot be read off the order. Measured and worse: seventeen
// direct table stores 40.01%, a local GXColor[17] copied with the table 21.76%,
// seventeen top-declared GXColor locals reloaded for the copy 1688 bytes (the pairer
// refuses it). The colour half is where the rest is: retail keeps seventeen four-byte
// colour temporaries, one slot each (0xc to 0x4f), while scoped blocks reuse six.
// Seventeen named GXColor locals reach only 17.27% (frame 0x190, nothing kept in a
// register), and reading the colour table through one array in a seventeen-trip loop
// scores 23.21%, so a distinct slot per element is not something source spelling buys
// here. 77.76% stays, its frame 0x20 too large. A later pass retired four more: non-const
// colour externs (no change - 139 differing instructions, the same 0/302 prefix),
// the array filled and then copied by seventeen statements instead of the loop, the
// copy written before the fills, and a const name array (it will not compile against
// the table). None moves the colour loads above instruction 60, so the schedule is
// still the whole of what is left. A later pass measured four shapes the earlier notes did
// not: element by element with the colour in its own scoped block 38.41% (304
// instructions, frame 0xf0, 212 instructions out of place against this body's 169),
// the same pairs colour first 38.94%, the table assigned straight from the constants
// 16.80% (frame 0x50 - the per-element staging slot is real, the struct copy emits
// it), and the seventeen pointer locals 40.01% (retail's exact 302 instructions
// and 0xe0 frame, first colour byte load at instruction 9 where retail has it at 26).
// A later pass measured three shapes none of the earlier batches had: the name store and its
// colour copy paired inside one block (colour staged in that block's local) 40.21%, the
// seventeen-name-pointer shape reproducing its own 40.01%, and a single GXColor local
// reused by all seventeen elements 21.80% - retail keeps sixteen distinct staging slots,
// so one shared slot is refuted and the sixteen the tree body's blocks give are real. The
// tree body therefore stays the highest scoring spelling of this constructor.
extern "C" void* fn_802AA714(void* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(u32**)pObj = lbl_803C7E88;

    char* names[17];
    names[0] = lbl_8038E928 + 0x00;
    names[1] = lbl_8038E928 + 0x09;
    names[2] = lbl_8038E928 + 0x16;
    names[3] = lbl_8038E928 + 0x1B;
    names[4] = lbl_8038E928 + 0x24;
    names[5] = lbl_8038E928 + 0x29;
    names[6] = lbl_8038E928 + 0x30;
    names[7] = lbl_8038E928 + 0x39;
    names[8] = lbl_8038E928 + 0x3C;
    names[9] = lbl_8038E928 + 0x3F;
    names[10] = lbl_8038E928 + 0x4E;
    names[11] = lbl_8038E928 + 0x5B;
    names[12] = lbl_8038E928 + 0x62;
    names[13] = lbl_8038E928 + 0x67;
    names[14] = lbl_8038E928 + 0x6A;
    names[15] = lbl_8038E928 + 0x6D;
    names[16] = lbl_8038E928 + 0x74;
    for (int i = 0; i < 17; i++) {
        lbl_804A8CE0[i] = names[i];
    }

    {
        GXColor color = lbl_804C445C;
        lbl_804A8D24[0] = color;
    }
    {
        GXColor color = lbl_804C4460;
        lbl_804A8D24[1] = color;
    }
    {
        GXColor color = lbl_804C4464;
        lbl_804A8D24[2] = color;
    }
    {
        GXColor color = lbl_804C4468;
        lbl_804A8D24[3] = color;
    }
    {
        GXColor color = lbl_804C446C;
        lbl_804A8D24[4] = color;
    }
    {
        GXColor color = lbl_804C4470;
        lbl_804A8D24[5] = color;
    }
    {
        GXColor color = lbl_804C4474;
        lbl_804A8D24[6] = color;
    }
    {
        GXColor color = lbl_804C4478;
        lbl_804A8D24[7] = color;
    }
    {
        GXColor color = lbl_804C447C;
        lbl_804A8D24[8] = color;
    }
    {
        GXColor color = lbl_804C4480;
        lbl_804A8D24[9] = color;
    }
    {
        GXColor color = lbl_804C4484;
        lbl_804A8D24[10] = color;
    }
    {
        GXColor color = lbl_804C4488;
        lbl_804A8D24[11] = color;
    }
    {
        GXColor color = lbl_804C448C;
        lbl_804A8D24[12] = color;
    }
    {
        GXColor color = lbl_804C4490;
        lbl_804A8D24[13] = color;
    }
    {
        GXColor color = lbl_804C4494;
        lbl_804A8D24[14] = color;
    }
    {
        GXColor color = lbl_804C4498;
        lbl_804A8D24[15] = color;
    }
    {
        GXColor color = lbl_804C449C;
        lbl_804A8D24[16] = color;
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA6B4(RPGolClub7E98* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The inlined destructor checks the pointer it receives once more
        if (pObj != NULL) {
            pObj->RPGolClub7E98::~RPGolClub7E98();
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802AA6B0() {}

/**
 * @brief Sets up and waits for a golf shot
 *
 * @param pObj Object
 * @param pArg Argument
 * @param mode Mode
 * @return Final mode or state
 */
extern "C" u32 fn_802AA614(u8* pObj, u8* pArg, u32 mode) {
    if (mode != 3) {
        return mode;
    }

    fn_802A58F4(pObj, pArg, lbl_804C44A0, 0x6, 0x0);
    fn_802A58CC(pObj, pArg, lbl_804C44A4);

    for (;;) {
        u32 value = fn_802A6528(pObj);
        if ((u16)value == 0) {
            return mode;
        }
        if ((u16)(value + 0xFFFF) <= 1) {
            return value;
        }
    }
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA5B8(RPGolClub* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The inlined destructor checks the pointer it receives a second time
        pObj->RPGolClub::~RPGolClub();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

inline RPGolClub::RPGolClub() {
    void* pObj;

    pObj = ::operator new(0x10);
    if (pObj != NULL) {
        pObj = fn_802B6058(pObj);
    }
    mItems[0] = (RPGolClubItem*)pObj;

    pObj = ::operator new(0x10);
    if (pObj != NULL) {
        pObj = fn_802B5B64(pObj);
    }
    mItems[1] = (RPGolClubItem*)pObj;

    pObj = ::operator new(0x10);
    if (pObj != NULL) {
        pObj = fn_802AFCE8(pObj);
    }
    mItems[2] = (RPGolClubItem*)pObj;

    pObj = ::operator new(0x10);
    if (pObj != NULL) {
        pObj = fn_802B0120(pObj);
    }
    mItems[3] = (RPGolClubItem*)pObj;

    mpEffect = new RPSysEffect(lbl_8038E698 + 0x275, 0, 0);

    mpSound = new RPGolClubSound;

    mp1874 = (RPGolClubState*)new RPGolSimulateManagerObj();

    fn_802A8170(this);
}

extern "C" void fn_802AA380() {
    lbl_804BF900 = new RPGolClub;
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AA33C() {
    delete lbl_804BF900;
    lbl_804BF900 = NULL;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802AA2E0(RPGolClubStub* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The inlined destructor checks the pointer it receives a second time
        pObj->RPGolClubStub::~RPGolClubStub();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the four clubs' head models and fills the rumble pattern table
 */
extern "C" void fn_802AA044(RPGolClub* pClub) {
    RPGrpHandle model0 = RPGolResourceManager::createModel(
        lbl_804BE858, RPGolResourceManager::EArchive_GameCommon);
    RPGrpHandle model1 = RPGolResourceManager::createModel(
        lbl_804BE85C, RPGolResourceManager::EArchive_GameCommon);

    for (int i = 0; i < 4; i++) {
        RPGolClubItem* pItem = pClub->mItems[i];
        RPGolClubSide* pSide[2];
        pSide[0] = pItem->mp8;
        pSide[1] = pItem->mpC;

        fn_802908E8(pSide[0], (u16)model0, lbl_803C7E50[i], 1, 0, 1, 0, 0, 1);
        fn_802908E8(pSide[1], (u16)model1, lbl_803C7E60[i], 1, 0, 1, 0, 0, 1);

        pSide[0]->mpModel->CreateBoundingInfo(1);
        pSide[1]->mpModel->CreateBoundingInfo(1);
    }

    pClub->mp20 = new RPGolClub795C[9];

    RPGolClub7E70* pStub = new RPGolClub7E70;

    fn_802C7678(&pClub->mp20[0], lbl_8038E698 + 0x124, 0x14, pStub,
                lbl_8038E698 + 0x145, 0);
    fn_802C7678(&pClub->mp20[1], lbl_8038E698 + 0x148, 0x14, pStub,
                lbl_8038E698 + 0x169, 0);
    fn_802C7678(&pClub->mp20[2], lbl_8038E698 + 0x179, 0x14, pStub,
                lbl_8038E698 + 0x19A, 0);
    fn_802C7678(&pClub->mp20[3], lbl_8038E698 + 0x1A8, 0x14, pStub,
                lbl_8038E698 + 0x1C9, 0);
    fn_802C7678(&pClub->mp20[4], lbl_8038E698 + 0x1D8, 0x14, pStub,
                lbl_8038E698 + 0x1F9, 0);
    fn_802C7678(&pClub->mp20[5], lbl_8038E698 + 0x1D8, 0x14, pStub,
                lbl_8038E698 + 0x206, 0);
    fn_802C7678(&pClub->mp20[6], lbl_8038E698 + 0x148, 0x14, pStub,
                lbl_8038E698 + 0x213, 0);
    fn_802C7678(&pClub->mp20[7], lbl_8038E698 + 0x220, 0x14, pStub,
                lbl_8038E698 + 0x241, 0);
    fn_802C7678(&pClub->mp20[8], lbl_8038E698 + 0x24F, 0x2D, pStub,
                lbl_8038E698 + 0x270, 0);
}

/**
 * @brief Resets the selected club and updates the swing sound
 */
extern "C" void fn_802A9FE0(RPGolClub* pClub) {
    pClub->mIndex = 0;
    RPGolWindSound* pTarget = lbl_804BF948->mpSound;

    if (pClub->mIndex == 3) {
        s32 isPuttTail = 0;
        u32 shiftedTail = lbl_804BF8D0->mp334->m6C + 0xFFFA;

        if ((u16)shiftedTail <= 5 && ((1 << shiftedTail) & 0x31) != 0) {
            isPuttTail = 1;
        }
        if (isPuttTail != 0) {
            pTarget->mC0 = 0;
        } else {
            pTarget->mC0 = 2;
        }
    } else if (pClub->mIndex == 0) {
        pTarget->mC0 = 3;
    } else {
        pTarget->mC0 = 1;
    }
}

extern "C" void fn_802A9BC8(RPGolClub* pClub, s32 arg) {
    RPGolWind334* pSub = lbl_804BF8D0->mp334;
    s32 isEnv = 0;
    u32 shifted = pSub->m6C + 0xFFFA;

    if ((u16)shifted <= 5 && ((1 << shifted) & 0x31) != 0) {
        isEnv = 1;
    }

    if (isEnv != 0) {
        PlayClubSe(0x52, 1 << pSub->m84);
        PlayClubSe(0x53, 1 << lbl_804BF8D0->mp334->m84);
        return;
    }

    if (arg != 0) {
        if (pClub->mIndex < 3) {
            pClub->mIndex = pClub->mIndex + 1;
            fn_802A2798(lbl_804BF8D0);
            fn_802A8E34(pClub);
            PlayClubSe(0x50, 1 << lbl_804BF8D0->mp334->m84);
            PlayClubSe(0x51, 1 << lbl_804BF8D0->mp334->m84);
        } else {
            PlayClubSe(0x52, 1 << pSub->m84);
            PlayClubSe(0x53, 1 << lbl_804BF8D0->mp334->m84);
        }
    } else {
        if (pClub->mIndex > 0) {
            pClub->mIndex = pClub->mIndex - 1;
            fn_802A2798(lbl_804BF8D0);
            fn_802A8E34(pClub);
            PlayClubSe(0x50, 1 << lbl_804BF8D0->mp334->m84);
            PlayClubSe(0x51, 1 << lbl_804BF8D0->mp334->m84);
        } else {
            PlayClubSe(0x52, 1 << pSub->m84);
            PlayClubSe(0x53, 1 << lbl_804BF8D0->mp334->m84);
        }
    }

    RPGolWindSound* pTarget = lbl_804BF948->mpSound;
    if (pClub->mIndex == 3) {
        s32 isPuttTail = 0;
        u32 shiftedTail = lbl_804BF8D0->mp334->m6C + 0xFFFA;

        if ((u16)shiftedTail <= 5 && ((1 << shiftedTail) & 0x31) != 0) {
            isPuttTail = 1;
        }
        if (isPuttTail != 0) {
            pTarget->mC0 = 0;
        } else {
            pTarget->mC0 = 2;
        }
    } else if (pClub->mIndex == 0) {
        pTarget->mC0 = 3;
    } else {
        pTarget->mC0 = 1;
    }
}

// TODO(fork): 99.8% registers: the club-mode block keeps its global pointer in r4 where
// retail loads it into r5.
extern "C" void fn_802A993C(RPGolClub* pClub) {
    s32 isPutt = 1;
    s32 isEnv = 0;
    RPGolWind334* pSub = lbl_804BF8D0->mp334;
    u16 mode = pSub->m6C;
    u32 shifted = mode + 0xFFFA;

    if ((u16)shifted <= 5 && ((1 << shifted) & 0x31) != 0) {
        isEnv = 1;
    }
    if (isEnv == 0 && mode != 9) {
        isPutt = 0;
    }

    if (isPutt != 0) {
        pClub->mIndex = 3;
    } else {
        s32 isConfig = 0;
        RPGolWindMode* pMode = (RPGolWindMode*)lbl_804BF8C4;

        if (pMode->m94 == 4 || pMode->m94 == 7) {
            isConfig = 1;
        }
        if (isConfig != 0) {
            pClub->mIndex = 2;
        } else {
            f32 base = fn_8029E760(pSub);
            f32 best = -base;

            pClub->mIndex = 4;
            for (s32 i = 0; i < 4; i++) {
                if (i == 3) {
                    continue;
                }
                if (i == 0 && mode == 3) {
                    continue;
                }

                f32 scaled = 9.144f * (f32)pClub->mItems[i]->V8();
                f32 value = scaled - base;
                if (best < 0.0f) {
                    if (value > best) {
                        best = value;
                        pClub->mIndex = i;
                    }
                } else if (value > 0.0f && value < best) {
                    pClub->mIndex = i;
                    best = value;
                }
            }

            if (pClub->mIndex == 4) {
                pClub->mIndex = 2;
            }
        }
    }

    fn_802A2798(lbl_804BF8D0);

    RPGolWindSound* pTarget = lbl_804BF948->mpSound;
    if (pClub->mIndex == 3) {
        s32 isPuttTail = 0;
        u32 shiftedTail = lbl_804BF8D0->mp334->m6C + 0xFFFA;

        if ((u16)shiftedTail <= 5 && ((1 << shiftedTail) & 0x31) != 0) {
            isPuttTail = 1;
        }
        if (isPuttTail != 0) {
            pTarget->mC0 = 0;
        } else {
            pTarget->mC0 = 2;
        }
    } else if (pClub->mIndex == 0) {
        pTarget->mC0 = 3;
    } else {
        pTarget->mC0 = 1;
    }

    pClub->mpEffect->forceKill();
}

// fabricated: helper for the repeated audio blocks; retail reloads the
// singleton at every block, which the per-call instance() read reproduces.
static inline void PlayClubSe(u32 id, u32 playerFlag) {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    if (((RPSndAudioMgrVt*)pMgr)->V44((u8*)pMgr + 0x928, id) != 0) {
        pMgr->setRemote(playerFlag);
    }
}

/**
 * @brief Gets the value of the current club as a float
 *
 * @return Value
 */
extern "C" f32 fn_802A98D8() {
    RPGolClubItem* pItem = lbl_804BF900->mItems[lbl_804BF900->mIndex];

    return (f32)pItem->V9() * lbl_804C43F8;
}

/**
 * @brief Gets the next or current club's side object
 *
 * @param next Whether to advance to the next club
 * @return Side object of the selected club
 */
extern "C" RPGolClubSide* fn_802A9898(int next) {
    RPGolClub* pClub = lbl_804BF900;
    s32 index;

    if (next != 0) {
        index = (pClub->mIndex + 1) % 4;
    } else {
        index = pClub->mIndex;
    }

    return fn_802A7A40(pClub->mItems[index]);
}

/**
 * @brief Sets the display state of the current club's model
 *
 * @param pClub Club object
 * @param value Value to store
 */
extern "C" void fn_802A9854(RPGolClub* pClub, u8 value) {
    RPGolClubSide* pSide = fn_802A7A40(pClub->mItems[pClub->mIndex]);

    pSide->mpModel->mDrawGroup = value;
}

/**
 * @brief Sets the position of the club's sound actors
 *
 * @param pClub Club object
 * @param rPos Position
 */
extern "C" void fn_802A9840(RPGolClub* pClub,
                            const nw4r::math::VEC3& rPos) {
    RPGolClubSound* pSound = pClub->mpSound;

    pSound->set3DPosition(rPos);
}

/**
 * @brief Updates the sound according to the current club's type
 *
 * @param pClub Club object
 */
extern "C" void fn_802A9744(RPGolClub* pClub) {
    f32 value = pClub->mItems[pClub->mIndex]->V6();

    pClub->mpSound->mRemoteFlag = 1 << lbl_804BF8D0->mp334->m84;

    switch (pClub->mItems[pClub->mIndex]->m4) {
    case 0:
        fn_802B7770(pClub->mpSound, 0x7, value);
        fn_802B7770(pClub->mpSound, 0x8, value);
        break;
    case 1:
    case 2:
        fn_802B7770(pClub->mpSound, 0x9, value);
        fn_802B7770(pClub->mpSound, 0xA, value);
        break;
    case 3:
        fn_802B7770(pClub->mpSound, 0xB, value);
        fn_802B7770(pClub->mpSound, 0xC, value);
        break;
    }
}

namespace EGG {
class CoreController;
}

extern "C" {
EGG::CoreController* fn_802A0CA8(RPGolWind334* pSub);
void fn_802A39E0(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pIn);
s32 fn_802A3DE4(RPGolClub7E88* pObj, const f32* pPos, f32* pOutPos,
                f32* pOutPos2, u16* pOutIndex, s32* pOutMask);
void fn_802955D0(nw4r::math::VEC3* pMtx, const nw4r::math::VEC3* pVecA,
                 const nw4r::math::VEC3* pVecB);
s32 fn_80297074(RPGolSimulateManagerObj* pObj);
f32 fn_8029792C();
void fn_802B7888(RPSportsSndObject* pSound, u32 type, f32 frame);
RPSysEffect* fn_802B81A0(RPSysEffect* pEffect, const char* pName,
                         const nw4r::math::VEC3* pPos,
                         const nw4r::math::VEC3* pDir);
RPSysEffect* fn_802B7F10(RPSysEffect* pEffect, const char* pName,
                         const f32* pMtx);
void fn_802B7E9C(RPSysEffect* pEffect, s32 flag);
void fn_802C7660(RPGolClub795C* pObj, EGG::CoreController* pController);
}

/**
 * @brief Updates the club's sounds, rumble and effect for the current swing
 *
 * @param pClub Club object
 * @param arg1 Shot type
 * @param arg2 Whether the update is paused
 * @param arg3 Whether the update is silent
 */
static inline f32 Linear(f32 x, f32 scale, f32 offset) {
    return x * scale + offset;
}

// TODO(fork): 99.8% registers: the load order and FPR allocation of the turn * normal + hit
// position sum differ; the body is complete.
extern "C" void fn_802A8FE4(RPGolClub* pClub, s32 arg1, s32 arg2, s32 arg3) {
    RPGolClubItem* pItem = pClub->mItems[pClub->mIndex];
    s32 type = pItem->m4;
    f32 frame = pItem->V7();

    pClub->mpSound->mRemoteFlag = 1 << lbl_804BF8D0->mp334->m84;

    if (arg2 == 0) {
        switch (type) {
        case 0:
            fn_802B7770(pClub->mpSound, 1, frame);
            fn_802B7770(pClub->mpSound, 2, frame);
            break;
        case 1:
        case 2:
            fn_802B7770(pClub->mpSound, 3, frame);
            fn_802B7770(pClub->mpSound, 4, frame);
            break;
        case 3:
            fn_802B7770(pClub->mpSound, 5, frame);
            fn_802B7770(pClub->mpSound, 6, frame);
            break;
        }
    }

    if (arg2 == 0) {
        RPGolWind334* pSub = lbl_804BF8D0->mp334;
        u16 mode = pSub->m6C;
        EGG::CoreController* pController = fn_802A0CA8(pSub);

        switch (type) {
        case 0:
            fn_802C7660(&pClub->mp20[0], pController);
            break;
        case 1:
        case 2:
            if (mode == 2) {
                fn_802C7660(&pClub->mp20[2], pController);
            } else if (mode == 3) {
                fn_802C7660(&pClub->mp20[3], pController);
            } else {
                fn_802C7660(&pClub->mp20[1], pController);
            }
            break;
        case 3:
            if (frame < 0.25f) {
                fn_802C7660(&pClub->mp20[4], pController);
            } else if (frame < 0.5f) {
                fn_802C7660(&pClub->mp20[5], pController);
            } else if (frame < 0.75f) {
                fn_802C7660(&pClub->mp20[6], pController);
            } else {
                fn_802C7660(&pClub->mp20[7], pController);
            }
            break;
        }
    }

    s32 flag = fn_80297074(lbl_804BF890->pCurrent);
    nw4r::math::VEC3 pos = *lbl_804BF890->pCurrent->mpUnk4C;
    nw4r::math::VEC3 dir(lbl_804BF8D0->mp334->m40.x, 0.0f,
                         lbl_804BF8D0->mp334->m40.y);

    if (arg2 == 0 && arg3 == 0 && flag != 0 && lbl_804BF900->mIndex != 3) {
        u8 effect[0x80];
        fn_802B81A0((RPSysEffect*)effect, lbl_8038E698 + 0xA4, &pos, &dir);

        f32 power = Linear(frame, 0.35f, 0.35f);
        if (power < 0.35f) {
            power = 0.35f;
        } else if (power > 0.7f) {
            power = 0.7f;
        }
        ((RPSysEffect*)effect)->setPowerSpecDir(power);

        f32 life = Linear(frame, 27.0f, 20.0f);
        if (life < 20.0f) {
            life = 20.0f;
        } else if (life > 47.0f) {
            life = 47.0f;
        }
        ((RPSysEffect*)effect)->setLife((u16)life);
        fn_802B7E9C((RPSysEffect*)effect, -1);
    }

    fn_802B7888(pClub->mpSound, arg1, frame);

    if (flag == 0 && arg2 == 0 && arg3 == 0) {
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (frame > 1.0f) {
            frame = 1.0f;
        }

        f32 turn = fn_8029792C();
        nw4r::math::VEC2 pos2D;
        fn_802A39E0(&pos2D, &pos);
        nw4r::math::VEC3 hitPos;
        nw4r::math::VEC3 normal;
        fn_802A3DE4(lbl_804BF908, &pos2D.x, &hitPos.x, &normal.x, 0, 0);

        f32 mtx[12];
        fn_802955D0((nw4r::math::VEC3*)mtx, &normal, &dir);
        f32 negTurn = -turn;
        mtx[9] = normal.x * negTurn + hitPos.x;
        mtx[10] = normal.y * negTurn + hitPos.y;
        mtx[11] = normal.z * negTurn + hitPos.z;

        switch (arg1) {
        case 1:
            if (type != 3) {
                u8 effect[0x80];
                fn_802B7F10((RPSysEffect*)effect, lbl_8038E698 + 0xB1, mtx);
                ((RPSysEffect*)effect)->setLife(
                    (u16)(Linear(frame, 15.0f, 30.0f)));
                ((RPSysEffect*)effect)->setEmitRatio(Linear(frame, 15.0f, 5.0f));
                ((RPSysEffect*)effect)->setPowerSpecDir(Linear(frame, 0.2f, 0.3f));
                ((RPSysEffect*)effect)->setPowerRadiationDir(Linear(frame, 0.3f, 0.3f));
                fn_802B7E9C((RPSysEffect*)effect, -1);
                return;
            }
            break;
        case 2:
            if (type != 3) {
                if (type != 0) {
                    pClub->mpEffect->create();
                    nw4r::math::MTX34 mtx34(mtx[0], mtx[3], mtx[6], mtx[9],
                                            mtx[1], mtx[4], mtx[7], mtx[10],
                                            mtx[2], mtx[5], mtx[8], mtx[11]);
                    pClub->mpEffect->setMtx(mtx34);
                    pClub->mpEffect->update();

                    u8 effectA[0x80];
                    fn_802B7F10((RPSysEffect*)effectA, lbl_8038E698 + 0xC2,
                                mtx);
                    u8 effectB[0x80];
                    fn_802B7F10((RPSysEffect*)effectB, lbl_8038E698 + 0xD8,
                                mtx);
                    fn_802B7E9C((RPSysEffect*)effectB, -1);
                    fn_802B7E9C((RPSysEffect*)effectA, -1);
                }

                u8 effect[0x80];
                fn_802B7F10((RPSysEffect*)effect, lbl_8038E698 + 0xEC, mtx);
                fn_802B7E9C((RPSysEffect*)effect, -1);
                return;
            }
            break;
        case 3:
            if (type != 3) {
                if (type == 0) {
                    frame = 0.5f;
                }

                u8 effectA[0x80];
                fn_802B7F10((RPSysEffect*)effectA, lbl_8038E698 + 0x100, mtx);
                ((RPSysEffect*)effectA)->setLife(
                    (u16)(Linear(frame, 15.0f, 30.0f)));
                ((RPSysEffect*)effectA)->setEmitRatio(Linear(frame, 12.0f, 1.0f));
                ((RPSysEffect*)effectA)->setPowerSpecDir(Linear(frame, 0.9f, 0.4f));
                ((RPSysEffect*)effectA)->setPowerRadiationDir(Linear(frame, 0.5f, 0.0f));

                u8 effectB[0x80];
                fn_802B7F10((RPSysEffect*)effectB, lbl_8038E698 + 0x112, mtx);
                ((RPSysEffect*)effectB)->setLife(
                    (u16)(Linear(frame, 15.0f, 30.0f)));
                ((RPSysEffect*)effectB)->setEmitRatio(Linear(frame, 50.0f, 30.0f));
                ((RPSysEffect*)effectB)->setPowerSpecDir(Linear(frame, 0.8f, 0.5f));
                ((RPSysEffect*)effectB)->setPowerRadiationDir(Linear(frame, 0.2f, 0.3f));
                fn_802B7E9C((RPSysEffect*)effectB, -1);
                fn_802B7E9C((RPSysEffect*)effectA, -1);
            }
            break;
        }
    }
}

/**
 * @brief Clears the club's sample history
 *
 * @param pClub Club object
 */
extern "C" void fn_802A8E34(RPGolClub* pClub) {
    for (s32 i = 0; i < 0x101; i++) {
        pClub->m24[i] = -9999.0f;
        pClub->mp428 = &pClub->m830[5];
        pClub->m42C[i] = -9999.0f;
    }

    for (s32 i = 0; i < 0x10B; i++) {
        pClub->m830[i] = 9999.0f;
    }

    pClub->m1868 = -9999;
    pClub->m186C = 9999.0f;
    pClub->m1870 = 0;
}

/**
 * @brief Samples the club's current value and fills the gaps to its neighbours
 *
 * @param pClub Club object
 * @return Whether a value was sampled
 */
extern "C" s32 fn_802A8280(RPGolClub* pClub) {
    f32 delta[2];
    RPGolWindVec3 pos;
    f32 value;
    u8 mode;
    u16 stroke;
    s32 sampled = 0;
    s32 valid = 0;

    if (pClub->mp1874->m5C != 0) {
        fn_80299890(pClub->mp1874, 0);

        if (pClub->mp1874->m98 != 0) {
            fn_802977C8(pClub->mp1874);
            sampled = 1;
            valid = 1;

            if (pClub->mp1874->m98 == 1) {
                if (fn_802974B0(pClub->mp1874, &pos.x, 0) == 0) {
                    pos = lbl_804BF8D0->mp334->m54;
                    stroke = lbl_804BF8D0->mp334->m6C;
                }
            } else if ((u32)(pClub->mp1874->m98 - 2) <= 1) {
                pos = lbl_804BF8D0->mp334->m54;
                stroke = lbl_804BF8D0->mp334->m6C;
            } else {
                goto block7;
            }
        } else {
block7:
            if (pClub->mp1874->m5C == 0) {
                f32* pPos = pClub->mp1874->mp4C;
                sampled = 1;
                pos.x = pPos[0];
                pos.y = pPos[1];
                pos.z = pPos[2];
                stroke = pClub->mp1874->m90;
            }
        }
    }

    if (sampled != 0) {
        mode = pClub->mp1874->m5E;
        s32 index = pClub->mC5C[pClub->m1868];

        if (mode == 0 && fn_80297124(pClub->mp1874) != 0) {
            value = lbl_804C43A4;
        } else {
            RPGolWindVec3* pMark = fn_80292294(lbl_804BF868);

            delta[1] = pos.z - pMark->z;
            delta[0] = pos.x - pMark->x;
            f32 dist = delta[0] * delta[0] + delta[1] * delta[1];
            value = dist <= lbl_804C43A4 ? lbl_804C43A4
                                        : dist * nw4r::math::FrSqrt(dist);

            if (stroke == 2) {
                value *= 1.1f;
            }
            if (stroke == 3) {
                value *= 1.3f;
            }
            if (valid != 0) {
                value *= 2.0f;
            }
            if (mode != 0) {
                RPGolClubItem* pItem = lbl_804BF900->mItems[lbl_804BF900->mIndex];
                value += 0.1f * (lbl_804C43F8 * (f32)pItem->V8());
            }
        }

        pClub->m24[index] = value;
        pClub->mp428[index] = value;

        s32 lower = pClub->m1060[index];
        if (lower != -9999) {
            s32 count = index - lower;
            f32 prev = pClub->m24[lower];
            f32 step = (value - prev) / (f32)count;
            for (s32 i = 1; i < count; i++) {
                prev += step;
                pClub->mp428[lower + i] = prev;
            }
        }

        s32 upper = pClub->m1464[index];
        if (upper != -9999) {
            s32 count = upper - index;
            f32 next = pClub->m24[upper];
            f32 step = (next - value) / (f32)count;
            for (s32 i = 1; i < count; i++) {
                next -= step;
                pClub->mp428[upper - i] = next;
            }
        }
    }

    return sampled;
}

extern "C" void fn_802B00A4(void* pObj, void* p, u16 h, f32* pVec,
                            f32* pSpeed, f32 value);
extern "C" void fn_802B5AD8(void* pObj, void* p, u16 h, f32* pVec,
                            f32* pSpeed, f32 value);
extern "C" void fn_802AFC5C(void* pObj, void* p, u16 h, f32* pVec,
                            f32* pSpeed, f32 value);
extern "C" void fn_802B5FCC(void* pObj, void* p, u16 h, f32* pVec,
                            f32* pSpeed, f32 value);

// fabricated: RPGolClubItem::V1 has no float parameter in its declaration, so
// the four club types' slot-0xC implementations are selected here.
static inline void CallClubItemV1(RPGolClubItem* pItem, void* p, u16 h,
                                  f32* pVec, f32* pSpeed, f32 value) {
    switch (pItem->m4) {
    case 0:
        fn_802B5FCC(pItem, p, h, pVec, pSpeed, value);
        break;
    case 1:
        fn_802B5AD8(pItem, p, h, pVec, pSpeed, value);
        break;
    case 2:
        fn_802AFC5C(pItem, p, h, pVec, pSpeed, value);
        break;
    default:
        fn_802B00A4(pItem, p, h, pVec, pSpeed, value);
        break;
    }
}

// fabricated: the end-of-gap index calculation is inlined at both its call sites
static inline s32 CalcZeroCenter(s32 start, s32 end) {
    f32 dist = fn_8029E760(lbl_804BF8D0->mp334);
    f32 high = 10.0f;
    f32 low = 15.0f;
    f32 range = high - low;
    f32 factor;
    if (0.0f == range) {
        factor = 0.5f;
    } else {
        factor = 0.5f + 0.5f * (dist - low) / range;
    }
    if (factor < 0.5f) {
        factor = 0.5f;
    } else if (factor > 1.0f) {
        factor = 1.0f;
    }

    s32 pos = (s32)((f32)start + factor * ((f32)end - (f32)start));
    f32 center = 0.5f * ((f32)start + (f32)end);
    if ((f32)pos - 12.8f > center) {
        center = (f32)pos - 12.8f;
    }
    return (s32)center;
}

/**
 * @brief Rebuilds the smoothed club curve and its selected position
 *
 * @param pClub Club object
 */
// TODO(fork): 76.20% layout/types: RPGolClubItem::V1 really takes a fifth f32
// argument (retail passes f1 = the club value straight into slot 0xC), but our
// declaration has four, so a type switch stands in for the virtual call. The
// header fix needs RPGolMapObjBall.cpp:489 to pass fn_802B2A40's result too:
// with it this function reaches 91.40%. That site can move in the same commit:
// retail leaves f1 as fn_802B2A40's return and never writes it before the call,
// so the fifth argument costs it nothing there. Measured again: the fifth parameter gives
// 91.4005% here and makes RPGolMapObjBall.cpp:490 fail to compile (10248), so the header
// cannot move before that call site does - one change, two files. Re-measured in
// Nothing inside RPGolClub.cpp closes the gap. Retail's first call site is
// cmpwi-free - it loads the item's table word, then the vptr, then branches once - while
// the switch spells two four-way trees of four calls each, which is most of the
// instructions we carry over retail and the whole of the missing pair of indirect calls.
// One vec/speed pair for the whole body (retail's frame 0x110) and the two zero
// counters declared in retail's order, 76.06 -> 76.20.
// A later pass measured the three-file move on the merged tree instead of trusting the earlier
// figures: with V1 taking the fifth f32 and both calls here written direct (no stand-in)
// this function scores 91.5332; fn_80299ACC in RPGolMapObjBall.cpp stays at 100.0000
// once its slot-0xC call passes fn_802B2A40's return as that fifth argument (retail
// already leaves the return in f1 across the branch), and fn_80297868 in the same file
// keeps its own four-argument view class and is untouched. Both files were reverted, so
// the landing needs RPGolMapObjBall.cpp in the same batch's Files; nothing inside this
// unit closes the gap.
// A later pass ruled out the half move: giving the fifth parameter a default value keeps
// RPGolMapObjBall.cpp compiling but costs fn_80299ACC its match (100.0000 -> 98.5714 - one
// constant load of 0.0 into f1 ahead of the virtual call, where retail leaves fn_802B2A40's
// return there), so the header cannot move on its own. On this merged tree the fifth
// parameter plus both calls written direct still measures 91.5332, so the move is worth one
// ticket that owns both files.
extern "C" void fn_802A8850(RPGolClub* pClub) {
    nw4r::math::VEC3 vec;
    f32 speed;

    if (pClub->m1868 == -9999) {
        pClub->m1868 = 0;

        RPGolWind334* pSub = lbl_804BF8D0->mp334;
        f32 value = (f32)pClub->mC5C[pClub->mIndex] * 0.00390625f;
        CallClubItemV1(pClub->mItems[pClub->mIndex], &pSub->m40, pSub->m6C,
                       &vec.x, &speed, value);
        fn_8029A5EC((RPGolSimulateManagerObj*)pClub->mp1874,
                    lbl_804BF890->pCurrent, NULL);
        fn_8029A1D0((RPGolSimulateManagerObj*)pClub->mp1874, &vec, speed,
                    0.0f);
    }

    if (pClub->m1868 <= 0x100) {
        for (s32 i = 0; i < 0xA0; i++) {
            if (fn_802A8280(pClub) != 0) {
                pClub->m1868++;
                if (pClub->m1868 > 0x100) {
                    break;
                }

                RPGolWind334* pSub = lbl_804BF8D0->mp334;
                f32 value = (f32)pClub->mC5C[pClub->m1868] * 0.00390625f;
                CallClubItemV1(pClub->mItems[pClub->mIndex], &pSub->m40,
                               pSub->m6C, &vec.x, &speed, value);
                fn_8029A5EC((RPGolSimulateManagerObj*)pClub->mp1874,
                            lbl_804BF890->pCurrent, NULL);
                fn_8029A1D0((RPGolSimulateManagerObj*)pClub->mp1874, &vec,
                            speed, 0.0f);
            }
        }
    }

    for (s32 i = 1; i <= 5; i++) {
        pClub->mp428[-i] = pClub->mp428[0];
        pClub->mp428[0x100 + i] = pClub->mp428[0x100];
    }
    pClub->m186C = 9999.0f;
    pClub->m1870 = 0;

    s32 inZero = 0;
    s32 zeroStart = 0;
    s32 longestLen = 0;
    s32 longestPos = 0;
    for (s32 i = 0; i < 0x101; i++) {
        f32 sample = pClub->m830[i + 5];
        if (sample == 0.0f) {
            pClub->m42C[i] = 0.0f;
            if (inZero == 0) {
                zeroStart = i;
                inZero = 1;
            }
        } else {
            pClub->m42C[i] =
                (pClub->m830[i + 0] + 5.0f * pClub->m830[i + 1] +
                 15.0f * pClub->m830[i + 2] + 30.0f * pClub->m830[i + 3] +
                 45.0f * pClub->m830[i + 4] + 51.0f * pClub->m830[i + 5] +
                 45.0f * pClub->m830[i + 6] + 30.0f * pClub->m830[i + 7] +
                 15.0f * pClub->m830[i + 8] + 5.0f * pClub->m830[i + 9] +
                 pClub->m830[i + 10]) /
                243.0f;
            if (inZero != 0) {
                s32 count = i - zeroStart;
                inZero = 0;
                if (count > longestLen) {
                    longestPos = CalcZeroCenter(zeroStart, i);
                    longestLen = count;
                }
            }
        }

        s32 lower;
        if (pClub->m42C[i] < pClub->m186C) {
            pClub->m186C = pClub->m42C[i];
            lower = 1;
        } else {
            lower = 0;
        }
        if (lower != 0) {
            pClub->m1870 = i;
        }
    }

    if (inZero != 0) {
        s32 count = 0x100 - zeroStart;
        if (count > longestLen) {
            longestPos = CalcZeroCenter(zeroStart, 0x100);
            longestLen = count;
        }
    }
    if (longestLen > 0) {
        pClub->m1870 = longestPos;
    }
}

/**
 * @brief Builds the value and neighbour tables of the club
 *
 * @param pClub Club object
 */
extern "C" void fn_802A8170(RPGolClub* pClub) {
    s32 index = 0;

    pClub->mC5C[0] = 0;

    for (s32 level = 0x100; level > 0; level >>= 1) {
        pClub->mC5C[++index] = level;

        s32 value = level;
        for (;;) {
            value += level * 2;
            if (value >= 0x101) {
                break;
            }
            pClub->mC5C[++index] = value;
        }
    }

    pClub->m1060[0] = -9999;
    pClub->m1464[0] = -9999;
    pClub->m1060[0x100] = 0;
    pClub->m1464[0x100] = -9999;

    for (s32 i = 2; i < 0x101; i++) {
        s32 value = pClub->mC5C[i];
        s32 lower = 0;
        s32 upper = 0x100;

        for (s32 j = 0; j < i; j++) {
            s32 entry = pClub->mC5C[j];

            if (lower < entry && entry < value) {
                lower = entry;
            }
            if (value < entry && entry < upper) {
                upper = entry;
            }
        }

        pClub->m1060[value] = lower == value - 1 ? -9999 : lower;
        pClub->m1464[value] = upper == value + 1 ? -9999 : upper;
    }
}

/**
 * @brief Gets the clamped value of the current club
 *
 * @param pClub Club object
 * @return Clamped value
 */
extern "C" f32 fn_802A8110(RPGolClub* pClub) {
    RPGolClubItem* pItem = pClub->mItems[pClub->mIndex];
    f32 value = pItem->V4();

    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > lbl_804C44AC) {
        value = lbl_804C44AC;
    }

    return value;
}

/**
 * @brief Blends the current club value towards the frame's target
 *
 * @param pClub Club object
 * @param pArg Argument for the club object
 * @param frame Frame value
 * @return Blended value
 */
extern "C" f32 fn_802A7CD8(RPGolClub* pClub, void* pArg, f32 frame) {
    RPGolClubItem* pItem = pClub->mItems[pClub->mIndex];
    f32 blend;
    f32 delta;
    f32 value = pItem->V4();
    f32 result = value;

    if (frame < lbl_804C43A8 && pClub->m186C < 300.0f) {
        f32 scale = (f32)pClub->m1870 * lbl_804C43B8;
        f32 current = pItem->V5(scale, pArg);
        delta = frame - current;
        delta = delta > lbl_804C43A4 ? delta : -delta;
        bool atZero = lbl_804C43A4 == pClub->m186C;

        f32 mix;
        if (pClub->mIndex == 3) {
            if (atZero) {
                f32 f1 = fn_8029E6D8(lbl_804BF8D0->mp334);

                f32 range = 150.0f;
                range -= lbl_804C43C4;
                blend = lbl_804C43A4;
                blend = (lbl_804C43A4 == range)
                            ? blend
                            : blend + lbl_804C43A8 * (f1 - lbl_804C43C4) / range;
                if (blend < lbl_804C43A4) {
                    blend = lbl_804C43A4;
                } else if (blend > lbl_804C43A8) {
                    blend = lbl_804C43A8;
                }

                f32 range2 = 75.0f - lbl_804C43CC;
                f32 blend2 = lbl_804C43A4;
                blend2 = (lbl_804C43A4 == range2)
                             ? blend2
                             : blend2 + lbl_804C43A8 * (f1 - lbl_804C43CC) / range2;
                if (blend2 < lbl_804C43A4) {
                    blend2 = lbl_804C43A4;
                } else if (blend2 > lbl_804C43A8) {
                    blend2 = lbl_804C43A8;
                }

                mix = frame > current ? 0.01f
                                      : blend2 * lbl_804C43D4 + lbl_804C43A8;

                f32 blend3 = mix + (lbl_804C43A8 - mix) * fn_802A3CF4(0.05f,
                                    (delta - lbl_804C43A4) / 0.2f);
                if (blend3 < mix) {
                    blend3 = mix;
                } else if (blend3 > lbl_804C43A8) {
                    blend3 = lbl_804C43A8;
                }

                mix = fn_802A3CF4(0.001f,
                                  (delta - lbl_804C43A4) / 0.3f);
                mix = 0.5f * mix + 0.5f;
                if (mix < 0.5f) {
                    mix = 0.5f;
                } else if (mix > lbl_804C43A8) {
                    mix = lbl_804C43A8;
                }

                if (atZero) {
                    f32 f2 = fn_802A3CF4(0.05f,
                                         (delta - lbl_804C43A4) / 0.05f);
                    f2 = 0.99f * f2 + 0.01f;
                    if (f2 < 0.01f) {
                        f2 = 0.01f;
                    } else if (f2 > lbl_804C43A8) {
                        f2 = lbl_804C43A8;
                    }
                    bool closer = f2 * f2 < mix * mix;
                    if (closer) {
                        mix = f2;
                    }
                }

                mix = blend * (mix - blend3) + blend3;
            } else {
                mix = fn_802A3CF4(0.001f,
                                  (delta - lbl_804C43A4) / 0.3f);
                mix = 0.5f * mix + 0.5f;
                if (mix < 0.5f) {
                    mix = 0.5f;
                } else if (mix > lbl_804C43A8) {
                    mix = lbl_804C43A8;
                }
            }
        } else {
            mix = fn_802A3CF4(0.001f,
                              (delta - lbl_804C43A4) / 0.3f);
            mix = 0.5f * mix + 0.5f;
            if (mix < 0.5f) {
                mix = 0.5f;
            } else if (mix > lbl_804C43A8) {
                mix = lbl_804C43A8;
            }

            if (atZero) {
                f32 f2 = fn_802A3CF4(0.05f,
                                     (delta - lbl_804C43A4) / 0.05f);
                f2 = 0.99f * f2 + 0.01f;
                if (f2 < 0.01f) {
                    f2 = 0.01f;
                } else if (f2 > lbl_804C43A8) {
                    f2 = lbl_804C43A8;
                }
                bool closer = f2 * f2 < mix * mix;
                if (closer) {
                    mix = f2;
                }
            }
        }

        result = mix * (value - scale) + scale;
    }

    if (result < lbl_804C43A4) {
        result = lbl_804C43A4;
    } else if (result > lbl_804C44AC) {
        result = lbl_804C44AC;
    }

    return result;
}

extern "C" void fn_802A7C74(RPGolClub* pClub, int arg) {
    RPGolClubItem* pItem = pClub->mItems[pClub->mIndex];

    f32 value = (f32)pClub->m1870 * lbl_804C43B8;
    pItem->V5(value, (void*)arg);
}
