// Behaviour-equivalent tier: enables the two sound remotes this unit owns,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <nw4r/snd.h>

//! Sound object, as seen by this unit
struct Unk802B1290Sound {
    void** pVtbl;    // at 0x0
    u8 pad_04[0x80]; // at 0x4
    s32 unk84;       // at 0x84 (player index, selects the remote bit)
};

//! Audio manager, as seen by this unit
struct Unk802B1290Mgr {
    virtual void V00();                        // at 0x8
    virtual void V01();                        // at 0xC
    virtual void V02();                        // at 0x10
    virtual void V03();                        // at 0x14
    virtual void V04();                        // at 0x18
    virtual void V05();                        // at 0x1C
    virtual void V06();                        // at 0x20
    virtual void V07();                        // at 0x24
    virtual void V08();                        // at 0x28
    virtual void V09();                        // at 0x2C
    virtual void V10();                        // at 0x30
    virtual void V11();                        // at 0x34
    virtual void V12();                        // at 0x38
    virtual void V13();                        // at 0x3C
    virtual void V14();                        // at 0x40
    virtual void V15();                        // at 0x44
    virtual void V16();                        // at 0x48
    virtual void V17();                        // at 0x4C
    virtual void V18();                        // at 0x50
    virtual void V19();                        // at 0x54
    virtual void V20();                        // at 0x58
    virtual void V21();                        // at 0x5C
    virtual void V22();                        // at 0x60
    virtual void V23();                        // at 0x64
    virtual void V24();                        // at 0x68
    virtual void V25();                        // at 0x6C
    virtual void V26();                        // at 0x70
    virtual void V27();                        // at 0x74
    virtual void V28();                        // at 0x78
    virtual void V29();                        // at 0x7C
    virtual void V30();                        // at 0x80
    virtual void V31();                        // at 0x84
    virtual void V32();                        // at 0x88
    virtual void V33();                        // at 0x8C
    virtual void V34();                        // at 0x90
    virtual void V35();                        // at 0x94
    virtual void V36();                        // at 0x98
    virtual void V37();                        // at 0x9C
    virtual void V38();                        // at 0xA0
    virtual void V39();                        // at 0xA4
    virtual void V40();                        // at 0xA8
    virtual void V41();                        // at 0xAC
    virtual void V42();                        // at 0xB0
    virtual bool V43(void* pHandle, s32 id, void* pSound, s32 arg); // at 0xB4
    virtual bool V44(void* pHandle, s32 id, void* pSound, s32 arg); // at 0xB8
    virtual void V45();                        // at 0xBC
    u8 pad_04[0x928 - 0x4];                    // at 0x4
    nw4r::snd::SoundHandle mHandleSystemSe;    // at 0x928 (passed to V44)
};

//! Global sound data, as seen by this unit
struct Unk802B1290Data {
    u8 pad_000[0x334];        // at 0x0
    Unk802B1290Sound* pSound; // at 0x334
};

extern "C" void setRemote__13RPSndAudioMgrFUl(Unk802B1290Mgr* pMgr,
                                              u32 remoteBit);
extern Unk802B1290Mgr* spInstance__13RPSndAudioMgr;
extern Unk802B1290Data* lbl_804BF8D0;

/**
 * @brief Enables the remote of one of this unit's system sounds
 *
 * @param id Sound id
 */
static void EnableRemote(s32 id) {
    Unk802B1290Mgr* pMgr = spInstance__13RPSndAudioMgr;
    Unk802B1290Sound* pSound = lbl_804BF8D0->pSound;

    if (pMgr->V44(&pMgr->mHandleSystemSe, id, pSound, 1) != 0) {
        setRemote__13RPSndAudioMgrFUl(pMgr, 1 << pSound->unk84);
    }
}

/**
 * @brief Enables the two sound remotes of this unit
 */
extern "C" void fn_802B1290() {
    EnableRemote(0x1D);
    EnableRemote(0x1E);
}
