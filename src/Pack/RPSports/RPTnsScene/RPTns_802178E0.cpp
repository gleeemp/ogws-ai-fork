#include <types.h>

#include <egg/core.h>
#include <decomp/decomp.h>
#include <nw4r/math.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" f32 lbl_804C2360;
extern "C" f32 lbl_804C2440;
extern "C" f32 lbl_804C24A0;
extern "C" void* lbl_803C3950[];
extern "C" void* lbl_803C39C8[];
extern "C" void* lbl_803C3C78[];

// Functions defined in other units
extern "C" void fn_80217328();
extern "C" void* fn_80218F34(void* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8021BE50(void* pObj, u32 arg, u32 flag);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int flag);
extern "C" void fn_8024B728(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);

/**
 * @brief One entry of the trail array
 */
struct TrailEntry {
    f32 x;     // offset 0x0, size 0x4
    f32 y;     // offset 0x4, size 0x4
    f32 z;     // offset 0x8, size 0x4
    f32 w;     // offset 0xC, size 0x4
    u32 state; // offset 0x10, size 0x4
};

/**
 * @brief 3D vector
 */
struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802178E0 {
    u8 pad_00[0x4];       // offset 0x0, size 0x4
    u8* mpField04;        // offset 0x4, size 0x4
    u8 pad_08[0x4];       // offset 0x8, size 0x4
    u8* mpField0C;        // offset 0xC, size 0x4
    u8 pad_10[0x4];       // offset 0x10, size 0x4
    f32 field_14;         // offset 0x14, size 0x4
    u32 field_18;         // offset 0x18, size 0x4
    f32 field_1C;         // offset 0x1C, size 0x4
    u8 pad_20[0x24];      // offset 0x20, size 0x24
    f32 field_44;         // offset 0x44, size 0x4
    f32 field_48;         // offset 0x48, size 0x4
    u8 pad_4C[0xC];       // offset 0x4C, size 0xC
    TrailEntry trail[32]; // offset 0x58, size 0x280
    TrailEntry* mpField2D8; // offset 0x2D8, size 0x4
    u8 pad_2DC[0x2C];     // offset 0x2DC, size 0x2C
    f32 field_308;        // offset 0x308, size 0x4
    s32 field_30C;        // offset 0x30C, size 0x4
    f32 arr_310[18];      // offset 0x310, size 0x48
    u8 pad_358[0x47AC];   // offset 0x358, size 0x47AC
    u8* mpField4B04;      // offset 0x4B04, size 0x4
    u32 field_4B08;       // offset 0x4B08, size 0x4
    u32 field_4B0C;       // offset 0x4B0C, size 0x4
};

extern "C" void fn_80219AFC(Unk802178E0* pObj);
extern "C" f32* fn_8021CB54(void* pObj);
extern "C" f32 lbl_804C2374;
extern "C" f32 lbl_804C2378;
extern "C" void* lbl_803C38F8[];
extern "C" void* lbl_803C3998[];
extern "C" f32 lbl_804A4770[];
extern "C" u32 lbl_804A47AC[];
extern "C" f32 lbl_804C2400;
extern "C" f32 lbl_804C2358;
extern "C" f32 lbl_804C236C;
extern "C" f32 lbl_804C2380;
extern "C" f32 lbl_804C23A0;
extern "C" f32 lbl_804C2404;
extern "C" u8* lbl_804BF768;
extern "C" f32 lbl_804C2364;
extern "C" void fn_8021701C(Unk802178E0* pObj);

/**
 * @brief Unused stub
 */
extern "C" void fn_80217B80() {}

/**
 * @brief Tail-calls a function of the previous unit
 */
