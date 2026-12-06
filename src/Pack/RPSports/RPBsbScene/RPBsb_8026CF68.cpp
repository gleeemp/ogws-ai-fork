#include <Pack/types_pack.h>

// Extern Functions
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" u32 fn_801BEBC0(u32 max);
extern "C" f32 fn_80259EF4(void* pObj);
extern "C" void fn_8025A04C(void* pObj);

// Extern Data
extern f32 lbl_804BE240;
extern f32 lbl_804BE244;
extern f32 lbl_804BE250;
extern f32 lbl_804BE25C;
extern f32 lbl_804BE260;
extern f32 lbl_804BE29C;
extern f32 lbl_804BE2A0;
extern f32 lbl_804BE2A4;
extern f32 lbl_804BE2A8;
extern f32 lbl_804BE2C8;
extern f32 lbl_804BE2CC;
extern f32 lbl_804BE2D0;
extern f32 lbl_804BE2D4;
extern f32 lbl_804C3724;
extern f32 lbl_804C3730;
extern f32 lbl_804C3734;
extern f32 lbl_804C3744;
extern f32 lbl_804C3790;
extern f32 lbl_804C37A0;

/**
 * @brief Updates a state machine against a blend weight
 *
 * @param pObj Object
 * @param pState State
 * @return One when the state was updated
 */
