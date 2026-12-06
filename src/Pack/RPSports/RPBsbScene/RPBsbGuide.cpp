#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Extern Functions
extern "C" void fn_801C46AC(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int flag);

// Extern Data
extern f32 lbl_804C3E30;
extern f32 lbl_804C3E64;
extern f32 lbl_804C3E50;
extern u8 lbl_803C7628[];
extern u8 lbl_8038E09C[];
extern const char* lbl_803C7658[];
extern wchar_t lbl_804BE800;

/**
 * @brief Object operated on by fn_8028C3F4
 */
struct Unk8028C3F4 {
    void* unk00;    // at 0x00
    u8 pad04[0x28]; // at 0x04
    f32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    s32 unk34;      // at 0x34
    u8 unk38;       // at 0x38
    u8 unk39;       // at 0x39
};

/**
 * @brief Object operated on by the update functions of this unit
 */
struct Unk8028D720 {
    u8 pad00[0x4];   // at 0x00
    RPSysLayout* unk04; // at 0x04
    u8 pad08[0x18];  // at 0x08
    s32 unk20;       // at 0x20
    u8 unk24;        // at 0x24
    u8 pad25[0x3];   // at 0x25
    u8 unk28;        // at 0x28
    s32 unk2C;       // at 0x2C
};

/**
 * @brief Pane object whose flag byte at 0xB7 is cleared by fn_8028D738
 */
struct Unk8028D738Pane {
    u8 pad00[0xB7]; // at 0x00
    u8 unkB7;       // at 0xB7
};

/**
 * @brief Sub-object operated on by fn_8028D738
 */
struct Unk8028D738Sub {
    Unk8028D738Pane* unk00; // at 0x00
    Unk8028D738Pane* unk04; // at 0x04
    Unk8028D738Pane* unk08; // at 0x08
    Unk8028D738Pane* unk0C; // at 0x0C
    Unk8028D738Pane* unk10; // at 0x10
    Unk8028D738Pane* unk14; // at 0x14
    Unk8028D738Pane* unk18; // at 0x18
};

/**
 * @brief Object operated on by fn_8028D738
 */
struct Unk8028D738 {
    u8 pad00[0xC];         // at 0x00
    Unk8028D738Sub* unk0C; // at 0x0C
    u8 pad10[0x14];        // at 0x10
    s32 unk24;             // at 0x24
    u8 unk28;              // at 0x28
    u8 unk29;              // at 0x29
    u8 pad2A[0x2];         // at 0x2A
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
};

/**
 * @brief Object operated on by fn_8028DD94
 */
struct Unk8028DD94 {
    u8 pad00[0x20]; // at 0x00
    s32 unk20;      // at 0x20
    u8 unk24;       // at 0x24
    u8 pad25[0x3];  // at 0x25
    s32 unk28;      // at 0x28
    s32 unk2C;      // at 0x2C
};

/**
 * @brief Object operated on by the allocation functions of this unit
 */
struct Unk8028D940 {
    u8 pad00[0x8]; // at 0x00
    void* unk08;   // at 0x08
    void* unk0C;   // at 0x0C
    void* unk10;   // at 0x10
};

/**
 * @brief Constructor
 *
 * @param pObj Object to construct
 */
