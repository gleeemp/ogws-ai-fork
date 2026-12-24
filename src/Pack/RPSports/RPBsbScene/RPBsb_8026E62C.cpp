#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <Pack/types_pack.h>

#include <nw4r/math.h>

struct Unk804A7818;

// Declarations of functions and data defined in other units
extern "C" void fn_801BC2B8(void* pObj, void* pData);
extern "C" void* fn_801C15D4(void* pResMgr, const char* pName, u32 archive);
extern void* lbl_804BF698;
extern u8 lbl_803C6090[];
extern "C" s32 fn_801BBF8C(void* pObj, Unk804A7818* pEntries, s32 max, s32 arg);
extern "C" void fn_801BF308(Vec* pOut, Vec* pA, Vec* pB);

/**
 * @brief Object whose first word points at a table
 */
struct Unk8026E8BC {
    void** unk0;  // at 0x0
    void* unk4;   // at 0x4
};

/**
 * @brief Sets the object's table and clears its field at 0x4
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E8BC(Unk8026E8BC* pObj) {
    pObj->unk4 = NULL;
    pObj->unk0 = (void**)lbl_803C6090;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8026E87C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Allocates and clears the object's member
 *
 * @param pObj Object to update
 */
extern "C" void fn_8026E838(Unk8026E8BC* pObj) {
    s32* pNew = static_cast<s32*>(::operator new(0x40));
    if (pNew != NULL) {
        *pNew = 0;
    }
    pObj->unk4 = pNew;
}

/**
 * @brief Updates the object's member of the global object
 *
 * @param pObj Object to update
 * @param pName Resource name
 */
extern "C" void fn_8026E7F8(Unk8026E8BC* pObj, const char* pName) {
    fn_801BC2B8(pObj->unk4, fn_801C15D4(lbl_804BF698, pName, 2));
}

/**
 * @brief One entry of the static table the target search scans
 *
 * TODO(fork): placeholder name and members. The record is the collision hit
 * the sphere query at 0x801BBF8C writes: a normal at 0xC, a push-out distance
 * at 0x18 and an attribute at 0x1C. Its declaration is file-local to the
 * collision unit, so this file cannot name it.
 */
struct Unk804A7818 {
    //! Gets the value at unk10
    f32 GetUnk10() const {
        return unk10;
    }

    char unk00[0xC]; // at 0x0
    f32 unk0C;       // at 0xC
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
    f32 unk18;       // at 0x18
    u16 unk1C;       // at 0x1C
    char unk1E[0x2]; // at 0x1E
};

/**
 * @brief Result of the target search
 *
 * TODO(fork): placeholder name and members. The search writes the centre of
 * the bounds at 0x0 and the chosen entry's id at 0xC, and reads an id to
 * exclude at 0x10.
 */
struct Unk8026E62CArg {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    s32 unk0C; // at 0xC
    u32 unk10; // at 0x10
};

static Unk804A7818 lbl_804A7818[0x10];

static s8 lbl_804BF7F8;

/**
 * @brief Picks the nearest table entry that is not the excluded id
 *
 * @param pObj Object holding the table owner at 0x4
 * @param pArg Search result
 * @param arg Table search argument
 * @return Whether an entry was found
 */
// TODO(fork): 98.26% scheduling: the y multiply is emitted one slot early with
// its operands in the other order; every spelling tried gives the same pairing
extern "C" s32 fn_8026E62C(Unk8026E8BC* pObj, Unk8026E62CArg* pArg, s32 arg) {
    if (lbl_804BF7F8 == 0) {
        lbl_804BF7F8 = 1;
    }

    s32 count = fn_801BBF8C(pObj->unk4, lbl_804A7818, 0x10, arg);
    if (count > 0x10) {
        count = 0x10;
    } else if (count <= 0) {
        return 0;
    }

    Vec min;
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    Vec max;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    Unk804A7818* pEntry = lbl_804A7818;
    f32 nearest = 10000.0f;
    s32 nearestIdx = 0;

    u16 id = (u16)pArg->unk10;
    for (s32 i = 0; i < count; pEntry++, i++) {
        if (id != pEntry->unk1C) {
            Vec pos = {pEntry->unk0C * pEntry->unk18,
                       pEntry->GetUnk10() * pEntry->unk18,
                       pEntry->unk14 * pEntry->unk18};

            if (pos.x < min.x) {
                min.x = pos.x;
            }
            if (pos.x > max.x) {
                max.x = pos.x;
            }
            if (pos.y < min.y) {
                min.y = pos.y;
            }
            if (pos.y > max.y) {
                max.y = pos.y;
            }
            if (pos.z < min.z) {
                min.z = pos.z;
            }
            if (pos.z > max.z) {
                max.z = pos.z;
            }

            if (pEntry->unk18 < nearest) {
                nearest = pEntry->unk18;
                nearestIdx = i;
            }
        }
    }

    Vec center;
    fn_801BF308(&center, &min, &max);
    pArg->unk00 = center.x;
    pArg->unk04 = center.y;
    pArg->unk08 = center.z;
    pArg->unk0C = lbl_804A7818[nearestIdx].unk1C;
    return 1;
}
