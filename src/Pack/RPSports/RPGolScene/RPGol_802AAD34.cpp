#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

#include <nw4r/math/math_arithmetic.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

extern "C" {
// Extern Functions
void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
void* fn_802AA714(void* pObj);
RPGolClubSide* fn_802A7A40(RPGolClubItem* pItem);

// Extern Data
extern RPGolClub* lbl_804BF900;
extern RPGolClub7E88* lbl_804BF908;
extern RPGolClub7E98* lbl_804BF910;
RPGolClub7EA8* lbl_804BF918;
extern RPGolWind8D0* lbl_804BF8D0;
extern RPGolWind948* lbl_804BF948;
extern u32 lbl_803C7E88[];
extern u32 lbl_803C7E98[];
}

extern "C" {
// Extern Functions (continued)
int vsnprintf(char* pDst, u32 size, const char* pFmt, std::va_list args);
}

//! Written when the object has no free message buffer left.
extern "C" const char lbl_8038E9A8[0x18] = "バッファが足りません";

// ---- retry: fn_802AA044 ----

extern "C" {
extern const char* lbl_804BE858;
extern const char* lbl_804BE85C;
extern const char* lbl_803C7E50[];
extern const char* lbl_803C7E60[];
void fn_802908E8(void* pObj, u16 model, const char* pName, int mode, u8 drawScene,
                 u32 viewNo, u32 arg7, u32 arg8, u32 unused);
void fn_802C7678(RPGolClub795C* pObj, const char* pSrc, s32 value,
                 RPGolClub7E70* pObj2, const char* pSrc2, s32 value2);
extern char lbl_8038E698[];
}

// ---- retry: fn_802AA380 ----
extern "C" {
void* fn_802B6058(void* pObj);
void* fn_802B5B64(void* pObj);
void* fn_802AFCE8(void* pObj);
void* fn_802B0120(void* pObj);
void fn_802A8170(RPGolClub* pClub);
extern char lbl_8038E698[];
}

/**
 * @brief Creates the singleton
 */
extern "C" void fn_802AAF44() {
    lbl_804BF918 = new RPGolClub7EA8();
}

/**
 * @brief Destroys the singleton if it exists
 */
extern "C" void fn_802AAF00() {
    delete lbl_804BF918;
    lbl_804BF918 = NULL;
}

/**
 * @brief Destroys the object and optionally frees it
 */
RPGolClub7EA8::~RPGolClub7EA8() {}

/**
 * @brief Formats and appends a string to the object's message queue
 *
 * @param pObj Object
 * @param pFmt Format string
 * @return Start of the written buffer, or the overflow message
 */
extern "C" char* fn_802AADEC(RPGolClub7EA8* pObj, const char* pFmt, ...) {
    if (pObj->m604 >= 0x20) {
        return (char*)lbl_8038E9A8;
    }

    std::va_list args;
    va_start(args, pFmt);
    vsnprintf(pObj->mBuffer[pObj->m604], 0x30, pFmt, args);
    va_end(args);

    return pObj->mBuffer[pObj->m604++];
}

/**
 * @brief Formats a string into one of the object's buffers
 *
 * @param pObj Object
 * @param index Buffer index
 * @param pFmt Format string
 * @return Start of the written buffer
 */
extern "C" char* fn_802AAD34(RPGolClub7EA8* pObj, int index, const char* pFmt, ...) {
    std::va_list args;
    va_start(args, pFmt);

    vsnprintf(pObj->unk608 + index * 0x30, 0x30, pFmt, args);

    va_end(args);
    return (char*)pObj + index * 0x30 + 0x608;
}