extern "C" void fn_80217B84() {
    fn_80217328();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218664() {}

/**
 * @brief Returns the value at 0x10 of the object at 0x2D8
 */
extern "C" u32 fn_80218E68(Unk802178E0* pObj) {
    return *(u32*)((u8*)pObj->mpField2D8 + 0x10);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E74() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E78() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E7C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218E80() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F30() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F70() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F74() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F78() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F7C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F80() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F84() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F88() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F8C() {}

/**
 * @brief Returns zero
 */
extern "C" int fn_80218F90() {
    return 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80218F98() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190C0() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190C4() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190C8() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190CC() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190D0() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190D4() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190D8() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_802190DC() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D7C() {}

/**
 * @brief Constructor
 */
extern "C" void* fn_80219CD8(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    f32 value = lbl_804C2440;
    *(void**)pObj = lbl_803C3C78;
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(f32*)((u8*)pObj + 0x8) = value;
    return pObj;
}

/**
 * @brief Dummy class describing the object's first virtual slots
 */
struct Vt80219D80 {
    virtual void v0();
    virtual void v1();
};

/**
 * @brief Calls the virtual function at vtable offset 0xC
 */
extern "C" void fn_80219D80(Unk802178E0* pObj) {
    ((Vt80219D80*)pObj)->v1();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D90() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D94() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D98() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219D9C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219DA0() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80219DA4() {}

/**
 * @brief Clears the field at 0x18
 */
extern "C" void fn_80219DA8(Unk802178E0* pObj) {
    *(u32*)((u8*)pObj + 0x18) = 0;
}

/**
 * @brief Initializes the ring buffer fields
 */
extern "C" void fn_802194E0(Unk802178E0* pObj) {
    pObj->mpField4B04 = (u8*)pObj + 0x4;
    pObj->field_4B08 = 0;
    pObj->field_4B0C = 0;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218F34(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C3950;
    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_802194F8(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C39C8;
    return pObj;
}

/**
 * @brief Decrements the timer and clamps it at zero
 */
extern "C" void fn_802188FC(Unk802178E0* pObj) {
    pObj->field_308 = lbl_804C2360;
    if (--pObj->field_30C < 0) {
        pObj->field_30C = 0;
    }
}

/**
 * @brief Dummy class describing the object's virtual slots
 */
class Vt80217B2C {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
};

/**
 * @brief Calls a virtual function and forwards to another unit
 */
extern "C" void fn_80217B2C(Unk802178E0* pObj, u32 arg) {
    ((Vt80217B2C*)pObj)->v17();
    fn_8021BE50(pObj->mpField04, arg, 1);
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_80218DB4(void* pObj, int flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_80219068(void* pObj, int flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_80219534(void* pObj, int flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_80219D24(void* pObj, int flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor with a nested null check
 */
extern "C" void* fn_80218E0C(void* pObj, int flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Starts a rumble on the controller of the player
 */
extern "C" void fn_80219F0C(Unk802178E0* pObj) {
    fn_80219AFC(pObj);
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(
            *(s32*)(*(u8**)((u8*)pObj->mpField04 + 0x38) + 0x8));
    pController->startPowerFrameRumble(lbl_804C24A0, 8, false);
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218D2C(Unk802178E0* pObj) {
    fn_80218F34(pObj);
    f32 zero = lbl_804C2360;
    *(void**)pObj = lbl_803C38F8;
    pObj->arr_310[0] = zero;
    pObj->arr_310[1] = zero;
    pObj->arr_310[2] = zero;
    pObj->arr_310[3] = zero;
    pObj->arr_310[4] = zero;
    pObj->arr_310[5] = zero;
    pObj->arr_310[6] = zero;
    pObj->arr_310[7] = zero;
    pObj->arr_310[8] = zero;
    pObj->arr_310[9] = zero;
    pObj->arr_310[10] = zero;
    pObj->arr_310[11] = zero;
    pObj->arr_310[12] = zero;
    pObj->arr_310[13] = zero;
    pObj->arr_310[14] = zero;
    pObj->arr_310[15] = zero;
    pObj->arr_310[16] = zero;
    pObj->arr_310[17] = zero;
    return pObj;
}

/**
 * @brief Updates the state and shrinks the distance value
 */
extern "C" void fn_80218668(Unk802178E0* pObj) {
    s32 state = *(s32*)((u8*)pObj->mpField2D8 + 0x10);
    if (state == 0) {
        *(s32*)((u8*)pObj->mpField04 + 0x80) = 0;
    } else if (state == 1) {
        *(s32*)((u8*)pObj->mpField04 + 0x80) = 1;
    } else {
        *(s32*)((u8*)pObj->mpField04 + 0x80) = 2;
    }

    fn_8021701C(pObj);

    if (*(s32*)((u8*)pObj->mpField04 + 0x30) == 0) {
        void* pA = *(void**)(lbl_804BF768 + 0x24);
        void* pB = *(void**)((u8*)pA + 0x1A0);
        if (*(s32*)((u8*)pB + 0x4) == 2) {
            f32 dist = pObj->field_14 * pObj->field_14 +
                       pObj->field_1C * pObj->field_1C;
            pObj->field_48 -= lbl_804C2364 * nw4r::math::FSqrt(dist);
            if (pObj->field_48 < 0.0f) {
                pObj->field_48 = 0.0f;
            }
        }
    }
}

/**
 * @brief 36-byte block copied verbatim
 */
struct Unk36 {
    u32 words[9];
};


/**
 * @brief 12-byte block copied verbatim
 */
struct Unk12 {
    u32 words[3];
};

// TODO(fork): 98.37% registers: retail keeps the first array element in f2 and
// lbl_804C2404 in f0; this spelling assigns the two the other way round.
/**
 * @brief Initializes the object's transform fields
 */
extern "C" void fn_80218E84(Unk802178E0* pObj) {
    *(u32*)((u8*)pObj + 0x4) = 0;
    f32 f44 = lbl_804C2400;
    f32 posX = lbl_804A4770[0];
    f32 f48 = lbl_804C2404;
    *(f32*)((u8*)pObj + 0x8) = posX;
    *(f32*)((u8*)pObj + 0xC) = lbl_804A4770[1];
    *(f32*)((u8*)pObj + 0x10) = lbl_804A4770[2];
    *(f32*)((u8*)pObj + 0x14) = lbl_804A4770[0];
    *(f32*)((u8*)pObj + 0x18) = lbl_804A4770[1];
    *(f32*)((u8*)pObj + 0x1C) = lbl_804A4770[2];
    *(Unk12*)((u8*)pObj + 0x20) = *(Unk12*)&lbl_804A47AC[0];
    *(Unk12*)((u8*)pObj + 0x2C) = *(Unk12*)&lbl_804A47AC[3];
    *(Unk12*)((u8*)pObj + 0x38) = *(Unk12*)&lbl_804A47AC[6];
    pObj->field_44 = f44;
    pObj->field_48 = f48;
    ((Vt80217B2C*)pObj)->v1();
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80218F9C(Unk802178E0* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C3998;
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(Vec3*)((u8*)pObj + 0xC) = *(Vec3*)lbl_804A4770;
    *(Unk12*)((u8*)pObj + 0x18) = *(Unk12*)&lbl_804A47AC[0];
    *(Unk12*)((u8*)pObj + 0x24) = *(Unk12*)&lbl_804A47AC[3];
    *(Unk12*)((u8*)pObj + 0x30) = *(Unk12*)&lbl_804A47AC[6];
    *(Vec3*)((u8*)pObj + 0x3C) = *(Vec3*)lbl_804A4770;
    *(u32*)((u8*)pObj + 0x8) = 0;
    return pObj;
}

extern "C" void fn_80219DB4(Unk802178E0* pObj, u32 value) {
    s32 state = *(s32*)(*(u8**)((u8*)pObj->mpField04 + 0x14) + 0x8);
    if (!(state != 0 && state != 1)) {
        pObj->field_18 = value;
    } else {
        pObj->field_18 = 0;
    }
    fn_8024B728(pObj->mpField0C);
}

// TODO(fork): 95.37% scheduling: retail walks the trail from &trail[31] with the decrement at the end
// (addi r5, r30, 0x2c4) and keeps the zero store between the two fsubs; the post-decrement spelling that
// starts at 31 makes MWCC unroll the loop, so the walk stays pre-decrement from &trail[32].
// 0x802178E0
extern "C" void fn_802178E0(Unk802178E0* pObj, f32 t, Vec3* pOffset) {
    Vec3 pos = *(Vec3*)fn_8021CB54(pObj->mpField04);
    if (pOffset != NULL) {
        pos.x += pOffset->x;
        pos.z += pOffset->z;
    }
    TrailEntry* pCur = pObj->mpField2D8;
    f32 zero = lbl_804C2360;
    pos.x = pos.x + t * (pCur->x - pos.x);
    pos.y = zero;
    pos.z = pos.z + t * (pCur->z - pos.z);
    TrailEntry* pEntry = &pObj->trail[32];
    while (--pEntry >= pObj->trail) {
        pEntry->x = pos.x;
        pEntry->y = zero;
        pEntry->z = pos.z;
        pEntry->w = zero;
        pEntry->state = 3;
    }
    pObj->mpField2D8 = &pObj->trail[0];
}
