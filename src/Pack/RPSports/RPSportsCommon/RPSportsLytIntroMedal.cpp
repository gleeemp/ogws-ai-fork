#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Declarations of data defined in other units
extern "C" u32 lbl_803C2FD0[3];
extern "C" u32 lbl_803C2FDC[3];
extern "C" f32 lbl_804C2104;
extern "C" f32 lbl_804C2110;

struct Point3 {
    u32 x, y, z;
};

/**
 * @brief Intro medal of the intro scene
 * @details Builds its layout from the medal archive, binds the medal's panes and owns the
 * three effects that play on it. Its constructor fn_801FC57C allocates 0x68 bytes and
 * creates the effects with `new RPSysEffect(pName, 0, 0)`.
 */
struct UnkIntroMedal {
    void* mpUnk00;                // at 0x00
    RPSysLayout* mpLayout;        // at 0x04
    RPSysLytAnmObj* mpAnmObj08;   // at 0x08
    RPSysLytAnmObj* mpAnmObj0C;   // at 0x0C
    char unk10[0x14 - 0x10];      // at 0x10
    RPSysLytAnmObj* mpAnmObj14;   // at 0x14
    RPSysLytAnmObj* mpAnmObj18;   // at 0x18
    nw4r::lyt::Pane* mpPanes[13]; // at 0x1C
    RPSysEffect* mpEffects[3];    // at 0x50
    s32 mUnk5C;                   // at 0x5C
    f32 mUnk60;                   // at 0x60
    u8 mUnk64;                    // at 0x64
    u8 mUnk65;                    // at 0x65
};

/**
 * @brief Layout owner of the medal list
 * @details Its six animation objects are created from one archive and bound to
 * the 16 panes found in the layout.
 */
struct UnkIntroMedalPanes {
    void* mpUnk00;                  // at 0x00
    RPSysLayout* mpLayout;          // at 0x04
    RPSysLytAnmObj* mpAnmObj08;     // at 0x08
    RPSysLytAnmObj* mpAnmObj0C;     // at 0x0C
    RPSysLytAnmObj* mpAnmObj10;     // at 0x10
    RPSysLytAnmObj* mpAnmObj14;     // at 0x14
    RPSysLytAnmObj* mpAnmObj18;     // at 0x18
    nw4r::lyt::Pane* mpPanes[16];   // at 0x1C
    u8 unk5C[0x64 - 0x5C];          // at 0x5C
    u32 mUnk64;                     // at 0x64
    u32 mUnk68;                     // at 0x68
    f32 mUnk6C;                     // at 0x6C
    f32 mUnk70;                     // at 0x70
    u8 mUnk74;                      // at 0x74
    u8 unk75[0x78 - 0x75];          // at 0x75
};

/**
 * @brief Event queued by the intro medal scene
 */
struct UnkIntroMedalEvent {
    s32 type;  // at 0x00
    s32 value; // at 0x04
};

/**
 * @brief Intro medal sequence
 * @details The scene allocates one (0x114 bytes) at 0x94 of its own object and queues the
 * actions the intro medal has to perform in its event list.
 */
struct UnkIntroMedalSequence {
    u32 mUnk00;                    // at 0x00
    u32 mUnk04;                    // at 0x04
    u32 mUnk08;                    // at 0x08
    s32 mUnk0C;                    // at 0x0C
    UnkIntroMedalEvent events[30]; // at 0x10
    UnkIntroMedalEvent* pEventEnd; // at 0x100
    u32 mUnk104;                   // at 0x104
    s32 mUnk108;                   // at 0x108
    s32 mUnk10C;                   // at 0x10C
    s32 mUnk110;                   // at 0x110
};

extern "C" void fn_801FB8D4(void) {}

extern "C" void fn_801FD31C(void) {}

/**
 * @brief Object whose thunk at fn_801FD320 draws its layout
 * @details Its class belongs to the unit that owns the neighbouring thunks; only the layout
 * member it draws is known here.
 */
