#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802C7924.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>

// Declarations of functions and data defined in other units
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void fn_801C2B04();
extern "C" int fn_801C2B64(void* pObj);
extern "C" void fn_801BB328(void* pObj);
extern "C" void fn_802F4758(void* pObj);
extern "C" void fn_802F438C(void* pObj);
extern "C" void fn_802C9C2C(Unk802C7924Obj* pObj);
extern "C" void fn_802C9F50(Unk802C7924Obj* pObj);
extern "C" void fn_802C9DB4(Unk802C7924Obj* pObj);
extern "C" Unk802C9BCC_Entry* fn_802C9BCC(Unk802C7924Obj* pObj, int kind);
extern "C" void fn_802DF8D8(void* pObj);
extern "C" void fn_801C2C38(void* pObj);
extern "C" void fn_802E8324(void* pObj);
extern "C" void fn_801C72A0(void* pObj);
extern "C" void fn_801C72E8(void* pObj, int arg);
extern "C" void fn_801BB3EC(void* pObj, u32 arg);
extern "C" void* lbl_803C8970[];
extern "C" void fn_802E436C(void* pObj);
extern "C" void fn_802F8F10(void* pObj);
extern "C" void fn_802D9850(void* pObj);
extern "C" void fn_802D984C(void* pObj);
extern "C" void
BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(s32 blend);
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" s32 lbl_804BDC28;
extern "C" s32 lbl_804C4D08;
extern "C" s32 lbl_804C4D0C;
extern "C" s32 lbl_804C4D10;
extern "C" s32 lbl_804C4D14;
extern "C" f32 lbl_804C4D18;
extern "C" f32 lbl_804BE8D0;
extern "C" void fn_801BB190(Unk802C9A24Obj* pObj);
extern "C" void fn_802C7924(Unk802C7924* pObj, f32 value);
extern "C" void fn_802C7D08(Unk802C9A24Obj* pObj);
extern "C" void* fn_802C7BB8(void* pThis, Unk802C9A24Obj* pObj, u32 start,
                             u32 count, s32 mode, s8 scale);
extern "C" u8* fn_802E87F4(void* pObj);
extern "C" u8* fn_802E0C58(void* pObj);
extern "C" u8* fn_802F55F4(void* pObj);
extern "C" u8* fn_802DDF2C(void* pObj, int arg);
extern "C" u8* fn_802F4180(void* pObj);
extern "C" void fn_801C29F0(void* pObj);
extern "C" void fn_801C2BEC();
extern "C" void fn_801C2CD0();
extern "C" void fn_802DBEE8(void* pObj, void* pOther, int arg);
extern "C" void fn_802DBE4C(void* pObj);
extern "C" void fn_802DBC2C(void* pObj);
extern "C" void fn_802DC1C4(void* pObj);
extern "C" void fn_802DC27C(void* pObj);
extern "C" void fn_802DC458(void* pObj);
extern "C" void fn_802DD1B8(void* pObj);
extern "C" void fn_802DFD4C(void* pObj);
extern "C" void fn_802E02E8(void* pObj);
extern "C" void fn_802E8698(void* pObj);
extern "C" void fn_802F90D0(void* pObj);
extern "C" void fn_802F917C(void* pObj);
extern "C" void fn_802F9260(void* pObj);
extern "C" void fn_802F9354(void* pObj);
extern "C" void fn_802F9404(void* pObj);
extern "C" void fn_802FB720(void* pObj);
extern "C" void fn_802FB7E8(void* pObj);
extern "C" void fn_802FB884(void* pObj, void* pOther);
extern "C" void fn_802FB8EC(void* pObj, void* pOther);
extern "C" void fn_802FB958(void* pObj);

extern Unk804BF958_Mgr* lbl_804BF958;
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
extern "C" u8 lbl_803C8988[];
extern nw4r::math::VEC3 lbl_804A4750;
f32 lbl_804A92D0[200];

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
 * @brief Constructs this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA774(Unk802C7924Obj* pObj) {
    u8* p;

    p = (u8*)::operator new(0x1D0);
    if (p != NULL) {
        p = (u8*)fn_802E87F4(p);
    }
    pObj->unk434 = p;

    pObj->unk438 = (u8*)new Unk80304A5C;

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
        pObj->unk41C[i] = (Unk802C9BCC_Sub*)p;
    }

    p = (u8*)::operator new(0x24);
    if (p != NULL) {
        p = (u8*)fn_802F4180(p);
    }
    pObj->unk428 = p;

    pObj->unk42C = (Unk802C9BCC_EntryHolder*)new RPBoxBallManager;

    pObj->unk430 = (Unk802C9BCC_EntryHolder*)new Unk803C98D0;

    lbl_804BE8D0 = lbl_804C4D18;
}

