#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Declarations of functions defined in other units
extern "C" void fn_801CBA0C(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CB574(void* pObj, u32 value);
extern "C" void fn_801CB57C(void* pObj, s32 index, u32 value);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" u8 lbl_80388DF8[];
extern "C" const char* lbl_803C3028[];
extern "C" char* lbl_804BDD08;
extern "C" char* lbl_804BDD0C;
extern "C" s8 fn_801FF2A8();
extern "C" void fn_801D79F0(void* p);
extern "C" void fn_801D6AE4(void* p1, s32 a, s32 b, s32 c, s32 d, ...);
extern "C" void fn_801C8A08(void* pObj, void* pArg);
extern "C" u32 lbl_80388F90[];

/**
 * @brief Virtual object embedded in the object of this unit
 */
class Unk801FD328Sub : public RP_DEBUG_STUB_2 {
public:
    virtual void v0(); // at 0x0C
    virtual void v1(); // at 0x10
};

/**
 * @brief Object pointed to by the object of this unit, as seen by its vtable
 */
class Unk801FD328Mgr {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
};

/**
 * @brief Layout object referenced by the object of this unit
 */
struct Unk801FD8E0Layout {
    u8 pad_00[0x2C]; // at 0x0
    f32 x;          // at 0x2C
    f32 y;          // at 0x30
    f32 z;          // at 0x34
    u8 pad_38[0xB7 - 0x38]; // at 0x38
    u8 flags;       // at 0xB7
};

/**
 * @brief Scene object referenced by this unit's object, allocated in fn_801FDA24
 */
struct Unk801CBB00 {
    u8 pad_00[0x30];       // at 0x0
    u32 field30;           // at 0x30
    u8 pad_34[0xB4 - 0x34]; // at 0x34
    u8 fieldB4;            // at 0xB4
    u8 fieldB5;            // at 0xB5
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801FD328 {
    u8 pad_00[0x4];              // at 0x0
    s32 state;                   // at 0x4
    u8 pad_08[0x24 - 0x08];       // at 0x8
    nw4r::lyt::Pane* pPane24;     // at 0x24
    u8 pad_28[0x34 - 0x28];       // at 0x28
    RPSysLytAnmObj* pAnmObj34;    // at 0x34
    u8 pad_38[0x4C - 0x38];       // at 0x38
    s32 field4C;                  // at 0x4C
    u8 pad_50[0x54 - 0x50];       // at 0x50
    void* pTable54;               // at 0x54
    Unk801CBB00* pArg58;          // at 0x58
    u8 pad_5C[0x74 - 0x5C];       // at 0x5C
    u8 flag74;                   // at 0x74
    u8 field75;                  // at 0x75
    u8 pad_76[0x7C - 0x76];       // at 0x76
    Unk801FD8E0Layout* pObj7C;   // at 0x7C
    f32 x80;                     // at 0x80
    f32 y84;                     // at 0x84
    u8 pad_88[0x8C - 0x88];       // at 0x88
    RPSysLayout* pLayout8C;      // at 0x8C
    u8 pad_90[0x98 - 0x90];       // at 0x90
    u8 field98;                  // at 0x98
    s32 field9C;                 // at 0x9C
    void* fieldA0;               // at 0xA0
    u8 pad_A4[0xBC - 0xA4];       // at 0xA4
    RPSysLayout* pLayoutBC;      // at 0xBC
    void* fieldC0;               // at 0xC0
    u8 pad_C4[0xC8 - 0xC4];       // at 0xC4
    Unk801FD328Sub subC8;        // at 0xC8
    u8 pad_CC[0x2F0 - 0xCC];      // at 0xCC
    RPSysLytResAccessor* pAccessor; // at 0x2F0
    RPSysMessage* pMessage2F4;    // at 0x2F4
    RPSysMessage* pMessage2F8;    // at 0x2F8
    u8 pad_2FC[0x328 - 0x2FC];    // at 0x2FC
    s32 field328;                // at 0x328
    u8 pad_32C[0x344 - 0x32C];    // at 0x32C
    Unk801FD328Mgr* field344;    // at 0x344
};

/**
 * @brief Controller status, as copied by this unit
 */
struct Unk801FD328Status {
    u32 words[0x84 / 4]; // at 0x0
};

/**
 * @brief Updates the cursor position of the object
 */
extern "C" void fn_801FD328(Unk801FD328* pObj) {
    pObj->pLayout8C->calc();

    Unk801FD328Status status =
        *(Unk801FD328Status*)((u8*)RPSysCoreController::getActiveController() + 0x14);

    pObj->x80 = -5000.0f;
    pObj->y84 = -5000.0f;
    s32 flag;
    if (((s8*)&status)[0x5E] > 0) {
        const EGG::Vector2f& rPos =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->x80 = rPos.x;
        pObj->y84 = rPos.y;
        flag = 1;
    } else {
        flag = 0;
    }
    pObj->flag74 = flag;
}

/**
 * @brief Updates the object's counter and sub-objects
 */
extern "C" void fn_801FDCE4(Unk801FD328* pObj) {
    pObj->field98 = fn_801FF2A8();
    s32 count = pObj->field9C;
    if (count == 0) {
        fn_801D79F0(pObj->fieldC0);
        fn_801D6AE4(pObj->fieldC0, 0, pObj->field328, lbl_80388F90[0],
                    lbl_80388F90[1], 0);
        pObj->field9C = pObj->field9C - 1;
    } else if (count > 0) {
        pObj->field9C = count - 1;
    }
    pObj->pLayoutBC->calc();
    if (pObj->fieldA0 != NULL) {
        fn_801C8A08(&pObj->subC8, pObj->fieldA0);
    }
    pObj->subC8.v1();
    pObj->field344->v32();
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FDCD8() {}

/**
 * @brief Draws the layout of the object
 */
extern "C" void fn_801FDCDC(Unk801FD328* pObj) {
    pObj->pLayoutBC->draw();
}

/**
 * @brief Tests whether the object's state is 4
 */
extern "C" s32 fn_801FD708(Unk801FD328* pObj) {
    return pObj->state == 4;
}

/**
 * @brief Tests whether the object's state is 6
 */
extern "C" s32 fn_801FD71C(Unk801FD328* pObj) {
    return pObj->state == 6;
}

/**
 * @brief Clears a flag and forwards the object
 */
extern "C" void fn_801FD6E8(Unk801FD328* pObj) {
    pObj->pObj7C->flags &= ~1;
    return fn_801CBA0C(pObj->pArg58, pObj->pLayout8C);
}

/**
 * @brief Creates the layout resource accessor
 */
extern "C" void fn_801FDB8C(Unk801FD328* pObj) {
    pObj->pAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Copies a 2D position into the layout object and clears Z
 */
extern "C" void fn_801FD8E0(Unk801FD328* pObj, const f32* pPos) {
    f32 zero = 0.0f;
    f32 x = pPos[0];
    f32 y = pPos[1];
    Unk801FD8E0Layout* pLayout = pObj->pObj7C;

    pLayout->x = x;
    pLayout->y = y;
    volatile f32 vec[3];
    vec[0] = x;
    vec[1] = y;
    vec[2] = zero;
    pLayout->z = zero;
}

/**
 * @brief Binds this object's animation to its layout panes
 */
extern "C" void fn_801FD914(Unk801FD328* pObj) {
    RPSysLayout* pLayout = pObj->pLayout8C;
    nw4r::lyt::Pane* pPane =
        pLayout->findPane((const char*)(lbl_80388DF8 + 0x97));
    fn_801CB574(pObj->pArg58, (u32)pPane);
    pObj->pArg58->field30 = 0;
    pObj->pArg58->fieldB4 = 0;
    pObj->pArg58->fieldB5 = 0;
    fn_801CE404(pObj->pTable54, 0, pObj->pArg58);
    nw4r::lyt::Pane* pPane2 = pLayout->findPane(lbl_803C3028[4]);
    pObj->pPane24 = pPane2;
    RPSysLayout::bindAnmObjToPane(pObj->pAnmObj34, pPane2, true);
    pObj->field4C = 0;
    nw4r::lyt::Pane* pPane3 =
        pLayout->findPane((const char*)(lbl_80388DF8 + 0xA2));
    ((Unk801FD8E0Layout*)pPane3)->flags &= ~1;
    pObj->flag74 = 1;
    pObj->field75 = 0;
    pObj->pObj7C = (Unk801FD8E0Layout*)pObj->pLayout8C->findPane(
        (const char*)(lbl_80388DF8 + 0x11B));
    pObj->pObj7C->flags &= ~1;
    pObj->state = 3;
    fn_801CBA0C(pObj->pArg58, pObj->pLayout8C);
}

/**
 * @brief Creates this object's layout, table and scene
 */
extern "C" void fn_801FDA24(Unk801FD328* pObj, EGG::Archive* pArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80388DF8 + 0x124), 0);
    pObj->pAccessor->mountArchive(pFile, NULL);
    RPSysLayout* pLayout = RPSysLayout::create(
        NULL, pObj->pAccessor, (const char*)(lbl_80388DF8 + 0x131));
    pObj->pLayout8C = pLayout;
    void* pTable = ::operator new(0x324);
    if (pTable != NULL) {
        pTable = fn_801CE528(pTable);
    }
    pObj->pTable54 = pTable;
    void* pScene = ::operator new(0xBC);
    if (pScene != NULL) {
        pScene = fn_801CBB00(pScene);
    }
    pObj->pArg58 = (Unk801CBB00*)pScene;
    RPSysLytAnmObj* pAnmObj =
        pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD08);
    fn_801CB57C(pObj->pArg58, 3, (u32)pAnmObj);
    pAnmObj = pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD08);
    fn_801CB57C(pObj->pArg58, 0, (u32)pAnmObj);
    pObj->pAnmObj34 =
        pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD0C);
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_80388DF8 + 0x143));
    pObj->pMessage2F8 = new RPSysMessage(pRes, NULL);
    pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_80388DF8 + 0x156));
    pObj->pMessage2F4 = new RPSysMessage(pRes, NULL);
}
