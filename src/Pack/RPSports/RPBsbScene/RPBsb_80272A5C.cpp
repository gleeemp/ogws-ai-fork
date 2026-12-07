#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

// Extern Functions
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" void __register_global_object(void* pObject, void* pFn, void* pMem);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 flags, s32 arg);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void fn_801C4654(void* pObj, s32 arg);
extern "C" void fn_801BEA7C(void);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C45A0(void);
extern "C" void fn_8027BF34(void* pObj, void* pArg);
extern "C" void fn_8027BF9C(void* pObj, void* pArg);
extern "C" void fn_8027C000(void* pObj, s32 idx);

// Extern Data
extern "C" f32 lbl_804C3838;
extern "C" f32 lbl_804C3884;
extern "C" f32 lbl_804C38C0;
extern "C" f32 lbl_804C38DC;
extern "C" f32 lbl_804C38E0;
extern "C" u8 lbl_803C6630[];
extern "C" u32 lbl_804BE380;
extern "C" u8 lbl_804A7A18[];
extern "C" f32 lbl_804A7A24[3];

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
    f32 value = lbl_804C38C0;

    pObj->mUnk14 = 0;
    pObj->mUnk18 = value;
}

/**
 * @brief Resets the state fields
 */
extern "C" void fn_80274ADC(RPBsbState* pObj) {
    f32 value = lbl_804C38DC;

    pObj->mMode = 0;
    pObj->mRequest = 0;
    pObj->mFrame = value;
}

/**
 * @brief Resets the state fields
 */
