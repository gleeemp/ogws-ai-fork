#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" int fn_80256EDC(void* pObj, void* pArg, f32 value);
extern "C" int fn_80257074(void* pObj, void* pArg);
extern "C" int fn_80264F58(void* pObj, void* pArg);
extern "C" int fn_80265008(void* pObj);
extern "C" int fn_80265074(void* pObj, void* pArg);
extern "C" void fn_80271170(void* pObj, s32 arg);

// Extern Data
extern f32 lbl_804C3CD0;
extern f32 lbl_804C3CD4;
extern f32 lbl_804C3CD8;
extern f32 lbl_804C3CDC;
extern f32 lbl_804C3CE0;

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027DFF8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the given object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027E3BC(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E414() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E418() {}

/**
 * @brief Runs one step of the batting character state machine
 *
 * @param pObj Object
 * @return 0
 */
extern "C" int fn_8027E0B8(u8* pObj) {
    u32 flags = 0;
    u8* pField24 = *(u8**)(pObj + 0x24);

    if (pField24 != NULL) {
        u8* pField118 = *(u8**)(pField24 + 0x118);
        if (pField118 != NULL) {
            flags = *(u32*)(pField118 + 0x188);
        }
    }

    switch (*(s32*)(pObj + 0x18)) {
    case 0:
        if (*(f32*)(pObj + 0x1C) > lbl_804C3CD4) {
            if (fn_80256EDC(*(u8**)(pObj + 0x2C), *(u8**)(pObj + 0x30), lbl_804C3CD8) != 0) {
                fn_80271170(*(u8**)(pObj + 0x24), 0x34);
            }
            fn_801BFD20(pObj);
        }
        break;
    case 1: {
        u8 vec[0xC];
        fn_80254AD0(vec, *(u8**)(*(u8**)(pObj + 0x30) + 8));
        if (fn_80257074(*(u8**)(pObj + 0x2C), vec) != 0) {
            fn_80271170(*(u8**)(pObj + 0x24), 0x33);
            fn_801BFD20(pObj);
        } else if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        }
        break;
    }
    case 2:
        if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        } else {
            switch (*(s32*)(pObj + 0x14)) {
            case 0: {
                u8 vec[0xC];
                fn_80254AD0(vec, *(u8**)(*(u8**)(pObj + 0x30) + 8));
                if (fn_80257074(*(u8**)(pObj + 0x2C), vec) != 0) {
                    if (*(u8*)(*(u8**)(*(u8**)(pObj + 0x30) + 8) + 0xAB) != 0) {
                        fn_801BFD20(pObj);
                    } else {
                        *(s32*)(pObj + 0x14) += 1;
                    }
                }
                break;
            }
            case 1: {
                u8* pField30 = *(u8**)(pObj + 0x30);
                if (*(u8*)(*(u8**)(pField30 + 8) + 0xAA) != 0) {
                    if (*(s32*)(*(u8**)(pField30 + 0x7C) + 0xC) == 6) {
                        fn_80271170(*(u8**)(pObj + 0x24), 0x33);
                    }
                    fn_801BFD20(pObj);
                }
                break;
            }
            }
        }
        break;
    case 3:
        switch (*(s32*)(pObj + 0x14)) {
        case 0:
            if (fn_80265008(*(u8**)(pObj + 0x28)) != 0) {
                *(f32*)(pObj + 0x1C) = lbl_804C3CD0;
                *(s32*)(pObj + 0x14) += 1;
            }
            break;
        case 1:
            if (*(f32*)(pObj + 0x1C) > lbl_804C3CDC) {
                if ((flags & 0x800) == 0) {
                    fn_80271170(*(u8**)(pObj + 0x24), 0x35);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    case 4:
        switch (*(s32*)(pObj + 0x14)) {
        case 0:
            if (fn_80264F58(*(u8**)(pObj + 0x28), pObj + 0x20) != 0) {
                *(s32*)(pObj + 0x14) += 1;
            }
            break;
        case 1: {
            s32 value;
            if (fn_80265074(*(u8**)(pObj + 0x28), &value) != 0) {
                if (*(s32*)(pObj + 0x20) == value) {
                    fn_80271170(*(u8**)(pObj + 0x24), 0x36);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        case 2:
            if (*(f32*)(pObj + 0x1C) > lbl_804C3CDC) {
                fn_80271170(*(u8**)(pObj + 0x24), 0x36);
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    }

    *(f32*)(pObj + 0x1C) += lbl_804C3CE0;
    return 0;
}
