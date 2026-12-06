#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>
#include <nw4r/snd/snd_Sound3DActor.h>

// Extern Functions
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive,
                                                                        u32 label);

// Extern Data
extern u32 lbl_803908E0[];
extern const f32 lbl_804C3FE0;
extern u8* spInstance__13RPSndAudioMgr;

/**
 * @brief Object handled by this unit
 */
struct Unk802ED010 {
    nw4r::snd::Sound3DActor* mActors[4]; // at 0x0
    u8 pad_10[0x4];                     // at 0x10
    nw4r::math::VEC3 mVec14;            // at 0x14
    nw4r::math::VEC3 mVec20;            // at 0x20
    nw4r::math::VEC3 mVec2C;            // at 0x2C
    u8 pad_38[0x10];                    // at 0x38
    nw4r::math::VEC3 mVec48;            // at 0x48
    nw4r::math::VEC3 mVec54;            // at 0x54
    nw4r::math::VEC3 mVec60;            // at 0x60
    u8 pad_6C[0x4];                     // at 0x6C
    u32 field_0x70;                     // at 0x70
};

/**
 * @brief Moves every sound actor of the object to the given position
 *
 * @param pObj Object to move
 * @param pPos Position to use
 */
extern "C" void fn_802EDA50(Unk802ED010* pObj, const nw4r::math::VEC3* pPos) {
    for (s32 i = 0; i < 4; i++) {
        pObj->mActors[i]->SetPosition(*pPos);
    }
}

/**
 * @brief Resets the vectors of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802EDAAC(Unk802ED010* pObj) {
    pObj->mVec14.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec14.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec14.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec20.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec20.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec20.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec2C.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec2C.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec2C.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec48.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec48.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec48.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec54.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec54.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec54.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->mVec60.x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mVec60.y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mVec60.z = RPUtlDohMath::VEC3_ZERO.z;

    pObj->field_0x70 = 0;
}

/**
 * @brief Plays the sound effect the given index selects
 *
 * @param index Index of the sound effect
 */
extern "C" void fn_802ED628(void* /* unused */, s32 index) {
    RPSndAudioMgr::instance()->startSystemSe(lbl_803908E0[index]);
}

struct Unk80390878 {
    u8 pad_00[0xB0];      // at 0x0
    u32 mSoundsB0[10];    // at 0xB0
    u32 mSoundsD8[10];    // at 0xD8
    u32 mSounds100[2];    // at 0x100
    u8 pad_108[0x180];    // at 0x108
    u32 mPlayerIds[10];   // at 0x288
};

extern Unk80390878 lbl_80390878;
extern u8* lbl_804BF958;
extern "C" s8 fn_802F5AB0(void* pPlayer);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 id);

struct Unk802ED24CPlayer {
    u8 pad_00[0xB4]; // at 0x0
    void* mpUnkB4;   // at 0xB4
};

struct Unk802ED24CLocal {
    u8 pad_00[0x414];                // at 0x0
    Unk802ED24CPlayer* mpPlayers[2]; // at 0x414
};

struct Unk802ED24CScene {
    u8 pad_00[0x9C];           // at 0x0
    Unk802ED24CLocal* mpLocal; // at 0x9C
};

extern "C" void fn_802ED24C(u32 arg0, u8 idx, u32 mask) {
    typedef int (*UnkVFunc)(void*, void*, u32);
    (void)arg0;
    Unk802ED24CScene* pScene = (Unk802ED24CScene*)lbl_804BF958;
    u32 player = 0;
    Unk80390878* pSounds = &lbl_80390878;

    if (mask & 1) {
        s8 id = fn_802F5AB0(pScene->mpLocal->mpPlayers[0]->mpUnkB4);
        if (id >= 0) {
            player = pSounds->mPlayerIds[id];
        } else {
            player = 0;
        }
    }

    if (mask & 2) {
        s8 id = fn_802F5AB0(pScene->mpLocal->mpPlayers[1]->mpUnkB4);
        player |= id >= 0 ? pSounds->mPlayerIds[id] : 0;
    }

    if (player != 0) {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSoundsB0[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }

        pMgr = spInstance__13RPSndAudioMgr;
        if ((*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(
                pMgr, pMgr + 0x928, pSounds->mSoundsD8[idx]) != 0) {
            setRemote__13RPSndAudioMgrFUl(pMgr, player);
        }
    } else {
        u8* pMgr = spInstance__13RPSndAudioMgr;
        u32 label = pSounds->mSounds100[idx];

        if (*(u8*)(pMgr + 0x970) != 0) {
            const u8* pName = (const u8*)
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                    *(void**)(pMgr + 0x100), label);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                return;
            }
        }

        (*(UnkVFunc*)(*(u8**)pMgr + 0xB4))(pMgr, pMgr + 0x928, label);
    }
}