struct UnkIntroMedalThunk {
    u8 unk00[0x8C];        // at 0x00
    RPSysLayout* mpLayout; // at 0x8C
};

extern "C" void fn_801FCD88(UnkIntroMedalPanes* pObj, u32 value) {
    pObj->mUnk68 = value;
}

extern "C" void fn_801FD320(UnkIntroMedalThunk* pObj) {
    pObj->mpLayout->draw();
}

extern "C" int fn_801FBE84(UnkIntroMedal* pObj) {
    return pObj->mUnk5C == 5;
}

extern "C" bool fn_801FBE98(UnkIntroMedal* pObj) {
    return pObj->mUnk5C >= 4;
}

extern "C" void fn_801FBEB4(UnkIntroMedal* pObj) {
    if (pObj->mUnk5C == 0) {
        pObj->mUnk5C = 1;
    }
}

extern "C" void fn_801FBECC(UnkIntroMedal* pObj) {
    if (pObj->mUnk64 != 0) {
        pObj->mpLayout->draw();
    }
}

extern "C" int fn_801FCD90(UnkIntroMedalPanes* pObj) {
    return pObj->mUnk64 == 3;
}

extern "C" void fn_801FCDA4(UnkIntroMedalPanes* pObj) {
    if (pObj->mUnk64 == 0) {
        pObj->mUnk64 = 1;
    }
}

extern "C" void fn_801FCDBC(UnkIntroMedalPanes* pObj) {
    if (pObj->mUnk74 != 0) {
        pObj->mpLayout->draw();
    }
}

extern "C" void fn_801FAC10(UnkIntroMedalSequence* pObj) {
    if (pObj->mUnk0C == 0) {
        Point3 pt = *(Point3*)lbl_803C2FD0;
        pObj->mUnk0C = 2;
        *(Point3*)&pObj->mUnk00 = pt;
        pObj->mUnk104 = 1;
    }
}

extern "C" void fn_801FAC60(UnkIntroMedalSequence* pObj) {
    if (pObj->mUnk0C == 0) {
        Point3 pt = *(Point3*)lbl_803C2FDC;
        pObj->mUnk0C = 1;
        *(Point3*)&pObj->mUnk00 = pt;
        pObj->mUnk104 = 1;
    }
}

extern "C" void fn_801FD088(UnkIntroMedalPanes* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    f32 value = lbl_804C2110;
    pObj->mUnk64 = 0;
    pObj->mUnk6C = value;
    pObj->mUnk74 = 0;
    pObj->mUnk70 = value;
}

extern "C" void fn_801FD2B4(UnkIntroMedalPanes* pObj) {
    f32 value = lbl_804C2110;
    pObj->mpUnk00 = NULL;
    pObj->mpLayout = NULL;
    pObj->mUnk64 = 0;
    pObj->mUnk68 = -1;
    pObj->mUnk70 = value;
    pObj->mUnk74 = 0;
    // TODO(fork): the panes are zeroed one by one by the bytes; a loop reorders the stores.
    pObj->mpPanes[0] = NULL;
    pObj->mpPanes[1] = NULL;
    pObj->mpPanes[2] = NULL;
    pObj->mpPanes[3] = NULL;
    pObj->mpPanes[4] = NULL;
    pObj->mpPanes[5] = NULL;
    pObj->mpPanes[6] = NULL;
    pObj->mpPanes[7] = NULL;
    pObj->mpPanes[8] = NULL;
    pObj->mpPanes[9] = NULL;
    pObj->mpPanes[10] = NULL;
    pObj->mpPanes[11] = NULL;
    pObj->mpPanes[12] = NULL;
    pObj->mpPanes[13] = NULL;
    pObj->mpPanes[14] = NULL;
    pObj->mpPanes[15] = NULL;
}

// Declarations of data defined in other units
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF748;
extern "C" u8 lbl_803C2F80[];