/**
 * @brief Releases the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA644(Unk802C7924Obj* pObj) {
    pObj->unk414 = pObj->unk41C[0];
    pObj->unk418 = pObj->unk41C[1];

    switch (lbl_804BF958->unkAC->unk0) {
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

        if (lbl_804BF958->unkAC->unk0 == 3) {
            fn_801C29F0(pObj->unk42C);
        }
        if (lbl_804BF958->unkAC->unk0 == 4) {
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

// TODO(fork): 94.95% registers: case 6 stores an uninitialized timer (retail keeps it in r6) and the sub-object pointer stays in a register where retail reloads it
/**
 * @brief Configures the sub-objects of this object for the current state
 *
 * @param pObj Object
 */
extern "C" void fn_802CA3AC(Unk802C7924Obj* pObj) {
    fn_801C2CD0();
    fn_802E8698(pObj->unk434);

    switch (lbl_804BF958->unkAC->unk0) {
    case 0:
    case 1:
    case 7: {
        int prev = 0;

        for (int i = 0; i < 2; i++) {
            int state = lbl_804BF958->unkAC->unk0;
            int a;
            int b;
            int c;

            if (state == 0 || state == 7) {
                if (prev == 0) {
                    a = 1;
                    b = 2;
                    c = 7;
                } else {
                    a = 0;
                    b = -1;
                    c = -1;
                }
            } else {
                a = 1;
                b = 3 + i;
                c = 5 + i;
            }

            Unk802C9BCC_Sub* p = (&pObj->unk414)[i];
            prev = 1;
            p->unk1A = b;
            p->unk1B = c;
            p->unk1C = a;
            p->unk1E = 0xF;
        }

        pObj->unk414->unkFC = pObj->unk418;
        pObj->unk418->unkFC = pObj->unk414;
        break;
    }
    case 2:
    case 3:
    case 4: {
        u16 timer;

        switch (lbl_804BF958->unkAC->unk0) {
        case 2:
            timer = 0x28;
            break;
        case 3:
            timer = 0xB0;
            break;
        case 4:
            timer = 0x28;
            break;
        }

        Unk802C9BCC_Sub* p = pObj->unk414;
        p->unk1A = 2;
        p->unk1B = 7;
        p->unk1C = 1;
        p->unk1E = timer;

        if (lbl_804BF958->unkAC->unk0 == 4) {
            p->unk100 = pObj->unk430;
        } else {
            p->unkFC = pObj->unk418;
        }

        Unk802C9BCC_Sub* q = pObj->unk418;
        q->unk1A = -1;
        q->unk1B = -1;
        q->unk1C = 0;
        q->unk1E = 0x20;
        q->unkFC = pObj->unk414;

        if (lbl_804BF958->unkAC->unk0 == 3) {
            q->unk104 = pObj->unk42C;
        } else if (lbl_804BF958->unkAC->unk0 == 4) {
            q->unk100 = pObj->unk430;
        }
        break;
    }
    case 6: {
        Unk802C9BCC_Sub* p = pObj->unk414;
        p->unk1A = 2;
        p->unk1B = 7;
        p->unk1C = 1;
        p->unk1E = 0x28;
        break;
    }
    }

    Unk802C7924Obj* p = pObj;
    for (int i = 0; i < 2; i++) {
        if (p->unk414->unkC & 1) {
            fn_802DD1B8(p->unk414);
        }
        p = (Unk802C7924Obj*)((u8*)p + 4);
    }
}

