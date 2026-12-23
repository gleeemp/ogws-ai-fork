#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802E0DD4SndActor.h>

// Extern Functions
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
    void* pArchive, u32 label);
extern "C" s8 fn_802F5AB0(void* pPlayer);
extern "C" void fn_802E17C4(void* pHolder, int arg, f32 value);
extern "C" void fn_802E2250(void* pObj, f32 value, int arg, s32 mode);

// Extern Data
const u32 lbl_80390878[26] = {83, 85, 113, 114, 42, 64, 119, 120, 121, 122, 78, 79, 82, 81, 84, 86, 115, 116, 43, 65, 0, 0, 0, 0, 0, 0};
extern const u32 lbl_804C51D8[2];
extern "C" void* lbl_804BF958;
extern "C" void* spInstance__13RPSndAudioMgr;

/**
 * @brief Sound table as seen by this unit
 */
struct Unk80390878 {
    u8 pad_00[0x158];  // at 0x0
    u32 field_158[2][5]; // at 0x158
    u32 field_180[2][5]; // at 0x180
    u32 field_1A8[11]; // at 0x1A8
    u32 field_1D4[11]; // at 0x1D4
    u8 pad_200[0x88];  // at 0x200
    u32 field_288[10]; // at 0x288
};

/**
 * @brief Audio manager as seen by this unit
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
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43(void* pHandle, u32 id);

    u8 pad_004[0x100 - 0x4];   // offset 0x4
    void* mpArchive;          // offset 0x100
    u8 pad_104[0x928 - 0x104]; // offset 0x104
    u8 mHandleSystemSe[0x48]; // offset 0x928
    bool mIsDisableFanfare;    // offset 0x970
};

struct Unk802ECCDCPlayer {
    u8 pad_00[0xB4]; // at 0x0
    void* mpUnkB4;   // at 0xB4
};

struct Unk802ECCDCLocal {
    u8 pad_00[0x414];               // at 0x0
    Unk802ECCDCPlayer* mpPlayers[2]; // at 0x414
};

struct Unk802ECCDCScene {
    u8 pad_00[0x9C];           // at 0x0
    Unk802ECCDCLocal* mpLocal; // at 0x9C
    s32* mpMode;               // at 0xA0
};

struct Unk802ECCDCEntry {
    u8 pad_00[0x8];     // at 0x0
    Unk802E0DD4Obj* mpSlots[2]; // at 0x8
    Unk802E0DD4Obj16* mp10;  // at 0x10
    u8 pad_14[0x34 - 0x14]; // at 0x14
};

struct Unk802ECCDCObj {
    Unk802ECCDCEntry mEntries[2]; // at 0x0
    s32 field_70;                 // at 0x70
};

extern "C" void fn_802E18F0(void* pObj, f32 value, int arg);
extern "C" void fn_802E240C(void* pObj, f32 value, u32 id, s32 mode);

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_802ECF7C(s32, s32 index) {
    u32 id = lbl_804C51D8[index];
    UnkRPSndAudioMgr* pMgr = (UnkRPSndAudioMgr*)spInstance__13RPSndAudioMgr;
    if (pMgr->mIsDisableFanfare) {
        const char* pName = GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
            pMgr->mpArchive, id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }
    pMgr->v43(pMgr->mHandleSystemSe, id);
}

/**
 * @brief Updates one sound parameter of the boxing scene
 */
// TODO(fork): 82.60% registers: pObj/index/id/unk land in r30/r27/r28/r29 where retail has
// r27/r28/r29/r30, and the sound-table index is added to the base (add+lwz) where retail
// materializes the base (addi+lwzx)
extern "C" void fn_802ECE1C(Unk802ECCDCObj* pObj, s32 index, s32 slot, s32 id,
                            s32 unk, f32 value) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (pObj->field_70 != 0) {
        return;
    }

    s8 player = fn_802F5AB0(
        ((Unk802ECCDCScene*)lbl_804BF958)->mpLocal->mpPlayers[(u8)index]->mpUnkB4);
    u32 sound = (player >= 0) ? pSounds->field_288[player] : 0;

    Unk802ECCDCEntry* pEntry = &pObj->mEntries[index];
    pEntry->mpSlots[(u8)slot]->mRemoteFlag = sound;
    pEntry->mp10->mRemoteFlag = sound;

    u32* pFlatA = (u32*)pSounds->field_158;
    u32* pFlatB = (u32*)pSounds->field_180;
    if (*((Unk802ECCDCScene*)lbl_804BF958)->mpMode != 4) {
        fn_802E18F0(pEntry->mpSlots[(u8)slot], value, pFlatA[unk * 5 + id]);
        fn_802E18F0(pEntry->mpSlots[(u8)slot], value, pFlatB[unk * 5 + id]);
    } else {
        s32 mode = 2;
        if (index == 0) {
            mode = 1;
        }
        fn_802E240C(pEntry->mp10, value, pFlatA[unk * 5 + id], mode);
        s32 mode2 = 2;
        if (index == 0) {
            mode2 = 1;
        }
        fn_802E240C(pEntry->mp10, value, pFlatB[unk * 5 + id], mode2);
    }
}

/**
 * @brief Updates one sound parameter of the boxing scene
 */
// TODO(fork): 81.47% registers: the scaled id lands in r29/r28 where retail has r27/r29,
// the sound value in r4 where retail has r0, and the mode test uses cmpwi where retail
// keeps the 1-index value (subfic) and re-tests it before the second call
extern "C" void fn_802ECCDC(Unk802ECCDCObj* pObj, s32 index, s32 slot, s32 id,
                            f32 value) {
    Unk80390878* pSounds = (Unk80390878*)lbl_80390878;

    if (pObj->field_70 != 0) {
        return;
    }

    s8 player = fn_802F5AB0(
        ((Unk802ECCDCScene*)lbl_804BF958)->mpLocal->mpPlayers[(u8)index]->mpUnkB4);
    u32 sound = (player >= 0) ? pSounds->field_288[player] : 0;

    Unk802ECCDCEntry* pEntry = &pObj->mEntries[index];
    pEntry->mpSlots[(u8)slot]->mRemoteFlag = sound;
    pEntry->mp10->mRemoteFlag = sound;

    if (*((Unk802ECCDCScene*)lbl_804BF958)->mpMode != 4) {
        u32* pTable = pSounds->field_1A8;
        pTable += id;
        fn_802E17C4(pEntry->mpSlots[(u8)slot], *pTable, value);
        pTable = pSounds->field_1D4;
        pTable += id;
        fn_802E17C4(pEntry->mpSlots[(u8)slot], *pTable, value);
    } else {
        s32 mode = 2;
        if (index == 1) {
            mode = 1;
        }
        u32* pTable = pSounds->field_1A8;
        pTable += id;
        fn_802E2250(pEntry->mp10, value, *pTable, mode);
        pTable = pSounds->field_1D4;
        pTable += id;
        fn_802E2250(pEntry->mp10, value, *pTable, mode);
    }
}