// Declarations of functions defined in other units
extern "C" void fn_801C9C8C(void* pObj);
extern "C" void fn_801CB3B8(void* pObj);
extern "C" void fn_801CE024(void* pObj);
extern "C" void* fn_801F9410(void* pObj);

/**
 * @brief Virtual object type used by the singleton at lbl_804BF748
 */
class UnkIntroMedal0 {
public:
    virtual void Reset(int arg);
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkManager {
    u8 pad_00[0x44]; // offset 0x0
    s32 field_44;    // offset 0x44
    u8 pad_48[0x4];  // offset 0x48
    u32 field_4C;    // offset 0x4C
};

struct Entry8 {
    s32 key;   // offset 0x0
    s32 value; // offset 0x4
};

extern "C" void fn_801FAB6C(void) {
    if (lbl_804BF748 != NULL) {
        ((UnkIntroMedal0*)lbl_804BF748)->Reset(1);
    }
    lbl_804BF748 = NULL;
}

extern "C" void fn_801FABB0(void) {
    u8* pObj = (u8*)::operator new(0x5CC);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C2F80;
        fn_801C9C8C(pObj + 0xF8);
        fn_801CB3B8(pObj + 0x350);
        fn_801CE024(pObj + 0x5B4);
    }
    lbl_804BF748 = pObj;
}



/**
 * @brief Restarts the intro medal and kills its effects
 *
 * @param pObj Medal
 */
// TODO(fork): 96% scheduling: every instruction but the placement of the loop counter's `li r31, 0` matches.
// Retail emits li r0, 0 / stw r0, 0x5C / li r31, 0 / stfs f0, 0x60 / stb r0, 0x64 / stb r0, 0x65; every honest
// spelling tried emits both li's together, because the counter's zero and the stores' zero are one constant.
extern "C" void fn_801FC378(UnkIntroMedal* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    f32 value = lbl_804C2104;
    int i = 0;
    pObj->mUnk5C = 0;
    pObj->mUnk60 = value;
    pObj->mUnk64 = 0;
    pObj->mUnk65 = 0;
    while (i < 3) {
        pObj->mpEffects[i]->forceKill();
        i++;
    }
}


extern "C" void fn_801F90D0(void* pObj);


extern "C" u32 lbl_804A48A0[];

