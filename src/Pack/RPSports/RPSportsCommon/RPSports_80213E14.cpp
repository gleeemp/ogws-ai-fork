#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CECD4.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801F7AC8(void* pObj);
extern "C" s32 fn_801F841C(void* pObj);
extern "C" u16 fn_801F8118(void* pObj);
extern "C" f32 fn_801F8360(void* pObj, s32 arg);
extern "C" u16 fn_801F7AB8(void* pObj);
extern "C" u16 fn_801F7E54(void* pObj);
extern "C" s8 fn_801F7AB0(void* pObj, s32 arg);
extern "C" s8 fn_801F7DE4(void* pObj, s32 arg);
extern "C" u8 fn_801F7DA8(void* pObj);
extern "C" s32 fn_801F7D80(void* pObj, s32 arg);

// Declarations of data defined in other units
extern "C" const f32 lbl_804C2330;

// Declarations of data defined in this unit
extern "C" IRPSysHostIOSocket* lbl_804BF760;

// fabricated: the append the blocks below share, inlined at every site
static inline void Append80213E14Entry(s32* pRing, s16 val8, s16 valA, s32 valC, s32 val10,
                                       s32 val14) {
    u8* pEntry = (u8*)pRing + ((*pRing) * 16);
    *(s16*)(pEntry + 0x8) = val8;
    pEntry = (u8*)pRing + ((*pRing) * 16);
    *(s16*)(pEntry + 0xA) = valA;
    pEntry = (u8*)pRing + ((*pRing) * 16);
    *(s32*)(pEntry + 0xC) = valC;
    pEntry = (u8*)pRing + ((*pRing) * 16);
    *(s32*)(pEntry + 0x10) = val10;
    pEntry = (u8*)pRing + ((*pRing) * 16);
    *(s32*)(pEntry + 0x14) = val14;
    (*pRing)++;
}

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

// TODO(fork): 96.37% registers: callee-saved band is one register higher than retail
// (r27-r31 for the parameters where retail uses r26-r30), so val and other need r25 and r26
/**
 * @brief Appends entries to the ring based on the object's state
 */
extern "C" void fn_80213E14(void*, s32* pRing, void* pObj, s32 mode, void* pArg,
                            s32 flag) {
    if (((fn_801F7AC8(pObj) == 0 && fn_801F841C(pObj) != 0) || flag != 0)) {
        Append80213E14Entry(pRing, 0, 0, 0xA, 0xA, 0xA);
    }
    if (((fn_801F7AC8(pObj) != 0 && fn_801F841C(pObj) == 0) || flag != 0)) {
        Append80213E14Entry(pRing, 0, 0, 0xB, 0xB, 0xB);
    }
    if ((((fn_801F8118(pObj) > 1 && fn_801F8360(pObj, 0) >= lbl_804C2330) || flag != 0) &&
         mode == 2)) {
        u32 limit = fn_801F7E54(pObj);
        if (fn_801F7AB8(pObj) < limit || flag != 0) {
            Append80213E14Entry(pRing, 0, 0, 0xC, 0xC, 0xC);
        }
    }
    {
        s32 val = *(s32*)((u8*)pArg + 0xAC);
        if ((((fn_801F7AB0(pObj, val) != 0x63 && fn_801F8360(pObj, 0) >= lbl_804C2330) ||
              flag != 0) &&
             mode == 3)) {
            s32 other = fn_801F7DE4(pObj, val);
            if (fn_801F7AB0(pObj, val) > other || flag != 0) {
                Append80213E14Entry(pRing, 0, 0, 0xC, 0xC, 0xC);
            }
        }
    }
    if ((mode == 0 || mode == 1 || mode == 4) &&
        (flag != 0 || *(u8*)((u8*)pObj + 0x39) != 0)) {
        Append80213E14Entry(pRing, 0, 0, 0xD, 0xD, 0xD);
    }
    if (mode == 2 && (*(u8*)((u8*)pObj + 0x3A) != 0 || flag != 0)) {
        Append80213E14Entry(pRing, 0, 0, 0xE, -1, 0xE);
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
                Append80213E14Entry(pRing, (s16)i, (s16)start, 0xE, -1, 0xE);
                start++;
            }
        }
    }
}
