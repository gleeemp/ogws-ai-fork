#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundObj.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801C18B0(void* pObj, int freeFlag);

// Extern Data
extern "C" const char lbl_8038CB50[];

/**
 * @brief Object whose sound and effect members fn_8025F468 creates
 */
struct Unk8025F468 {
    u8 unk00[0x38];       // at 0x0
    RPBsbSoundObject* mpSound38; // at 0x38
    RPSysEffect* mpEffect3C;      // at 0x3C
};

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk8025F650Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk8025F680 {
    u32 unk0;                         // at 0x0
    Unk8025F650Obj* mpObj;            // at 0x4
    void (Unk8025F650Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk8025F650 {
    u32 unk0;                         // at 0x0
    Unk8025F650Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk8025F650Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Unused stub
 */
extern "C" void fn_8025F6B0() {}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F680(Unk8025F680* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F650(Unk8025F650* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8025F5F8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the sound object and the bat blur effect
 *
 * @param pObj Object
 */
extern "C" void fn_8025F468(Unk8025F468* pObj) {
    pObj->mpEffect3C = new RPSysEffect(lbl_8038CB50 + 0xA6, 0, 0);
    pObj->mpSound38 = (RPBsbSoundObject*)new RPBsbSoundObj4();
}
