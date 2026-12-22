#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>

// Extern Functions
extern "C" void fn_8022750C(Unk803C4230* pObj);

// TODO(fork): the overload info's constructor and destructor are compiled into
// the kernel's own unit, so both stay undefined calls here.
extern "C" void* __vt__24RPSysKokeshiOverloadInfo;
extern "C" void __dt__24RPSysKokeshiOverloadInfoFv(RPSysKokeshiOverloadInfo* pThis, s32 freeFlag);

// Extern Data
extern "C" void* lbl_804BF768;

/**
 * @brief This function's view of the object it runs on
 *
 * fabricated: name; the function reads the four work objects at 0x34, 0x24, 0x14
 * and 0x4 with an avatar at 0x84, 0x80, 0x7C and 0x78 each, then the fifth work
 * object at 0x74 with its avatar at 0xAC.
 */
struct Unk8024C804 {
    char unk00[0xAC];   // at 0x0
    void* mpTailAvatar; // at 0xAC
};

/**
 * @brief The object the light texture comes from, at lbl_804BF768->0x18
 *
 * fabricated: name; it holds one texture pointer for each of the five work
 * objects, read from 0x10 down to 0x4 and then 0x4 again.
 */
struct Unk8024C804Textures {
    char unk00[0x4];   // at 0x0
    void* mpUnk4;      // at 0x4
    void* mpUnk8;      // at 0x8
    void* mpUnkC;      // at 0xC
    void* mpUnk10;     // at 0x10
};

/**
 * @brief Reloads the light texture of the five work objects and releases the four
 * avatars that went with them
 */
// TODO(fork): R4 kept: the work objects, their member at 0x4 and the avatars at
// 0x78..0x84 are unnamed by any header.
extern "C" void fn_8024C804(Unk8024C804* pObj) {
    u8* p = (u8*)pObj;

    // TODO(fork): the caller builds the overload info in place and destroys it
    // after each release: retail only stores its vtable and clothes type, never
    // runs the constructor.
    char info[0x8];
    RPSysKokeshiOverloadInfo* pInfo = (RPSysKokeshiOverloadInfo*)info;

    for (s32 i = 0; i < 4; i++) {
        u8* pWork = *(u8**)(p + 0x34 - i * 0x10);
        RPSysKokeshi* pAvatar = *(RPSysKokeshi**)(p + 0x84 - i * 4);
        Unk8024C804Textures* pTextures = (Unk8024C804Textures*)*(void**)((u8*)lbl_804BF768 + 0x18);

        *(void**)(info + 0x4) = &__vt__24RPSysKokeshiOverloadInfo;
        pInfo->SetClothesType(4);

        *(void**)(pWork + 0x4) = (&pTextures->mpUnk10)[-i];
        fn_8022750C((Unk803C4230*)pWork);

        if (pAvatar != NULL) {
            pAvatar->LoadResource();
        }

        __dt__24RPSysKokeshiOverloadInfoFv((RPSysKokeshiOverloadInfo*)pInfo, -1);
    }

    u8* pTailWork = *(u8**)(p + 0x74);
    Unk8024C804Textures* pTextures = (Unk8024C804Textures*)*(void**)((u8*)lbl_804BF768 + 0x18);

    // TODO(fork): the fifth release gets a temporary of its own, zeroed past the
    // clothes type: retail's destructor call reads that word back.
    *(u32*)info = 0;
    pInfo->SetClothesType(4);

    *(void**)(pTailWork + 0x4) = pTextures->mpUnk4;
    fn_8022750C((Unk803C4230*)pTailWork);

    RPSysKokeshi* pTailAvatar = (RPSysKokeshi*)pObj->mpTailAvatar;
    if (pTailAvatar != NULL) {
        pTailAvatar->LoadResource();
    }

    __dt__24RPSysKokeshiOverloadInfoFv((RPSysKokeshiOverloadInfo*)pInfo, -1);
}