extern "C" void fn_801FC648(void) {
    lbl_804A48A0[0] = 1;
    lbl_804A48A0[1] = 0;
    lbl_804A48A0[2] = 1;
    lbl_804A48A0[3] = 29610;
    lbl_804A48A0[4] = 0;
    lbl_804A48A0[5] = 1;
    lbl_804A48A0[6] = 1;
    lbl_804A48A0[7] = 1;
    lbl_804A48A0[8] = 29611;
    lbl_804A48A0[9] = 0;
    lbl_804A48A0[10] = 1;
    lbl_804A48A0[11] = 2;
    lbl_804A48A0[12] = 1;
    lbl_804A48A0[13] = 29612;
    lbl_804A48A0[14] = 0;
    lbl_804A48A0[15] = 0;
    lbl_804A48A0[16] = 0;
    lbl_804A48A0[17] = 2;
    lbl_804A48A0[18] = 29620;
    lbl_804A48A0[19] = 0;
    lbl_804A48A0[20] = 0;
    lbl_804A48A0[21] = 1;
    lbl_804A48A0[22] = 1;
    lbl_804A48A0[23] = 29621;
    lbl_804A48A0[24] = 0;
    lbl_804A48A0[25] = 0;
    lbl_804A48A0[26] = 2;
    lbl_804A48A0[27] = 1;
    lbl_804A48A0[28] = 29622;
    lbl_804A48A0[29] = 0;
    lbl_804A48A0[30] = 2;
    lbl_804A48A0[31] = 0;
    lbl_804A48A0[32] = 1;
    lbl_804A48A0[33] = 29630;
    lbl_804A48A0[34] = 0;
    lbl_804A48A0[35] = 2;
    lbl_804A48A0[36] = 1;
    lbl_804A48A0[37] = 1;
    lbl_804A48A0[38] = 29631;
    lbl_804A48A0[39] = 0;
    lbl_804A48A0[40] = 2;
    lbl_804A48A0[41] = 2;
    lbl_804A48A0[42] = 1;
    lbl_804A48A0[43] = 29632;
    lbl_804A48A0[44] = 0;
    lbl_804A48A0[45] = 4;
    lbl_804A48A0[46] = 0;
    lbl_804A48A0[47] = 1;
    lbl_804A48A0[48] = 29650;
    lbl_804A48A0[49] = 0;
    lbl_804A48A0[50] = 4;
    lbl_804A48A0[51] = 1;
    lbl_804A48A0[52] = 1;
    lbl_804A48A0[53] = 29652;
    lbl_804A48A0[54] = 0;
    lbl_804A48A0[55] = 4;
    lbl_804A48A0[56] = 2;
    lbl_804A48A0[57] = 1;
    lbl_804A48A0[58] = 29651;
    lbl_804A48A0[59] = 0;
    lbl_804A48A0[60] = 3;
    lbl_804A48A0[61] = 0;
    lbl_804A48A0[62] = 1;
    lbl_804A48A0[63] = 29642;
    lbl_804A48A0[64] = 0;
    lbl_804A48A0[65] = 3;
    lbl_804A48A0[66] = 1;
    lbl_804A48A0[67] = 1;
    lbl_804A48A0[68] = 29641;
    lbl_804A48A0[69] = 0;
    lbl_804A48A0[70] = 3;
    lbl_804A48A0[71] = 2;
    lbl_804A48A0[72] = 1;
    lbl_804A48A0[73] = 29640;
    lbl_804A48A0[74] = 0;
    lbl_804A48A0[75] = 5;
    lbl_804A48A0[76] = 3;
    lbl_804A48A0[77] = 0;
    lbl_804A48A0[78] = 0;
    lbl_804A48A0[79] = 0;
}

extern "C" s32 lbl_804BF750;
extern "C" const char* lbl_803C3018[];


extern "C" s32 fn_801F93C4(void* pObj, s32 arg);



extern "C" s32 fn_801F93FC(void* pObj);


extern "C" s32 fn_801F9390(void* pObj, s32 arg);
extern "C" s32 fn_801F7FE4(s32 arg);

/**
 * @brief Pane object seen by this unit
 */
struct UnkPane {
    u8 pad_00[0xB7]; // offset 0x0
    u8 field_B7;     // offset 0xB7
};


extern "C" u8 lbl_803889A0[];

extern "C" void fn_801FC3F0(UnkIntroMedal* pObj, EGG::Archive* pArchive, void* arg5) {
    u8* pBase = lbl_803889A0;
    pObj->mpUnk00 = arg5;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, (const char*)(pBase + 0x73), NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)(pBase + 0x8A));
    pObj->mpAnmObj08 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xA6));
    pObj->mpAnmObj0C = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xC8));
    pObj->mpAnmObj14 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xEB));
    pObj->mpAnmObj18 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0x110));
    pObj->mpPanes[1] = pObj->mpLayout->findPane((const char*)(pBase + 0x136));
    pObj->mpPanes[2] = pObj->mpLayout->findPane((const char*)(pBase + 0x141));
    pObj->mpPanes[3] = pObj->mpLayout->findPane((const char*)(pBase + 0x14C));
    pObj->mpPanes[4] = pObj->mpLayout->findPane((const char*)(pBase + 0x157));
    pObj->mpPanes[5] = pObj->mpLayout->findPane((const char*)(pBase + 0x162));
    pObj->mpPanes[6] = pObj->mpLayout->findPane((const char*)(pBase + 0x16D));
    pObj->mpPanes[7] = pObj->mpLayout->findPane((const char*)(pBase + 0x179));
    pObj->mpPanes[8] = pObj->mpLayout->findPane((const char*)(pBase + 0x185));
    pObj->mpPanes[9] = pObj->mpLayout->findPane((const char*)(pBase + 0x191));
    pObj->mpPanes[10] = pObj->mpLayout->findPane((const char*)(pBase + 0x19D));
}


