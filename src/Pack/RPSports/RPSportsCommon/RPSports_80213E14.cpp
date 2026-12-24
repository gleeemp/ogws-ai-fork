#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CECD4.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801F7AC8(Unk801F8268* pObj);
extern "C" s32 fn_801F841C(Unk801F8268* pObj);
extern "C" u16 fn_801F8118(Unk801F8268* pObj);
extern "C" f32 fn_801F8360(Unk801F8268* pObj, s32 arg);
extern "C" u16 fn_801F7AB8(Unk801F8268* pObj);
extern "C" u16 fn_801F7E54(Unk801F8268* pObj);
extern "C" s8 fn_801F7AB0(Unk801F8268* pObj, s32 arg);
extern "C" s8 fn_801F7DE4(Unk801F8268* pObj, s32 arg);
extern "C" u8 fn_801F7DA8(Unk801F8268* pObj);
extern "C" s32 fn_801F7D80(Unk801F8268* pObj, s32 arg);

// Declarations of data defined in this unit
extern "C" IRPSysHostIOSocket* lbl_804BF760;

/**
 * @brief Creates the socket object of this unit
 */
extern "C" void fn_8021442C() {
    lbl_804BF760 = new Unk80213E14Socket();
}

/**
 * @brief Destroys the socket object of this unit
 */
extern "C" void fn_802143E8() {
    delete lbl_804BF760;
    lbl_804BF760 = NULL;
}

/**
 * @brief Destructor
 */
Unk80213E14Socket::~Unk80213E14Socket() {}

/**
 * @brief Attaches a WiiConnect24 manager to the socket object
 *
 * @param pSocket Socket object
 * @param pUnk Unknown object
 * @param pHeap Heap to allocate from
 */
extern "C" void fn_80214320(Unk80213E14Socket* pSocket, void* pUnk,
                            EGG::Heap* pHeap) {
    pSocket->mpNwc24Mgr = new (pHeap, 4) Unk801CECD4(pHeap);
    pSocket->mpUnk08 = pUnk;
    pSocket->mUnk0C = 0;
}

/**
 * @brief Empty function of the update of the socket object
 */
extern "C" void fn_8021431C() {}

/**
 * @brief Empty function of the socket object
 */
extern "C" void fn_80214318() {}

/**
 * @brief Appends entries to the ring based on the object's state
 */
extern "C" void fn_80213E14(void*, Unk80213E14List* pList, Unk801F8268* pObj,
                            s32 mode, Unk80201A48Mode* pArg, s32 flag) {
    if ((fn_801F7AC8(pObj) == 0 && fn_801F841C(pObj) != 0) || flag != 0) {
        pList->append(0, 0, 0xA, 0xA, 0xA);
    }
    if ((fn_801F7AC8(pObj) != 0 && fn_801F841C(pObj) == 0) || flag != 0) {
        pList->append(0, 0, 0xB, 0xB, 0xB);
    }
    if ((((fn_801F8118(pObj) > 1 && fn_801F8360(pObj, 0) >= 500.0f) || flag != 0) &&
         mode == 2)) {
        u32 limit = fn_801F7E54(pObj);
        if (fn_801F7AB8(pObj) < limit || flag != 0) {
            pList->append(0, 0, 0xC, 0xC, 0xC);
        }
    }
    {
        if ((((fn_801F7AB0(pObj, pArg->mUnkAC) != 0x63 && fn_801F8360(pObj, 0) >= 500.0f) ||
              flag != 0) &&
             mode == 3)) {
            // other first, so that the two locals take retail's registers
            s32 other;
            s32 val = pArg->mUnkAC;
            other = fn_801F7DE4(pObj, val);
            if (fn_801F7AB0(pObj, val) > other || flag != 0) {
                pList->append(0, 0, 0xC, 0xC, 0xC);
            }
        }
    }
    if ((mode == 0 || mode == 1 || mode == 4) &&
        (flag != 0 || pObj->mUnk39 != 0)) {
        pList->append(0, 0, 0xD, 0xD, 0xD);
    }
    if (mode == 2 && (pObj->mUnk3A != 0 || flag != 0)) {
        pList->append(0, 0, 0xE, -1, 0xE);
    }
    if (mode == 3) {
        s16 start = fn_801F7DA8(pObj);
        s32 count = 0;
        for (s32 i = 0; i < 9; i++) {
            if (fn_801F7D80(pObj, i + 1) != 0) {
                count++;
            }
        }
        if (count > 1) {
            start = start - (count - 1);
        }
        for (s32 i = 0; i < 9; i++) {
            if (fn_801F7D80(pObj, i + 1) != 0 || (i == 0 && flag != 0)) {
                pList->append((s16)i, start, 0xE, -1, 0xE);
                start++;
            }
        }
    }
}
