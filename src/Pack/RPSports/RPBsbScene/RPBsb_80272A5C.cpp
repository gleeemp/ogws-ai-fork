#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Extern Functions
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 flags, s32 arg);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C45A0(void);
extern "C" void fn_8027BF34(void* pObj, void* pArg);
extern "C" void fn_8027BF9C(void* pObj, void* pArg);
extern "C" void fn_8027C000(void* pObj, s32 idx);

// Extern Data
extern "C" f32 lbl_804C3838;
extern "C" u8 lbl_803C6630[];
f32 lbl_804BE37C = -90.0f;
u32 lbl_804BE380 = 10;

/**
 * @brief Empty function
 */
extern "C" void fn_802734A8(void) {}

/**
 * @brief Empty function
 */
extern "C" void fn_802734AC(void) {}

/**
 * @brief Calls the function at 0x801C45A0
 */
extern "C" void fn_80273E28(void) {
    fn_801C45A0();
}

/**
 * @brief Calls the function at 0x801BFD20
 */
extern "C" void fn_80274494(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Calls the function at 0x801BFD20
 */
extern "C" void fn_80274934(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Calls the function at 0x801BFD20
 */
extern "C" void fn_80274CE4(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Empty function
 */
extern "C" void fn_80274AF4(void) {}

/**
 * @brief Empty function
 */
extern "C" void fn_80274AF8(void) {}

/**
 * @brief Returns the message at offset 0x2C
 */
extern "C" RPSysMessage* fn_8027402C(RPBsbGameTextLayout* pObj) {
    return pObj->mpMessage;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80274498(void) {
    return 0;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80274938(void) {
    return 0;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_80274CE8(void) {
    return 0;
}

/**
 * @brief Sets the mode at offset 0x18
 */
extern "C" void fn_80274A18(RPBsbState* pObj) {
    pObj->mMode = 2;
}

//! Object whose virtual function this unit calls
struct Unk8027383C {
    virtual void VF_0x08();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20
    virtual void VF_0x24();  // at 0x24
    virtual void VF_0x28();  // at 0x28
    virtual void VF_0x2C();  // at 0x2C
    virtual void VF_0x30();  // at 0x30
    virtual void VF_0x34();  // at 0x34
    virtual void VF_0x38();  // at 0x38
    virtual void VF_0x3C();  // at 0x3C
};

/**
 * @brief Calls the virtual function at vtable offset 0x3C
 */
extern "C" void fn_8027383C(Unk8027383C* pObj) {
    pObj->VF_0x3C();
}

/**
 * @brief Resets the state and timer
 */
extern "C" void fn_802745B8(RPBsbLytState* pObj) {
    f32 value = 0.0f;

    pObj->mUnk14 = 0;
    pObj->mUnk18 = value;
}

/**
 * @brief Resets the state fields
 */
extern "C" void fn_80274ADC(RPBsbState* pObj) {
    f32 value = 0.0f;

    pObj->mMode = 0;
    pObj->mRequest = 0;
    pObj->mFrame = value;
}

/**
 * @brief Resets the state fields
 */
extern "C" void fn_80274C74(RPBsbTimerState* pObj) {
    f32 value = 0.0f;

    pObj->mState = 0;
    pObj->mpIndex = NULL;
    pObj->mTimer = value;
}

/**
 * @brief Updates the object when its request matches
 */
extern "C" void fn_80274A58(RPBsbState* pObj, s32 idx) {
    if (pObj->mRequest == (s32)lbl_804BE380) {
        fn_8027C000(pObj->mp14, idx);
    }
}

//! Object whose member function pointers this unit calls
struct UnkPmfInner {
    virtual void v0();
};

struct UnkPmfOuter {
    u8 pad_0[0x4];
    UnkPmfInner* mpObj;           // at 0x4
    void (UnkPmfInner::*mpPmf)();  // at 0x8
    void (UnkPmfInner::*mpPmf2)(); // at 0x14
};

/**
 * @brief Calls the member function pointer at offset 0x14
 */
extern "C" void fn_80273448(UnkPmfOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

/**
 * @brief Calls the member function pointer at offset 0x8
 */
extern "C" void fn_80273478(UnkPmfOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

// Static vector of the unit
RPUtlVec3 lbl_804A7A24(80.0f, 0.0f, 80.0f);

/**
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_80272D30(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_80273174(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Object of this unit that extends the layout wrapper
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80274378 : public Unk803C19A8 {
public:
    virtual ~Unk80274378(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80274378::~Unk80274378() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk802745CC : public Unk803C17F8 {
public:
    virtual ~Unk802745CC(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk802745CC::~Unk802745CC() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80274AFC : public Unk803C17F8 {
public:
    virtual ~Unk80274AFC(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80274AFC::~Unk80274AFC() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80274C8C : public Unk803C17F8 {
public:
    virtual ~Unk80274C8C(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80274C8C::~Unk80274C8C() {}

//! Object whose virtual function this unit calls
struct Unk802743D0 {
    virtual void unk08(int arg); // at 0x8
};

// Extern Data
extern "C" Unk802743D0* lbl_804BF818;

/**
 * @brief Releases the global object
 */
extern "C" void fn_802743D0(void) {
    if (lbl_804BF818 != NULL) {
        lbl_804BF818->unk08(1);
    }
    lbl_804BF818 = NULL;
}

/**
 * @brief Dispatches to one of the object's update functions
 */
extern "C" void fn_80274A24(RPBsbState* pObj, s32 arg, void* pArg) {
    if (pObj->mRequest == (s32)lbl_804BE380) {
        if (arg == 0) {
            fn_8027BF9C(pObj->mp14, pArg);
        } else {
            fn_8027BF34(pObj->mp14, pArg);
        }
    }
}

//! Object holding ten entries
struct Unk80273E2C {
    u8 pad_0[0x30];    // at 0x00
    void* entries[10]; // at 0x30
};

/**
 * @brief Tests whether one of the ten entries is ready
 */
extern "C" s32 fn_80273E2C(Unk80273E2C* pObj) {
    for (s32 i = 0; i < 10; i++) {
        if (fn_801BFD0C(pObj->entries[i]) != 0) {
            return 1;
        }
    }
    return 0;
}

//! Entry whose virtual function this unit calls
struct Unk80273DBC {
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
};

//! Object holding ten entries
struct Unk80273DBCObj {
    u8 pad_0[0x30];       // at 0x00
    Unk80273DBC* entries[10]; // at 0x30
};

/**
 * @brief Releases the ten entries
 */
extern "C" void fn_80273DBC(Unk80273DBCObj* pObj) {
    for (s32 i = 0; i < 10; i++) {
        pObj->entries[i]->VF_0x24();
    }
    fn_801BFD20(pObj);
}

/**
 * @brief Constructor
 */
extern "C" RPBsbState* fn_80274B54(RPBsbState* pObj) {
    fn_801BFE4C(pObj);
    f32 value = 0.0f;
    pObj->mUnk14 = 0;
    // The constructor's implicit vtable store; the unit owns lbl_803C6630 as data.
    *(void**)pObj = lbl_803C6630;
    pObj->mMode = 0;
    pObj->mFrame = value;
    pObj->mRequest = 0;
    return pObj;
}

/**
 * @brief Updates the object when it is not ready
 */
extern "C" void fn_80274A74(RPBsbStateVt* pObj, s32 arg) {
    pObj->unk14(arg);

    if (fn_801BFD0C(pObj) == 0) {
        pObj->mRequest = arg;
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

// ---- retry functions ----
extern "C" void fn_801C46AC(void* pObj);
extern "C" u8 lbl_803C65C0[];
extern "C" f32 lbl_804C38A0;

/**
 * @brief Creates the global object
 */
extern "C" void fn_80274414(void) {
    RPBsbGameTextLayout* pObj = (RPBsbGameTextLayout*)::operator new(0x5c);

    if (pObj != NULL) {
        fn_801C46AC(pObj);
        // The constructor's implicit vtable store; the unit owns lbl_803C65C0 as data.
        pObj->mpVTable = lbl_803C65C0;
        pObj->mpMessage = NULL;
        pObj->mUnk58 = 0;
        pObj->mpEntries[0] = NULL;
        pObj->mpEntries[1] = NULL;
        pObj->mpEntries[2] = NULL;
        pObj->mpEntries[3] = NULL;
        pObj->mpEntries[4] = NULL;
        pObj->mpEntries[5] = NULL;
        pObj->mpEntries[6] = NULL;
        pObj->mpEntries[7] = NULL;
        pObj->mpEntries[8] = NULL;
        pObj->mpEntries[9] = NULL;
    }
    lbl_804BF818 = (Unk802743D0*)pObj;
}

#include <nw4r/snd.h>

//! Object whose virtual function this unit calls
struct Unk80273950 {
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual nw4r::snd::SoundHandle* VF_0x3C(s32 arg); // at 0x3C
};

/**
 * @brief Writes a variable to the sequence sound
 */
extern "C" void fn_80273950(Unk80273950* pObj, s8 arg) {
    nw4r::snd::SoundHandle* pHandle;

    if (arg == 0) {
        pHandle = pObj->VF_0x3C(0x40);
    } else {
        pHandle = pObj->VF_0x3C(0x3f);
    }

    if (pHandle != NULL) {
        nw4r::snd::SeqSoundHandle handle(pHandle);
        handle.WriteVariable(0, arg);
    }
}

//! Entry whose id this unit tests
struct Unk80273E8CId {
    s32 mId; // at 0x0
};

//! Entry holding an id object
struct Unk80273E8CEntry {
    u8 pad_0[0x60];           // at 0x00
    Unk80273E8CId* mpId;     // at 0x60
};

//! Object holding ten entries
struct Unk80273E8CObj {
    u8 pad_0[0x30];              // at 0x00
    Unk80273E8CEntry* entries[10]; // at 0x30
};

/**
 * @brief Tests whether one of the ten entries has the given id
 */
extern "C" s32 fn_80273E8C(Unk80273E8CObj* pObj, s32 arg) {
    for (s32 i = 0; i < 10; i++) {
        Unk80273E8CEntry* pEntry = pObj->entries[i];

        if (fn_801BFD0C(pEntry) != 0) {
            s32 id = pEntry->mpId != NULL ? pEntry->mpId->mId : 0;
            if (arg == id) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" void fn_8027C844(void* pObj, void* pArg);
extern "C" void fn_8027C8E8(void* pObj, void* pArg);
extern "C" void fn_8027C7A0(void* pObj, void* pArg);

/**
 * @brief Computes a clamped value and forwards it to the inner object
 */
extern "C" f32 fn_802734E0(RPBsbSoundObject* pObj, s32 arg4, s32 arg5, f32 farg) {
    RPBsbSoundValueHolder* pO;
    f32 value;

    pObj->mUnk80 = arg5;
    pO = pObj->unk5C(arg4, 0);
    if (pO != NULL) {
        value = 0.7f * farg + 0.3f;
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        if (pO->mpValue != NULL) {
            value = pO->mpValue->unk38(value, 0);
        }
    }
    return value;
}

/**
 * @brief Scales and clamps a value, then forwards it to the inner object
 */
extern "C" f32 fn_80273638(RPBsbSoundObject* pObj, s32 arg4, f32 farg) {
    RPBsbSoundValueHolder* pO;
    f32 value;

    if (!(farg < lbl_804C38A0)) {
        pO = pObj->unk7C(arg4, 0);
        if (pO != NULL) {
            value = 0.6f * farg + 0.4f;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            if (pO->mpValue != NULL) {
                value = pO->mpValue->unk38(value, 0);
            }
        }
    }
    return value;
}

/**
 * @brief Advances the timer and dispatches on the mode at 0x18
 */
extern "C" s32 fn_80274BA8(RPBsbTimerState* pObj) {
    switch (pObj->mState) {
    case 0:
        pObj->mTimer = 0.0f;
        break;
    case 1:
        pObj->mTimer += 1.0f;
        if (pObj->mTimer > pObj->mLimit) {
            switch (pObj->mMode) {
            case 0:
                fn_8027C844(pObj->mpDispatch, pObj->mpIndex);
                break;
            case 1:
                fn_8027C8E8(pObj->mpDispatch, pObj->mpIndex);
                break;
            case 2:
                fn_8027C7A0(pObj->mpDispatch, pObj->mpIndex);
                break;
            }
            pObj->mState = 0;
        }
        break;
    }
    return 0;
}

#include <Pack/RPKernel/RPSysLytTextBox.h>

extern "C" void* fn_801C4528(void* pObj, s32 color);

/**
 * @brief Sets two messages on the textbox for the colour in the argument
 */
extern "C" void fn_80273B90(RPBsbGameTextLayout* pObj, RPBsbGameTextMsgArg* pArg) {
    s32 color = 0;

    switch (pArg->unk4) {
    case 0:
        color = 0;
        break;
    case 1:
        color = 2;
        break;
    case 2:
        color = 4;
        break;
    case 3:
        color = 6;
        break;
    case 4:
        color = 8;
        break;
    }
    ((RPSysLytTextBox*)fn_801C4528(pObj, color))
        ->setMessage(pObj->mpMessage, pArg->unk8, pArg->unkC, 0);
    ((RPSysLytTextBox*)fn_801C4528(pObj, color + 1))
        ->setMessage(pObj->mpMessage, pArg->unk8, pArg->unkC, 0);
}

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pTextBox);
extern "C" u8 lbl_8038CEB0[];

/**
 * @brief Finds the ten text boxes of the layout and registers them
 */
extern "C" void fn_80273C6C(RPBsbGameTextLayout* pObj) {
    const char* pNames = (const char*)lbl_8038CEB0;

    fn_801C43D0(pObj, 0, pObj->mpLayout->findTextBox(pNames + 0xD7));
    fn_801C43D0(pObj, 1, pObj->mpLayout->findTextBox(pNames + 0xE4));
    fn_801C43D0(pObj, 2, pObj->mpLayout->findTextBox(pNames + 0xF1));
    fn_801C43D0(pObj, 3, pObj->mpLayout->findTextBox(pNames + 0xFF));
    fn_801C43D0(pObj, 4, pObj->mpLayout->findTextBox(pNames + 0x10D));
    fn_801C43D0(pObj, 5, pObj->mpLayout->findTextBox(pNames + 0x117));
    fn_801C43D0(pObj, 6, pObj->mpLayout->findTextBox(pNames + 0x121));
    fn_801C43D0(pObj, 7, pObj->mpLayout->findTextBox(pNames + 0x12E));
    fn_801C43D0(pObj, 8, pObj->mpLayout->findTextBox(pNames + 0x13B));
    fn_801C43D0(pObj, 9, pObj->mpLayout->findTextBox(pNames + 0x147));
}

extern "C" void* fn_801C4538(void* pObj, s32 idx);
extern "C" void fn_801C4308(void* pObj, const char* pStr);

/**
 * @brief Unbinds the animations and resets the five animation objects
 */
extern "C" void fn_80274034(RPBsbGameTextLayout* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    fn_801C4308(fn_801C4538(pObj, 0), (const char*)lbl_8038CEB0 + 0x153);
    fn_801C4308(fn_801C4538(pObj, 1), (const char*)lbl_8038CEB0 + 0x160);
    fn_801C4308(fn_801C4538(pObj, 2), (const char*)lbl_8038CEB0 + 0x16E);
    fn_801C4308(fn_801C4538(pObj, 3), (const char*)lbl_8038CEB0 + 0x178);
    fn_801C4308(fn_801C4538(pObj, 4), (const char*)lbl_8038CEB0 + 0x185);

    for (s32 i = 0; i < 5; i++) {
        RPSysLytAnmObj* pAnm = ((RPBsbAnmEntry*)fn_801C4538(pObj, i))->mpAnmObj;

        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        ((RPBsbAnmEntry*)fn_801C4538(pObj, i))->mpAnmObj->mFrameCtrl.mIsEnabled = 0;
    }
}

/**
 * @brief Initializes the first free entry of the ten-entry array
 */
//! Pane moved by this function
struct Unk802739E0Pane {
    u8 pad_00[0x2C];     // at 0x00
    nw4r::math::VEC3 mTranslate; // at 0x2C
};


// TODO(fork): dont_inline stands in for the call fn_802739E0 makes to fn_80273B90, which -inline
// deferred inlines (fn_802739E0 is its only caller).
#pragma dont_inline on

/**
 * @brief Initializes the first free entry of the ten-entry array
 */
extern "C" void fn_802739E0(RPBsbGameTextLayout* pObj, RPBsbGameTextMsgArg* pArg,
                            void* argV) {
    for (s32 i = 0; i < 10; i++) {
        RPBsbGameTextEntry* pEntry = pObj->mpEntries[i];

        if (fn_801BFD0C(pEntry) != 0) {
            continue;
        }
        pEntry->unk14();
        pEntry->mpUnk60 = pArg;
        void* pAnm = NULL;

        switch (pArg->unk4) {
        case 0:
            pAnm = fn_801C4538(pObj, 0);
            break;
        case 1:
            pAnm = fn_801C4538(pObj, 1);
            break;
        case 2:
            pAnm = fn_801C4538(pObj, 2);
            break;
        case 3:
            pAnm = fn_801C4538(pObj, 3);
            break;
        case 4:
            pAnm = fn_801C4538(pObj, 4);
            break;
        }
        pEntry->mpUnk64 = pAnm;
        pEntry->mUnk1C = (u8)(u32)argV;
        fn_80273B90(pObj, pArg);

        if (pArg->unk18 != 0) {
            nw4r::math::_VEC3 v;

            v.y = lbl_804BE37C;
            v.x = 0.0f;
            v.z = 0.0f;
            Unk802739E0Pane* pPane = (Unk802739E0Pane*)pObj->mpLayout->findPane(
                (const char*)lbl_8038CEB0 + 0xCE);

            pPane->mTranslate.x = v.x;
            pPane->mTranslate.y = v.y;
            pPane->mTranslate.z = v.z;
        } else {
            nw4r::math::_VEC3 v;

            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            Unk802739E0Pane* pPane = (Unk802739E0Pane*)pObj->mpLayout->findPane(
                (const char*)lbl_8038CEB0 + 0xCE);

            pPane->mTranslate.x = v.x;
            pPane->mTranslate.y = v.y;
            pPane->mTranslate.z = v.z;
        }
        fn_801BFD48(pEntry, 0x4000, 0);
        break;
    }
}

#pragma dont_inline off

// ---- T11749 batch ----

#include <Pack/RPKernel/RPSysMessage.h>

extern "C" void fn_8027C028(void* pObj);
extern "C" void fn_8027C034(void* pObj);
extern "C" f32 lbl_804BE384;

/**
 * @brief Advances the state machine of the object
 */
extern "C" s32 fn_80274940(RPBsbState* pObj) {
    switch (pObj->mMode) {
    case 0:
        if (pObj->mRequest == (s32)lbl_804BE380) {
            fn_8027C034(pObj->mp14);
        }
        pObj->mMode++;
        break;
    case 2:
        if (pObj->mRequest == (s32)lbl_804BE380) {
            fn_8027C028(pObj->mp14);
        }
        pObj->mFrame = 1.0f;
        pObj->mMode++;
        break;
    case 3:
        pObj->mFrame -= lbl_804BE384;
        if (pObj->mFrame < 0.0f) {
            pObj->mFrame = 0.0f;
            pObj->mMode++;
            fn_801BFD20(pObj);
        }
        break;
    }
    return 0;
}

// ---- retry functions ----
extern "C" f32 lbl_804C3838;
extern "C" RPBsbInputMode* lbl_804BF708;
extern "C" void* lbl_804BF740;
extern "C" void* fn_801F9390(void* pMgr, int idx);
extern "C" f32 fn_801F8360(void* p, int idx);
extern "C" f32 fn_801BEB1C(f32 v);

/**
 * @brief Updates the timer of the object from the current input value
 */
extern "C" void fn_802731B4(RPBsbTimer* pObj) {
    if (lbl_804BF708 == NULL) {
        return;
    }
    switch (lbl_804BF708->mMode) {
    case 2: {
        void* p = fn_801F9390(lbl_804BF740, 0);
        f32 f30 = 0.0f;
        f32 f31 = fn_801F8360(p, 0);
        if (f31 > 0.0f && f31 < 1200.0f) {
            f30 = fn_801BEB1C(100.0f) - 50.0f;
        }
        f32 f = (f31 + f30) / 1200.0f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pObj->mValue = f;
        break;
    }
    }
}

/**
 * @brief Initializes the timer object and clears its entry array
 *
 */
// TODO(fork): 76.77% registers: the loop setup schedules before the scalar stores.
extern "C" void fn_80273290(RPBsbTimer* pObj) {
    RPBsbTimerEntry* pEntry;
    RPBsbTimerEntry* pEnd;

    pObj->mpUnk00 = NULL;
    pObj->mpUnk04 = NULL;
    pObj->mUnk10 = 0;
    pObj->mUnk14 = 0;
    pObj->mValue = 0.0f;
    pObj->mUnk1C = 0;
    pObj->mUnk20 = 0;
    pObj->mUnk21 = 0;
    pObj->mUnk22 = 0;

    pEnd = pObj->mEntries + 1;
    for (pEntry = pObj->mEntries; pEntry < pEnd; pEntry++) {
        pEntry->mUnk00 = 0;
        pEntry->mUnk04 = 0;
        pEntry->mUnk05 = 0;
        pEntry->mUnk06 = 0;
    }

    pObj->mpUnk0C = NULL;
    pObj->mpUnk08 = NULL;
}



//! Entry of the table initialized by fn_80274624
struct Unk804A7A98Entry {
    s32 unk0;  // at 0x0
    s32 unk4;  // at 0x4
    s32 unk8;  // at 0x8
    s32 unkC;  // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    u8 unk18;  // at 0x18
};

extern "C" Unk804A7A98Entry lbl_804A7A98[22];

/**
 * @brief Initializes the 22-entry table at 0x804A7A98
 */
extern "C" void fn_80274624(void) {
    lbl_804A7A98[0].unk0 = 0x1;
    lbl_804A7A98[0].unk4 = 0x2;
    lbl_804A7A98[0].unk8 = 0x5780;
    lbl_804A7A98[0].unkC = 0x0;
    lbl_804A7A98[0].unk10 = 0.0f;
    lbl_804A7A98[0].unk14 = 0.0f;
    lbl_804A7A98[0].unk18 = 0x0;
    lbl_804A7A98[1].unk0 = 0x2;
    lbl_804A7A98[1].unk4 = 0x2;
    lbl_804A7A98[1].unk8 = 0x5780;
    lbl_804A7A98[1].unkC = 0x1;
    lbl_804A7A98[1].unk10 = 0.0f;
    lbl_804A7A98[1].unk14 = 0.0f;
    lbl_804A7A98[1].unk18 = 0x0;
    lbl_804A7A98[2].unk0 = 0x3;
    lbl_804A7A98[2].unk4 = 0x4;
    lbl_804A7A98[2].unk8 = 0x578a;
    lbl_804A7A98[2].unkC = 0x0;
    lbl_804A7A98[2].unk10 = 0.0f;
    lbl_804A7A98[2].unk14 = 60.0f;
    lbl_804A7A98[2].unk18 = 0x0;
    lbl_804A7A98[3].unk0 = 0x4;
    lbl_804A7A98[3].unk4 = 0x4;
    lbl_804A7A98[3].unk8 = 0x578a;
    lbl_804A7A98[3].unkC = 0x1;
    lbl_804A7A98[3].unk10 = 0.0f;
    lbl_804A7A98[3].unk14 = 60.0f;
    lbl_804A7A98[3].unk18 = 0x0;
    lbl_804A7A98[4].unk0 = 0x5;
    lbl_804A7A98[4].unk4 = 0x4;
    lbl_804A7A98[4].unk8 = 0x578a;
    lbl_804A7A98[4].unkC = 0x2;
    lbl_804A7A98[4].unk10 = 0.0f;
    lbl_804A7A98[4].unk14 = 60.0f;
    lbl_804A7A98[4].unk18 = 0x0;
    lbl_804A7A98[5].unk0 = 0x6;
    lbl_804A7A98[5].unk4 = 0x4;
    lbl_804A7A98[5].unk8 = 0x578a;
    lbl_804A7A98[5].unkC = 0x3;
    lbl_804A7A98[5].unk10 = 0.0f;
    lbl_804A7A98[5].unk14 = 60.0f;
    lbl_804A7A98[5].unk18 = 0x0;
    lbl_804A7A98[6].unk0 = 0x7;
    lbl_804A7A98[6].unk4 = 0x0;
    lbl_804A7A98[6].unk8 = 0x5668;
    lbl_804A7A98[6].unkC = 0x0;
    lbl_804A7A98[6].unk10 = 0.0f;
    lbl_804A7A98[6].unk14 = 0.0f;
    lbl_804A7A98[6].unk18 = 0x0;
    lbl_804A7A98[7].unk0 = 0x8;
    lbl_804A7A98[7].unk4 = 0x0;
    lbl_804A7A98[7].unk8 = 0x5668;
    lbl_804A7A98[7].unkC = 0x1;
    lbl_804A7A98[7].unk10 = 0.0f;
    lbl_804A7A98[7].unk14 = 0.0f;
    lbl_804A7A98[7].unk18 = 0x1;
    lbl_804A7A98[8].unk0 = 0x9;
    lbl_804A7A98[8].unk4 = 0x0;
    lbl_804A7A98[8].unk8 = 0x5668;
    lbl_804A7A98[8].unkC = 0x2;
    lbl_804A7A98[8].unk10 = 0.0f;
    lbl_804A7A98[8].unk14 = 0.0f;
    lbl_804A7A98[8].unk18 = 0x1;
    lbl_804A7A98[9].unk0 = 0xa;
    lbl_804A7A98[9].unk4 = 0x0;
    lbl_804A7A98[9].unk8 = 0x5668;
    lbl_804A7A98[9].unkC = 0x3;
    lbl_804A7A98[9].unk10 = 0.0f;
    lbl_804A7A98[9].unk14 = 0.0f;
    lbl_804A7A98[9].unk18 = 0x1;
    lbl_804A7A98[10].unk0 = 0xb;
    lbl_804A7A98[10].unk4 = 0x0;
    lbl_804A7A98[10].unk8 = 0x5668;
    lbl_804A7A98[10].unkC = 0x4;
    lbl_804A7A98[10].unk10 = 0.0f;
    lbl_804A7A98[10].unk14 = 0.0f;
    lbl_804A7A98[10].unk18 = 0x0;
    lbl_804A7A98[11].unk0 = 0xc;
    lbl_804A7A98[11].unk4 = 0x0;
    lbl_804A7A98[11].unk8 = 0x5668;
    lbl_804A7A98[11].unkC = 0x5;
    lbl_804A7A98[11].unk10 = 0.0f;
    lbl_804A7A98[11].unk14 = 0.0f;
    lbl_804A7A98[11].unk18 = 0x0;
    lbl_804A7A98[12].unk0 = 0xd;
    lbl_804A7A98[12].unk4 = 0x1;
    lbl_804A7A98[12].unk8 = 0x565e;
    lbl_804A7A98[12].unkC = 0x0;
    lbl_804A7A98[12].unk10 = 0.0f;
    lbl_804A7A98[12].unk14 = 0.0f;
    lbl_804A7A98[12].unk18 = 0x0;
    lbl_804A7A98[13].unk0 = 0xe;
    lbl_804A7A98[13].unk4 = 0x1;
    lbl_804A7A98[13].unk8 = 0x565e;
    lbl_804A7A98[13].unkC = 0x1;
    lbl_804A7A98[13].unk10 = 0.0f;
    lbl_804A7A98[13].unk14 = 0.0f;
    lbl_804A7A98[13].unk18 = 0x0;
    lbl_804A7A98[14].unk0 = 0xf;
    lbl_804A7A98[14].unk4 = 0x1;
    lbl_804A7A98[14].unk8 = 0x565e;
    lbl_804A7A98[14].unkC = 0x2;
    lbl_804A7A98[14].unk10 = 0.0f;
    lbl_804A7A98[14].unk14 = 0.0f;
    lbl_804A7A98[14].unk18 = 0x0;
    lbl_804A7A98[15].unk0 = 0x10;
    lbl_804A7A98[15].unk4 = 0x1;
    lbl_804A7A98[15].unk8 = 0x565e;
    lbl_804A7A98[15].unkC = 0x3;
    lbl_804A7A98[15].unk10 = 0.0f;
    lbl_804A7A98[15].unk14 = 0.0f;
    lbl_804A7A98[15].unk18 = 0x0;
    lbl_804A7A98[16].unk0 = 0x11;
    lbl_804A7A98[16].unk4 = 0x3;
    lbl_804A7A98[16].unk8 = 0x5672;
    lbl_804A7A98[16].unkC = 0x0;
    lbl_804A7A98[16].unk10 = 0.0f;
    lbl_804A7A98[16].unk14 = 0.0f;
    lbl_804A7A98[16].unk18 = 0x1;
    lbl_804A7A98[17].unk0 = 0x12;
    lbl_804A7A98[17].unk4 = 0x3;
    lbl_804A7A98[17].unk8 = 0x5672;
    lbl_804A7A98[17].unkC = 0x1;
    lbl_804A7A98[17].unk10 = 0.0f;
    lbl_804A7A98[17].unk14 = 0.0f;
    lbl_804A7A98[17].unk18 = 0x1;
    lbl_804A7A98[18].unk0 = 0x13;
    lbl_804A7A98[18].unk4 = 0x3;
    lbl_804A7A98[18].unk8 = 0x5672;
    lbl_804A7A98[18].unkC = 0x2;
    lbl_804A7A98[18].unk10 = 0.0f;
    lbl_804A7A98[18].unk14 = 0.0f;
    lbl_804A7A98[18].unk18 = 0x0;
    lbl_804A7A98[19].unk0 = 0x14;
    lbl_804A7A98[19].unk4 = 0x3;
    lbl_804A7A98[19].unk8 = 0x5672;
    lbl_804A7A98[19].unkC = 0x3;
    lbl_804A7A98[19].unk10 = 0.0f;
    lbl_804A7A98[19].unk14 = 0.0f;
    lbl_804A7A98[19].unk18 = 0x0;
    lbl_804A7A98[20].unk0 = 0x15;
    lbl_804A7A98[20].unk4 = 0x3;
    lbl_804A7A98[20].unk8 = 0x5672;
    lbl_804A7A98[20].unkC = 0x4;
    lbl_804A7A98[20].unk10 = 0.0f;
    lbl_804A7A98[20].unk14 = 0.0f;
    lbl_804A7A98[20].unk18 = 0x0;
    lbl_804A7A98[21].unk0 = 0x0;
    lbl_804A7A98[21].unk4 = 0x0;
    lbl_804A7A98[21].unk8 = 0x0;
    lbl_804A7A98[21].unkC = 0x0;
    lbl_804A7A98[21].unk10 = 0.0f;
    lbl_804A7A98[21].unk14 = 0.0f;
    lbl_804A7A98[21].unk18 = 0x0;
}

/**
 * @brief Finds the entry of the message table with the given key
 */
static Unk804A7A98Entry* Find80273F24(s32 key) {
    Unk804A7A98Entry* pEntry = lbl_804A7A98;
    s32 i = 0;

    while (pEntry->unk0 != 0) {
        if (key == pEntry->unk0) {
            return &lbl_804A7A98[i];
        }
        pEntry++;
        i++;
    }
    return NULL;
}

/**
 * @brief Looks up the message entry and passes it to fn_802739E0
 */
extern "C" void fn_80273F24(RPBsbGameTextLayout* pObj, s32 arg, void* arg2) {
    Unk804A7A98Entry* pEntry = Find80273F24(arg);
    Unk804A7A98Entry* pEntry2 = Find80273F24(arg);
    const wchar_t* pMsg = NULL;

    if (pEntry2->unk8 != 0 || pEntry2->unkC != 0) {
        pMsg = pObj->mpMessage->GetMsg(pEntry2->unk8, pEntry2->unkC);
    }
    if (pMsg != NULL) {
        fn_802739E0(pObj, (RPBsbGameTextMsgArg*)pEntry, arg2);
    }
}

/**
 * @brief Scales and clamps a sound value and forwards it to the holder
 */
extern "C" void fn_8027357C(RPBsbSoundObject* pObj, u32 arg4, s32 arg5, f32 farg) {
    RPBsbSoundValueHolder* pO;
    f32 value;

    pObj->mUnk80 = arg5;
    pO = pObj->unk5C(arg4, 0);
    if (pO != NULL) {
        value = farg;
        if (arg4 - 0x10 > 1) {
            value = 0.6f * value + 0.4f;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        if (pO->mpValue != NULL) {
            pO->mpValue->unk38(value, 0);
        }
    }
}

extern "C" void fn_801C41F0(void* pObj);
extern "C" void fn_801C40C4(void* pObj);
extern "C" f32 lbl_804BE378;

//! Object advanced by fn_802744A0
struct Unk802744A0Obj {
    u8 pad_00[0x14];       // at 0x00
    s32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    u8 unk1C;              // at 0x1C
    u8 pad_1D[0x60 - 0x1D]; // at 0x1D
    u8* mp60;              // at 0x60
    u8* mp64;              // at 0x64
};

/**
 * @brief Advances the animation state machine
 */
extern "C" s32 fn_802744A0(Unk802744A0Obj* pObj) {
    f32 timer = pObj->unk18 + lbl_804BE378;

    pObj->unk18 = timer;
    switch (pObj->unk14) {
    case 0:
        if (timer > *(f32*)(pObj->mp60 + 0x10)) {
            fn_801C41F0(pObj->mp64);
            pObj->unk18 = 0.0f;
            pObj->unk14++;
        }
        break;
    case 1:
        if (timer > 30.0f) {
            fn_801C40C4(pObj->mp64);
            pObj->unk18 = 0.0f;
            pObj->unk14++;
        }
        break;
    case 2:
        if (pObj->unk1C == 0 && timer > *(f32*)(pObj->mp60 + 0x14)) {
            ((RPSysLytAnmObj*)*(void**)(pObj->mp64 + 4))->play(-1);
            pObj->unk14++;
        }
        break;
    case 3:
        if ((*(u8*)(*(u8**)(pObj->mp64 + 4) + 5) & 1) != 0) {
            fn_801BFD20(pObj);
        }
        break;
    }
    return 1;
}

extern "C" void fn_801C446C(void* pObj, s32 arg1, s32 arg2);
extern "C" u8 lbl_803C65F0[];
extern "C" const wchar_t lbl_803C6618[];
extern "C" int swprintf(wchar_t* pBuf, u32 size, const wchar_t* pFmt, ...);

//! Entry created ten times by fn_802742B8
struct Unk802742B8Obj {
    u8 pad_00[0x14];   // at 0x00
    s32 unk14;         // at 0x14
    f32 unk18;         // at 0x18
    u8 unk1C;          // at 0x1C
    u8 pad_1D;         // at 0x1D
    wchar_t buf[0x21]; // at 0x1E
    void* unk60;       // at 0x60
    void* unk64;       // at 0x64
    void* unk68;       // at 0x68
};

/**
 * @brief Creates ten entries and stores them in the array at 0x30
 */
extern "C" void fn_802742B8(RPBsbGameTextLayout* pObj) {
    Unk802742B8Obj* pNew;
    s32 i;
    f32 value;

    fn_801C446C(pObj, 5, 0xa);
    value = 0.0f;
    for (i = 0; i < 10; i++) {
        pNew = (Unk802742B8Obj*)::operator new(0x6c);

        if (pNew != NULL) {
            fn_801BFE4C(pNew);
            *(void**)pNew = lbl_803C65F0;
            pNew->unk14 = 0;
            pNew->unk18 = value;
            pNew->unk1C = 0;
            pNew->unk60 = 0;
            pNew->unk64 = 0;
            pNew->unk68 = 0;
            swprintf(pNew->buf, 0x1e, lbl_803C6618);
        }
        pObj->mpEntries[i] = (RPBsbGameTextEntry*)pNew;
    }
}

/**
 * @brief Scales, clamps and forwards a sound value chosen by the sound index
 */
extern "C" void fn_802736DC(RPBsbSoundObject* pObj, s32 arg, f32 farg) {
    RPBsbSoundValueHolder* pO = NULL;

    switch (arg) {
    case 0:
        pO = pObj->unk60(0x14, 0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        pO = pObj->unk60(0x14, 0);
        break;
    case 5:
    case 8:
    case 9:
        pO = pObj->unk60(0x12, 0);
        break;
    case 6:
    case 7:
        pO = pObj->unk60(0x13, 0);
        break;
    case 0xA:
    case 0xB:
    case 0xC:
        pO = pObj->unk60(0x15, 0);
        break;
    }

    if (pO != NULL) {
        f32 value = 0.3f * farg + 0.7f;

        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        if (pO->mpValue != NULL) {
            pO->mpValue->unk38(value, 0);
        }
    }
}

//! Object whose own vtable slot at 0x4C fn_8027384C calls
class Unk8027384CObj {
public:
    virtual void unk08(); // at 0x08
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
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual RPBsbSoundValueHolder* unk4C(s32 arg); // at 0x4C

    char unk04[0x50 - 0x04]; // at 0x04, after the vtable pointer
    char unk50[0x6C - 0x50]; // at 0x50
    f32 mUnk6C;             // at 0x6C
    f32 mUnk70;             // at 0x70
    s32 mUnk74;             // at 0x74
};

/**
 * @brief Interpolates the sound value towards its target and forwards it
 */
extern "C" void fn_8027384C(Unk8027384CObj* pObj, f32 value) {
    if (value != pObj->mUnk6C) {
        pObj->mUnk70 = pObj->mUnk6C;
        pObj->mUnk74 = 1;
    }

    s32 count = pObj->mUnk74;
    f32 result;

    if (count != 0) {
        f32 prev = pObj->mUnk70;

        count++;
        result = (f32)count * ((value - prev) / 60.0f) + prev;
        pObj->mUnk74 = count;
    } else {
        result = value;
    }
    if (count > 0x3C) {
        pObj->mUnk74 = 0;
    }
    pObj->mUnk6C = value;

    RPBsbSoundValueHolder* pO = pObj->unk4C(0x32);

    if (pO != NULL) {
        if (result < 0.0f) {
            result = 0.0f;
        }
        if (result > 1.0f) {
            result = 1.0f;
        }
        if (pO->mpValue != NULL) {
            pO->mpValue->unk38(result, 0);
        }
    }
}

#include <Pack/RPSystem/RPSysResourceManager.h>

//! Entry of the array whose message pointer fn_80274158 sets
struct Unk80274158Sub {
    u8 pad_00[0x68];     // at 0x0
    RPSysMessage* mpMsg; // at 0x68
};

//! Object constructed by fn_80274158
class Unk80274158Obj {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28(); // at 0x28

    RPSysMessage* mpMsg;       // at 0x2C
    Unk80274158Sub* mpSub[10]; // at 0x30
};

extern "C" void* lbl_804BE358;
extern "C" void* lbl_804BE35C;
extern "C" void* lbl_804BE360;
extern "C" void* lbl_804BE364;
extern "C" void* lbl_804BE368;
extern "C" void* lbl_804BE36C;
extern "C" void* lbl_804BE370;
extern "C" void* lbl_804BE374;
extern "C" void fn_801C45D4(void* pObj, void* p1, void* p2);
extern "C" void* fn_801C43E4(void* pObj, s32 idx, void* p3, s32 arg3);

/**
 * @brief Creates the message of the object and binds its layout entries
 */
extern "C" void fn_80274158(Unk80274158Obj* pObj) {
    RPSysMessage* pResource = (RPSysMessage*)RPSysResourceManager::GetMessageResource(
        (const char*)lbl_804BE358);

    pObj->mpMsg = new RPSysMessage(pResource, NULL);
    pObj->mpSub[0]->mpMsg = pObj->mpMsg;
    pObj->mpSub[1]->mpMsg = pObj->mpMsg;
    pObj->mpSub[2]->mpMsg = pObj->mpMsg;
    pObj->mpSub[3]->mpMsg = pObj->mpMsg;
    pObj->mpSub[4]->mpMsg = pObj->mpMsg;
    pObj->mpSub[5]->mpMsg = pObj->mpMsg;
    pObj->mpSub[6]->mpMsg = pObj->mpMsg;
    pObj->mpSub[7]->mpMsg = pObj->mpMsg;
    pObj->mpSub[8]->mpMsg = pObj->mpMsg;
    pObj->mpSub[9]->mpMsg = pObj->mpMsg;

    fn_801C45D4(pObj, lbl_804BE35C, lbl_804BE360);
    fn_801C43E4(pObj, 0, lbl_804BE364, -1);
    fn_801C43E4(pObj, 1, lbl_804BE368, -1);
    fn_801C43E4(pObj, 2, lbl_804BE36C, -1);
    fn_801C43E4(pObj, 3, lbl_804BE370, -1);
    fn_801C43E4(pObj, 4, lbl_804BE374, -1);
    pObj->VF_0x28();
}

// ---- fn_80272A5C ----

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

extern "C" void fn_8025749C(nw4r::math::VEC3* pOut, void* pIn);
extern "C" Unk8026F108* fn_80278D34(u8* pThis, void* arg1, nw4r::math::VEC3* pVec,
                                    s32 index);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" u8 lbl_803C6548[];
extern "C" u8 lbl_803C6520[];
extern "C" u8 lbl_803C64F8[];

//! Sound actor fn_80272A5C creates at 0x134
class RPBsb80272A5CSnd : public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    RPBsb80272A5CSnd() : TRPSndAudioActorBaseWithHandles<4, 4>(1) {
        mUnk70 = 0.0f;
        mUnk6C = 0.0f;
        mUnk74 = 0;
    }

    virtual void stopSound(u32, int) {}
    virtual void stopSound(unsigned int, int) {}
    virtual void stopSound(const char*, int) {}
    virtual void stopAllSound(int) {}
    virtual void setActorVolume(f32, int) {}
    virtual void update() {}

    s32 mUnk68; // at 0x68
    f32 mUnk6C; // at 0x6C
    f32 mUnk70; // at 0x70
    s32 mUnk74; // at 0x74
};

//! Object fn_80272A5C creates at 0xEC (vtable lbl_803C6548)
class Unk80272A5CEC {
public:
    char unk00[0x14 - 0x00]; // at 0x0
    s32 mUnk14;             // at 0x14
    f32 mUnk18;             // at 0x18
    s32 mUnk1C;             // at 0x1C
    s32 mUnk20;             // at 0x20
    s32 mUnk24;             // at 0x24
    s32 mUnk28;             // at 0x28
    s32 mUnk2C;             // at 0x2C
    s32 mUnk30;             // at 0x30
    s32 mUnk34;             // at 0x34
};

//! Object fn_80272A5C creates at 0x138 (vtable lbl_803C6520)
class Unk80272A5C138 {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC

    char unk04[0x14 - 0x04]; // at 0x4
    Unk803C76C8* mp14;      // at 0x14
    s32 mUnk18;             // at 0x18
    s32 mUnk1C;             // at 0x1C
    s32 mUnk20;             // at 0x20
    s32 mUnk24;             // at 0x24
    u8 mUnk28;              // at 0x28
    char unk29[0x2C - 0x29]; // at 0x29
    f32 mUnk2C;             // at 0x2C
};

void Unk80272A5C138::unk08() {}
void Unk80272A5C138::unk0C() {}

//! Object fn_80272A5C creates at 0x13C (vtable lbl_803C64F8)
class Unk80272A5C13C {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC

    char unk04[0x14 - 0x04]; // at 0x4
    Unk803C76F0* mp14;      // at 0x14
    s32 mUnk18;             // at 0x18
    s32 mUnk1C;             // at 0x1C
};

void Unk80272A5C13C::unk08() {}
void Unk80272A5C13C::unk0C() {}

//! Object constructed by fn_80272A5C
class Unk80272A5CObj {
public:
    char unk00[0xEC]; // at 0x0
    Unk80272A5CEC* mpEC; // at 0xEC
    char unkF0[0x100 - 0xF0]; // at 0xF0
    void** mp100;    // at 0x100
    u32 mUnk104;     // at 0x104
    Unk8026F108* mp108; // at 0x108
    Unk8026F108* mp10C; // at 0x10C
    void* mp110;     // at 0x110
    void* mp114;     // at 0x114
    char unk118[0x134 - 0x118]; // at 0x118
    RPBsb80272A5CSnd* mp134; // at 0x134
    Unk80272A5C138* mp138; // at 0x138
    Unk80272A5C13C* mp13C; // at 0x13C
};

/**
 * @brief Builds the baseball scene's sound and action objects
 */
// TODO(fork): 98.92% registers: the outer allocation pointer lands in r29 where retail
// keeps it in r30 (and the nested object in the other), so the three constructor blocks
// differ by register name only.
extern "C" void fn_80272A5C(Unk80272A5CObj* pObj, void** pConfig) {
    nw4r::math::VEC3 arg;
    RPBsb80272A5CSnd* pSnd;
    Unk8026F108* p108;
    Unk8026F108* p10C;
    Unk80272A5CEC* pEC;
    Unk80272A5C138* p138;
    Unk80272A5C13C* p13C;
    pObj->mUnk104 = (u32)lbl_804BF818;
    pObj->mp100 = pConfig;
    void* p1 = pConfig[1];
    void* p0 = pConfig[0];
    void* p2 = pConfig[2];
    void* p3 = pConfig[3];
    pObj->mp110 = p1;
    pObj->mp114 = (u8*)p1 + 0x10;

    pSnd = new RPBsb80272A5CSnd();
    pObj->mp134 = pSnd;

    fn_8025749C(&arg, p0);

    p108 = (Unk8026F108*)::operator new(0x3B4);
    if (p108 != NULL) {
        p108 = fn_80278D34((u8*)p108, p2, &arg, 0);
    }
    pObj->mp108 = p108;
    p108->Unk40();

    p10C = (Unk8026F108*)::operator new(0x3B4);
    if (p10C != NULL) {
        p10C = fn_80278D34((u8*)p10C, p3, &arg, 1);
    }
    pObj->mp10C = p10C;
    p10C->Unk40();

    pEC = (Unk80272A5CEC*)::operator new(0x38);
    if (pEC != NULL) {
        fn_801BFE4C(pEC);
        *(void**)pEC = lbl_803C6548;
        pEC->mUnk14 = 0;
        pEC->mUnk18 = 0.0f;
        pEC->mUnk1C = 0;
        pEC->mUnk20 = 0;
        pEC->mUnk24 = 0;
        pEC->mUnk28 = 0;
        pEC->mUnk30 = 0;
        pEC->mUnk34 = 3;
    }
    pObj->mpEC = pEC;

    p138 = (Unk80272A5C138*)::operator new(0x34);
    if (p138 != NULL) {
        fn_801BFE4C(p138);
        *(void**)p138 = lbl_803C6520;
        p138->mp14 = NULL;
        p138->mUnk18 = 0;
        p138->mUnk24 = -1;
        p138->mUnk28 = 0;
        p138->mUnk2C = -1.0f;
        p138->mp14 = new Unk803C76C8();
        p138->mUnk1C = -1;
        p138->mUnk20 = -1;
    }
    pObj->mp138 = p138;
    p138->unk0C();

    p13C = (Unk80272A5C13C*)::operator new(0x20);
    if (p13C != NULL) {
        fn_801BFE4C(p13C);
        *(void**)p13C = lbl_803C64F8;
        p13C->mp14 = NULL;
        p13C->mUnk18 = 0;
        p13C->mp14 = new Unk803C76F0();
        p13C->mUnk1C = -1;
    }
    pObj->mp13C = p13C;
    p13C->unk0C();
}

// ---- fn_80272D70 ----

extern "C" void fn_801C4994(void* pObj);
extern "C" u8 lbl_803C6464[];
extern "C" u8 lbl_803C6570[];
extern "C" f32 lbl_804C3850;

class Unk80272D70Obj;

typedef void (Unk80272D70Obj::*Unk80272D70Pmf)();

//! One callback block of the object constructed by fn_80272D70
struct Unk80272D70Action {
    void* mpVTable;             // at 0x0
    Unk80272D70Obj* mpOwner;    // at 0x4
    Unk80272D70Pmf mpCallback;  // at 0x8
    Unk80272D70Pmf mpUpdate;    // at 0x14
};

//! Object constructed by fn_80272D70 (vtable lbl_803C6464)
class Unk80272D70Obj {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    virtual void unk3C(); // at 0x3C
    virtual void unk40(); // at 0x40
    virtual void unk44(); // at 0x44
    virtual void unk48(); // at 0x48
    virtual void unk4C(); // at 0x4C
    virtual void unk50(); // at 0x50
    virtual void unk54(); // at 0x54
    virtual void unk58(); // at 0x58
    virtual void unk5C(); // at 0x5C
    virtual void unk60(); // at 0x60
    virtual void unk64(); // at 0x64
    virtual void unk68(); // at 0x68
    virtual void unk6C(); // at 0x6C
    virtual void unk70(); // at 0x70
    virtual void unk74(); // at 0x74
    virtual void unk78(); // at 0x78
    virtual void unk7C(); // at 0x7C
    virtual void unk80(); // at 0x80
    virtual void unk84(); // at 0x84
    virtual void unk88(); // at 0x88
    virtual void unk8C(); // at 0x8C
    virtual void unk90(); // at 0x90

    Unk80272D70Action mActions[6]; // at 0x2C
    s32 mUnkEC;                    // at 0xEC
    f32 mUnkF0;                    // at 0xF0
    f32 mUnkF4;                    // at 0xF4
    f32 mUnkF8;                    // at 0xF8
    s32 mUnkFC;                    // at 0xFC
    void* mpUnk100;                // at 0x100
    void* mpUnk104;                // at 0x104
    void* mpUnk108;                // at 0x108
    void* mpUnk10C;                // at 0x10C
    void* mpUnk110;                // at 0x110
    void* mpUnk114;                // at 0x114
    void* mpUnk118;                // at 0x118
    void* mpUnk11C;                // at 0x11C
    void* mpUnk120;                // at 0x120
    void* mpUnk124;                // at 0x124
    void* mpUnk128;                // at 0x128
    void* mpUnk12C[2];             // at 0x12C
    void* mpUnk134;                // at 0x134
    void* mpUnk138;                // at 0x138
    void* mpUnk13C;                // at 0x13C
    void* mpUnk140;                // at 0x140
};

//! Pair of member function pointers one callback block receives
struct Unk80272D70Pair {
    Unk80272D70Pmf mpUpdate;
    Unk80272D70Pmf mpCallback;
};

//! Shared member-pointer table; the twelve pointers follow the two jump tables
//! at the start of the data section.
extern "C" u8 jumptable_803C6238[];
extern "C" Unk80272D70Pmf __ptmf_null;

/**
 * @brief Constructs the game object base with its six action blocks
 */
// TODO(fork): 75.99% registers: retail materializes each member-pointer address
// with addi and keeps its locals in r21-r29; ours loads the table words with
// displacements from the base register and saves one extra callee-saved word.
extern "C" void fn_80272D70(Unk80272D70Obj* pObj) {
    Unk80272D70Pmf* pPmfs = (Unk80272D70Pmf*)(jumptable_803C6238 + 0x38);
    fn_801C4994(pObj);
    // RULE-EXCEPTION: R4, the vtable pointer is the compiler's implicit member
    *(void**)((u8*)pObj + 0x28) = lbl_803C6464;

    pObj->mActions[0].mpVTable = lbl_803C6570;
    pObj->mActions[0].mpOwner = NULL;
    pObj->mActions[0].mpCallback = __ptmf_null;
    pObj->mActions[0].mpUpdate = __ptmf_null;

    pObj->mActions[1].mpVTable = lbl_803C6570;
    pObj->mActions[1].mpOwner = NULL;
    pObj->mActions[1].mpCallback = __ptmf_null;
    pObj->mActions[1].mpUpdate = __ptmf_null;

    pObj->mActions[2].mpVTable = lbl_803C6570;
    pObj->mActions[2].mpOwner = NULL;
    pObj->mActions[2].mpCallback = __ptmf_null;
    pObj->mActions[2].mpUpdate = __ptmf_null;

    pObj->mActions[3].mpVTable = lbl_803C6570;
    pObj->mActions[3].mpOwner = NULL;
    pObj->mActions[3].mpCallback = __ptmf_null;
    pObj->mActions[3].mpUpdate = __ptmf_null;

    pObj->mActions[4].mpVTable = lbl_803C6570;
    pObj->mActions[4].mpOwner = NULL;
    pObj->mActions[4].mpCallback = __ptmf_null;
    pObj->mActions[4].mpUpdate = __ptmf_null;

    pObj->mActions[5].mpVTable = lbl_803C6570;
    pObj->mActions[5].mpOwner = NULL;
    pObj->mActions[5].mpCallback = __ptmf_null;
    pObj->mActions[5].mpUpdate = __ptmf_null;

    pObj->mUnkEC = 0;
    pObj->mUnkF0 = lbl_804C3850;
    pObj->mUnkF4 = lbl_804C3838;
    pObj->mUnkF8 = lbl_804C3838;
    pObj->mUnkFC = 0;
    pObj->mpUnk100 = NULL;
    pObj->mpUnk104 = NULL;
    pObj->mpUnk118 = NULL;
    pObj->mpUnk11C = NULL;
    pObj->mpUnk120 = NULL;
    pObj->mpUnk124 = NULL;
    pObj->mpUnk128 = NULL;
    pObj->mpUnk134 = NULL;
    pObj->mpUnk138 = NULL;
    pObj->mpUnk13C = NULL;
    pObj->mpUnk140 = NULL;
    pObj->mpUnk12C[0] = NULL;
    pObj->mpUnk110 = NULL;
    pObj->mpUnk12C[1] = NULL;
    pObj->mpUnk114 = NULL;
    pObj->mpUnk108 = NULL;
    pObj->mpUnk10C = NULL;

    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[0];
        pair.mpCallback = pPmfs[1];
        pObj->mActions[0].mpOwner = pObj;
        pObj->mActions[0].mpCallback = pair.mpCallback;
        pObj->mActions[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[2];
        pair.mpCallback = pPmfs[3];
        pObj->mActions[1].mpOwner = pObj;
        pObj->mActions[1].mpCallback = pair.mpCallback;
        pObj->mActions[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[4];
        pair.mpCallback = pPmfs[5];
        pObj->mActions[2].mpOwner = pObj;
        pObj->mActions[2].mpCallback = pair.mpCallback;
        pObj->mActions[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[6];
        pair.mpCallback = pPmfs[7];
        pObj->mActions[3].mpOwner = pObj;
        pObj->mActions[3].mpCallback = pair.mpCallback;
        pObj->mActions[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[8];
        pair.mpCallback = pPmfs[9];
        pObj->mActions[4].mpOwner = pObj;
        pObj->mActions[4].mpCallback = pair.mpCallback;
        pObj->mActions[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80272D70Pair pair;
        pair.mpUpdate = pPmfs[10];
        pair.mpCallback = pPmfs[11];
        pObj->mActions[5].mpOwner = pObj;
        pObj->mActions[5].mpCallback = pair.mpCallback;
        pObj->mActions[5].mpUpdate = pair.mpUpdate;
    }
}
