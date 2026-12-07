#include <Pack/types_pack.h>

// Extern Functions
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void* __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void* __ct__18IRPSysHostIOSocketFv(void* pObj);
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void* __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void fn_80306A48(void* pObj);

// Declarations of functions defined in this unit
extern "C" void* fn_803074F8(void* pObj, int freeFlag) DECOMP_DONT_INLINE;

// Extern Data
extern void* lbl_803C9E08[];
extern void* lbl_803C9EC8[];
extern void* lbl_803C9FA0[];
extern void* lbl_803CA028[];
extern void* lbl_803CA120[];
extern void* lbl_804BF990;

/**
 * @brief Object allocated by fn_803075A4
 */
struct Unk803073D0 {
    void** mpVtbl;       // at 0x0
    void** mpVtblSocket; // at 0x4
    u8 pad8[0x8];        // at 0x8
    u8 unk10;            // at 0x10
};

/**
 * @brief Sub-object created by fn_803073D0
 */
struct Unk803073D0_Stub {
    void** mpVtbl; // at 0x0
};

/**
 * @brief Sub-object of fn_803073D0 with a virtual interface
 */
class Unk803073D0_Obj {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

/**
 * @brief Object set up by fn_803073D0
 */
struct Unk803073D0_Self {
    u8 pad00[0x58];           // at 0x00
    Unk803073D0_Stub* unk58;  // at 0x58
    u8 pad5C[0x4];            // at 0x5C
    Unk803073D0_Stub* unk60;  // at 0x60
    Unk803073D0_Stub* unk64;  // at 0x64
    Unk803073D0_Stub* unk68;  // at 0x68
};

/**
 * @brief Object whose virtual function fn_80307560 calls
 */
class Unk80307560 {
public:
    virtual void VF_0x08(u32 flag); // at 0x8
};

/**
 * @brief Creates the four sub-objects of the specified object and resets them
 *
 * @param pSelf Object to set up
 */
extern "C" void fn_803073D0(Unk803073D0_Self* pSelf) {
    Unk803073D0_Stub* pObj =
        static_cast<Unk803073D0_Stub*>(::operator new(0x34));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        pObj->mpVtbl = lbl_803CA028;
    }

    pSelf->unk58 = pObj;

    pObj = static_cast<Unk803073D0_Stub*>(::operator new(0xFC));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        pObj->mpVtbl = lbl_803C9FA0;

        fn_80306A48((u8*)pObj + 0x9C);
    }

    pSelf->unk60 = pObj;

    pObj = static_cast<Unk803073D0_Stub*>(::operator new(0xB8));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        pObj->mpVtbl = lbl_803C9EC8;
    }

    pSelf->unk64 = pObj;

    pObj = static_cast<Unk803073D0_Stub*>(::operator new(0x2C));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        pObj->mpVtbl = lbl_803CA120;
    }

    pSelf->unk68 = pObj;

    ((Unk803073D0_Obj*)pSelf->unk58)->VF_0x0C();
    ((Unk803073D0_Obj*)pSelf->unk60)->VF_0x0C();
    ((Unk803073D0_Obj*)pSelf->unk64)->VF_0x0C();
    ((Unk803073D0_Obj*)pSelf->unk68)->VF_0x0C();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_803074F8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0x4, 0);
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object of this unit
 */
extern "C" void fn_80307560() {
    if (lbl_804BF990 != NULL) {
        ((Unk80307560*)lbl_804BF990)->VF_0x08(1);
    }

    lbl_804BF990 = NULL;
}

/**
 * @brief Creates the object of this unit
 */
extern "C" void fn_803075A4() {
    Unk803073D0* pObj = static_cast<Unk803073D0*>(::operator new(0x8C));

    if (pObj != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pObj);
        __ct__18IRPSysHostIOSocketFv((u8*)pObj + 0x4);

        pObj->mpVtbl = lbl_803C9E08;
        pObj->mpVtblSocket = (void**)((u8*)lbl_803C9E08 + 0xC);

        fn_80306A48((u8*)pObj + 0x10);
    }

    lbl_804BF990 = pObj;
}

/**
 * @brief Destructor of the socket subobject at offset 0x4
 *
 * @param pObj Socket subobject
 * @param freeFlag Whether to free the object
 */
extern "C" void fn_80307608(void* pObj, int freeFlag) {
    fn_803074F8((u8*)pObj - 0x4, freeFlag);
}