extern "C" u8 lbl_80388B48[];

extern "C" void fn_801FD0D0(UnkIntroMedalPanes* pObj, EGG::Archive* pArchive, void* arg5) {
    u8* pBase = lbl_80388B48;
    pObj->mpUnk00 = arg5;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, (const char*)(pBase + 0x71), NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)(pBase + 0x80));
    pObj->mpAnmObj08 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0x94));
    pObj->mpAnmObj0C = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xAE));
    pObj->mpAnmObj10 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xC8));
    pObj->mpAnmObj14 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xE3));
    pObj->mpAnmObj18 = pObj->mpLayout->createAnmObj(NULL, pAccessor, (const char*)(pBase + 0xFD));
    pObj->mpPanes[2] = pObj->mpLayout->findPane((const char*)(pBase + 0x118));
    pObj->mpPanes[3] = pObj->mpLayout->findPane((const char*)(pBase + 0x123));
    pObj->mpPanes[4] = pObj->mpLayout->findPane((const char*)(pBase + 0x12E));
    pObj->mpPanes[5] = pObj->mpLayout->findPane((const char*)(pBase + 0x139));
    pObj->mpPanes[6] = pObj->mpLayout->findPane((const char*)(pBase + 0x144));
    pObj->mpPanes[7] = pObj->mpLayout->findPane((const char*)(pBase + 0x14F));
    pObj->mpPanes[8] = pObj->mpLayout->findPane((const char*)(pBase + 0x15A));
    pObj->mpPanes[9] = pObj->mpLayout->findPane((const char*)(pBase + 0x165));
    pObj->mpPanes[10] = pObj->mpLayout->findPane((const char*)(pBase + 0x170));
    pObj->mpPanes[11] = pObj->mpLayout->findPane((const char*)(pBase + 0x17B));
    pObj->mpPanes[12] = pObj->mpLayout->findPane((const char*)(pBase + 0x186));
    pObj->mpPanes[13] = pObj->mpLayout->findPane((const char*)(pBase + 0x191));
    pObj->mpPanes[14] = pObj->mpLayout->findPane((const char*)(pBase + 0x19C));
    pObj->mpPanes[15] = pObj->mpLayout->findPane((const char*)(pBase + 0x18));
}

class PmfHolder {
public:
    void (PmfHolder::*pmf)(); // 0x0
    u8 pad_0C[0xF4];
    u32 field_100; // 0x100
    u32 field_104; // 0x104
};

extern "C" void fn_801FB8D8(PmfHolder* pObj) {
    if (pObj->field_104 != 0) {
        pObj->field_104 = 0;
        pObj->field_100 = (u32)((u8*)pObj + 0x10);
    }
    (pObj->*pObj->pmf)();
}

/**
 * @brief Updates the intro medal state from the manager state
 *
 * @param pObj Object
 */
extern "C" UnkIntroMedalSequence* fn_801FBA3C(UnkIntroMedalSequence* pObj) {
    switch (((UnkManager*)lbl_804BF730)->field_44) {
    case 0:
        pObj->mUnk108 = (u32)fn_801F9410(lbl_804BF740);
        pObj->mUnk10C = 0;
        pObj->mUnk110 = 0;
        break;
    case 1:
    case 2:
    default:
        break;
    }

    return pObj;
}

