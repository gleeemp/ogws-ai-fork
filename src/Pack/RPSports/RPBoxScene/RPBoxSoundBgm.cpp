#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

// Extern Functions
extern "C" void fn_802E2738(void* pObj, int arg);
extern "C" void fn_802E2810(void* pObj, u32 id);

// Extern Data
extern u8 lbl_80390A78[];
extern u8 lbl_80390A84[];

/**
 * @brief Object holding a pointer at 0x6C
 */
struct Unk802ECAC8 {
    u8 unk0[0x6C]; // at 0x0
    void* unk6C;   // at 0x6C
};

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
    u8 unk0[0xA0];       // at 0x0
    Unk802ECB00* unkA0;  // at 0xA0
    u8 unkA4[0xAC - 0xA4]; // at 0xA4
    Unk802ECB10* unkAC;  // at 0xAC
};

extern Unk802ECB20* lbl_804BF958;

/**
 * @brief Plays the specified sound if the scene is ready
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802ECAC8(Unk802ECAC8* pObj) {
    if (lbl_804BF958->unkAC->unk4 == 2) {
        return;
    }

    fn_802E2738(pObj->unk6C, 0x83);
}

/**
 * @brief Plays one of two sound tables depending on the scene mode
 *
 * @param pObj Unknown object
 * @param id Sound table index
 */
extern "C" void fn_802ECC40(Unk802ECAC8* pObj, u8 id) {
    if (lbl_804BF958->unkA0->unk4 != 0xA) {
        fn_802E2810(pObj->unk6C, ((u32*)lbl_80390A78)[id]);
    } else {
        fn_802E2810(pObj->unk6C, ((u32*)lbl_80390A84)[id]);
    }
}

// Extern Functions
extern "C" void fn_802E15AC(void* pObj, void* arg);
extern "C" void fn_802E1FAC(void* pObj, int arg);

/**
 * @brief Plays an entry of the 0x34-byte table at the start of the object
 *
 * @param pObj Unknown object
 * @param index Table entry index
 * @param arg Argument for the first sound function
 */
extern "C" void fn_802ECC84(void* pObj, int index, void* arg) {
    if (*(s32*)((u8*)pObj + 0x70) == 2) {
        return;
    }

    if (((Unk802ECB00*)lbl_804BF958->unkA0)->unk0 != 4) {
        fn_802E15AC(*(void**)((u8*)pObj + index * 0x34 + 0x4), arg);
    } else {
        void* pEntry = *(void**)((u8*)pObj + index * 0x34 + 0x10);
        int sel = 2;
        if (index == 0) {
            sel = 1;
        }
        fn_802E1FAC(pEntry, sel);
    }
}

// Extern Functions
extern "C" void fn_802E29AC(void* pObj, u32 id);

// Extern Data
extern u32 lbl_80390AB4[];
extern u32 lbl_80390AD8[];
extern u8 lbl_80390B10[];
extern u32 lbl_80390A90[];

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

/**
 * @brief Plays a sound through the object or the system sound handle
 *
 * @param pObj Unknown object
 * @param id Sound table index
 */
extern "C" void fn_802ECB84(void* pObj, u32 id) {
    if ((s32)id < 5) {
        fn_802E29AC(*(void**)((u8*)pObj + 0x6C), lbl_80390A90[id]);
    } else {
        RPSndAudioMgr::instance()->startSystemSe(lbl_80390A90[id]);
    }
}
