#include <Pack/types_pack.h>

#include <egg/core/eggController.h>

// Extern Functions
extern "C" void fn_803474F4(void* pObj);
extern "C" void* fn_801F93C4(void* pLayout, int index);
extern "C" void* fn_801F9390(void* pLayout, int index);
extern "C" void fn_801F8360(void* pPane, int value);
extern "C" bool fn_801F841C(void);

// Extern Data
extern "C" void* lbl_804BF740;
extern void* spActiveController__19RPSysCoreController;

// Extern Constants
extern "C" const f32 lbl_804C65CC;
extern "C" const f32 lbl_804C65D0;
extern "C" const f32 lbl_804C65EC;
extern "C" const f32 lbl_804C65F0;
extern "C" const f32 lbl_804C65F4;
extern "C" const f32 lbl_804C65F8;
extern "C" const f32 lbl_804C65FC;
extern "C" const f32 lbl_804C6600;
extern "C" const f32 lbl_804C6604;
extern "C" const f32 lbl_804C6608;
extern "C" const f32 lbl_804C660C;

// Extern Data (defined in this unit)
extern "C" f32 lbl_804BD270[12];

/**
 * @brief Unnamed controller pad wrapper
 */
struct BowPad {
    s32 mId;          // at 0x0
    s32 mIndex;       // at 0x4
    u8 mEnabled;      // at 0x8
    u8 mLatch;        // at 0x9
    u8 pad_0xA[0x2];   // at 0xA
    s32 mField_0xC[4]; // at 0xC
};

/**
 * @brief Initializes the global float table
 */
extern "C" void fn_80347574(void) {
    lbl_804BD270[0] = lbl_804C65EC;
    lbl_804BD270[1] = lbl_804C65D0;
    lbl_804BD270[2] = lbl_804C65F0;
    lbl_804BD270[3] = lbl_804C65F4;
    lbl_804BD270[4] = lbl_804C65F8;
    lbl_804BD270[5] = lbl_804C65FC;
    lbl_804BD270[6] = lbl_804C6600;
    lbl_804BD270[7] = lbl_804C65CC;
    lbl_804BD270[8] = lbl_804C6604;
    lbl_804BD270[9] = lbl_804C6608;
    lbl_804BD270[10] = lbl_804C65CC;
    lbl_804BD270[11] = lbl_804C660C;
}

/**
 * @brief Destructor thunk
 */
extern "C" void fn_803475DC(BowPad* pPad) {
    fn_803474F4((u8*)pPad - 0x4);
}

/**
 * @brief Starts a power frame rumble on the pad's controller
 */
extern "C" void fn_803475E4(BowPad* pPad, int frame, f32 power) {
    EGG::CoreControllerMgr::instance()
        ->getNthController(pPad->mIndex)
        ->startPowerFrameRumble(power, frame, false);
}

/**
 * @brief Reads the acceleration of the pad's controller
 */
extern "C" void fn_80347638(nw4r::math::VEC3* pOut, BowPad* pPad, int index) {
    f32 y, z;

    z = EGG::CoreControllerMgr::instance()
            ->getNthController(pPad->mIndex)
            ->getCoreStatus(index)
            ->acc.z;
    y = EGG::CoreControllerMgr::instance()
            ->getNthController(pPad->mIndex)
            ->getCoreStatus(index)
            ->acc.y;

    pOut->x = EGG::CoreControllerMgr::instance()
                  ->getNthController(pPad->mIndex)
                  ->getCoreStatus(index)
                  ->acc.x;
    pOut->y = y;
    pOut->z = z;
}

/**
 * @brief Returns the controller's read length
 */
extern "C" s32 fn_803476EC(BowPad* pPad) {
    s32 index = pPad->mIndex;
    return EGG::CoreControllerMgr::instance()
        ->getNthController(index)
        ->getReadLength();
}

/**
 * @brief Sets the controller's acceleration parameters
 */
extern "C" void fn_8034771C(BowPad* pPad, f32 playRadius, f32 sensitivity) {
    EGG::CoreControllerMgr::instance()
        ->getNthController(pPad->mIndex)
        ->setAccParam(playRadius, sensitivity);
}

/**
 * @brief Tests the controller's right button
 */
extern "C" s32 fn_80347778(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->hold >>
            1) &
           1;
}

/**
 * @brief Tests the controller's left button
 */
extern "C" s32 fn_803477C0(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return EGG::CoreControllerMgr::instance()
               ->getNthController(pPad->mIndex)
               ->getCoreStatus()
               ->hold &
           1;
}

/**
 * @brief Tests the controller's down button
 */
extern "C" s32 fn_80347808(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->hold >>
            2) &
           1;
}

/**
 * @brief Tests the controller's up trigger
 */
extern "C" s32 fn_80347850(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->trig >>
            3) &
           1;
}