extern "C" Unk8028C3F4* fn_8028C3F4(Unk8028C3F4* pObj) {
    fn_801C46AC(pObj);
    pObj->unk2C = lbl_804C3E30;
    pObj->unk00 = lbl_803C7628;
    pObj->unk30 = 0;
    pObj->unk34 = 0;
    pObj->unk38 = 0;
    pObj->unk39 = 1;
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028CC88() {}

/**
 * @brief Resets the object and its panes
 */
extern "C" void fn_8028D738(Unk8028D738* pObj) {
    f32 b;
    f32 a;

    a = lbl_804C3E64;
    b = lbl_804C3E50;
    pObj->unk2C = a;
    pObj->unk28 = 0;
    pObj->unk29 = 0;
    pObj->unk24 = 0;
    pObj->unk30 = b;
    pObj->unk0C->unk00->unkB7 &= ~1;
    pObj->unk0C->unk04->unkB7 &= ~1;
    pObj->unk0C->unk08->unkB7 &= ~1;
    pObj->unk0C->unk0C->unkB7 &= ~1;
    pObj->unk0C->unk10->unkB7 &= ~1;
    pObj->unk0C->unk14->unkB7 &= ~1;
    pObj->unk0C->unk18->unkB7 &= ~1;
}

/**
 * @brief Draws the layout when the flag at 0x28 is set
 */
extern "C" void fn_8028D720(Unk8028D720* pObj) {
    if (pObj->unk28) {
        pObj->unk04->draw();
    }
}

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_8028D940(Unk8028D940* pObj) {
    pObj->unk08 = ::operator new[](0x20);
    pObj->unk0C = ::operator new[](0x1C);
    pObj->unk10 = ::operator new[](0x14);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Delete flag
 * @return Object
 */
extern "C" void* fn_8028D98C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Draws the layout when the flag at 0x24 is set
 */
extern "C" void fn_8028DD7C(Unk8028D720* pObj) {
    if (pObj->unk24) {
        pObj->unk04->draw();
    }
}

/**
 * @brief Resets the state of the object
 */
extern "C" void fn_8028DD94(Unk8028DD94* pObj) {
    pObj->unk28 = -1;
    pObj->unk24 = 0;
    pObj->unk20 = 0;
    pObj->unk2C = 0;
}

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_8028DECC(Unk8028D940* pObj) {
    pObj->unk08 = ::operator new[](4);
    pObj->unk0C = ::operator new[](4);
    pObj->unk10 = ::operator new[](0);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Delete flag
 * @return Object
 */
extern "C" void* fn_8028DF18(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Baseball guide object
 */
struct RPBsbGuide {
    u8 pad00[0x4];                // at 0x00
    RPSysLayout* unk04;           // at 0x04
    RPSysLytAnmObj** unk08;        // at 0x08
    nw4r::lyt::Pane** unk0C;       // at 0x0C
    RPSysLytTextBox** unk10;       // at 0x10
    u8 pad14[0x4];                // at 0x14
    s32 unk18;                    // at 0x18
    RPSysMessage* unk1C;          // at 0x1C
    s32 unk20;                    // at 0x20
    s32 unk24;                    // at 0x24
    u8 unk28;                     // at 0x28
    u8 unk29;                     // at 0x29
    u8 pad2A[0x2];                // at 0x2A
    f32 unk2C;                    // at 0x2C
    f32 unk30;                    // at 0x30
};

/**
 * @brief Creates the layout, its panes, texts and animations
 *
 * @param pThis Guide object
 */
extern "C" void fn_8028D7E8(RPBsbGuide* pThis) {
    RPSysLytResAccessor* pAccessor;
    void* pFile;
    u16 i;
    const char** ppNames = lbl_803C7658;
    const char** pName = ppNames;

    pFile = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameLocalArchive(-1, NULL),
        (const char*)(lbl_8038E09C + 0x112));
    pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(pFile, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038E09C + 0x11F));

    pThis->unk1C = new RPSysMessage(pMsgRes, NULL);
    pThis->unk04 = RPSysLayout::create(
        NULL, pAccessor, (const char*)(lbl_8038E09C + 0x132));

    for (i = 0; i < 8; i++) {
        pThis->unk08[i] = pThis->unk04->createAnmObj(NULL, pAccessor, pName[i]);
    }
    pName = ppNames + 8;
    for (i = 0; i < 7; i++) {
        pThis->unk0C[i] = pThis->unk04->findPane(pName[i]);
    }
    pName = ppNames + 15;
    for (i = 0; i < 5; i++) {
        pThis->unk10[i] = pThis->unk04->findTextBox(pName[i]);
        pThis->unk10[i]->setText(&lbl_804BE800, 0);
    }
}

/**
 * @brief Animation object fields used by fn_8028D9E8
 */
struct Unk8028D9E8Anm {
    u8 pad00[0x4]; // at 0x00
    u8 unk04;      // at 0x04
    u8 unk05;      // at 0x05
    s16 unk06;     // at 0x06
    s16 unk08;     // at 0x08
    s16 unk0A;     // at 0x0A
    u8 pad0C[0x4]; // at 0x0C
    f32 unk10;     // at 0x10
    f32 unk14;     // at 0x14
};

extern f32 lbl_804C3E6C;
extern f32 lbl_804C3E70;

/**
 * @brief Restarts the guide animation
 *
 * @param pThis Guide object
 * @param arg Restart flag
 */
extern "C" void fn_8028D9E8(RPBsbGuide* pThis, int arg) {
    switch (arg) {
    case 0:
        pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[0]);
        ((Unk8028D9E8Anm*)pThis->unk08[0])->unk10 = lbl_804C3E6C;
        RPSysLytAnmObj* pAnm = (RPSysLytAnmObj*)pThis->unk08[0];
        pAnm->play((s16)(pAnm->getFrameMax() - lbl_804C3E70));
        ((Unk8028D9E8Anm*)pThis->unk08[0])->unk04 = 1;
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[0],
                                     pThis->unk0C[0], true);
        pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[0])->unk0A -
                       ((Unk8028D9E8Anm*)pThis->unk08[0])->unk08;
        break;
    default:
        break;
    }
    s32 frame = pThis->unk18;
    pThis->unk20 = 3;
    *(s32*)&pThis->unk28 = frame;
}