/**
 * @brief Rebinds the medal panes to the controller's animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_801FBBD4(UnkIntroMedalPanes* pObj) {
    void* pMgr = lbl_804BF740;
    s32 controller = fn_801F93C4(pMgr, fn_801F93FC(pMgr));
    controller = EGG::CoreControllerMgr::instance()->getNthController(controller)->getChannelID();
    s32 j;

    for (int i = 1; i <= 4; i++) {
        RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[i], true);
        RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[i], true);
    }

    j = 0;
    for (int i = 1; i <= 4; i++) {
        if (j == controller) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[i], true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[i], true);
        }

        j++;
    }
}

struct UnkIntroMedalMgr {
    u8 pad_00[0x7C]; // offset 0x0
    u32 field_7C;    // offset 0x7C
};

extern "C" void fn_801FCC78(UnkIntroMedalPanes* pObj, s32 arg1, s32 arg2, s32 arg3);
extern "C" void fn_801FF988(void* pObj);
extern "C" void fn_801FF958(void* pObj, s32 index);
extern "C" void fn_801FF9D0(void* pObj, void* pPane, u32 arg2, f32 arg3, f32 arg4);
extern "C" s32 fn_801FF9B0(void* pObj);
extern "C" void fn_801FC7F8(UnkIntroMedalPanes* pObj);
extern "C" void fn_801FC9BC(UnkIntroMedalPanes* pObj);
extern "C" f32 lbl_804C2114;

/**
 * @brief Advances the intro medal state machine
 *
 * @param pObj Object
 */
extern "C" void fn_801FCDD4(UnkIntroMedalPanes* pObj) {
    switch (pObj->mUnk64) {
    case 0:
        pObj->mUnk74 = 0;
        break;
    case 1: {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnmObj08);

        pObj->mpAnmObj08->restart();

        if ((s32)fn_801F9410(lbl_804BF740) == 1) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[12], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[13], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[14], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPanes[15], true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[12], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[13], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[14], true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPanes[15], true);
        }

        s32 i;
        u32 pMgr = ((UnkIntroMedalMgr*)lbl_804BF730)->field_7C;
        s32 count = (s32)fn_801F9410(lbl_804BF740);
        fn_801FF988((void*)pMgr);
        for (i = 0; i < count; i++) {
            fn_801FF958((void*)pMgr, i);
        }

        nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane((const char*)(lbl_80388B48 + 0x60));
        f32 value = lbl_804C2110;
        fn_801FF9D0((void*)pMgr, pPane, 0, value, value);
        fn_801FC7F8(pObj);
        fn_801FC9BC(pObj);
        pObj->mUnk6C = lbl_804C2110;
        pObj->mUnk64++;
    }
        // fall through
    case 2:
        if ((s32)fn_801F9410(lbl_804BF740) == 1) {
            fn_801FCC78(pObj, 0, 2, 1);
            fn_801FCC78(pObj, 1, 7, 0);
        } else {
            fn_801FCC78(pObj, 0, 2, 1);
            fn_801FCC78(pObj, 1, 7, 1);
        }

        pObj->mpLayout->calc();

        if (fn_801FF9B0((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C) != 0) {
            pObj->mUnk64++;
        }

        pObj->mUnk74 = 1;
        break;
    case 3:
        if (pObj->mUnk70 > lbl_804C2110) {
            pObj->mUnk70 -= lbl_804C2114;
            pObj->mpLayout->calc();
            pObj->mUnk74 = 1;
        } else {
            pObj->mUnk74 = 0;
        }
        break;
    }
}

// Declarations of data defined in other units
extern "C" f32 lbl_804C20E8;
extern "C" u32 lbl_803C2FE8[3];
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF760;

// Declarations of functions defined in other units
extern "C" void fn_801EE518(void* pMgr, u32 arg);
extern "C" void fn_802016CC(void* pUnk);
extern "C" void fn_801F935C(void* pMgr);
extern "C" void fn_801E73B0(void* pMgr);
extern "C" void fn_801ECA7C(u32 arg);
extern "C" s32 fn_801F9390(void* pMgr, s32 arg);
extern "C" void fn_80212000(void* pA, s32 arg);
extern "C" void fn_801F9098(void* pMgr);
extern "C" s32 fn_801F9090(void* pMgr);
extern "C" void fn_80202C00(void* pUnk);
extern "C" s32 fn_801EE354(void* pMgr);
extern "C" void fn_801EFA3C(void* pObj);
extern "C" s32 fn_80202BA8(void* pUnk);

