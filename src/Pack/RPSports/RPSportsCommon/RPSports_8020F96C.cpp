#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Functions
extern "C" void fn_801CE28C(void* p1, void* p2, u32 arg);
extern "C" u8* spActiveController__19RPSysCoreController;
extern "C" void fn_80211B60(void* p1, void* p2, s32 a, s32 b, s32 c, s32 d);

// Extern Data
struct GolSys {
    u8 pad_00[0x8];
    s32 field_08; // at 0x8
    s32 field_0C; // at 0xC
    s32 field_10; // at 0x10
};

extern "C" GolSys* lbl_804BF708;

/**
 * @brief Gets a width for the specified layout kind
 *
 * @param kind Layout kind
 */
extern "C" u32 fn_8021010C(int kind) {
    u32 width = 0x136;

    switch (kind) {
    case 0:
        width = 0x226;
        break;
    case 1:
        width = 0x32F;
        break;
    }

    return width + 0x28;
}

/**
 * @brief Tests whether the object's state is 3
 *
 * @param pObj Object
 */
extern "C" u32 fn_8021146C(u8* pObj) {
    return *(u32*)(pObj + 0x4) == 3;
}

/**
 * @brief Copies a vector and forwards it to controller code
 *
 * @param pObj Object
 * @param pArg Vector
 */
extern "C" void fn_80211610(u8* pObj, const u32* pArg) {
    u32 vec[2];

    vec[0] = pArg[0];
    vec[1] = pArg[1];

    fn_801CE28C(*(void**)(pObj + 0x10), vec, *(u32*)(pObj + 0x90));
}

// Extern Data (cursor and screen constants)
extern "C" const f32 lbl_804C2310;
extern "C" void fn_801D017C(Vec2* pDst, const Vec2* pSrc);

/**
 * @brief Moves the object's cursor position to the active cursor
 *
 * @param pObj Object
 * @return Whether the cursor is valid
 */
extern "C" u32 fn_80211650(u8* pObj) {
    EGG::CoreStatus status =
        *(EGG::CoreStatus*)(spActiveController__19RPSysCoreController + 0x14);

    *(f32*)(pObj + 0x7C) = lbl_804C2310;
    *(f32*)(pObj + 0x80) = lbl_804C2310;

    if (status.getDPDValidFlag() > 0) {
        const EGG::Vector2f& rPos =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();

        *(f32*)(pObj + 0x7C) = rPos.x;
        *(f32*)(pObj + 0x80) = rPos.y;

        Vec2 in = *(Vec2*)(pObj + 0x7C);

        Vec2 out;
        fn_801D017C(&out, &in);

        *(f32*)(pObj + 0x84) = out.x;
        *(f32*)(pObj + 0x88) = out.y;

        return 1;
    }

    return 0;
}

// Extern Functions used by fn_80211A80
extern "C" void* fn_8020B900(void* pMem);
extern "C" void* fn_8020F530(void* pMem, s32 arg);
extern "C" void* fn_801CE024(void* pMem);
extern "C" void fn_8021442C(void);

/**
 * @brief Creates the object's layout, sound and Mii resources
 *
 * @param pObj Object
 */
extern "C" void fn_80211A80(u8* pObj) {
    *(RPSysLytResAccessor**)(pObj + 0x2FC) = RPSysLytResAccessor::create(NULL);

    u8* pMem = (u8*)::operator new(0x98);
    if (pMem != NULL) {
        pMem = (u8*)fn_8020B900(pMem);
    }
    *(u8**)(pObj + 0x310) = pMem;

    pMem = (u8*)::operator new(0x19F8);
    if (pMem != NULL) {
        pMem = (u8*)fn_8020F530(pMem, 1);
    }
    *(u8**)(pObj + 0x314) = pMem;

    *(u8**)(pObj + 0x334) = (u8*)::operator new(0x24);

    pMem = (u8*)::operator new(0x18);
    if (pMem != NULL) {
        pMem = (u8*)fn_801CE024(pMem);
    }
    *(u8**)(pObj + 0x338) = pMem;

    {
        RPSysKokeshiGenInfo info;
        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo(0);
        info.SetIconView(RPSysKokeshiManager::IconView_CloseUp);
        info.SetIconWidth(0x60);
        info.SetIconHeight(0x60);

        *(RPSysKokeshiIcon**)(pObj + 0x30C) = new RPSysKokeshiIcon(&info);
    }

    fn_8021442C();
}

/**
 * @brief Updates the controller selection state
 *
 * @param pObj Object
 * @param arg Value returned when no input is active
 */
extern "C" u32 fn_80211550(u8* pObj, u32 arg) {
    if (*(u8*)(pObj + 0x71) == 1) {
        u8* pCtrl = spActiveController__19RPSysCoreController;
        s32 v = *(s32*)(pObj + 0x68);
        u32 flags = *(u32*)(pCtrl + 0x18);

        if ((flags & 0x10008) && v == 0) {
            v++;
        } else if ((flags & 0x20004) && v == 1) {
            v--;
        }

        v = v % 2;
        *(s32*)(pObj + 0x68) = v;

        return v;
    }

    u8* pCtrl = spActiveController__19RPSysCoreController;
    u32 flags = *(u32*)(pCtrl + 0x18);

    if ((flags & 0x10008) || (flags & 0x20004) || (flags & 0x40001) ||
        (flags & 0x80002)) {
        *(u8*)(pObj + 0x71) = 1;
        *(u32*)(pObj + 0x68) = *(u32*)(pObj + 0x60);

        return *(u32*)(pObj + 0x68);
    }

    return arg;
}

/**
 * @brief Sets up a sports-common entry and forwards it
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_80212000(u8* pObj, u8* pArg) {
    GolSys* pSys = lbl_804BF708;
    s32 a;

    if (RPSysSceneCreator::instance()->getSportID() == 0) {
        a = 1;
    } else if (RPSysSceneCreator::instance()->getSportID() == 1) {
        a = 0;
    } else if (RPSysSceneCreator::instance()->getSportID() == 2) {
        a = 3;
    } else if (RPSysSceneCreator::instance()->getSportID() == 3) {
        a = 4;
    } else if (RPSysSceneCreator::instance()->getSportID() == 4) {
        a = 2;
    }

    s32 b;
    s32 c;

    if (pArg == NULL) {
        b = 2;
    } else {
        if (pSys->field_08 == 2) {
            b = 0;
        }
        if (pSys->field_08 == 0) {
            b = 1;
        }

        if (a == 0) {
            if (pSys->field_0C == 0) {
                c = 2;
            }
            if (pSys->field_0C == 1) {
                c = 1;
            }
            if (pSys->field_0C == 2) {
                c = 0;
            }
        } else {
            if (pSys->field_0C == 0) {
                c = 0;
            }
            if (pSys->field_0C == 1) {
                c = 1;
            }
            if (pSys->field_0C == 2) {
                c = 2;
            }
        }
    }

    fn_80211B60(pObj, pArg, a, b, c, 0);
}