/**
 * @brief Tests the controller's up button
 */
extern "C" s32 fn_80347898(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->hold >>
            3) &
           1;
}

/**
 * @brief Tests the controller's 1 or 2 trigger
 */
extern "C" s32 fn_803478E0(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }

    bool result = true;
    if ((EGG::CoreControllerMgr::instance()
             ->getNthController(pPad->mIndex)
             ->getCoreStatus()
             ->trig &
         0x200) == 0 &&
        (EGG::CoreControllerMgr::instance()
             ->getNthController(pPad->mIndex)
             ->getCoreStatus()
             ->trig &
         0x100) == 0) {
        result = false;
    }

    return result;
}

/**
 * @brief Tests the controller's B trigger
 */
extern "C" s32 fn_80347960(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->trig >>
            10) &
           1;
}

/**
 * @brief Tests the controller's B button with a latch
 */
extern "C" s32 fn_803479A8(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }

    if (!pPad->mLatch) {
        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(pPad->mIndex)
                 ->getCoreStatus()
                 ->hold &
             0x400) == 0) {
            pPad->mLatch = 1;
        }
        return 0;
    }

    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->hold >>
            10) &
           1;
}

/**
 * @brief Clears the pad's latch
 */
extern "C" void fn_80347A2C(BowPad* pPad) {
    pPad->mLatch = 0;
}

/**
 * @brief Tests the controller's A trigger
 */
extern "C" s32 fn_80347A38(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->trig >>
            11) &
           1;
}

/**
 * @brief Sets the pad's pane
 */
extern "C" void fn_80347A80(BowPad* pPad) {
    void* pPane = fn_801F9390(lbl_804BF740, pPad->mId);
    fn_801F8360(pPane, 0);
}

/**
 * @brief Tests the active controller's A trigger
 */
extern "C" s32 fn_80347AB4(void) {
    return (((EGG::CoreController*)spActiveController__19RPSysCoreController)
                ->getCoreStatus()
                ->trig >>
            11) &
           1;
}

/**
 * @brief Tests the controller's A trigger
 */
extern "C" s32 fn_80347AC4(BowPad* pPad) {
    if (!pPad->mEnabled) {
        return 0;
    }
    return (EGG::CoreControllerMgr::instance()
                ->getNthController(pPad->mIndex)
                ->getCoreStatus()
                ->trig >>
            11) &
           1;
}

/**
 * @brief Converts the pad's index to a bit
 */
extern "C" u32 fn_80347B0C(BowPad* pPad) {
    if (pPad->mIndex == 0) {
        return 1;
    }
    if (pPad->mIndex == 1) {
        return 2;
    }
    if (pPad->mIndex == 2) {
        return 4;
    }
    return (pPad->mIndex == 3) ? 8 : 0;
}

/**
 * @brief Resolves the pad's controller index
 */
extern "C" void fn_80347B58(BowPad* pPad) {
    if (lbl_804BF740 != NULL) {
        pPad->mIndex = (s32)fn_801F93C4(lbl_804BF740, pPad->mId);
    } else {
        pPad->mIndex = pPad->mId;
    }
}

/**
 * @brief Updates the pad's pane states
 */
extern "C" void fn_80347BA8(BowPad* pPad) {
    for (int i = 0; i < 4; i++) {
        int index = (s32)fn_801F93C4(lbl_804BF740, i);
        pPad->mField_0xC[i] = i;

        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(index)
                 ->getCoreStatus()
                 ->hold &
             0x8) != 0) {
            pPad->mField_0xC[i] = 0;
        }
        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(index)
                 ->getCoreStatus()
                 ->hold &
             0x1) != 0) {
            pPad->mField_0xC[i] = 1;
        }
        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(index)
                 ->getCoreStatus()
                 ->hold &
             0x4) != 0) {
            pPad->mField_0xC[i] = 2;
        }
        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(index)
                 ->getCoreStatus()
                 ->hold &
             0x2) != 0) {
            pPad->mField_0xC[i] = 3;
        }

        fn_801F9390(lbl_804BF740, i);

        if (fn_801F841C()) {
            pPad->mField_0xC[i] += 4;
        }
    }
}

/**
 * @brief Constructor
 */
extern "C" void fn_80347C9C(BowPad* pPad, s32 id) {
    pPad->mId = id;
    pPad->mEnabled = 1;
    pPad->mLatch = 0;

    if (lbl_804BF740 != NULL) {
        pPad->mIndex = (s32)fn_801F93C4(lbl_804BF740, id);
    } else {
        pPad->mIndex = id;
    }
}

/**
 * @brief Clears the pad's id and index
 */
extern "C" void fn_80347CF8(BowPad* pPad) {
    pPad->mId = 0;
    pPad->mIndex = 0;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80347D08(void) {}
