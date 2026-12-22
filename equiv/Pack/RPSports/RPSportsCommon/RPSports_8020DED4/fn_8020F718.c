// Behaviour-equivalent tier: opens the unit's BGM label unless fanfares are
// disabled and it is already the one the label holds.
#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <types.h>

/** The label this body reads its name from, as the map spells it */
extern "C" const char lbl_8038AB50[];

/**
 * @brief A view of the audio manager's fields by byte offset
 *
 * The fanfare flag is private in RPSndAudioMgr, so this view names the members
 * the way the class header does rather than exposing them there.
 */
struct RPSndAudioMgrView { // fabricated: offset view of RPSndAudioMgr
    u8 unk00[0x928];                        // at 0x0
    nw4r::snd::SoundHandle mHandleSystemSe; // at 0x928
    u8 unk92C[0x970 - 0x92C];               // at 0x92C
    bool mIsDisableFanfare;                 // at 0x970
};

/**
 * @brief A view of the audio manager's vtable, naming the slot this body calls
 *
 * The slot is inherited from EGG::ExpAudioMgr and not declared as a virtual in
 * RPSndAudioMgr, so it is named by the byte offset it occupies (0xBC).
 */
struct RPSndAudioMgrVtView { // fabricated: offset view of RPSndAudioMgr's vtable
    virtual void V00(); // at 0x8
    virtual void V01(); // at 0xC
    virtual void V02(); // at 0x10
    virtual void V03(); // at 0x14
    virtual void V04(); // at 0x18
    virtual void V05(); // at 0x1C
    virtual void V06(); // at 0x20
    virtual void V07(); // at 0x24
    virtual void V08(); // at 0x28
    virtual void V09(); // at 0x2C
    virtual void V10(); // at 0x30
    virtual void V11(); // at 0x34
    virtual void V12(); // at 0x38
    virtual void V13(); // at 0x3C
    virtual void V14(); // at 0x40
    virtual void V15(); // at 0x44
    virtual void V16(); // at 0x48
    virtual void V17(); // at 0x4C
    virtual void V18(); // at 0x50
    virtual void V19(); // at 0x54
    virtual void V20(); // at 0x58
    virtual void V21(); // at 0x5C
    virtual void V22(); // at 0x60
    virtual void V23(); // at 0x64
    virtual void V24(); // at 0x68
    virtual void V25(); // at 0x6C
    virtual void V26(); // at 0x70
    virtual void V27(); // at 0x74
    virtual void V28(); // at 0x78
    virtual void V29(); // at 0x7C
    virtual void V30(); // at 0x80
    virtual void V31(); // at 0x84
    virtual void V32(); // at 0x88
    virtual void V33(); // at 0x8C
    virtual void V34(); // at 0x90
    virtual void V35(); // at 0x94
    virtual void V36(); // at 0x98
    virtual void V37(); // at 0x9C
    virtual void V38(); // at 0xA0
    virtual void V39(); // at 0xA4
    virtual void V40(); // at 0xA8
    virtual void V41(); // at 0xAC
    virtual void V42(); // at 0xB0
    virtual void V43(); // at 0xB4
    virtual void V44(); // at 0xB8
    virtual void V45(nw4r::snd::SoundHandle* pHandle, const char* pName,
                     u32 unk); // at 0xBC
};

/**
 * @brief Opens a BGM unless fanfares are disabled and it is already "BGM"
 *
 * The caller's own name is not forwarded: the helper is given the unit's name
 * label instead, which retail does as well.
 *
 * @param pUnusedName The name handed in by the caller, dropped by retail
 * @param unk Third argument to the helper (a priority), from the caller
 */
extern "C" void fn_8020F718(const char* pUnusedName, u32 unk) {
    static const char sBgmName[] = "BGM";

    RPSndAudioMgrView* pView = (RPSndAudioMgrView*)RPSndAudioMgr::instance();

    if (!pView->mIsDisableFanfare) {
        goto openBgm;
    }

    if (lbl_8038AB50[0x3B7] != sBgmName[0]) {
        goto openBgm;
    }
    if (lbl_8038AB50[0x3B8] != sBgmName[1]) {
        goto openBgm;
    }
    if (lbl_8038AB50[0x3B9] != sBgmName[2]) {
        goto openBgm;
    }

    return;

openBgm:
    // @bug retail drops the caller's name and opens the unit's label instead
    (void)pUnusedName;
    ((RPSndAudioMgrVtView*)pView)->V45(&pView->mHandleSystemSe,
                                       lbl_8038AB50 + 0x3B0, unk);
}
