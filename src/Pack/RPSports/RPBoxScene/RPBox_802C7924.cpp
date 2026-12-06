#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>

// Declarations of functions and data defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void fn_801C2B04();
extern "C" int fn_801C2B64(void* pObj);
extern "C" void fn_801BB328(void* pObj);
extern "C" void fn_802F4758(void* pObj);
extern "C" void fn_802F438C(void* pObj);
extern "C" void fn_802C9C2C(void* pObj);
extern "C" void fn_802C9F50(void* pObj);
extern "C" void fn_802C9DB4(void* pObj);
extern "C" void fn_802DF8D8(void* pObj);
extern "C" void fn_801C2C38(void* pObj);
extern "C" void fn_802E8324(void* pObj);
extern "C" void fn_801C72A0(void* pObj);
extern "C" void fn_801C72E8(void* pObj, int arg);
extern "C" void fn_801BB3EC(void* pObj, u32 arg);
extern "C" void __ct__18IRPSysHostIOSocketFv(void* pObj);
extern "C" void* lbl_803C8958[];
extern "C" void* lbl_803C8970[];
extern "C" void fn_802E436C(void* pObj);
extern "C" void fn_802F8F10(void* pObj);
extern "C" void fn_802D9850(void* pObj);
extern "C" void fn_802D984C(void* pObj);
extern "C" void
BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(s32 blend);
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" f32 lbl_804C4D18;
extern "C" f32 lbl_804BE8D0;
extern "C" u8* fn_802E87F4(void* pObj);
extern "C" u8* fn_80305350(void* pObj);
extern "C" u8* fn_802E0C58(void* pObj);
extern "C" u8* fn_802F55F4(void* pObj);
extern "C" u8* fn_802DDF2C(void* pObj, int arg);
extern "C" u8* fn_802F4180(void* pObj);
extern "C" u8* fn_802FC584(void* pObj);
extern "C" u8* fn_802F9CF4(void* pObj);
extern "C" void fn_801C29F0(void* pObj);

extern "C" void* lbl_804BF958;
extern const f32 lbl_804C4CD8;
extern const f32 lbl_804C4CA8;
extern const f32 lbl_804C4CB0;
extern const f32 lbl_804C4CC0;
extern const f32 lbl_804C4CC4;
extern const f32 lbl_804C4CC8;
extern const f32 lbl_804C4CCC;
extern const f32 lbl_804C4CD0;
extern const f32 lbl_804C4D00;
extern const f32 lbl_804C4D04;

extern "C" u8 lbl_803C8994[];
extern "C" f32 lbl_804A92D0[];

class Unk802C7BB8Base {
public:
    u8 pad[0x10];
};

class Unk802C7BB8IF : public Unk802C7BB8Base {
public:
    virtual void v0();                        // at 0x8
    virtual void v1();                        // at 0xC
    virtual void v2();                        // at 0x10
    virtual void v3();                        // at 0x14
    virtual void v4();                        // at 0x18
    virtual void v5();                        // at 0x1C
    virtual nw4r::math::VEC3* GetVec(u32 i);   // at 0x20
};

/**
 * @brief Builds an array of vector components
 *
 * @param pThis Object
 * @param pObj Source object
 * @param start First index
 * @param count Number of entries
 * @param mode Component to read, or 3 for the magnitude
 * @param scale Scale factor
 */
