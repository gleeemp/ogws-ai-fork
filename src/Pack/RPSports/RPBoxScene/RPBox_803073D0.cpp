#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Forward declarations
extern "C" void fn_80306DEC(Unk803075A4* pObj, const Unk80306A48* pMsg);
extern "C" void fn_80306D54(Unk803075A4* pObj, Unk80306A48* pMsg);
extern "C" void fn_80306C74(Unk803075A4* pObj, Unk80306A48* pMsg);

// Extern Data
extern Unk803075A4* lbl_804BF990;

//! Names of the layouts
static const char* sLayoutNames[] = {
    "boxMsg_00.brlyt",
    "boxGauge_00.brlyt",
    "boxJudge_00.brlyt",
    "boxFTest_00.brlyt",
    "boxEx_00.brlyt",
};

/**
 * @brief Creates the boxing HUD singleton
 */
extern "C" void fn_803075A4() {
    lbl_804BF990 = new Unk803075A4;
}

/**
 * @brief Destroys the boxing HUD singleton
 */
extern "C" void fn_80307560() {
    delete lbl_804BF990;
    lbl_804BF990 = NULL;
}

/**
 * @brief Destructor of the boxing HUD singleton
 */
Unk803075A4::~Unk803075A4() {}

/**
 * @brief Creates the four layout screens of the boxing HUD and initialises them
 */
void Unk803075A4::VF_0x20() {
    mp58 = new Unk803CA028;

    mp60 = new Unk803C9FA0;

    mp64 = new Unk803C9EC8;

    mp68 = new Unk803CA120;

    mp58->unk0C();
    mp60->unk0C();
    mp64->unk0C();
    mp68->unk0C();
}

void Unk803075A4::VF_0x24() {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, "boxing.arc", NULL);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    mp08 = pAccessor;
    pAccessor->mountArchive(pFile, NULL);

    void* pMsg = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mp0C = new RPSysMessage(pMsg, NULL);

    mp58->VF_0x14(sLayoutNames[1]);
    mp60->VF_0x14(sLayoutNames[2]);
    mp64->VF_0x14(sLayoutNames[3]);
    mp68->VF_0x14(sLayoutNames[4]);

    m6C = 1.0f;
}

void Unk803075A4::VF_0x28() {
    m6C = 1.0f;
    mp58->unk18();
    mp60->unk18();
    mp64->unk18();
    mp68->unk18();
}

void Unk803075A4::VF_0x2C() {
    mp60->unk1C();
    mp68->unk1C();
    mp58->unk1C();
    mp64->unk1C();
}

void Unk803075A4::VF_0x30() {
    mp58->unk20();
    mp60->unk20();
    mp64->unk20();
    mp68->unk20();
}

void Unk803075A4::VF_0x34() {
    mp58->unk24();
    mp60->unk24();
    mp64->unk24();
    mp68->unk24();
}

extern "C" void fn_80306FB4(Unk803075A4* pObj, Unk80306A48* pMsg) {
    Unk80306A48* pDst = &pObj->mMsg;

    *pDst = *pMsg;

    switch (pMsg->m00) {
    case 1:
        switch (pMsg->m04) {
        case 0:
            fn_80309B84(pObj->mp58, 1);
            break;
        case 1:
            fn_803099C8(pObj->mp58, pMsg->m20);
            break;
        case 2:
            fn_80309884(pObj->mp58, pMsg);
            break;
        case 3:
            fn_80309B84(pObj->mp58, 0);
            break;
        }
        break;
    case 2:
        fn_80306DEC(pObj, pMsg);
        break;
    case 3:
        fn_80306D54(pObj, pMsg);
        break;
    case 4:
        fn_80306C74(pObj, pMsg);
        break;
    }
}

extern "C" void fn_80306FAC(Unk803075A4* pObj, s32 time) {
    fn_803095AC(pObj->mp58, time);
}

extern "C" void fn_80306FA4(Unk803075A4* pObj, f32 value) {
    fn_80307610(pObj->mp64, value);
}

extern "C" u8 fn_80306F98(Unk803075A4* pObj) {
    return ((u8*)pObj->mp68)[0x24];
}

