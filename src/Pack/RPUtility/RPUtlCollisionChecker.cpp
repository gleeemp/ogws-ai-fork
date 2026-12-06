#include <Pack/RPUtility.h>

/**
 * @brief Object with a single word reset by fn_801BD510
 */
struct Unk801BD510 {
    u32 unk0; // at 0x0
};

/**
 * @brief Structure whose words are converted from offsets to pointers
 */
struct Unk801BD4CC_Data {
    u32 unk0; // at 0x0
    u32 unk4; // at 0x4
    u32 unk8; // at 0x8
    u32 unkC; // at 0xC
};

/**
 * @brief Object holding the structure converted by fn_801BD4CC
 */
struct Unk801BD4CC {
    Unk801BD4CC_Data* mpData; // at 0x0
};

/**
 * @brief Three-component vector
 */
struct Unk801BC7C8_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Collision element prepared by fn_801BC7C8
 */
struct Unk801BC7C8 {
    u8 pad00[0x1C];     // at 0x00
    u16* unk1C;         // at 0x1C
    u32 unk20;          // at 0x20
    f32 unk24;          // at 0x24
    f32 unk28;          // at 0x28
    f32 unk2C;          // at 0x2C
    f32 unk30;          // at 0x30
    f32 unk34;          // at 0x34
    f32 unk38;          // at 0x38
    f32 unk3C;          // at 0x3C
    f32 unk40;          // at 0x40
    u32 unk44;          // at 0x44
    u8 pad48[0x134];    // at 0x48
    int unk17C;         // at 0x17C
};

extern "C" int fn_801BC854(Unk801BC7C8* pSelf, u32* pUnk44, u32 unk);
extern "C" int fn_801BD3C4(Unk801BC7C8* pSelf);
extern "C" int fn_801BCC84(Unk801BC7C8* pSelf, u32 unk);
extern "C" int fn_801BCC10(Unk801BC7C8* pSelf, u32 unk);
extern "C" int fn_801BD230(Unk801BC7C8* pSelf, f32* pPos, u32 unk);

/**
 * @brief Checks the collision element against its neighbour list
 *
 * @param pSelf Collision element
 * @param unk Argument forwarded to the tests
 * @return Whether a neighbour was accepted
 */
extern "C" int fn_801BC418(Unk801BC7C8* pSelf, u32 unk) {
    switch (pSelf->unk20) {
    case 0:
        return fn_801BCC84(pSelf, unk);
    case 1:
        while (*++pSelf->unk1C != 0) {
            if (fn_801BD230(pSelf, &pSelf->unk38, unk)) {
                return 1;
            }
        }
        return 0;
    case 2: {
        int (*const pfn)(Unk801BC7C8*, u32) = &fn_801BCC10;
        return pfn(pSelf, unk);
    }
    case 3:
        while (*pSelf->unk1C != 0) {
            while (pSelf->unk17C >= 0) {
                f32* pEntry = (f32*)((u8*)pSelf + pSelf->unk17C * 0x18);

                pSelf->unk38 = pEntry[0x17];
                pSelf->unk3C = pEntry[0x18];
                pSelf->unk40 = pEntry[0x19];

                int result = fn_801BD230(pSelf, &pSelf->unk38, unk);
                pSelf->unk17C--;

                if (result) {
                    return 1;
                }
            }

            pSelf->unk17C = 7;
            pSelf->unk1C++;
        }
        return 0;
    }

    return 0;
}

/**
 * @brief Clears the word at 0x0 of the specified object
 *
 * @param pObj Target object
 */
extern "C" void fn_801BD510(Unk801BD510* pObj) {
    pObj->unk0 = 0;
}

/**
 * @brief Converts the four stored offsets of a structure into pointers
 *
 * @param pObj Target object
 * @param pData Structure to convert
 */
extern "C" void fn_801BD4CC(Unk801BD4CC* pObj, Unk801BD4CC_Data* pData) {
    pObj->mpData = pData;
    pObj->mpData->unk0 = (u32)((u8*)pObj->mpData + pObj->mpData->unk0);
    pObj->mpData->unk4 = (u32)((u8*)pObj->mpData + pObj->mpData->unk4);
    pObj->mpData->unk8 = (u32)((u8*)pObj->mpData + pObj->mpData->unk8);
    pObj->mpData->unkC = (u32)((u8*)pObj->mpData + pObj->mpData->unkC);
}

/**
 * @brief Sets up the transform of a collision element
 *
 * @param pSelf Collision element
 * @param pPos Position
 * @param radius Radius
 * @return Whether the element was set up
 */
extern "C" int fn_801BC7C8(Unk801BC7C8* pSelf, const Unk801BC7C8_Vec* pPos, f32 radius) {
    if (!fn_801BD3C4(pSelf)) {
        return 0;
    }

    pSelf->unk24 = pPos->x;
    pSelf->unk28 = pPos->y;
    pSelf->unk2C = pPos->z;
    pSelf->unk30 = radius;
    pSelf->unk34 = radius * radius;
    pSelf->unk20 = 0;

    return 1;
}

/**
 * @brief Advances through the element list, testing each entry
 *
 * @param pSelf Collision element
 * @param unk Argument forwarded to the test
 * @return Whether an entry was accepted
 */
extern "C" int fn_801BCC10(Unk801BC7C8* pSelf, u32 unk) {
    while (*++pSelf->unk1C != 0) {
        if (fn_801BC854(pSelf, &pSelf->unk44, unk)) {
            return 1;
        }
    }

    return 0;
}
