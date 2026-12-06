#include <Pack/RPSports/RPTnsScene.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8021462C {
    // total size: 0x38
    u8 pad_00[0x14];   // offset 0x0, size 0x14
    u32 field_0x14;    // offset 0x14, size 0x4
    u8 pad_18[0x18];   // offset 0x18, size 0x18
    u32 field_0x30;    // offset 0x30, size 0x4
};

// Extern Functions
extern "C" void fn_8023F660(void* pObj);
extern "C" void fn_80231C54(void* pObj);
extern "C" void fn_80232E70(void* pObj);
extern "C" void fn_8022CBB0(void* pObj);
extern "C" void fn_80220E44(void* pObj);
extern "C" void fn_8024037C(void* pObj);
extern "C" void fn_80234278(void* pObj);
extern "C" void fn_8022CC68(void* pObj);
extern "C" void fn_80220E98(void* pObj);
extern "C" void fn_80232EF4(void* pObj);

/**
 * @brief Object operated on by the update functions
 */
struct Unk802147DC {
    u8 pad_00[0x8];   // offset 0x0, size 0x8
    s32 field_0x8;    // offset 0x8, size 0x4
    s32 field_0xC;    // offset 0xC, size 0x4
    s32 field_0x10;   // offset 0x10, size 0x4
    void* field_0x14; // offset 0x14, size 0x4
    void* field_0x18; // offset 0x18, size 0x4
    void* field_0x1C; // offset 0x1C, size 0x4
    void* field_0x20; // offset 0x20, size 0x4
    void* field_0x24; // offset 0x24, size 0x4
    void* field_0x28; // offset 0x28, size 0x4
    void* field_0x2C; // offset 0x2C, size 0x4
    void* field_0x30; // offset 0x30, size 0x4
    u32 field_0x34;  // offset 0x34, size 0x4
};

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_802147DC(Unk802147DC* pObj) {
    if (pObj->field_0x8 <= 0) {
        fn_80232E70(pObj->field_0x28);
        fn_8022CBB0(pObj->field_0x1C);
        fn_80220E44(pObj->field_0x18);
        fn_8024037C(pObj->field_0x2C);
        fn_80234278(pObj->field_0x24);
    }
}

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_80214838(Unk802147DC* pObj) {
    if (pObj->field_0x8 <= 0) {
        fn_8022CC68(pObj->field_0x1C);
        fn_80220E98(pObj->field_0x18);
        fn_80232EF4(pObj->field_0x28);
    }
}

/**
 * @brief Forwards the object at offset 0x30 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_8021462C(Unk8021462C* pObj) {
    fn_8023F660((void*)pObj->field_0x30);
}

/**
 * @brief Forwards the object at offset 0x14 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_80214634(Unk8021462C* pObj) {
    fn_80231C54((void*)pObj->field_0x14);
}

extern "C" u32 OSGetTick();
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" void fn_80216810(void* pObj);
extern "C" void fn_802320C0(void* pObj);
extern "C" void fn_802331B4(void* pObj);
extern "C" void fn_8022CECC(void* pObj);
extern "C" void fn_802342C4(void* pObj);
extern "C" void fn_80220F88(void* pObj);
extern "C" void fn_8023F870(void* pObj);
extern "C" void fn_8021C8138(void* pObj);

/**
 * @brief Initializes the random seed and all sub objects
 *
 * @param pObj Object
 */
extern "C" void fn_80214978(Unk802147DC* pObj) {
    u32 tick;
    do {
        tick = OSGetTick();
        lbl_804BF678 = tick;
    } while (tick == 0);
    do {
        tick = OSGetTick();
        lbl_804BF67C = tick;
    } while (tick == 0);
    pObj->field_0x10 = 0;
    fn_80216810(pObj->field_0x20);
    fn_802320C0(pObj->field_0x14);
    fn_802331B4(pObj->field_0x28);
    fn_8022CECC(pObj->field_0x1C);
    fn_802342C4(pObj->field_0x24);
    fn_80220F88(pObj->field_0x18);
    fn_8023F870(pObj->field_0x30);
    fn_8021C8138(pObj->field_0x2C);
}

// Extern Functions
extern "C" char lbl_8038B1A8[];
extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" void init__20RPUtlGameResourceMgrFPCc(void* pMgr, const char* pName);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void attachArchive__13RPSndAudioMgrFPCcbPQ34nw4r3snd9SoundHeap(
    void* pMgr, const char* pName, bool arg, void* pHeap);


// Extern Functions
extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pMgr, const char* pName,
                                                        u32 arg);
extern "C" void setEffectResource__18RPSysEffectCreatorFPvPv(void* pEffect, void* p1,
                                                             void* p2);
extern "C" void* lbl_804BF730;
extern "C" void fn_80232248(void* pObj);
extern "C" void fn_802210D0(void* pObj);
extern "C" void fn_8022D08C(void* pObj);
extern "C" void fn_80233218(void* pObj);
extern "C" void fn_8023F8EC(void* pObj);
extern "C" void fn_80232118(void* pObj);

/**
 * @brief Loads the effect resources
 *
 * @param pObj Object
 */
extern "C" void fn_80214A08(Unk802147DC* pObj) {
    void* pMgr = spInstance__20RPUtlGameResourceMgr;
    void* pRes1 = getFile__20RPUtlGameResourceMgrFPCcUl(pMgr, lbl_8038B1A8 + 0x13, 0);
    void* pRes2 = getFile__20RPUtlGameResourceMgrFPCcUl(pMgr, lbl_8038B1A8 + 0x2E, 0);
    setEffectResource__18RPSysEffectCreatorFPvPv(
        *(void**)((char*)lbl_804BF730 + 0x34), pRes1, pRes2);
    pObj->field_0x34 = *(u32*)((char*)lbl_804BF730 + 0x60);
    fn_80232248(pObj->field_0x14);
    fn_802210D0(pObj->field_0x18);
    fn_8022D08C(pObj->field_0x1C);
    fn_80233218(pObj->field_0x28);
    fn_8023F8EC(pObj->field_0x30);
    fn_80232118(pObj->field_0x14);
}

/**
 * @brief Sound manager virtual table, as far as this unit calls it
 */
class UnkRPSndAudioMgr {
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
    virtual void v35();
    virtual void v36(int, int, int);
};

/**
 * @brief Initializes the sound system
 *
 * @param pObj Object
 */
extern "C" void fn_80214AC8(Unk802147DC* pObj) {
    const char* pName;
    switch (*(s32*)((char*)*(void**)&pObj->field_0x20 + 0x20)) {
    case 1:
        pName = lbl_8038B1A8 + 0x49;
        break;
    case 0:
        pName = lbl_8038B1A8 + 0x5A;
        break;
    }
    init__20RPUtlGameResourceMgrFPCc(spInstance__20RPUtlGameResourceMgr, pName);
    attachArchive__13RPSndAudioMgrFPCcbPQ34nw4r3snd9SoundHeap(
        spInstance__13RPSndAudioMgr, lbl_8038B1A8 + 0x6B, false, NULL);
    ((UnkRPSndAudioMgr*)spInstance__13RPSndAudioMgr)->v36(0, 0, 0);
}

// Extern Functions
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int index);
extern "C" void fn_80234280(void* pObj);
extern "C" void fn_80232088(void* pObj);
extern "C" void fn_8023F7F4(void* pObj);
extern "C" void fn_80232F78(void* pObj);
extern "C" void fn_8022CCF0(void* pObj);
extern "C" void fn_80220EEC(void* pObj);