extern "C" void* fn_802C7BB8(void* pThis, u8* pObj, u32 start, u32 count,
                             s32 mode, s8 scale) {
    *(void**)pThis = (void*)lbl_803C8994;

    f32* pOut = lbl_804A92D0;
    u32 end = start + count - 1;

    for (u32 i = 0; i < count; i++) {
        Unk802C7BB8IF* pSub = (Unk802C7BB8IF*)*(u8**)(pObj + 0xC);
        nw4r::math::VEC3* pVec = pSub->GetVec(end - i);

        switch (mode) {
        case 0:
            *pOut = (f32)scale * pVec->x;
            break;
        case 1:
            *pOut = (f32)scale * pVec->y;
            break;
        case 2:
            *pOut = (f32)scale * pVec->z;
            break;
        case 3:
            *pOut = PSVECMag((const Vec*)pVec);
            break;
        }

        pOut++;
    }

    return pThis;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_802CA07C() {
    fn_801C2B04();
}

/**
 * @brief Frees an object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C7B78(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Frees an object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C97F0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Element of the array at 0x98
 */
struct Unk802C9830_98 {
    f32 unk0;  // at 0x0
    f32 unk4;  // at 0x4
    f32 unk8;  // at 0x8
    f32 unkC;  // at 0xC
    u16 unk10; // at 0x10
    u16 unk12; // at 0x12
};

/**
 * @brief Object at 0x9C
 */
struct Unk802C9830_9C {
    nw4r::math::VEC3 unk0;  // at 0x0
    nw4r::math::VEC3 unkC;  // at 0xC
    Mtx unk18;             // at 0x18
    f32 unk48;             // at 0x48
    f32 unk4C;             // at 0x4C
    f32 unk50;             // at 0x50
    f32 unk54;             // at 0x54
    f32 unk58;             // at 0x58
    f32 unk5C;             // at 0x5C
    f32 unk60;             // at 0x60
};

/**
 * @brief Object at 0xA0
 */
struct Unk802C9830_A0 {
    u8 pad0[0x48]; // at 0x0
    u32 unk48;     // at 0x48
    f32 unk4C;     // at 0x4C
    f32 unk50;     // at 0x50
    f32 unk54;     // at 0x54
    f32 unk58;     // at 0x58
    f32 unk5C;     // at 0x5C
    u8 unk60;      // at 0x60
    u8 unk61;      // at 0x61
    u8 pad62[0x2]; // at 0x62
    f32 unk64;     // at 0x64
    u8 unk68;      // at 0x68
};

/**
 * @brief Object initialized by fn_802C9830
 */
struct Unk802C9830 {
    u8 pad0[0x74];         // at 0x0
    void* unk74;           // at 0x74
    u8 pad78[0x8];         // at 0x78
    u32 unk80;             // at 0x80
    u8 pad84[0x8];         // at 0x84
    f32 unk8C;             // at 0x8C
    u16 unk90;             // at 0x90
    u16 unk92;             // at 0x92
    u16 unk94;             // at 0x94
    u16 unk96;             // at 0x96
    Unk802C9830_98* unk98; // at 0x98
    Unk802C9830_9C* unk9C; // at 0x9C
    Unk802C9830_A0* unkA0; // at 0xA0
};

/**
 * @brief Initializes this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9830(Unk802C9830* pObj) {
    for (int i = 0; i < 3; i++) {
        Unk802C9830_98* p = &pObj->unk98[i];

        p->unk4 = lbl_804C4CB0;
        p->unk0 = lbl_804C4CB0;
        p->unk8 = lbl_804C4CCC;
        p->unkC = lbl_804C4CD0;
        p->unk10 = 0;
        p->unk12 = 10;
    }

    Unk802C9830_A0* pA0 = pObj->unkA0;
    pA0->unk4C = lbl_804C4CB0;
    pA0->unk50 = lbl_804C4CB0;
    pA0->unk48 = 0;
    pA0->unk58 = lbl_804C4CC0;
    pA0->unk5C = lbl_804C4CC4;
    pA0->unk54 = lbl_804C4CC8;
    pA0->unk60 = 0;
    pA0->unk61 = 6;
    pA0->unk64 = lbl_804C4CB0;
    pA0->unk68 = 0;
    pObj->unkA0->unk58 = lbl_804C4D00;
    pObj->unkA0->unk5C = lbl_804C4D00;
    pObj->unkA0->unk54 = lbl_804C4D04;
    pObj->unkA0->unk61 = 10;

    PSMTXIdentity(pObj->unk9C->unk18);

    pObj->unk9C->unk0 = RPUtlDohMath::VEC3_ZERO;
    pObj->unk9C->unkC = RPUtlDohMath::VEC3_ZERO;

    pObj->unk9C->unk4C = lbl_804C4CB0;
    pObj->unk9C->unk48 = lbl_804C4CB0;
    pObj->unk9C->unk50 = lbl_804C4CA8;
    pObj->unk9C->unk5C = lbl_804C4CA8;
    pObj->unk9C->unk58 = lbl_804C4CA8;
    pObj->unk9C->unk54 = lbl_804C4CA8;
    pObj->unk9C->unk60 = lbl_804C4CC4;

    pObj->unk90 = 100;
    pObj->unk8C = lbl_804C4CB0;
    pObj->unk80 = 0;
    fn_801C72A0(pObj->unk74);

    pObj->unk96 = 0;
    pObj->unk94 = 0;
    pObj->unk92 = 0;
}

/**
 * @brief Frees an object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C9B8C(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Frees an object
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802CA890(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Object constructed by this unit
 */
struct Unk802C99E0 {
    u16 field_0x0;   // at 0x0
    f32 field_0x4;   // at 0x4
    u8 pad_0x8[0x80]; // at 0x8
    u32 field_0x88;  // at 0x88
};

/**
 * @brief Initializes this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C99E0(Unk802C99E0* pObj) {
    pObj->field_0x0 = 1;
    pObj->field_0x4 = lbl_804C4CD8;
    fn_801BB328(pObj);
    pObj->field_0x88 = 0;
}

/**
 * @brief Object constructed by fn_802C9A24
 */
struct Unk802C9A24 {
    u8 pad0[0x40];  // at 0x0
    void* unk40;    // at 0x40
    u8 unk44;       // at 0x44
    u8 pad45[0x3];  // at 0x45
    u16 unk48;      // at 0x48
    u8 pad4A[0x2];  // at 0x4A
    f32 unk4C;      // at 0x4C
    f32 unk50;      // at 0x50
    f32 unk54;      // at 0x54
    u8 pad58[0x1C]; // at 0x58
    void* unk74;    // at 0x74
    u32 unk78;      // at 0x78
    u16 unk7C;      // at 0x7C
    u8 pad7E[0x1A]; // at 0x7E
    void* unk98;    // at 0x98
    void* unk9C;    // at 0x9C
    void* unkA0;    // at 0xA0
};

/**
 * @brief Constructs this object
 *
 * @param pObj Object
 * @param flags Allocation flags
 * @param arg5 Argument forwarded to the base constructor
 * @param arg6 Field at 0x44
 */
extern "C" Unk802C9A24* fn_802C9A24(Unk802C9A24* pObj, u32 flags, u32 arg5,
                                    u8 arg6) {
    fn_801BB3EC(pObj, arg5);

    pObj->unk44 = arg6;
    pObj->unk40 = (void*)lbl_803C8970;
    pObj->unk78 = flags;
    pObj->unk7C = arg5;
    pObj->unk98 = NULL;
    pObj->unk9C = NULL;
    pObj->unkA0 = NULL;

    if (flags & 1) {
        pObj->unk9C = ::operator new(0x64);
    }
    if (flags & 2) {
        pObj->unkA0 = ::operator new(0x6C);
    }
    if (flags & 4) {
        pObj->unk98 = ::operator new(0x3C);
    }

    pObj->unk54 = lbl_804C4CD0;
    pObj->unk48 = 0x1E;
    pObj->unk4C = lbl_804C4D04;
    pObj->unk50 = lbl_804C4CC8;

    void* pSocket = ::operator new(0x38);
    if (pSocket != NULL) {
        __ct__18IRPSysHostIOSocketFv(pSocket);
        *(void**)pSocket = (void*)lbl_803C8958;
    }
    pObj->unk74 = pSocket;
    fn_801C72E8(pSocket, 0);

    return pObj;
}

/**
 * @brief Destructor of the host IO socket
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C9B34(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk802C9BCC {
    u8 pad_0x0[0x40C];   // at 0x0
    void* field_0x40C;   // at 0x40C
    void* field_0x410;   // at 0x410
    u8 pad_0x414[0x4];   // at 0x414
    void* field_0x418;   // at 0x418
    u8 pad_0x41C[0x10];  // at 0x41C
    void* field_0x42C;   // at 0x42C
    void* field_0x430;   // at 0x430
    void* field_0x434;   // at 0x434
};

/**
 * @brief Gets a sub-object by kind
 *
 * @param pObj Object
 * @param kind Sub-object kind
 */
extern "C" void* fn_802C9BCC(Unk802C9BCC* pObj, int kind) {
    switch (kind) {
    case 2: {
        return *(void**)((u8*)pObj->field_0x418 + 0xB4);
    }
    case 3: {
        void* pSub = pObj->field_0x42C;

        if (pSub == NULL) {
            return pSub;
        }

        return (u8*)pSub + 0x10;
    }
    case 4: {
        void* pSub = pObj->field_0x430;

        if (pSub == NULL) {
            return pSub;
        }

        return (u8*)pSub + 0x10;
    }
    }

    return NULL;
}

/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA314(Unk802C9BCC* pObj) {
    int state = *(int*)((u8*)*(void**)((u8*)lbl_804BF958 + 0xB0) + 0x1C);

    if (state == 1) {
        return;
    }

    fn_802E8324(pObj->field_0x434);

    int state2 = *(int*)((u8*)*(void**)((u8*)lbl_804BF958 + 0xAC));

    switch (state2) {
    case 0:
    case 1:
    case 7:
        fn_802C9F50(pObj);
        break;
    case 2:
    case 3:
    case 4:
        fn_802C9DB4(pObj);
        break;
    case 5:
        break;
    }

    fn_801C2C38(pObj);
}

/**
 * @brief Object constructed by fn_802CA774
 */
struct Unk802CA774 {
    u8 pad0[0x40C];  // at 0x0
    void* unk40C;    // at 0x40C
    void* unk410;    // at 0x410
    void* unk414;    // at 0x414
    void* unk418;    // at 0x418
    void* unk41C[3]; // at 0x41C
    void* unk428;    // at 0x428
    void* unk42C;    // at 0x42C
    void* unk430;    // at 0x430
    void* unk434;    // at 0x434
    void* unk438;    // at 0x438
};

/**
 * @brief Releases the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA644(Unk802CA774* pObj) {
    pObj->unk414 = pObj->unk41C[0];
    pObj->unk418 = pObj->unk41C[1];

    switch (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xAC))) {
    case 5:
        fn_801C29F0(pObj->unk410);
        break;
    case 0:
    case 1:
    case 7:
        fn_801C29F0(pObj->unk414);
        fn_801C29F0(pObj->unk418);
        fn_801C29F0(pObj->unk40C);
        fn_801C29F0(pObj->unk410);
        fn_801C29F0(pObj->unk428);
        break;
    case 2:
    case 3:
    case 4:
        pObj->unk418 = pObj->unk41C[2];
        fn_801C29F0(pObj->unk414);
        fn_801C29F0(pObj->unk418);

        if (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xAC)) == 3) {
            fn_801C29F0(pObj->unk42C);
        }
        if (*(s32*)(*(void**)((u8*)lbl_804BF958 + 0xAC)) == 4) {
            fn_801C29F0(pObj->unk430);
        }

        fn_801C29F0(pObj->unk40C);
        fn_801C29F0(pObj->unk428);
        break;
    case 6:
        fn_801C29F0(pObj->unk414);
        fn_801C29F0(pObj->unk40C);
        fn_801C29F0(pObj->unk428);
        break;
    }

    fn_801C29F0(pObj->unk438);
}

/**
 * @brief Constructs this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA774(Unk802CA774* pObj) {
    u8* p;

    p = (u8*)::operator new(0x1D0);
    if (p != NULL) {
        p = (u8*)fn_802E87F4(p);
    }
    pObj->unk434 = p;

    p = (u8*)::operator new(0x88);
    if (p != NULL) {
        p = (u8*)fn_80305350(p);
    }
    pObj->unk438 = p;

    p = (u8*)::operator new(0xD8);
    if (p != NULL) {
        p = (u8*)fn_802E0C58(p);
    }
    pObj->unk40C = p;

    p = (u8*)::operator new(0x2EC);
    if (p != NULL) {
        p = (u8*)fn_802F55F4(p);
    }
    pObj->unk410 = p;

    for (int i = 0; i < 3; i++) {
        p = (u8*)::operator new(0x43C);
        if (p != NULL) {
            p = (u8*)fn_802DDF2C(p, i);
        }
        pObj->unk41C[i] = p;
    }

    p = (u8*)::operator new(0x24);
    if (p != NULL) {
        p = (u8*)fn_802F4180(p);
    }
    pObj->unk428 = p;

    p = (u8*)::operator new(0x344);
    if (p != NULL) {
        p = (u8*)fn_802FC584(p);
    }
    pObj->unk42C = p;

    p = (u8*)::operator new(0xA8);
    if (p != NULL) {
        p = (u8*)fn_802F9CF4(p);
    }
    pObj->unk430 = p;

    lbl_804BE8D0 = lbl_804C4D18;
}


/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9D38(Unk802C9BCC* pObj) {
    fn_802F4758(pObj->field_0x410);

    int state = *(int*)((u8*)*(void**)((u8*)lbl_804BF958 + 0xAC));

    switch (state) {
    case 5:
        fn_802F438C(pObj->field_0x410);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        fn_802C9C2C(pObj);
        break;
    }

    fn_802DF8D8(pObj->field_0x40C);
}

