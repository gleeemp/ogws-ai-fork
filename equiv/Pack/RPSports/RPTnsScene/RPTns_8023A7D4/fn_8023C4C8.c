// Behaviour-equivalent tier: creates the tennis object's animated model from the
// two resource files named at lbl_8038BA10. Offsets from the unit's own source
// (src/Pack/RPSports/RPTnsScene/RPTns_8023A7D4.cpp) and its header. The scalar
// names (u8, u16, s32, u32, f32) come from the unit's prefix header.

// Animation manager: the vtable pointer sits at 0x68, slot 0x10 is v10.
struct Unk8023C4C8Anm {
    u8 unk00[0x68];
    void** mpVtbl; // at 0x68
};

// The model the function creates. Its 0x4 holds the object whose 0x2C is the
// animation manager; the scale goes to 0x8.
struct Unk8023C4C8Model {
    u8 unk00[0x4];  // at 0x0
    u8* mpSub;      // at 0x4
    f32 mScale;     // at 0x8
};

// The owner the function fills: model at 0x8, scale at 0xC, state word at 0x10.
struct Unk8023C4C8Owner {
    u8 unk00[0x8];             // at 0x0
    Unk8023C4C8Model* mpModel; // at 0x8
    f32 mScale;                // at 0xC
    s32 mType;                 // at 0x10
};

extern "C" void* fn_801BE444(void* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, s32 arg1, u16 arg2);
extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pMgr,
                                                       const char* pName,
                                                       u32 size);
extern "C" void* CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pMgr, s32 type, void* pData, u32 arg3);

extern void* lbl_804BF770;
extern u8 lbl_8038BA10[];
extern void* spInstance__20RPUtlGameResourceMgr;
extern void* spCurrent__20RPGrpModelResManager;

// The default case of the switch keeps the name the caller passed in its
// second register, as retail's code does.
extern "C" void fn_8023C4C8(void* pSelf, const char* pDefaultName) {
    Unk8023C4C8Owner* pOwner = (Unk8023C4C8Owner*)pSelf;
    const char* pName = pDefaultName;
    s32 handle;
    void* pObj;
    Unk8023C4C8Anm* pAnm;

    switch (*(s32*)((u8*)lbl_804BF770 + 0x20)) {
    case 1:
        pOwner->mType = 1;
        pName = (const char*)lbl_8038BA10;
        break;
    case 0:
        pOwner->mType = 0;
        pName = (const char*)(lbl_8038BA10 + 0x16);
        break;
    }

    void* pMgr = spCurrent__20RPGrpModelResManager;
    void* pRes = spInstance__20RPUtlGameResourceMgr;

    CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        pMgr, 0xC, getFile__20RPUtlGameResourceMgrFPCcUl(pRes, pName, 2), 0);

    handle = (s32)CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        pMgr, 0xC,
        getFile__20RPUtlGameResourceMgrFPCcUl(pRes, (const char*)(lbl_8038BA10 + 0x2C),
                                              2),
        0);

    pObj = ::operator new(0x44);
    if (pObj != 0) {
        pObj = fn_801BE444(pObj);
    }
    pOwner->mpModel = (Unk8023C4C8Model*)pObj;

    fn_801BE3CC(pObj, (u16)handle, (const char*)(lbl_8038BA10 + 0x40), 2, -1, 0, 0);

    pOwner->mpModel->mScale = pOwner->mScale;
    pAnm = (Unk8023C4C8Anm*)*(u8**)(pOwner->mpModel->mpSub + 0x2C);

    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 0, 2);
    ((void (*)(Unk8023C4C8Anm*, s32, s32, u16, const char*, s32))pAnm->mpVtbl[4])(
        pAnm, 0, 0, (u16)handle, (const char*)(lbl_8038BA10 + 0x4A), 0);
    ((void (*)(Unk8023C4C8Anm*, s32, s32, u16, const char*, s32))pAnm->mpVtbl[4])(
        pAnm, 0, 1, (u16)handle, (const char*)(lbl_8038BA10 + 0x59), 0);
}
