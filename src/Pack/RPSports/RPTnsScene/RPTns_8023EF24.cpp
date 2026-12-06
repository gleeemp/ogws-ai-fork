#include <Pack/RPSports/RPTnsScene.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
void __dl__FPv(void* pBlock);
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
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