/**
 * @brief Pane fields touched by the guide functions
 */
struct BsbPaneView {
    u8 pad00[0xB4]; // at 0x00
    u8 unkB4;       // at 0xB4
    u8 padB5[0x2];  // at 0xB5
    u8 unkB7;       // at 0xB7
};

extern const f32 lbl_804C3E40;
extern const f32 lbl_804C3E60;
extern u16 lbl_8038E088[];
extern "C" void fn_8028C598(RPBsbGuide* pThis);
extern "C" void fn_802734A8(RPBsbGuide* pThis);

#define BSB_ANM_INIT(k)                                                        \
    ((Unk8028D9E8Anm*)pThis->unk08[k])->unk04 = 0;                             \
    ((Unk8028D9E8Anm*)pThis->unk08[k])->unk10 = lbl_804C3E40;                  \
    {                                                                          \
        Unk8028D9E8Anm* pAnm = (Unk8028D9E8Anm*)pThis->unk08[k];               \
        pAnm->unk14 = (f32)pAnm->unk08;                                        \
        pAnm->unk05 = 0;                                                      \
        pAnm->unk06 = 1;                                                      \
    }

extern "C" void fn_8028C790(RPBsbGuide* pThis, s32 mode, s32 arg) {
    s32 i;
    s32 msgId;
    s32 entry;

    pThis->unk20 = mode;
    pThis->unk28 = 1;
    pThis->unk29 = 0;
    pThis->unk24 = 1;

    for (i = 0; i < 7; i++) {
        ((BsbPaneView**)pThis->unk0C)[i]->unkB4 = 0xFF;
    }

    fn_8028C598(pThis);

    pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[6]);
    BSB_ANM_INIT(6);
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[6],
                                 pThis->unk0C[3], true);
    pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[6])->unk0A -
                   ((Unk8028D9E8Anm*)pThis->unk08[6])->unk08;
    ((BsbPaneView*)pThis->unk0C[3])->unkB7 = (((BsbPaneView*)pThis->unk0C[3])->unkB7 & 0xFE) | 1;

    pThis->unk2C = (f32)pThis->unk18;

    switch (pThis->unk20) {
    case 0:
    case 1:
        pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[2]);
        BSB_ANM_INIT(2);
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[2],
                                     pThis->unk0C[1], true);
        pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[2])->unk0A -
                       ((Unk8028D9E8Anm*)pThis->unk08[2])->unk08;
        ((BsbPaneView*)pThis->unk0C[1])->unkB7 = (((BsbPaneView*)pThis->unk0C[1])->unkB7 & 0xFE) | 1;
        ((BsbPaneView*)pThis->unk0C[2])->unkB7 &= ~1;
        break;
    case 2:
    case 3:
        pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[2]);
        BSB_ANM_INIT(2);
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[2],
                                     pThis->unk0C[2], true);
        pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[2])->unk0A -
                       ((Unk8028D9E8Anm*)pThis->unk08[2])->unk08;
        ((BsbPaneView*)pThis->unk0C[1])->unkB7 &= ~1;
        ((BsbPaneView*)pThis->unk0C[2])->unkB7 = (((BsbPaneView*)pThis->unk0C[2])->unkB7 & 0xFE) | 1;
        break;
    }

    pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[0]);
    BSB_ANM_INIT(0);
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[0],
                                 pThis->unk0C[0], true);
    pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[0])->unk0A -
                   ((Unk8028D9E8Anm*)pThis->unk08[0])->unk08;
    ((BsbPaneView*)pThis->unk0C[0])->unkB7 = (((BsbPaneView*)pThis->unk0C[0])->unkB7 & 0xFE) | 1;
    ((BsbPaneView*)pThis->unk0C[4])->unkB7 = (((BsbPaneView*)pThis->unk0C[4])->unkB7 & 0xFE) | 1;
    ((BsbPaneView*)pThis->unk0C[5])->unkB7 = (((BsbPaneView*)pThis->unk0C[5])->unkB7 & 0xFE) | 1;
    ((BsbPaneView*)pThis->unk0C[6])->unkB7 = (((BsbPaneView*)pThis->unk0C[6])->unkB7 & 0xFE) | 1;

    pThis->unk2C = (f32)pThis->unk18;

    switch (mode) {
    case 0:
    case 2:
        entry = 0;
        break;
    case 1:
    case 3:
        entry = 5;
        break;
    }

    msgId = lbl_8038E088[entry];
    pThis->unk10[0]->setMessage(pThis->unk1C, msgId, 0, 0);
    pThis->unk10[1]->setMessage(pThis->unk1C, msgId, 0, 0);

    if (arg >= 0) {
        pThis->unk30 = lbl_804C3E60 * (f32)arg - pThis->unk2C -
                       (f32)(((Unk8028D9E8Anm*)pThis->unk08[7])->unk0A -
                             ((Unk8028D9E8Anm*)pThis->unk08[7])->unk08);
        if (pThis->unk30 < lbl_804C3E50) {
            pThis->unk30 = lbl_804C3E50;
        }
    }
}

