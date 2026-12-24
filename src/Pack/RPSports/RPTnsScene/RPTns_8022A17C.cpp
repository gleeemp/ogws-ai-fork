#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPAudio/RPTnsSndObject.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022A17C.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

#include <nw4r/snd.h>

#include <revolution/MTX.h>

/**
 * @brief Vtable slot of an object of an unidentified class
 *
 * TODO(fork): placeholder; fn_8022A740 forwards its argument to the slot at
 * 0x48 of the object it is given, which is a member of the Sports context, and
 * nothing in this unit says which class that object belongs to.
 */
class Unk8022A740Vt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
};

/**
 * @brief Takes the next payload from the list of the given object
 *
 * @param pObj Object
 * @return Next payload, or NULL at the end
 */
static Unk8022A750Data* NextNode(Unk8022A750Obj* pObj) {
    Unk8022A750Node* pNext;
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pNext = pList->mpNext;
    if (pNext == NULL) {
        return NULL;
    }

    pList->mpPrev = pNext;
    pList->mpNext = pNext->mpNext;
    return *pNext->ppUnk0;
}

extern "C" {
extern u32 lbl_804BF678;
extern u32 lbl_804BF67C;
}

/**
 * @brief Object reached through a payload's 0xC, holding the sound target
 *
 * TODO(fork): placeholder; only the pointer at 0x4 is read.
 */
struct Unk8022A7C0Holder {
    char unk00[0x4]; // at 0x0
    void* mpUnk4;    // at 0x4
};

/**
 * @brief Context reached through Unk8022A7C0Holder, with the target at 0x2C
 *
 * TODO(fork): placeholder; only the pointer at 0x2C is read.
 */
struct Unk8022A7C0Ctx {
    char unk00[0x2C];                 // at 0x0
    class Unk8022A7C0Target* mpTarget; // at 0x2C
};

/**
 * @brief Target whose virtual slots 0x40 and 0x4C fn_8022A7C0 calls
 *
 * TODO(fork): placeholder; the vptr sits at 0x68 after the data, slot 0x40
 * takes a float and slot 0x4C returns a word. Nothing names the class.
 */
class Unk8022A7C0Target {
public:
    char unkData[0x68]; // at 0x0
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(s32 arg1, s32 arg2, f32 value); // at 0x40
    virtual void unk3C();
    virtual void unk40();
    virtual s32 unk44(s32 arg1, s32 arg2); // at 0x4C
};

/**
 * @brief Starts every sound of the given object's list and then clears them
 *
 * @param pObj Object whose list is walked
 */
extern "C" void fn_8022A7C0(Unk8022A750Obj* pObj) {
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    Unk8022A750Data* pData;
    while ((pData = NextNode(pObj)) != NULL) {
        Unk8022A7C0Holder* pHolder = (Unk8022A7C0Holder*)pData->mpUnk0C;
        Unk8022A7C0Ctx* pCtx = (Unk8022A7C0Ctx*)pHolder->mpUnk4;
        Unk8022A7C0Target* pTarget = pCtx->mpTarget;

        s32 value = pTarget->unk44(0, 0);

        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if (lbl_804BF67C & 1) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        u32 bits = lbl_804BF678 ^ lbl_804BF67C;
        s32 rnd = (s32)(bits >> 1) & 0x7FFF;

        f32 frac = (f32)rnd / 32767.0f;
        pTarget->unk38(0, 0, (f32)value * frac);
    }

    pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    while ((pData = NextNode(pObj)) != NULL) {
        pData->mUnk1C = 0;
    }
}

/**
 * @brief Stores a position in every payload of the given object's list
 *
 * @param pObj Object
 * @param pPos Position
 */
extern "C" void fn_8022A750(Unk8022A750Obj* pObj,
                            const nw4r::math::VEC3* pPos) {
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    Unk8022A750Data* pData;
    while ((pData = NextNode(pObj)) != NULL) {
        pData->mPos.x = pPos->x;
        pData->mPos.y = pPos->y;
        pData->mPos.z = pPos->z;
    }
}

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_8022A740(Unk8022A740Vt* pObj, u32 arg) {
    (void)arg;
    pObj->v16();
}

/**
 * @brief Sound actor behind fn_8022A17C
 *
 * TODO(fork): placeholder; nothing names the class. Its vptr sits at 0x78
 * after the data, the selection counter at 0x84 and two state words at
 * 0x88/0x8C. Only startSoundById at 0x5C is identified; the slots before it
 * are not recovered.
 */
class Unk8022A17CObj {
public:
    char unk00[0x78]; // at 0x0
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual nw4r::snd::SoundHandle* startSoundById(u32 id, s32 index); // at 0x5C
    char unk7C[0x84 - 0x7C]; // at 0x7C
    s32 mCounter;           // at 0x84
    s32 mState88;           // at 0x88
    s32 mState8C;           // at 0x8C
};

/**
 * @brief Starts a sound at an index, blending its pan around 1.0
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 * @param blend Blend input
 */
extern "C" void fn_8022A614(Unk8022A17CObj* pObj, u32 id, s32 mode, f32 volume,
                            f32 blend) {
    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(
        id, ((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1 ? mode : 0);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = 0.15f * (1.0f + blend) - 1.0f;
            break;
        case 1:
            pan = 0.15f * (1.0f + blend) + 0.7f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

/**
 * @brief Starts a sound at an index and pans it by the animation mode
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 */
extern "C" void fn_8022A4E0(Unk8022A17CObj* pObj, u32 id, s32 mode,
                            f32 volume) {
    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(id, flag);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = -1.0f;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = -1.0f;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

/**
 * @brief Starts a sound at an index and pans it by the animation mode
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 */
extern "C" void fn_8022A3AC(Unk8022A17CObj* pObj, u32 id, s32 mode,
                            f32 volume) {
    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(id, flag);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = -1.0f;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = -1.0f;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

// TODO(fork): 92.32% registers: everything matches but the LCG preamble, where
// the multiplier is built in r0 instead of retail's r6, so the random word lands
// in r6 and the counter in r8 instead of r0.
/**
 * @brief Picks the next sound to play and updates its pan and volume
 *
 * @param pObj Sound selection object
 * @param mode Animation mode (0 to 3)
 * @param kind Which sound group to start (1 = the 0x2C group)
 * @param arg Unused
 * @param value Volume scale
 */
extern "C" void fn_8022A17C(Unk8022A17CObj* pObj, s32 mode, s32 kind,
                            void* arg, f32 value) {
    static u32 lbl_804BDDE8 = 0x12345678;

    (void)arg;

    s32 sel = 0;

    u32 rnd = lbl_804BDDE8 * 0x19660D + 0x3C6EF35F;
    lbl_804BDDE8 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;

    if ((pObj->mCounter & 1) == 1) {
        if ((u16)r == 3 && pObj->mState88 == 0 && pObj->mState8C == 0) {
            pObj->mState88 = 1;
            sel = 3;
        } else {
            pObj->mState88 = 0;
            sel = 1;
        }
    } else {
        if ((u16)r == 3 && pObj->mState88 == 0 && pObj->mState8C == 0) {
            pObj->mState8C = 1;
            sel = 2;
        } else {
            pObj->mState8C = 0;
        }
    }
    pObj->mCounter++;

    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle;
    if (kind != 1) {
        pHandle = pObj->startSoundById(sel + 0x1C, flag);
        if (pHandle == NULL) {
            return;
        }
    } else {
        pHandle = pObj->startSoundById(sel + 0x2C, flag);
        if (pHandle == NULL) {
            return;
        }
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = -1.0f;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = -1.0f;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }
    pHandle->SetVolume(value, 0);
}