/**
 * @brief Manager object seen by fn_801FAF28
 */
struct Unk801FAF28Mgr {
    u8 pad_00[0x4C]; // at 0x0
    s32 field_4C;    // at 0x4C
    f32 field_50;    // at 0x50
    u32 field_54;    // at 0x54
    u8 pad_58[0x10]; // at 0x58
    void* field_68;  // at 0x68
    u8 pad_6C[0x14]; // at 0x6C
    void* field_80;  // at 0x80
};

/**
 * @brief Object reached through the manager's field at 0x80
 */
struct Unk801FAF28Obj {
    u8 pad_00[0x10];      // at 0x0
    s32 field_10;         // at 0x10
    u8 pad_14[0x250 - 0x14]; // at 0x14
    s32 field_250;        // at 0x250
};


/**
 * @brief Event queue view of the intro medal object
 */
struct Unk801FAF28 {
    s32 field_00;                  // at 0x0
    s32 field_04;                  // at 0x4
    s32 field_08;                  // at 0x8
    s32 field_0C;                  // at 0xC
    UnkIntroMedalEvent events[30]; // at 0x10
    UnkIntroMedalEvent* pEventEnd; // at 0x100
    u32 field_104;                 // at 0x104
    s32 field_108;                 // at 0x108
    s32 field_10C;                 // at 0x10C
    s32 field_110;                 // at 0x110
};

/**
 * @brief Tests whether an event is queued, queueing it when it is not
 *
 * @param pObj Object
 * @param type Event type
 */
static inline bool CheckEvent(Unk801FAF28* pObj, s32 type) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    UnkIntroMedalEvent* pIt = pEntry;
    while (--pIt >= pObj->events) {
        if (pIt->type == type) {
            return false;
        }
    }
    pObj->pEventEnd++;
    pEntry->type = type;
    return true;
}

/**
 * @brief Gets the value of a queued event, queueing it as enabled when absent
 *
 * @param pObj Object
 * @param type Event type
 */
static inline bool GetEventBool(Unk801FAF28* pObj, s32 type) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    UnkIntroMedalEvent* pIt = pEntry;
    while (--pIt >= pObj->events) {
        if (pIt->type == type) {
            return pIt->value > 0;
        }
    }
    pObj->pEventEnd++;
    pEntry->type = type;
    pEntry->value = 1;
    return true;
}

/**
 * @brief Writes the value of a queued event
 *
 * @param pObj Object
 * @param type Event type
 * @param value New value
 */
static inline void SetEventValue(Unk801FAF28* pObj, s32 type, s32 value) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    while (--pEntry >= pObj->events) {
        if (pEntry->type == type) {
            pEntry->value = value;
            return;
        }
    }
}

/**
 * @brief Handles the queued events of the intro medal scene
 *
 * @param pObj Object
 */