extern const f32 lbl_804C3E38;
extern const f32 lbl_804C3E3C;

/**
 * @brief Updates the guide state and fades its panes
 *
 * @param pThis Guide object
 */
extern "C" void fn_8028CC8C(RPBsbGuide* pThis) {
    s32 i;

    if (!pThis->unk28) {
        return;
    }

    if (pThis->unk2C > lbl_804C3E50) {
        pThis->unk2C -= lbl_804C3E40;
    }

    if (pThis->unk24 == 7) {
        for (i = 0; i < 7; i++) {
            ((BsbPaneView**)pThis->unk0C)[i]->unkB4 =
                (u8)(lbl_804C3E38 * pThis->unk2C / lbl_804C3E3C);
        }
    }

    if (pThis->unk2C != lbl_804C3E50 || pThis->unk24 > 7) {
        return;
    }
}

/**
 * @brief Restarts the guide animation with a message
 *
 * @param pThis Guide object
 * @param arg1 Message
 * @param arg2 Frame adjustment
 */
extern "C" void fn_8028DAC4(RPBsbGuide* pThis, s32 arg1, s32 arg2) {
    pThis->unk1C = (RPSysMessage*)arg1;
    *(u8*)&pThis->unk24 = 1;
    pThis->unk20 = 1;
    switch (arg1) {
    case 0:
        pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[0]);
        ((Unk8028D9E8Anm*)pThis->unk08[0])->unk04 = 0;
        ((Unk8028D9E8Anm*)pThis->unk08[0])->unk10 = lbl_804C3E70;
        {
            Unk8028D9E8Anm* pAnm = (Unk8028D9E8Anm*)pThis->unk08[0];
            pAnm->unk14 = (f32)pAnm->unk08;
            pAnm->unk05 = 0;
            pAnm->unk06 = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[0],
                                     pThis->unk0C[0], true);
        pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[0])->unk0A -
                       ((Unk8028D9E8Anm*)pThis->unk08[0])->unk08;
        break;
    default:
        break;
    }
    *(s32*)&pThis->unk28 = pThis->unk18;
    ((BsbPaneView*)pThis->unk0C[0])->unkB7 =
        (((BsbPaneView*)pThis->unk0C[0])->unkB7 & 0xFE) | 1;
    if (arg2 >= 0) {
        s32 v = arg2 - (*(s32*)&pThis->unk28 << 1);
        *(s32*)&pThis->unk2C = v;
        if (v < 0) {
            *(s32*)&pThis->unk2C = 0;
        }
    } else {
        *(s32*)&pThis->unk2C = arg2;
    }
}

