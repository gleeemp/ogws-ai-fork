#include <Pack/types_pack.h>

// Extern Functions
extern "C" void* fn_802AC42C(void* pObj);

/// Debug stub with a virtual destructor
class RPDebugStub {
public:
    virtual ~RPDebugStub();
};

// Extern Data
extern "C" RPDebugStub* lbl_804BF920;


extern "C" void fn_802AB32C(void* pObj, int arg);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);


extern "C" void* fn_802ADAC8(u8* p, int freeFlag) {
    if (p != NULL) {
        if (p + 0x54 != NULL) {
            fn_802AB32C(p + 0x54, 0);
        }
        if (p + 0x40 != NULL) {
            fn_802AB32C(p + 0x40, 0);
        }
        if (p + 0x2C != NULL) {
            fn_802AB32C(p + 0x2C, 0);
        }
        if (p + 0x18 != NULL) {
            fn_802AB32C(p + 0x18, 0);
        }
        if (p + 0x4 != NULL) {
            fn_802AB32C(p + 0x4, 0);
        }
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}


extern "C" void* fn_802AD9B4(u8* p, int freeFlag) {
    if (p != NULL) {
        if (p + 0xCC != NULL) {
            fn_802AB32C(p + 0xCC, 0);
        }
        if (p + 0xB8 != NULL) {
            fn_802AB32C(p + 0xB8, 0);
        }
        if (p + 0xA4 != NULL) {
            fn_802AB32C(p + 0xA4, 0);
        }
        if (p + 0x90 != NULL) {
            fn_802AB32C(p + 0x90, 0);
        }
        if (p + 0x7C != NULL) {
            fn_802AB32C(p + 0x7C, 0);
        }
        if (p + 0x68 != NULL) {
            fn_802AB32C(p + 0x68, 0);
        }
        if (p + 0x54 != NULL) {
            fn_802AB32C(p + 0x54, 0);
        }
        if (p + 0x40 != NULL) {
            fn_802AB32C(p + 0x40, 0);
        }
        if (p + 0x2C != NULL) {
            fn_802AB32C(p + 0x2C, 0);
        }
        if (p + 0x18 != NULL) {
            fn_802AB32C(p + 0x18, 0);
        }
        if (p + 0x4 != NULL) {
            fn_802AB32C(p + 0x4, 0);
        }
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}


extern "C" void* fn_802AD8A0(u8* p, int freeFlag) {
    if (p != NULL) {
        if (p + 0xCC != NULL) {
            fn_802AB32C(p + 0xCC, 0);
        }
        if (p + 0xB8 != NULL) {
            fn_802AB32C(p + 0xB8, 0);
        }
        if (p + 0xA4 != NULL) {
            fn_802AB32C(p + 0xA4, 0);
        }
        if (p + 0x90 != NULL) {
            fn_802AB32C(p + 0x90, 0);
        }
        if (p + 0x7C != NULL) {
            fn_802AB32C(p + 0x7C, 0);
        }
        if (p + 0x68 != NULL) {
            fn_802AB32C(p + 0x68, 0);
        }
        if (p + 0x54 != NULL) {
            fn_802AB32C(p + 0x54, 0);
        }
        if (p + 0x40 != NULL) {
            fn_802AB32C(p + 0x40, 0);
        }
        if (p + 0x2C != NULL) {
            fn_802AB32C(p + 0x2C, 0);
        }
        if (p + 0x18 != NULL) {
            fn_802AB32C(p + 0x18, 0);
        }
        if (p + 0x4 != NULL) {
            fn_802AB32C(p + 0x4, 0);
        }
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}


extern "C" void* fn_802AD7BC(u8* p, int freeFlag) {
    if (p != NULL) {
        if (p + 0x90 != NULL) {
            fn_802AB32C(p + 0x90, 0);
        }
        if (p + 0x7C != NULL) {
            fn_802AB32C(p + 0x7C, 0);
        }
        if (p + 0x68 != NULL) {
            fn_802AB32C(p + 0x68, 0);
        }
        if (p + 0x54 != NULL) {
            fn_802AB32C(p + 0x54, 0);
        }
        if (p + 0x40 != NULL) {
            fn_802AB32C(p + 0x40, 0);
        }
        if (p + 0x2C != NULL) {
            fn_802AB32C(p + 0x2C, 0);
        }
        if (p + 0x18 != NULL) {
            fn_802AB32C(p + 0x18, 0);
        }
        if (p + 0x4 != NULL) {
            fn_802AB32C(p + 0x4, 0);
        }
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Destroys the object's members and releases it when asked
 */
extern "C" void* fn_802AD6D8(u8* p, int freeFlag) {
    if (p != NULL) {
        if (p + 0x90 != NULL) {
            fn_802AB32C(p + 0x90, 0);
        }
        if (p + 0x7C != NULL) {
            fn_802AB32C(p + 0x7C, 0);
        }
        if (p + 0x68 != NULL) {
            fn_802AB32C(p + 0x68, 0);
        }
        if (p + 0x54 != NULL) {
            fn_802AB32C(p + 0x54, 0);
        }
        if (p + 0x40 != NULL) {
            fn_802AB32C(p + 0x40, 0);
        }
        if (p + 0x2C != NULL) {
            fn_802AB32C(p + 0x2C, 0);
        }
        if (p + 0x18 != NULL) {
            fn_802AB32C(p + 0x18, 0);
        }
        if (p + 0x4 != NULL) {
            fn_802AB32C(p + 0x4, 0);
        }
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Creates the global debug stub
 */
extern "C" void fn_802AD6A4() {
    u8* pObj = (u8*)::operator new(0x30);
    if (pObj != NULL) {
        pObj = (u8*)fn_802AC42C(pObj);
    }
    lbl_804BF920 = (RPDebugStub*)pObj;
}

/**
 * @brief Destroys the global debug stub
 */
extern "C" void fn_802AD660() {
    delete lbl_804BF920;
    lbl_804BF920 = NULL;
}