extern "C" void fn_80274C74(RPBsbTimerState* pObj) {
    f32 value = lbl_804C38E0;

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

/**
 * @brief Registers the global object
 */
extern "C" void fn_802734B0(void) {
    lbl_804A7A24[0] = lbl_804C3884;
    lbl_804A7A24[1] = lbl_804C3838;
    lbl_804A7A24[2] = lbl_804C3884;
    __register_global_object(lbl_804A7A24, fn_801BEA7C, lbl_804A7A18);
}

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
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_80274378(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_802745CC(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_80274AFC(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 */
extern "C" void* fn_80274C8C(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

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
    f32 value = lbl_804C38DC;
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

// ---- T1824 retry functions ----
extern "C" void fn_801C46AC(void* pObj);
extern "C" u8 lbl_803C65C0[];
extern "C" f32 lbl_804C3888;
extern "C" f32 lbl_804C388C;
extern "C" f32 lbl_804C3890;
extern "C" f32 lbl_804C3894;
extern "C" f32 lbl_804C3898;
extern "C" f32 lbl_804C389C;
extern "C" f32 lbl_804C38A0;
extern "C" f32 lbl_804C38E4;
extern "C" f64 lbl_804C38C8;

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
        value = lbl_804C3890 * farg + lbl_804C388C;
        if (value < lbl_804C3888) {
            value = lbl_804C3888;
        }
        if (value > lbl_804C3894) {
            value = lbl_804C3894;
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
            value = lbl_804C389C * farg + lbl_804C3898;
            if (value < lbl_804C3888) {
                value = lbl_804C3888;
            }
            if (value > lbl_804C3894) {
                value = lbl_804C3894;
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
        pObj->mTimer = lbl_804C38E0;
        break;
    case 1:
        pObj->mTimer += lbl_804C38E4;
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

extern "C" f32 lbl_804BE37C;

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
            v.x = lbl_804C38C0;
            v.z = lbl_804C38C0;
            Unk802739E0Pane* pPane = (Unk802739E0Pane*)pObj->mpLayout->findPane(
                (const char*)lbl_8038CEB0 + 0xCE);

            pPane->mTranslate.x = v.x;
            pPane->mTranslate.y = v.y;
            pPane->mTranslate.z = v.z;
        } else {
            nw4r::math::_VEC3 v;

            v.x = lbl_804C38C0;
            v.y = lbl_804C38C0;
            v.z = lbl_804C38C0;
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

// ---- T2288 retry functions ----
extern "C" f32 lbl_804C3838;
extern "C" f32 lbl_804C3850;
extern "C" f32 lbl_804C3878;
extern "C" f32 lbl_804C387C;
extern "C" f32 lbl_804C3880;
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
        f32 f30 = lbl_804C3838;
        f32 f31 = fn_801F8360(p, 0);
        if (f31 > lbl_804C3838 && f31 < lbl_804C3880) {
            f30 = fn_801BEB1C(lbl_804C3878) - lbl_804C387C;
        }
        f32 f = (f31 + f30) / lbl_804C3880;
        if (f > lbl_804C3850) {
            f = lbl_804C3850;
        } else if (f < lbl_804C3838) {
            f = lbl_804C3838;
        }
        pObj->mValue = f;
        break;
    }
    }
}


extern "C" f32 lbl_804C38D4;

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
    lbl_804A7A98[0].unk10 = lbl_804C38C0;
    lbl_804A7A98[0].unk14 = lbl_804C38C0;
    lbl_804A7A98[0].unk18 = 0x0;
    lbl_804A7A98[1].unk0 = 0x2;
    lbl_804A7A98[1].unk4 = 0x2;
    lbl_804A7A98[1].unk8 = 0x5780;
    lbl_804A7A98[1].unkC = 0x1;
    lbl_804A7A98[1].unk10 = lbl_804C38C0;
    lbl_804A7A98[1].unk14 = lbl_804C38C0;
    lbl_804A7A98[1].unk18 = 0x0;
    lbl_804A7A98[2].unk0 = 0x3;
    lbl_804A7A98[2].unk4 = 0x4;
    lbl_804A7A98[2].unk8 = 0x578a;
    lbl_804A7A98[2].unkC = 0x0;
    lbl_804A7A98[2].unk10 = lbl_804C38C0;
    lbl_804A7A98[2].unk14 = lbl_804C38D4;
    lbl_804A7A98[2].unk18 = 0x0;
    lbl_804A7A98[3].unk0 = 0x4;
    lbl_804A7A98[3].unk4 = 0x4;
    lbl_804A7A98[3].unk8 = 0x578a;
    lbl_804A7A98[3].unkC = 0x1;
    lbl_804A7A98[3].unk10 = lbl_804C38C0;
    lbl_804A7A98[3].unk14 = lbl_804C38D4;
    lbl_804A7A98[3].unk18 = 0x0;
    lbl_804A7A98[4].unk0 = 0x5;
    lbl_804A7A98[4].unk4 = 0x4;
    lbl_804A7A98[4].unk8 = 0x578a;
    lbl_804A7A98[4].unkC = 0x2;
    lbl_804A7A98[4].unk10 = lbl_804C38C0;
    lbl_804A7A98[4].unk14 = lbl_804C38D4;
    lbl_804A7A98[4].unk18 = 0x0;
    lbl_804A7A98[5].unk0 = 0x6;
    lbl_804A7A98[5].unk4 = 0x4;
    lbl_804A7A98[5].unk8 = 0x578a;
    lbl_804A7A98[5].unkC = 0x3;
    lbl_804A7A98[5].unk10 = lbl_804C38C0;
    lbl_804A7A98[5].unk14 = lbl_804C38D4;
    lbl_804A7A98[5].unk18 = 0x0;
    lbl_804A7A98[6].unk0 = 0x7;
    lbl_804A7A98[6].unk4 = 0x0;
    lbl_804A7A98[6].unk8 = 0x5668;
    lbl_804A7A98[6].unkC = 0x0;
    lbl_804A7A98[6].unk10 = lbl_804C38C0;
    lbl_804A7A98[6].unk14 = lbl_804C38C0;
    lbl_804A7A98[6].unk18 = 0x0;
    lbl_804A7A98[7].unk0 = 0x8;
    lbl_804A7A98[7].unk4 = 0x0;
    lbl_804A7A98[7].unk8 = 0x5668;
    lbl_804A7A98[7].unkC = 0x1;
    lbl_804A7A98[7].unk10 = lbl_804C38C0;
    lbl_804A7A98[7].unk14 = lbl_804C38C0;
    lbl_804A7A98[7].unk18 = 0x1;
    lbl_804A7A98[8].unk0 = 0x9;
    lbl_804A7A98[8].unk4 = 0x0;
    lbl_804A7A98[8].unk8 = 0x5668;
    lbl_804A7A98[8].unkC = 0x2;
    lbl_804A7A98[8].unk10 = lbl_804C38C0;
    lbl_804A7A98[8].unk14 = lbl_804C38C0;
    lbl_804A7A98[8].unk18 = 0x1;
    lbl_804A7A98[9].unk0 = 0xa;
    lbl_804A7A98[9].unk4 = 0x0;
    lbl_804A7A98[9].unk8 = 0x5668;
    lbl_804A7A98[9].unkC = 0x3;
    lbl_804A7A98[9].unk10 = lbl_804C38C0;
    lbl_804A7A98[9].unk14 = lbl_804C38C0;
    lbl_804A7A98[9].unk18 = 0x1;
    lbl_804A7A98[10].unk0 = 0xb;
    lbl_804A7A98[10].unk4 = 0x0;
    lbl_804A7A98[10].unk8 = 0x5668;
    lbl_804A7A98[10].unkC = 0x4;
    lbl_804A7A98[10].unk10 = lbl_804C38C0;
    lbl_804A7A98[10].unk14 = lbl_804C38C0;
    lbl_804A7A98[10].unk18 = 0x0;
    lbl_804A7A98[11].unk0 = 0xc;
    lbl_804A7A98[11].unk4 = 0x0;
    lbl_804A7A98[11].unk8 = 0x5668;
    lbl_804A7A98[11].unkC = 0x5;
    lbl_804A7A98[11].unk10 = lbl_804C38C0;
    lbl_804A7A98[11].unk14 = lbl_804C38C0;
    lbl_804A7A98[11].unk18 = 0x0;
    lbl_804A7A98[12].unk0 = 0xd;
    lbl_804A7A98[12].unk4 = 0x1;
    lbl_804A7A98[12].unk8 = 0x565e;
    lbl_804A7A98[12].unkC = 0x0;
    lbl_804A7A98[12].unk10 = lbl_804C38C0;
    lbl_804A7A98[12].unk14 = lbl_804C38C0;
    lbl_804A7A98[12].unk18 = 0x0;
    lbl_804A7A98[13].unk0 = 0xe;
    lbl_804A7A98[13].unk4 = 0x1;
    lbl_804A7A98[13].unk8 = 0x565e;
    lbl_804A7A98[13].unkC = 0x1;
    lbl_804A7A98[13].unk10 = lbl_804C38C0;
    lbl_804A7A98[13].unk14 = lbl_804C38C0;
    lbl_804A7A98[13].unk18 = 0x0;
    lbl_804A7A98[14].unk0 = 0xf;
    lbl_804A7A98[14].unk4 = 0x1;
    lbl_804A7A98[14].unk8 = 0x565e;
    lbl_804A7A98[14].unkC = 0x2;
    lbl_804A7A98[14].unk10 = lbl_804C38C0;
    lbl_804A7A98[14].unk14 = lbl_804C38C0;
    lbl_804A7A98[14].unk18 = 0x0;
    lbl_804A7A98[15].unk0 = 0x10;
    lbl_804A7A98[15].unk4 = 0x1;
    lbl_804A7A98[15].unk8 = 0x565e;
    lbl_804A7A98[15].unkC = 0x3;
    lbl_804A7A98[15].unk10 = lbl_804C38C0;
    lbl_804A7A98[15].unk14 = lbl_804C38C0;
    lbl_804A7A98[15].unk18 = 0x0;
    lbl_804A7A98[16].unk0 = 0x11;
    lbl_804A7A98[16].unk4 = 0x3;
    lbl_804A7A98[16].unk8 = 0x5672;
    lbl_804A7A98[16].unkC = 0x0;
    lbl_804A7A98[16].unk10 = lbl_804C38C0;
    lbl_804A7A98[16].unk14 = lbl_804C38C0;
    lbl_804A7A98[16].unk18 = 0x1;
    lbl_804A7A98[17].unk0 = 0x12;
    lbl_804A7A98[17].unk4 = 0x3;
    lbl_804A7A98[17].unk8 = 0x5672;
    lbl_804A7A98[17].unkC = 0x1;
    lbl_804A7A98[17].unk10 = lbl_804C38C0;
    lbl_804A7A98[17].unk14 = lbl_804C38C0;
    lbl_804A7A98[17].unk18 = 0x1;
    lbl_804A7A98[18].unk0 = 0x13;
    lbl_804A7A98[18].unk4 = 0x3;
    lbl_804A7A98[18].unk8 = 0x5672;
    lbl_804A7A98[18].unkC = 0x2;
    lbl_804A7A98[18].unk10 = lbl_804C38C0;
    lbl_804A7A98[18].unk14 = lbl_804C38C0;
    lbl_804A7A98[18].unk18 = 0x0;
    lbl_804A7A98[19].unk0 = 0x14;
    lbl_804A7A98[19].unk4 = 0x3;
    lbl_804A7A98[19].unk8 = 0x5672;
    lbl_804A7A98[19].unkC = 0x3;
    lbl_804A7A98[19].unk10 = lbl_804C38C0;
    lbl_804A7A98[19].unk14 = lbl_804C38C0;
    lbl_804A7A98[19].unk18 = 0x0;
    lbl_804A7A98[20].unk0 = 0x15;
    lbl_804A7A98[20].unk4 = 0x3;
    lbl_804A7A98[20].unk8 = 0x5672;
    lbl_804A7A98[20].unkC = 0x4;
    lbl_804A7A98[20].unk10 = lbl_804C38C0;
    lbl_804A7A98[20].unk14 = lbl_804C38C0;
    lbl_804A7A98[20].unk18 = 0x0;
    lbl_804A7A98[21].unk0 = 0x0;
    lbl_804A7A98[21].unk4 = 0x0;
    lbl_804A7A98[21].unk8 = 0x0;
    lbl_804A7A98[21].unkC = 0x0;
    lbl_804A7A98[21].unk10 = lbl_804C38C0;
    lbl_804A7A98[21].unk14 = lbl_804C38C0;
    lbl_804A7A98[21].unk18 = 0x0;
}