/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA314(Unk802C7924Obj* pObj) {
    int state = lbl_804BF958->unkB0->unk1C;

    if (state == 1) {
        return;
    }

    fn_802E8324(pObj->unk434);

    int state2 = lbl_804BF958->unkAC->unk0;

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

// TODO(fork): 99.78% registers: retail keeps the 0x414 entry in r4 across the flags and 0x14 loads
/**
 * @brief Updates the shadow objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802CA0A0(Unk802C7924Obj* pObj) {
    fn_801C2BEC();

    if (lbl_804BF958->unkB0->unk1C == 1) {
        return;
    }

    for (int n = 0; n < lbl_804BDC28; n++) {
        Unk802C7924Obj* p = pObj;

        for (int i = 0; i < 2; i++) {
            if (p->unk414->unkC & 1) {
                fn_802DC27C(p->unk414);
                fn_802DC458(p->unk414);
            }

            p = (Unk802C7924Obj*)((u8*)p + 4);
        }

        if (pObj->unk42C->unkC & 1) {
            fn_802FB958(pObj->unk42C);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F9404(pObj->unk430);
        }

        if (((Unk802C9BCC_Sub*)pObj->unk40C)->unkC & 1) {
            fn_802E02E8(pObj->unk40C);
        }

        if (pObj->unk414->unkC & 1) {
            if (pObj->unk418->unkC & 1) {
                fn_802DBEE8(pObj->unk414, pObj->unk418, 1);
                fn_802DBEE8(pObj->unk418, pObj->unk414, 0);
            }
        }

        p = pObj;
        for (int i = 0; i < 2; i++) {
            if (p->unk414->unkC & 1) {
                if (p->unk414->unk14 == 0) {
                    if (pObj->unk430->unkC & 1) {
                        fn_802F9260(pObj->unk430);
                    }
                    if (pObj->unk42C->unkC & 1) {
                        fn_802FB884(pObj->unk42C, p->unk414);
                    }
                }

                if (((Unk802C9BCC_Sub*)pObj->unk40C)->unkC & 1) {
                    fn_802DBE4C(p->unk414);
                }

                fn_802DBC2C(p->unk414);
            }

            p = (Unk802C7924Obj*)((u8*)p + 4);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F917C(pObj->unk430);
        }

        if ((pObj->unk42C->unkC & 1) && n == lbl_804BDC28 - 1) {
            fn_802FB7E8(pObj->unk42C);
        }

        if (((Unk802C9BCC_Sub*)pObj->unk40C)->unkC & 1) {
            if (pObj->unk430->unkC & 1) {
                fn_802F9354(pObj->unk430);
            }
            if (pObj->unk42C->unkC & 1) {
                fn_802FB8EC(pObj->unk42C, pObj->unk40C);
            }
        }

        p = pObj;
        for (int i = 0; i < 2; i++) {
            if (p->unk414->unkC & 1) {
                fn_802DC1C4(p->unk414);
            }

            p = (Unk802C7924Obj*)((u8*)p + 4);
        }

        if (((Unk802C9BCC_Sub*)pObj->unk40C)->unkC & 1) {
            fn_802DFD4C(pObj->unk40C);
        }

        if (pObj->unk42C->unkC & 1) {
            fn_802FB720(pObj->unk42C);
        }

        if (pObj->unk430->unkC & 1) {
            fn_802F90D0(pObj->unk430);
        }
    }
}

// TODO(fork): 11.88% other: GC/3.0a5.2 sibling-calls this wrapper (`b fn_801C2B64`); retail keeps the
// LR frame, as the MetroTRK twin built with GC/2.7 does. No return-type shape gives the frame without a conversion.
/**
 * @brief Enters the models of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_802CA080(void* pObj) {
    fn_801C2B64(pObj);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_802CA07C() {
    fn_801C2B04();
}

// TODO(fork): 96.15% registers: case block order and two register swaps
/**
 * @brief Sets the state of the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9F50(Unk802C7924Obj* pObj) {
    Unk804BF958_State* pState = lbl_804BF958->unkAC;
    s32 a = lbl_804C4D08;
    s32 b = lbl_804C4D0C;
    s32 frame = (s32)pState->unk8;

    switch (pState->unk4) {
    case 0:
        a = 1;
        b = 1;
        break;
    case 1:
        a = 2;
        b = 2;
        break;
    case 2:
        a = 3;
        b = 3;
        break;
    case 3:
    case 4:
        a = 4;
        b = 4;
        break;
    case 5:
        a = 6;
        b = 6;
        break;
    case 6:
        a = 5;
        b = 5;
        break;
    case 8:
        a = 7;
        b = 7;
        break;
    case 9:
        if (pState->unk7 == 8 && pState->unk38 == 3) {
            break;
        }

        switch (pState->unk38) {
        case 1:
            a = 8;
            b = 9;
            break;
        case 2:
            a = 9;
            b = 8;
            break;
        case 3:
            a = 8;
            b = 8;
            break;
        }
        break;
    }

    if (frame == 0) {
        if (a != -1) {
            pObj->unk414->unk54 = a;
        }
        if (b != -1) {
            pObj->unk418->unk54 = b;
        }
    }
}

// TODO(fork): 95.34% registers: the inlined fn_802C9BCC matches; the state reload before the inner switch and the a/b register order still differ
/**
 * @brief Sets the state of the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9DB4(Unk802C7924Obj* pObj) {
    Unk804BF958_State* pState = lbl_804BF958->unkAC;
    s32 a = lbl_804C4D10;
    s32 b = lbl_804C4D14;
    s32 frame = (s32)pState->unk8;

    switch (pState->unk4) {
    case 0:
        a = 1;
        b = 0xE;
        break;
    case 1:
        a = 4;
        switch (pState->unk0) {
        case 2:
            b = 0xA;
            break;
        case 3:
            b = 0xB;
            break;
        case 4:
            b = 0xC;
            break;
        }
        if (frame == 0) {
            Unk802C9BCC_Entry* p =
                fn_802C9BCC(pObj, (u8)lbl_804BF958->unkAC->unk0);
            p->v1();
        }
        break;
    case 2:
        if (frame == 0) {
            a = 0xD;
            if (pState->unk0 == 4) {
                b = 0xE;
            }
        }
        break;
    }

    if (frame == 0) {
        if (a != -1) {
            pObj->unk414->unk54 = a;
        }
        if (b != -1) {
            pObj->unk418->unk54 = b;
        }
    }
}

/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9D38(Unk802C7924Obj* pObj) {
    fn_802F4758(pObj->unk410);

    int state = lbl_804BF958->unkAC->unk0;

    switch (state) {
    case 5:
        fn_802F438C(pObj->unk410);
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

    fn_802DF8D8(pObj->unk40C);
}

// TODO(fork): 98.51% registers: the state switch layout differs by one branch
/**
 * @brief Draws and updates the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9C2C(Unk802C7924Obj* pObj) {
    switch (lbl_804BF615) {
    case 2:
    case 3:
    case 4: {
        switch (lbl_804BDC0C) {
        case 7: {
            BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(0);

            Unk802C7924Obj* p = pObj;
            for (int i = 0; i < 2; i++) {
                Unk802C9BCC_Sub* pSub = p->unk414;

                if (pSub->unkC & 1) {
                    fn_802E436C(pSub->unkB8);
                }

                p = (Unk802C7924Obj*)((u8*)p + 4);
            }

            if (pObj->unk430->unkC & 1) {
                fn_802F8F10(pObj->unk430);
            }
            break;
        }
        }

        if (lbl_804BF615 == 4) {
            fn_802D9850(pObj->unk414);
            fn_802D9850(pObj->unk418);
        } else {
            fn_802D9850(pObj->unk418);
            fn_802D9850(pObj->unk414);
        }
        break;
    }
    case 5:
    case 6:
    case 7: {
        Unk802C7924Obj* p = pObj;
        for (int i = 0; i < 2; i++) {
            fn_802D984C(p->unk414);
            p = (Unk802C7924Obj*)((u8*)p + 4);
        }
        break;
    }
    }
}

/**
 * @brief Gets a sub-object by kind
 *
 * @param pObj Object
 * @param kind Sub-object kind
 */
extern "C" Unk802C9BCC_Entry* fn_802C9BCC(Unk802C7924Obj* pObj, int kind) {
    switch (kind) {
    case 2: {
        return (Unk802C9BCC_Entry*)pObj->unk418->unkB4;
    }
    case 3: {
        Unk802C9BCC_EntryHolder* pSub = pObj->unk42C;

        if (pSub != NULL) {
            return &pSub->entry;
        }

        return (Unk802C9BCC_Entry*)pSub;
    }
    case 4: {
        Unk802C9BCC_EntryHolder* pSub = pObj->unk430;

        if (pSub != NULL) {
            return &pSub->entry;
        }

        return (Unk802C9BCC_Entry*)pSub;
    }
    }

    return NULL;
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
 * @brief Destructor of the host IO socket
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
Unk802C9B34Socket::~Unk802C9B34Socket() {}

/**
 * @brief Constructs this object
 *
 * @param pObj Object
 * @param flags Allocation flags
 * @param arg5 Argument forwarded to the base constructor
 * @param arg6 Field at 0x44
 */
extern "C" Unk802C9A24Obj* fn_802C9A24(Unk802C9A24Obj* pObj, u32 flags,
                                       u32 arg5, u8 arg6) {
    fn_801BB3EC(pObj, arg5);

    pObj->unk44 = arg6;
    pObj->unk40 = (void*)lbl_803C8970;
    pObj->unk78 = flags;
    pObj->unk7C = arg5;
    pObj->unk98 = NULL;
    pObj->unk9C = NULL;
    pObj->unkA0 = NULL;

    if (flags & 1) {
        pObj->unk9C = (Unk802C9830_9C*)::operator new(0x64);
    }
    if (flags & 2) {
        pObj->unkA0 = (Unk802C9830_A0*)::operator new(0x6C);
    }
    if (flags & 4) {
        pObj->unk98 = (Unk802C9830_98*)::operator new(0x3C);
    }

    pObj->unk54 = lbl_804C4CD0;
    pObj->unk48 = 0x1E;
    pObj->unk4C = lbl_804C4D04;
    pObj->unk50 = lbl_804C4CC8;

    Unk802C9B34Socket* pSocket = new Unk802C9B34Socket();
    pObj->unk74 = pSocket;
    fn_801C72E8(pSocket, 0);

    return pObj;
}

/**
 * @brief Initializes this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C99E0(Unk802C9A24Obj* pObj) {
    pObj->unk0 = 1;
    pObj->unk4 = lbl_804C4CD8;
    fn_801BB328(pObj);
    pObj->unk88 = 0;
}

/**
 * @brief Initializes this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C9830(Unk802C9A24Obj* pObj) {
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
extern "C" void* fn_802C97F0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

//! Statistics over the samples in lbl_804A92D0
struct Unk802C9838Stat {
    void* vptr; // at 0x0
    f32 sum;    // at 0x4
    f32 max;    // at 0x8
    f32 min;    // at 0xC
};

//! Reads a component series into lbl_804A92D0 and summarizes it
static inline void CalcStat(Unk802C9838Stat* pStat, Unk802C9A24Obj* pObj,
                            u32 start, u32 count, s32 mode, s8 scale) {
    fn_802C7BB8(pStat, pObj, start, count, mode, scale);

    pStat->vptr = lbl_803C8988;
    pStat->sum = 0.0f;

    for (int i = 0; i < count; i++) {
        pStat->sum += lbl_804A92D0[i];
    }

    int minIdx = 0;
    for (int i = 1; i < count; i++) {
        bool better = lbl_804A92D0[i] <= lbl_804A92D0[minIdx];
        if (better) {
            minIdx = i;
        }
    }
    pStat->min = lbl_804A92D0[minIdx];

    int maxIdx = 0;
    for (int i = 1; i < count; i++) {
        bool better = lbl_804A92D0[maxIdx] <= lbl_804A92D0[i];
        if (better) {
            maxIdx = i;
        }
    }
    pStat->max = lbl_804A92D0[maxIdx];
}

//! Moves a 2D spring point towards its target
static inline void UpdateSpring(Unk802C9830_98* p, const nw4r::math::VEC2& rTarget) {
    nw4r::math::VEC2 delta(rTarget.x - p->unk0, rTarget.y - p->unk4);
    f32 len = nw4r::math::VEC2Len(&delta);

    if (len < p->unk8) {
        p->unk10++;
    } else {
        p->unk10 = 0;
    }

    if (len > 0.0f) {
        f32 scale = p->unkC / len;
        p->unk0 += scale * delta.x;
        p->unk4 += scale * delta.y;
    }
}

// TODO(fork): 87.03% scheduling: the long sum loops unroll by 10 with per-add stores where retail unrolls by 8 with a tail and deferred stores; a few call-setup and event-order register differences remain
/**
 * @brief Updates this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C8360(Unk802C9A24Obj* pObj) {
    fn_801BB190(pObj);

    s8 sign = (pObj->unk44 == 0) ? -1 : 1;
    nw4r::math::VEC2 xy(pObj->mPos.x, pObj->mPos.y);
    nw4r::math::VEC2 xz(pObj->mPos.x, pObj->mPos.z);
    nw4r::math::VEC2 yz(pObj->mPos.y, pObj->mPos.z);

    if (pObj->unk98 != NULL) {
        u16 limitCount = pObj->unk48;
        for (int i = 2; i >= 0; i--) {
            pObj->unk98[i].unk12 = limitCount;
        }
        f32 limit = pObj->unk4C;
        for (int i = 2; i >= 0; i--) {
            pObj->unk98[i].unk8 = limit;
        }
        f32 response = pObj->unk50;
        for (int i = 2; i >= 0; i--) {
            pObj->unk98[i].unkC = response;
        }

        UpdateSpring(&pObj->unk98[0], xy);
        UpdateSpring(&pObj->unk98[1], xz);
        UpdateSpring(&pObj->unk98[2], yz);
    }

    if (pObj->unkA0 != NULL) {
        fn_802C7924((Unk802C7924*)pObj->unkA0, pObj->mPos.x);
        fn_802C7924((Unk802C7924*)pObj->unkA0 + 1, pObj->mPos.y);
        fn_802C7924((Unk802C7924*)pObj->unkA0 + 2, pObj->mPos.z);
    }

    if (pObj->unk9C != NULL) {
        fn_802C7D08(pObj);
    }

    pObj->unk88 = 0;
    u32 state = 0;

    if (pObj->unk90 == 0) {
        Unk802C9838Stat statX;
        Unk802C9838Stat statY;
        Unk802C9838Stat statZ;
        Unk802C9838Stat statMag;
        f32 average[4];
        Unk802C9838Stat recentX;
        Unk802C9838Stat recentY;
        Unk802C9838Stat recentZ;
        Unk802C9838Stat recentMag;
        f32 delta[4];

        u32 longCount = 0x50;
        u32 recentCount = 6;

        CalcStat(&statX, pObj, 6, 0x50, 0, sign);
        CalcStat(&statY, pObj, 6, 0x50, 1, 1);
        CalcStat(&statZ, pObj, 6, 0x50, 2, 1);
        CalcStat(&statMag, pObj, 6, 0x50, 3, 1);

        average[0] = statX.sum / (f32)longCount;
        average[1] = statY.sum / (f32)longCount;
        average[2] = statZ.sum / (f32)longCount;
        average[3] = statMag.sum / (f32)longCount;

        CalcStat(&recentX, pObj, 0, 6, 0, sign);
        CalcStat(&recentY, pObj, 0, 6, 1, 1);
        CalcStat(&recentZ, pObj, 0, 6, 2, 1);
        CalcStat(&recentMag, pObj, 0, 6, 3, 1);

        delta[0] = recentX.sum / (f32)recentCount - average[0];
        delta[1] = recentY.sum / (f32)recentCount - average[1];
        delta[2] = recentZ.sum / (f32)recentCount - average[2];
        delta[3] = recentMag.sum / (f32)recentCount - average[3];

        if (pObj->unk92 >= 0) {
            pObj->unk92--;
        } else if (pObj->unk94 > 0) {
            pObj->unk94--;
        } else {
            pObj->unk94 = 0;
            pObj->unk92 = 0;
        }

        if (delta[1] < -10.0f) {
            pObj->unk90 = 0x14;
            state = 2;
        } else {
            if (delta[3] > 1.6f && pObj->unk92 >= 0) {
                if (delta[1] <= 0.0f &&
                    (delta[0] <= 0.0f || __fabsf(delta[2]) >= 0.0f)) {
                    pObj->unk88 = 2;
                    state = 1;
                }
            }

            if (state == 0 && delta[3] > 0.4f && pObj->unk92 >= 0 &&
                delta[1] < 0.0f) {
                pObj->unk88 = 1;
                state = 1;
            }

            if (state == 1) {
                pObj->unk94 = 0;
                pObj->unk92 = 0;
                pObj->unk90 = 0x14;

                f32 d = __fabsf(recentMag.max - average[3]);
                f32 value;
                if (d <= 0.4f) {
                    value = 0.0f;
                } else if (d >= 1.6f) {
                    value = 1.0f;
                } else {
                    value = (d - 0.4f) / 1.2f;
                }
                pObj->unk8C = value;
            }
        }

        if (delta[3] > 0.4f && pObj->unk92 == 0 && pObj->unk94 == 0) {
            pObj->unk92 = 0;
            pObj->unk94 = 0;
            state = 2;
        }
    }

    if (pObj->unk90 != 0) {
        pObj->unk90--;
    }

    u8 result = (u8)state;
    pObj->unk14->set(&result, 0);
    pObj->unk80++;
}

//! Reads one local axis of a matrix
static inline void GetColumn(const Mtx& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx[0][column];
        pOut->y = rMtx[1][column];
        pOut->z = rMtx[2][column];
    }
}

//! Removes the part of a vector beyond a limit on an axis
static inline void LimitOnAxis(nw4r::math::VEC3* pOut,
                               const nw4r::math::VEC3* pIn,
                               const nw4r::math::VEC3* pAxis, f32 limit) {
    f32 excess = nw4r::math::VEC3Dot(pAxis, pIn) - limit;
    pOut->x = pIn->x - excess * pAxis->x;
    pOut->y = pIn->y - excess * pAxis->y;
    pOut->z = pIn->z - excess * pAxis->z;
}

//! Rotation that turns one direction towards another
static inline void MakeRotation(Quaternion* pOut,
                                const nw4r::math::VEC3& rFrom,
                                const nw4r::math::VEC3& rTo, f32 ratio) {
    nw4r::math::VEC3 axis;
    PSVECCrossProduct(rFrom, rTo, axis);
    f32 mag = PSVECMag(axis);
    if (mag <= RPUtlDohMath::FLOAT_EPSILON) {
        pOut->x = pOut->y = pOut->z = 0.0f;
        pOut->w = 1.0f;
    } else {
        f32 angle =
            nw4r::math::Atan2Rad(mag, nw4r::math::VEC3Dot(&rFrom, &rTo));
        f32 sin, cos;
        nw4r::math::SinCosRad(&sin, &cos, 0.5f * (ratio * angle));
        f32 scale = sin / mag;
        pOut->w = cos;
        pOut->x = axis.x * scale;
        pOut->y = axis.y * scale;
        pOut->z = axis.z * scale;
    }
}

// TODO(fork): 97.26% registers: the gravity vector's address is cached in a callee-saved register where retail recomputes it
/**
 * @brief Updates the orientation and angles of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802C7D08(Unk802C9A24Obj* pObj) {
    PSMTXIdentity(pObj->unk9C->unk18);

    if (pObj->mMag > 0.0f) {
        nw4r::math::MTX34 rot;
        nw4r::math::VEC3 col0;
        nw4r::math::VEC3 col1;
        nw4r::math::VEC3 col2;
        nw4r::math::VEC3 v;
        nw4r::math::VEC3 gravity = lbl_804A4750;
        nw4r::math::VEC3 sign(1.0f, 1.0f, 1.0f);
        nw4r::math::VEC3Scale(&v, &pObj->mPos, 1.0f / pObj->mMag);

        if (nw4r::math::VEC3Dot(&gravity, &v) > 0.0f) {
            Quaternion quat;
            MakeRotation(&quat, gravity, v, 1.0f);
            PSMTXQuat(pObj->unk9C->unk18, &quat);
            Unk802C9830_9C* p = pObj->unk9C;
            p->unk48 = v.x;
            p->unk4C = v.y;
            p->unk50 = v.z;
        } else {
            Quaternion quat;
            v *= -1.0f;
            MakeRotation(&quat, v, gravity, 1.0f);
            PSMTXQuat(pObj->unk9C->unk18, &quat);

            {
                Unk802C9830_9C* p = pObj->unk9C;
                GetColumn(p->unk18, 0, &col0);
                GetColumn(p->unk18, 1, &col1);
                GetColumn(p->unk18, 2, &col2);
            }

            f32 limit = (1.0f - pObj->unk9C->unk60) *
                            __fabsf(pObj->unk9C->unk48) -
                        pObj->unk9C->unk60 * __fabsf(pObj->unk9C->unk50);

            if (limit > 0.0f) {
                nw4r::math::VEC3 axis;
                LimitOnAxis(&axis, &col1, &RPUtlDohMath::AXIS_XP, 0.0f);
                PSVECNormalize(axis, axis);
                f32 dot =
                    nw4r::math::VEC3Dot(&axis, &RPUtlDohMath::AXIS_ZP);
                nw4r::math::VEC3 cross;
                PSVECCrossProduct(axis, RPUtlDohMath::AXIS_ZP, cross);
                f32 angle = 0.024543693f * nw4r::math::Atan2FIdx(
                                nw4r::math::VEC3Dot(
                                    &cross, &RPUtlDohMath::AXIS_XP),
                                dot);
                PSMTXRotRad(rot, 'x', -2.0f * (3.1415927f - angle));
                sign.z = -1.0f;
            } else {
                nw4r::math::VEC3 axis;
                LimitOnAxis(&axis, &col1, &RPUtlDohMath::AXIS_ZP, 0.0f);
                PSVECNormalize(axis, axis);
                f32 dot =
                    nw4r::math::VEC3Dot(&axis, &RPUtlDohMath::AXIS_XP);
                nw4r::math::VEC3 cross;
                PSVECCrossProduct(axis, RPUtlDohMath::AXIS_XP, cross);
                f32 angle = 0.024543693f * nw4r::math::Atan2FIdx(
                                nw4r::math::VEC3Dot(
                                    &cross, &RPUtlDohMath::AXIS_ZP),
                                dot);
                PSMTXRotRad(rot, 'z', -2.0f * (3.1415927f - angle));
                sign.x = -1.0f;
            }
            PSMTXConcat(pObj->unk9C->unk18, rot, pObj->unk9C->unk18);
        }

        {
            Unk802C9830_9C* p = pObj->unk9C;
            GetColumn(p->unk18, 0, &col0);
            GetColumn(p->unk18, 1, &col1);
            GetColumn(p->unk18, 2, &col2);
        }

        nw4r::math::VEC3Scale(&pObj->unk9C->unk0, &col1, -1.0f);
        pObj->unk9C->unkC.x = pObj->unk9C->unk0.x;
        pObj->unk9C->unkC.z = pObj->unk9C->unk0.z;
        pObj->unk9C->unkC.x =
            0.024543693f *
            nw4r::math::Atan2FIdx(pObj->unk9C->unkC.x,
                sign.x * (1.0f - pObj->unk9C->unkC.x * pObj->unk9C->unkC.x)) /
            3.1415927f;
        pObj->unk9C->unkC.z =
            0.024543693f *
            nw4r::math::Atan2FIdx(pObj->unk9C->unkC.z,
                sign.z * (1.0f - pObj->unk9C->unkC.z * pObj->unk9C->unkC.z)) /
            3.1415927f;
    } else {
        pObj->unk9C->unk0 = RPUtlDohMath::VEC3_ZERO;
    }
}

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
extern "C" void* fn_802C7BB8(void* pThis, Unk802C9A24Obj* pObj, u32 start,
                             u32 count, s32 mode, s8 scale) {
    *(void**)pThis = (void*)lbl_803C8994;

    f32* pOut = lbl_804A92D0;
    u32 end = start + count - 1;

    for (u32 i = 0; i < count; i++) {
        Unk802C7BB8IF* pSub = pObj->unkC;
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

// TODO(fork): 99.40% registers: .sdata2 pool is 8 bytes off retail and two float temporaries swap registers
/**
 * @brief Advances the state machine of this object
 *
 * @param pObj Object
 * @param value New value
 */
extern "C" void fn_802C7924(Unk802C7924* pObj, f32 value) {
    f32 d8 = value - pObj->unk8;
    f32 d4 = value - pObj->unk4;
    pObj->unk4 = value;

    f32 ad8 = __fabsf(d8);
    f32 k = (d8 > 0.0f) ? 1.0f : -1.0f;

    switch (pObj->state) {
    case 0:
        if (pObj->unk8 != 0.0f) {
            pObj->unk8 = 0.0f;
        }
        if (__fabsf(d4) >= pObj->unkC) {
            pObj->unk8 = value;
            pObj->unk1C = 0.0f;
            pObj->unk20 = (s8)k;
            pObj->state = 1;
            pObj->unk18 = 0;
        }
        break;
    case 1:
        if ((f32)pObj->unk20 * k > 0.0f) {
            if (ad8 >= pObj->unk10) {
                pObj->unk18 = 0;
                pObj->state = 2;
            } else if (__fabsf(d4) < pObj->unkC) {
                pObj->state = 0;
            }
        } else {
            pObj->state = 0;
        }
        break;
    case 2:
        if (ad8 >= pObj->unk10) {
            if (ad8 >= pObj->unk1C) {
                pObj->unk1C = ad8;
            }
            if (++pObj->unk18 >= 10) {
                pObj->state = 0;
            }
        } else {
            pObj->unk18 = 0;
            pObj->state = 3;
        }
        break;
    case 3:
        if (k * (f32)pObj->unk20 < 0.0f && ad8 >= pObj->unk14) {
            pObj->state = 4;
            pObj->unk18 = 0;
        } else if (++pObj->unk18 >= pObj->unk19) {
            pObj->state = 0;
        }
        break;
    case 4:
        pObj->state = 5;
        break;
    case 5:
        if (++pObj->unk18 > 5) {
            pObj->state = 0;
        }
        break;
    }
}