// TODO(fork): R4 kept, 0xF4 is a member of the boxJudge_00.brlyt layout object
// (mp60), whose class is only modelled by unit-local structs elsewhere
// (Unk803085EC in RPBoxLytPoint); naming it here would invent a class.
extern "C" s32 fn_80306F8C(Unk803075A4* pObj) {
    return pObj->mp60->mUnkF4;
}

extern "C" void fn_80306DEC(Unk803075A4* pObj, const Unk80306A48* pMsg) {
    switch (pMsg->m04) {
    case 0:
        fn_80308A14(pObj->mp60);
        break;
    case 1: {
        Unk80306A48 copy;
        copy.m00 = pMsg->m00;
        copy.m04 = pMsg->m04;
        copy.m08 = pMsg->m08;
        copy.m0Cw = pMsg->m0Cw;
        copy.m10w = pMsg->m10w;
        copy.m14 = pMsg->m14;
        copy.m18 = pMsg->m18;
        copy.m1C = pMsg->m1C;
        copy.m20 = pMsg->m20;
        copy.m24 = pMsg->m24;
        copy.m28 = pMsg->m28;
        copy.m2C = pMsg->m2C;
        copy.m30 = pMsg->m30;
        copy.m34 = pMsg->m34;
        copy.m38 = pMsg->m38;
        copy.m3C = pMsg->m3C;
        copy.m40 = pMsg->m40;
        copy.m44 = pMsg->m44;
        fn_80308938(pObj->mp60, &copy);
        break;
    }
    case 2:
        fn_80308810(pObj->mp60);
        break;
    case 3:
        fn_80308778(pObj->mp60, 3, 3);
        break;
    case 4:
        fn_80308778(pObj->mp60, 4, 4);
        break;
    case 5:
        fn_80308778(pObj->mp60, 5, 5);
        break;
    case 6:
        fn_80308778(pObj->mp60, 6, 6);
        break;
    case 7:
        fn_80308778(pObj->mp60, 7, 7);
        break;
    case 8:
        fn_80308778(pObj->mp60, 8, 8);
        break;
    case 9:
        fn_803085EC(pObj->mp60, 1, 2);
        break;
    case 10:
        fn_803085EC(pObj->mp60, 2, 1);
        break;
    }
}

extern "C" void fn_80306D54(Unk803075A4* pObj, Unk80306A48* pMsg) {
    switch (pMsg->m04) {
    case 0:
        fn_80308024(pObj->mp64, 1);
        break;
    case 1:
        fn_80307F54(pObj->mp64, 1);
        break;
    case 2:
        fn_80308024(pObj->mp64, 2);
        break;
    case 3:
        fn_80307F54(pObj->mp64, 2);
        break;
    case 4:
        fn_80308024(pObj->mp64, 3);
        break;
    case 5:
        fn_80307F54(pObj->mp64, 3);
        break;
    case 6: {
        f32 value = pMsg->m24;
        fn_80307610(pObj->mp64, value);
        break;
    }
    case 7:
        fn_80307C6C(pObj->mp64, pMsg->m28, pMsg->m2C == 1);
        break;
    }
}

extern "C" void fn_80306C74(Unk803075A4* pObj, Unk80306A48* pMsg) {
    bool flag = false;
    int id;
    switch (pMsg->m04) {
    case 0:
    case 6:
        id = 0;
        break;
    case 1:
    case 7:
        id = 1;
        break;
    case 2:
    case 8:
        id = 2;
        break;
    case 3:
    case 9:
        id = 3;
        break;
    case 4:
    case 10:
        id = 4;
        break;
    case 5:
    case 11:
        id = 5;
        break;
    case 12:
    case 18:
        id = 6;
        break;
    case 13:
    case 19:
        id = 7;
        break;
    case 14:
    case 20:
        id = 8;
        break;
    case 15:
    case 21:
        id = 9;
        break;
    case 16:
    case 22:
        id = 10;
        break;
    case 17:
    case 23:
        id = 11;
        break;
    }

    switch (pMsg->m04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        flag = true;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        flag = false;
        break;
    }

    if (flag) {
        fn_8030AADC(pObj->mp68, id, flag, pMsg->m08, pMsg->m44);
    } else {
        fn_8030AA6C(pObj->mp68, id);
    }
}
