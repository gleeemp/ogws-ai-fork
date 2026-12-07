#include <Pack/RPSports/RPTnsScene.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
void fn_80218F34(void* pObj);

// Data left in the retail binary, not yet reproduced from source
extern char lbl_803C4AE8[]; // Virtual function table
}

/**
 * @brief Object operated on by this unit
 */
struct Unk8023EF24 {
    // total size: 0x9C
    void** ppVtbl;   // offset 0x0, size 0x4
    u8 pad_04[0x98]; // offset 0x4, size 0x98
};

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" Unk8023EF24* fn_8023F524(Unk8023EF24* pObj) {
    fn_80218F34(pObj);

    pObj->ppVtbl = (void**)lbl_803C4AE8;

    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8023F560(Unk8023EF24* pObj, int freeFlag) {
    if (pObj != NULL) {
        // Base destructor, guarded the way the base class guards it
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
/**
 * @brief Vector of three floats
 */
struct Vec3f {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

/**
 * @brief Block of nine words copied into the object
 */
struct Unk8023F3B0Block {
    u32 words[9]; // offset 0x0, size 0x24
};

/**
 * @brief Water splash effect, as seen by fn_8023F3B0
 */
struct Unk8023F3B0Obj {
    void** ppVtbl;  // offset 0x0, size 0x4
    u8 pad_04[0x4]; // offset 0x4, size 0x4
    Vec3f vec08;    // offset 0x8, size 0xC
    u8 pad_14[0xC]; // offset 0x14, size 0xC
    Unk8023F3B0Block block20; // offset 0x20, size 0x24
    u8 pad_44[0x8];  // offset 0x44, size 0x8
    Vec3f vec4C;     // offset 0x4C, size 0xC
    Vec3f vec58;     // offset 0x58, size 0xC
    s32 unk64;       // offset 0x64, size 0x4
    Unk8023F3B0Block block68; // offset 0x68, size 0x24
    Vec3f vec8C;     // offset 0x8C, size 0xC
    f32 unk98;       // offset 0x98, size 0x4
    f32 unk9C;       // offset 0x9C, size 0x4
    s32 unkA0;       // offset 0xA0, size 0x4
};

extern "C" {
int fn_801BE1A8(f32* pDst, const f32* pSrc);
}

extern u8 lbl_804A4770[];
extern u8 lbl_804A47AC[];
extern u8 lbl_804A6118[];
extern u8 lbl_804A477C[];
extern const f32 lbl_804C2D34;
extern const f32 lbl_804C2D4C;
extern const f32 lbl_804C2D54;

// TODO(fork): 74.06% registers: the three table bases are materialised late and the
// 9-word block copies are scheduled one word at a time; retail hoists the bases into
// the prologue and pairs the loads and stores.
/**
 * @brief Initialises the effect and falls back to a default direction
 */
extern "C" void fn_8023F3B0(Unk8023F3B0Obj* pObj) {
    Vec3f* pPos = (Vec3f*)lbl_804A4770;
    Vec3f* pTable = (Vec3f*)lbl_804A6118;
    Unk8023F3B0Block* pBlock = (Unk8023F3B0Block*)lbl_804A47AC;

    pObj->vec08 = *pPos;
    pObj->vec58 = *pPos;

    pObj->block20.words[0] = pBlock->words[0];
    pObj->block20.words[1] = pBlock->words[1];
    pObj->block20.words[2] = pBlock->words[2];
    pObj->block20.words[3] = pBlock->words[3];
    pObj->block20.words[4] = pBlock->words[4];
    pObj->block20.words[5] = pBlock->words[5];
    pObj->block20.words[6] = pBlock->words[6];
    pObj->block20.words[7] = pBlock->words[7];
    pObj->block20.words[8] = pBlock->words[8];

    *(f32*)&pObj->block20.words[0] = lbl_804C2D54;
    *(f32*)&pObj->block20.words[8] = lbl_804C2D54;

    pObj->block68.words[0] = pObj->block20.words[0];
    pObj->block68.words[1] = pObj->block20.words[1];
    pObj->block68.words[2] = pObj->block20.words[2];
    pObj->block68.words[3] = pObj->block20.words[3];
    pObj->block68.words[4] = pObj->block20.words[4];
    pObj->block68.words[5] = pObj->block20.words[5];
    pObj->block68.words[6] = pObj->block20.words[6];
    pObj->block68.words[7] = pObj->block20.words[7];
    pObj->block68.words[8] = pObj->block20.words[8];

    pObj->unk64 = 0;
    pObj->vec4C = *pPos;
    pObj->unk98 = lbl_804C2D34;
    pObj->vec8C = *pTable;

    if (fn_801BE1A8(&pObj->vec8C.x, &pObj->vec8C.x) == 0) {
        pObj->vec8C = *(Vec3f*)lbl_804A477C;
    }

    pObj->unk9C = lbl_804C2D4C;
    pObj->unkA0 = 0;
}
