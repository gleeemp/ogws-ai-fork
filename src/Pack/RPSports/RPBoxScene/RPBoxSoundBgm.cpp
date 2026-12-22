#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundBgm.h>

// Extern Functions
extern "C" void fn_802E2738(Unk802E0DD4Obj16* pObj, u32 id);
// TODO(fork): the callee also takes a third f32 parameter, which this site
// leaves in f1 untouched
extern "C" void fn_802E2810(Unk802E0DD4Obj16* pObj, u32 id);

// Extern Data
extern u32 lbl_80390A78[];
extern u32 lbl_80390A84[];

/**
 * @brief Small object read through the scene's pointer at 0xA0
 */
struct Unk802ECB00 {
    s32 unk0; // at 0x0
    s32 unk4; // at 0x4
};

/**
 * @brief Small object read through the scene's pointer at 0xAC
 */
struct Unk802ECB10 {
    u8 unk0[0x4]; // at 0x0
    u8 unk4;      // at 0x4
};

/**
 * @brief Current scene object
 */
struct Unk802ECB20 {
    u8 unk0[0xA0];         // at 0x0
    Unk802ECB00* unkA0;    // at 0xA0
    u8 unkA4[0xAC - 0xA4]; // at 0xA4
    Unk802ECB10* unkAC;    // at 0xAC
};

extern Unk802ECB20* lbl_804BF958;

// Extern Functions
extern "C" void fn_802E15AC(void* pObj, void* arg);
extern "C" void fn_802E1FAC(void* pObj, int arg);

// Extern Functions
extern "C" void fn_802E29AC(Unk802E0DD4Obj16* pObj, u32 id);

// Extern Data
extern const u32 lbl_80390AB4[];
extern u32 lbl_80390AD8[];
extern u8 lbl_80390B10[];
extern u32 lbl_80390A90[];

/**
 * @brief Plays a sound of one of the two player entries
 *
 * @param pObj Sound object
 * @param index Entry index
 * @param arg Argument for the first sound function
 */
extern "C" void fn_802ECC84(Unk802EE1DCObj* pObj, int index, void* arg) {
    if (pObj->mUnk70 == 2) {
        return;
    }

    if (lbl_804BF958->unkA0->unk0 != 4) {
        fn_802E15AC(pObj->mEntries[index].mpUnk0, arg);
    } else {
        void* pEntry = pObj->mEntries[index].mpUnkC;
        int sel = 2;
        if (index == 0) {
            sel = 1;
        }
        fn_802E1FAC(pEntry, sel);
    }
}

/**
 * @brief Plays one of two sound tables depending on the scene mode
 *
 * @param pObj Sound object
 * @param id Sound table index
 */
extern "C" void fn_802ECC40(Unk802EE1DCObj* pObj, u8 id) {
    if (lbl_804BF958->unkA0->unk4 != 0xA) {
        fn_802E2810(pObj->mpActor, lbl_80390A78[id]);
    } else {
        fn_802E2810(pObj->mpActor, lbl_80390A84[id]);
    }
}

/**
 * @brief Plays a sound through the sound actor or the system sound handle
 *
 * @param pObj Sound object
 * @param id Sound table index
 */
extern "C" void fn_802ECB84(Unk802EE1DCObj* pObj, u32 id) {
    if ((s32)id < 5) {
        fn_802E29AC(pObj->mpActor, lbl_80390A90[id]);
    } else {
        RPSndAudioMgr::instance()->startSystemSe(lbl_80390A90[id]);
    }
}

/**
 * @brief Plays the system sound effect the given index selects
 *
 * @param id Sound table index
 */
extern "C" void fn_802ECAEC(void*, s32 id) {
    RPSndAudioMgr::instance()->startSystemSe(lbl_80390AB4[id]);
}

/**
 * @brief Plays the specified sound if the scene is ready
 *
 * @param pObj Sound object
 */
extern "C" void fn_802ECAC8(Unk802EE1DCObj* pObj) {
    if (lbl_804BF958->unkAC->unk4 == 2) {
        return;
    }

    fn_802E2738(pObj->mpActor, 0x83);
}

/**
 * @brief Plays the specified system sound effect
 *
 * @param id Sound table index
 */
extern "C" void fn_802EC938(void*, int id) {
    if (id == 6) {
        const char* pName = (const char*)lbl_80390B10;
        RPSndAudioMgr::instance()->startWaveSound(pName);
    } else if (id <= 5) {
        RPSndAudioMgr::instance()->startStream(lbl_80390AD8[id]);
    } else {
        RPSndAudioMgr::instance()->startWaveSound(lbl_80390AD8[id]);
    }
}
