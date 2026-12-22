// Behaviour-equivalent tier: the current entry's position, or the zero vector.
// Layout from include/Pack/RPAudio/RPTnsSndObject.h (offsets only).

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct RPTnsSndEntry RPTnsSndEntry;
typedef struct RPTnsSndEntryList RPTnsSndEntryList;

struct RPTnsSndEntryList {
    RPTnsSndEntry** mpBase; // at 0x0
    RPTnsSndEntry** mpEnd;  // at 0x4
    RPTnsSndEntry** mpHead; // at 0x8
    RPTnsSndEntry** mpTail; // at 0xC
    RPTnsSndEntry** mpFree; // at 0x10
};

struct RPTnsSndEntry {
    char unk00[0x8]; // at 0x0
    Vec3 mVec08;     // at 0x8
};

typedef struct RPTnsSndObject {
    char unk0[0xC4];                 // at 0x0
    RPTnsSndEntryList* mpUnkC4;      // at 0xC4
    RPTnsSndEntry* mpEntryC8;        // at 0xC8
    RPTnsSndEntry* mpEntryCC;        // at 0xCC
} RPTnsSndObject;

extern "C" Vec3 lbl_804A4770;

extern "C" Vec3* fn_8021BCDC(RPTnsSndObject* pObj) {
    RPTnsSndEntry* pEntry = pObj->mpEntryC8;

    if (pEntry == 0) {
        RPTnsSndEntryList* pList = pObj->mpUnkC4;

        if (pList->mpHead != pList->mpTail) {
            pEntry = *pList->mpHead;
        } else {
            pEntry = 0;
        }
        if (pEntry == 0) {
            pEntry = pObj->mpEntryCC;
        }
    }

    if (pEntry != 0) {
        return &pEntry->mVec08;
    }
    return &lbl_804A4770;
}