/**
 * @brief Updates the guide animation state machine
 *
 * @param pThis Guide object
 */
extern "C" void fn_8028DBFC(RPBsbGuide* pThis) {
    if (*(u8*)&pThis->unk24 != 0) {
        if (*(s32*)&pThis->unk28 > 0) {
            *(s32*)&pThis->unk28 -= 1;
        }
        if (*(s32*)&pThis->unk28 == 0) {
            switch (pThis->unk20) {
            case 0:
                *(s32*)&pThis->unk28 = -1;
                break;
            case 1:
                pThis->unk20 = 2;
                *(s32*)&pThis->unk28 = *(s32*)&pThis->unk2C;
                break;
            case 2:
                s32 msg = (s32)pThis->unk1C;
                pThis->unk20 = 3;
                switch (msg) {
                case 0:
                    pThis->unk04->unbindAnmObj((RPSysLytAnmObj*)pThis->unk08[0]);
                    ((Unk8028D9E8Anm*)pThis->unk08[0])->unk10 = lbl_804C3E6C;
                    RPSysLytAnmObj* pAnm = (RPSysLytAnmObj*)pThis->unk08[0];
                    pAnm->play((s16)(pAnm->getFrameMax() - lbl_804C3E70));
                    ((Unk8028D9E8Anm*)pThis->unk08[0])->unk04 = 1;
                    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pThis->unk08[0],
                                                 pThis->unk0C[0], true);
                    pThis->unk18 = ((Unk8028D9E8Anm*)pThis->unk08[0])->unk0A -
                                   ((Unk8028D9E8Anm*)pThis->unk08[0])->unk08;
                    break;
                }
                s32 frame = pThis->unk18;
                pThis->unk20 = 3;
                *(s32*)&pThis->unk28 = frame;
                break;
            case 3:
                pThis->unk20 = 0;
                *(s32*)&pThis->unk28 = -1;
                *(u8*)&pThis->unk24 = 0;
                break;
            }
        }
        pThis->unk04->calc();
    }
}

extern u8 lbl_8038E1E0[];
DECL_SECTION(".sdata") extern const char* lbl_804BE808;
DECL_SECTION(".sdata") extern const char* lbl_804BE80C;
DECL_SECTION(".sdata") extern const char* lbl_804BE810;
DECL_SECTION(".sdata2") extern u16 lbl_804C3E68;
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    RPSysLytTextBox* pBox, RPSysMessage* pMessage, u32 id, int arg, int arg2, ...);

/**
 * @brief Creates the layout, its animation, panes and message textbox
 *
 * @param pThis Guide object
 */
extern "C" void fn_8028DDB0(RPBsbGuide* pThis, EGG::Heap*) {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)lbl_8038E1E0 + 0x37);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(pFile, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(
        (const char*)lbl_8038E1E0 + 0x44);

    RPSysMessage* pMsg = new RPSysMessage(pMsgRes, NULL);
    pThis->unk04 = RPSysLayout::create(NULL, pAccessor,
                                       (const char*)lbl_8038E1E0 + 0x57);
    pThis->unk08[0] = pThis->unk04->createAnmObj(NULL, pAccessor, lbl_804BE808);
    pThis->unk0C[0] = pThis->unk04->findPane(lbl_804BE80C);
    pThis->unk04->findTextBox(lbl_804BE810)
        ->setMessage(pMsg, lbl_804C3E68, 0, 0);
}