// TODO(fork): 99.96% registers: every instruction but the three of the case-2 tail matches; the compiler
// keeps the scene creator instance in r29 (the register pObj just died in) where retail keeps it in r28.
extern "C" void fn_801FAF28(Unk801FAF28* pObj) {
    Unk801FAF28Obj* pUnk;
    Unk801FAF28Mgr* pMgr = (Unk801FAF28Mgr*)lbl_804BF730;
    pUnk = (Unk801FAF28Obj*)pMgr->field_80;

    if (CheckEvent(pObj, 0x22C)) {
        fn_801EE518(pMgr, 0);
        pMgr->field_4C = 1;
        fn_802016CC(pUnk);
    }

    if (GetEventBool(pObj, 0x23A)) {
        bool notReady = !(lbl_804C20E8 == pMgr->field_50);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x23A, notReady);
    }

    if (CheckEvent(pObj, 0x23C)) {
        fn_801F935C(lbl_804BF740);
        fn_801E73B0(lbl_804BF708);
        fn_801ECA7C(0);
        void* pUnk2 = lbl_804BF760;
        fn_80212000(pUnk2, fn_801F9390(lbl_804BF740, -1));
        fn_801F9098(lbl_804BF740);
    }

    if (GetEventBool(pObj, 0x252)) {
        bool notReady = !fn_801F9090(lbl_804BF740);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x252, notReady);
    }

    if (CheckEvent(pObj, 0x254)) {
        fn_80202C00(pUnk);
        if ((s32)fn_801F9410(lbl_804BF740) == 1) {
            RPSysCursorDrawMgr::instance()->startDpdCheck();
            RPSysCursorDrawMgr::instance()->createActiveCursor();
        }
    }

    if (GetEventBool(pObj, 0x262)) {
        bool notDone = fn_801EE354(pMgr) == 0;
        if (!notDone) {
            SetEventValue(pObj, 0x262, 0);
        }
    }

    if (GetEventBool(pObj, 0x266)) {
        bool notReady = !fn_80202BA8(pUnk);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x266, notReady);
    }

    if (CheckEvent(pObj, 0x268)) {
        switch (pUnk->field_250) {
        case 0:
            RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
            return;
        case 1:
            RPSysSceneCreator::instance()->changeSceneAfterFade(10, false);
            return;
        case 2:
            if (pObj->field_10C + 1 == pObj->field_108) {
                Point3 pt = *(Point3*)lbl_803C2FE8;
                pObj->field_0C = 3;
                *(Point3*)&pObj->field_00 = pt;
                pObj->field_104 = 1;
                return;
            }
            RPSndAudioMgr::instance()->setAutoFadeOnRetry();
            pObj->field_110 = pObj->field_10C + 1;
            {
                RPSysSceneCreator* pCreator = RPSysSceneCreator::instance();
                pCreator->changeSceneAfterFade(
                    pCreator->getSceneID((RPSysSceneCreator::ESportID)(
                        (Unk801FAF28Mgr*)lbl_804BF730)->field_54),
                    false);
            }
            break;
        default:
            return;
        }
    }
}

/**
 * @brief Handles the back-button events of the intro medal scene
 *
 * @param pObj Event queue object
 */
extern "C" void fn_801FB4A8(Unk801FAF28* pObj) {
    Unk801FAF28Obj* pUnk;
    Unk801FAF28Mgr* pMgr = (Unk801FAF28Mgr*)lbl_804BF730;
    pUnk = (Unk801FAF28Obj*)pMgr->field_68;

    if (CheckEvent(pObj, 0x1E8)) {
        fn_801EE518(pMgr, 0);
        void* pUnk2;
        s32 i = (s32)fn_801F9410(lbl_804BF740) - 1;
        do {
            pUnk2 = lbl_804BF760;
            fn_80212000(pUnk2, fn_801F9390(lbl_804BF740, i));
        } while (--i >= 0);
        fn_801F9098(lbl_804BF740);
    }

    if (GetEventBool(pObj, 0x1FB)) {
        bool notReady = !fn_801F9090(lbl_804BF740);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x1FB, notReady);
    }

    if (CheckEvent(pObj, 0x1FD)) {
        fn_801EFA3C(pUnk);
        RPSysCursorDrawMgr::instance()->startDpdCheck();
        RPSysCursorDrawMgr::instance()->createActiveCursor();
    }

    if (GetEventBool(pObj, 0x209)) {
        bool notDone = fn_801EE354(pMgr) == 0;
        if (!notDone) {
            SetEventValue(pObj, 0x209, 0);
        }
    }

    if (GetEventBool(pObj, 0x20C)) {
        s32 notReady = pUnk->field_10 < 0;
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x20C, notReady);
    }

    if (CheckEvent(pObj, 0x20E)) {
        switch (pUnk->field_10) {
        case 0:
            if (RPSysSceneCreator::instance()->getSportID(-1) == 2) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(14, false);
            } else {
                RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
            }
            break;

        case 1:
            RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
            break;
        }
    }
}