extern "C" s32 fn_8026CF68(u8* pObj, u8* pState) {
    f32 value = fn_801BEB1C(lbl_804C3734);

    if (*(s32*)(pState + 0x4) == 1) {
        if (value <= lbl_804C37A0) {
            f32 scaled = lbl_804C3790 * *(f32*)pState;

            *(s32*)(pState + 0x4) = 0;
            *(s32*)(pState + 0x8) = 1;
            *(f32*)pState = scaled;
            pObj[0x3D] = 1;
            return 1;
        }
    } else {
        u8* pData = *(u8**)(pObj + 0x4);
        u8 flag = pState[0xD];
        f32 limit = (*(s32*)(pData + 0x14) == 0) ? lbl_804C3744 : lbl_804C37A0;

        if (value <= limit) {
            if (flag != 0) {
                if (*(s32*)(pState + 0x4) == 2 && *(s32*)(pState + 0x8) == 2) {
                    *(s32*)(pState + 0x8) = 1;
                }
                if (*(s32*)(pState + 0x4) == 3 && *(s32*)(pState + 0x8) == 0) {
                    *(s32*)(pState + 0x8) = 1;
                }
            } else {
                if (*(s32*)(pState + 0x4) == 2 && *(s32*)(pState + 0x8) == 0) {
                    *(s32*)(pState + 0x8) = 1;
                }
                if (*(s32*)(pState + 0x4) == 3 && *(s32*)(pState + 0x8) == 2) {
                    *(s32*)(pState + 0x8) = 1;
                }
            }
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Gets the neutral blend weight
 *
 * @return Blend weight
 */
extern "C" f32 fn_8026D0A8(void) {
    return 1.0f;
}

/**
 * @brief Remaps a normalized blend weight above the half-way point
 *
 * @param arg0 First factor
 * @param arg1 Second factor
 * @return Remapped weight
 */
extern "C" f32 fn_8026D0B0(f32 arg0, f32 arg1) {
    f32 value = arg0 * arg1;

    if (value < 0.5f) {
        return 0.0f;
    }

    return 0.8f * (value - 0.5f) / 0.5f;
}

/**
 * @brief Gets the current blend value of the object
 *
 * @param pObj Object
 * @param arg Swing input
 * @return Blend value
 */
extern "C" f32 fn_8026D0DC(u8* pObj, f32 arg) {
    u8* pData = *(u8**)(pObj + 0x4);
    f32 result = lbl_804C3724;

    switch (*(s32*)(pData + 0x10)) {
    case 0: {
        s32 index = fn_801BEBC0(0x15);

        if (index >= 6 && index < 0xE) {
            if (index >= 0xA) {
                index -= 4;
            }
        } else if (index >= 0xE) {
            index -= 4;
        }

        f32 rand = fn_801BEB1C(lbl_804C3744);
        f32 value = lbl_804C3744 * (f32)index + lbl_804BE240 + rand;

        if (value > lbl_804BE244) {
            value = lbl_804BE244;
        } else if (value < lbl_804BE240) {
            value = lbl_804BE240;
        }

        f32 blend = lbl_804C3724;
        f32 abs = __fabs(arg);

        if (abs > lbl_804BE2A0) {
            f32 t = (abs - lbl_804BE2A0) / (lbl_804BE29C - lbl_804BE2A0);

            if (t > lbl_804C3734) {
                t = lbl_804C3734;
            } else if (t < lbl_804C3724) {
                t = lbl_804C3724;
            }

            blend = t * (lbl_804BE2A8 - lbl_804BE2A4) + lbl_804BE2A4;

            if (value < lbl_804C3724) {
                blend *= lbl_804C3730;
            }
        }

        result = value + blend;

        if (*(s32*)(*(u8**)(*(u8**)(pObj + 0x10) + 0x50) + 0x1C) == 1) {
            if (result < lbl_804C3724) {
                result *= lbl_804C3730;
            }
            result += lbl_804BE250;
        }
        break;
    }
    case 1:
        result = (lbl_804BE260 - lbl_804BE25C) * fn_801BEB1C(lbl_804C3734) + lbl_804BE25C;
        break;
    case 2: {
        s32 index = fn_801BEBC0(0x15);

        if (index >= 6 && index < 0xE) {
            if (index >= 0xA) {
                index -= 4;
            }
        } else if (index >= 0xE) {
            index -= 4;
        }

        f32 rand = fn_801BEB1C(lbl_804C3744);
        result = lbl_804C3744 * (f32)index + lbl_804BE240 + rand;

        if (result > lbl_804BE244) {
            result = lbl_804BE244;
        } else if (result < lbl_804BE240) {
            result = lbl_804BE240;
        }

        if (*(s32*)(*(u8**)(*(u8**)(pObj + 0x10) + 0x50) + 0x1C) == 1) {
            if (result < lbl_804C3724) {
                result *= lbl_804C3730;
            }
        }
        break;
    }
    case 3:
        result = lbl_804C37A0;
        break;
    }

    return result;
}

/**
 * @brief Picks the swing strength bucket for the current pose weight
 *
 * @param pObj Object
 * @param pWeight[out] Bucket weight
 */
extern "C" void fn_8026D358(void* pObj, f32* pWeight) {
    u8* pSelf = (u8*)pObj;

    f32 value = fn_80259EF4(*(void**)((u8*)*(void**)(pSelf + 0x44) + 0x8));

    s32 index;
    if (value > lbl_804BE2D4) {
        index = 4;
    } else if (value > lbl_804BE2D0) {
        index = 3;
    } else if (value > lbl_804BE2CC) {
        index = 2;
    } else {
        index = (value > lbl_804BE2C8) ? 1 : 0;
    }

    f32 weights[5] = {0.0f, 0.25f, 0.5f, 0.75f, 1.0f};

    *pWeight = weights[index];
}

/**
 * @brief Input object holding a controller channel
 */
struct BsbMotion {
    u8 pad_00[0x4]; // at 0x0
    s32 mChannel;   // at 0x4
};

/**
 * @brief Object with a virtual function table
 */
class UnkBsbActionObj {
public:
    virtual void vf00();        // at 0x8
    virtual void vf01();        // at 0xC
    virtual void vf02();        // at 0x10
    virtual void vf03();        // at 0x14
    virtual void vf04();        // at 0x18
    virtual void vf05();        // at 0x1C
    virtual void vf06();        // at 0x20
    virtual void vf07();        // at 0x24
    virtual void vf08();        // at 0x28
    virtual void vf09();        // at 0x2C
    virtual void vf10();        // at 0x30
    virtual void vf11();        // at 0x34
    virtual void vf12();        // at 0x38
    virtual void vf13();        // at 0x3C
    virtual void vf14();        // at 0x40
    virtual void vf15();        // at 0x44
    virtual void vf16();        // at 0x48
    virtual void vf17();        // at 0x4C
    virtual void vf18();        // at 0x50
    virtual void vf19();        // at 0x54
    virtual void vf20(s32 arg); // at 0x58
};

extern "C" u32 fn_80260024(BsbMotion* pObj);
extern "C" u32 fn_80260054(BsbMotion* pObj);

/**
 * @brief Handles the controller input for the action state machine
 *
 * @param pObj Object
 * @return Selected action, or -1 when none was chosen
 */
extern "C" s32 fn_8026D414(u8* pObj) {
    BsbMotion* pMotion = *(BsbMotion**)(pObj + 0x44);
    s32 selected = -1;

    u32 trig = fn_80260024(pMotion);
    u32 hold = fn_80260054(pMotion);

    s32 isZero = *(s32*)(*(u8**)(pObj + 0x4) + 0x14) == 0;
    bool changed = false;

    if (trig & 0x8) {
        selected = 1;
        changed = true;
    }
    if (trig & 0x2) {
        selected = 0;
        if (isZero) {
            selected = 2;
        }
        changed = true;
    }
    if (trig & 0x4) {
        selected = 1;
        changed = true;
    }
    if (trig & 0x1) {
        selected = 2;
        if (isZero) {
            selected = 0;
        }
        changed = true;
    }

    s32 state = 0;
    if (hold & 0x800) {
        state = 3;
    }
    if (hold & 0x400) {
        state = 2;
    }
    if ((hold & 0x800) && (hold & 0x400)) {
        state = 1;
    }

    *(s32*)(pObj + 0x1C) = state;

    if (trig & 0x200) {
        *(u8*)(pObj + 0x26) = 0;
        changed = true;
    }
    if (trig & 0x100) {
        changed = true;
        *(u8*)(pObj + 0x26) = 1;
    }

    if (selected > -1) {
        *(s32*)(pObj + 0x20) = selected;
    }

    if (changed) {
        ((UnkBsbActionObj*)pObj)->vf20(4);
    }

    return selected;
}

/**
 * @brief Gets the current pose state of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8026D564(void* pObj) {
    fn_8025A04C(*(void**)((u8*)*(void**)((u8*)pObj + 0x44) + 0x8));
}
