#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysNWC24Manager.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPKernel/RPSysSystem.h>
#include <Pack/RPKernel/RPSysTagProcessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F72D4.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>

#include <MSL/internal/wstring.h>
#include <revolution/OS.h>
#include <stdlib.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" {
void fn_80212160(Unk80213E14Socket* pObj, wchar_t* pBuffer, u32 maxLen,
                 u16 date16, u32 date32);
void fn_80212290(Unk80213E14Socket* pObj, u32 msgId, u32 value,
                 wchar_t* pBuffer, u32 bufferSize, void* pCtx);
OSCalendarTime fn_802095E0(u16 date);
void fn_801CEBF0(RPSysNWC24Manager* pMgr, const wchar_t* pAltName,
                 const wchar_t* pMsg, u16 date, const RPSysAvatar* pAvatar,
                 s32 game, int argc, ...);

RPSysKokeshiIcon* fn_801F84B8(Unk801F8268* pObj);
bool fn_801F841C(Unk801F8268* pObj);
f32 fn_801F8360(Unk801F8268* pObj, s32 count);
u16 fn_801F8118(void* pObj);
u16 fn_801F8010(void* pObj);
u16 fn_801F8218(void* pObj);
u16 fn_801F8244(void* pObj);
u16 fn_801F7AB8(void* pObj);
s8 fn_801F7AB0(void* pObj, s32 course);
s8 fn_801F7DE4(void* pObj, s32 course);
u8 fn_801F7E1C(void* pObj);
u16 fn_801F7E54(void* pObj);
void fn_801F7AC0(Unk801F7308Record* pOut, void* pObj);
void fn_801F7D58(Unk801F7308Record* pOut, void* pObj);
struct Unk801F8750Entry;
Unk801F8750Entry* fn_801F8E0C(void* pObj, s32 arg);
Unk801F8750Entry* fn_801F8E7C(void* pObj, s32 arg);
Unk801F8750Entry* fn_801F8EEC(void* pObj, s32 arg);
const wchar_t* fn_801F8D70(Unk801F8750Entry* pEntry);
void fn_802068A4(Unk801F7308Record* pRecord, s32 a, wchar_t* pBuffer,
                 u32 maxLen, s32 b);
s32 fn_80206A20(Unk801F7308Record* pRecord, s32 a);
void fn_80206A30(Unk801F7308Record* pRecord, s32 a);
}

// Declarations of data defined in other units
extern "C" Unk80201A48Mgr* lbl_804BF730;

// fabricated: the context fn_802131C8 fills and fn_80212290 reads
struct Unk80212290Ctx {
    Unk801F8268* mpPlayer;    // at 0x0
    s32 mSubState;           // at 0x4
    s32 mSport;              // at 0x8
    RPSysKokeshiIcon* mpIcon; // at 0xC
    const void* mpUnk10;           // at 0x10
    wchar_t* mpDate;         // at 0x14
    const Unk80201A48Mode* mpMode; // at 0x18
    s16 mUnk1C;              // at 0x1C
    s16 mUnk1E;              // at 0x1E
};

// fabricated: the record read through ctx->mpUnk10
struct Unk80212290Data {
    s32 mUnk00; // at 0x0
    s32 mUnk04; // at 0x4
    u16 mUnk08; // at 0x8
    u16 mUnk0A; // at 0xA
    s32 mUnk0C; // at 0xC
};

// fabricated: the event record fn_802131C8 receives; only the fields it reads
// are named
struct Unk802131C8Arg {
    u8 unk00[0xA];   // at 0x0
    u16 mUnk0A;      // at 0xA
    u8 unk0C[0x4];   // at 0xC
    void* mpUnk10;   // at 0x10
};

// TODO(fork): 99.56% scheduling, two regions left: the game flag lands in
// r9 where retail keeps it in r8, so the final select emits a register move
// retail does not have, and at the four newline appends that open a taken
// branch retail takes the literal's address before the text buffer's
/**
 * @brief Builds the mail text for one ring of events and commits it
 *
 * @param pSocket Socket whose ring is read
 * @param pRing Ring: count, work value, then the entries
 * @param pPlayer Player entry, or NULL
 * @param sport Sport index
 * @param unused Unused
 * @param playerIndex Player index
 * @param pMode Mode object, or NULL
 * @param pArg Event record, or NULL
 */
extern "C" void fn_802131C8(Unk80213E14Socket* pSocket, s32* pRing,
                            Unk801F8268* pPlayer, s32 sport, s32 /* unused */,
                            s32 playerIndex,
                            const Unk80201A48Mode* pMode,
                            const void* pArg) {
    const Unk802131C8Arg* pRecord = (const Unk802131C8Arg*)pArg;
    Unk80213E14Entry* pEntry;
    s32 sport10;
    s32 value2;
    s32 value1;
    s32 work = pRing[1];
    s32 subState = 0;
    u16 date16;


    if (pMode != NULL) {
        s32 state = pMode->mUnkAC;
        if (state == 0) {
            subState = 3;
        }
        if (state == 1) {
            subState = 0;
        }
        if (state == 2) {
            subState = 1;
        }
        if (state == 3) {
            subState = 2;
        }
    }

    RPSysSystem* pSystem = RPSysSystem::instance();
    date16 = pSystem->getCalendarTime16();
    u32 date32 = pSystem->getCalendarTime32();

    wchar_t date[0x80];
    fn_80212160(pSocket, date, 0x80, date16, date32);

    if (pArg != NULL) {
        date16 = pRecord->mUnk0A;
    }

    Unk80212290Ctx ctx;
    ctx.mpPlayer = pPlayer;
    ctx.mSubState = subState;
    ctx.mSport = sport;
    ctx.mpIcon = pPlayer != NULL ? fn_801F84B8(pPlayer)
                                : (RPSysKokeshiIcon*)pRecord->mpUnk10;
    ctx.mpUnk10 = pArg;
    ctx.mpDate = date;
    ctx.mpMode = pMode;

    // TODO(fork): the field at 0xC of the icon is checked but not named yet
    if (*(s32*)((u8*)ctx.mpIcon + 0xC) != 0) {
        return;
    }

    pEntry = (Unk80213E14Entry*)(pRing + 2);
    sport10 = sport * 10;
    value1 = playerIndex + sport10;
    value2 = work + playerIndex * 4 + sport * 0x14;

    for (s32 i = 0; i < pRing[0]; pEntry++, i++) {
        wchar_t text[0x1000];
        wchar_t msg[0x80];
        wchar_t tmp[0x400];
        memset(text, 0, sizeof(text));
        memset(msg, 0, sizeof(msg));
        memset(tmp, 0, sizeof(tmp));

        ctx.mUnk1C = pEntry->mUnk00;
        ctx.mUnk1E = pEntry->mUnk02;

        u32 id0 = pEntry->mUnk04 + 0x1FA4;
        s32 value = 0;
        if (id0 == 0x1FB9) {
            value = work;
        }
        if (id0 == 0x1FB2) {
            value = sport10;
        }
        fn_80212290(pSocket, id0, value, msg, 0x80, &ctx);

        if (pEntry->mUnk04 != 0x1E) {
            fn_80212290(pSocket, 0x22C4, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, L"\n");
        }

        if (pEntry->mUnk08 != -1) {
            u32 id = pEntry->mUnk08 + 0x2008;
            s32 value3 = 0;
            if ((id - 0x2012) <= 3) {
                value3 = sport10;
            }
            if (id == 0x201D) {
                value3 = value2;
            }
            if (id == 0x201C) {
                value3 = value1;
            }
            fn_80212290(pSocket, id, value3, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, L"\n");
        }

        if (pEntry->mUnk04 != 0x1E) {
            fn_80212290(pSocket, 0x22C5, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            for (s32 j = 0; j < 2; j++) {
                wcscat(text, L"\n");
            }
        }

        u32 id = pEntry->mUnk0C + 0x206C;
        s32 value4 = 0;
        if (id == 0x2076 || id == 0x2077 || id == 0x2079) {
            value4 = sport10;
        }
        if (id == 0x2080) {
            value4 = value1;
        }
        if (id == 0x2081) {
            value4 = value2;
        }
        if (id == 0x207A) {
            if (sport == 2) {
                value4 = 0x32;
            } else {
                value4 = pEntry->mUnk00 + 0x1E;
            }
        }
        if (id == 0x2078) {
            value4 = 0x14;
            if (sport != 2) {
                value4 = subState + 0x1E;
            }
        }

        if (pEntry->mUnk0C >= 0x2A && pEntry->mUnk0C <= 0x2E) {
            fn_80212290(pSocket, 0x2094, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            for (s32 j = 0; j < 2; j++) {
                wcscat(text, L"\n");
            }
            fn_80212290(pSocket, 0x2095, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, L"\n");
            if (pEntry->mUnk0C != 0x2E) {
                wcscat(text, L"\n");
                fn_80212290(pSocket, 0x2096, pEntry->mUnk0C - 0x2A, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
        } else {
            fn_80212290(pSocket, id, value4, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, L"\n");

            if (pEntry->mUnk0C == 0xC) {
                wcscat(text, L"\n");
                fn_80212290(pSocket, 0x207F, 0, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
            if (pEntry->mUnk0C == 0x14) {
                wcscat(text, L"\n");
                value4 = 0;
                if (sport == 1 && playerIndex == 0) {
                    value4 = 1;
                }
                if (sport == 3 && playerIndex == 1) {
                    value4 = 2;
                }
                fn_80212290(pSocket, 0x2089, value4, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
        }

        if (pEntry->mUnk04 != 0 && pEntry->mUnk04 != 0x16 && pEntry->mUnk04 != 0x17) {
            wcscat(text, L"\n");

            u32 id = pEntry->mUnk04 + 0x2134;
            s32 value5 = 0;
            if ((id - 0x213E) <= 3) {
                value5 = sport10;
            }
            if (id == 0x2142) {
                value5 = sport == 2;
            }
            fn_80212290(pSocket, id, value5, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, L"\n");

            if ((id - 0x213E) <= 2) {
                fn_80212290(pSocket, id, value5 + 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, value5 + 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, value5 + 7, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
            if (id == 0x2141) {
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 7, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
            if (id == 0x2148) {
                fn_80212290(pSocket, id, work + 1, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
            if (id == 0x2149) {
                value5 = 1;
                if (sport == 1 && playerIndex == 0) {
                    value5 = 2;
                }
                if (sport == 3 && playerIndex == 1) {
                    value5 = 3;
                }
                fn_80212290(pSocket, id, value5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
            if (id == 0x2152) {
                fn_80212290(pSocket, id, 1, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 2, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
                fn_80212290(pSocket, id, 3, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                for (s32 j = 0; j < 2; j++) {
                    wcscat(text, L"\n");
                }
                fn_80212290(pSocket, id, 4, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, L"\n");
            }
        }

        s32 ids[3] = {0x16, 0x17, 0xE};
        s32 game = 0;
        for (s32 j = 0; j < 3; j++) {
            if (pEntry->mUnk04 == ids[j]) {
                game = 1;
            }
        }
        fn_801CEBF0(pSocket->mpNwc24Mgr, msg, text, date16, ctx.mpIcon,
                    pSocket->mUnk0C != 0 ? 2 : game, 0);
    }
}


/**
 * @brief Writes a date and its weekday
 */
static inline void AppendDate(Unk80213E14Socket* pObj, wchar_t* pBuffer,
                              u16 date) {
    wchar_t buf[0x80];

    pBuffer[0] = 0;
    OSCalendarTime display = fn_802095E0(date);
    display.month++;

    RPSysStringUtility::GetStringHalfSizeDate(display.year, display.month,
                                              display.mday, buf, 0x80, 4);
    wcscat(pBuffer, buf);
    wcscat(pBuffer, L" ");
    wcscat(pBuffer,
           ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x698D, display.wday));
}

/**
 * @brief Builds the date and time line of one event
 *
 * @param pObj Socket holding the message resource
 * @param pBuffer Output buffer
 * @param maxLen Buffer length in wide characters
 * @param date16 Date as a 16-bit calendar time
 * @param date32 Date as a 32-bit calendar time
 */
extern "C" void fn_80212160(Unk80213E14Socket* pObj, wchar_t* pBuffer,
                            u32 /* maxLen */, u16 date16, u32 date32) {
    wchar_t buf[0x80];

    pBuffer[0] = 0;
    RPSysSystem* pSystem = RPSysSystem::instance();
    OSCalendarTime display = fn_802095E0(date16);
    display.month++;

    RPSysStringUtility::GetStringHalfSizeDate(display.year, display.month,
                                              display.mday, buf, 0x80, 4);
    wcscat(pBuffer, buf);
    wcscat(pBuffer, L" ");
    wcscat(pBuffer,
           ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x698D, display.wday));
    wcscat(pBuffer, L" ");

    RPTime32 time32 = date32;
    u32 year, mon, mday, hour, min;
    pSystem->getCalendarTime(&time32, year, mon, mday, hour, min);
    RPSysStringUtility::GetStringHalfSizeTime(hour, min, buf, 0x80);
    wcscat(pBuffer, buf);
}

/**
 * @brief Formats the text of one message id into a buffer
 *
 * @param pObj Socket holding the message resource
 * @param msgId Message id
 * @param value Message variant
 * @param pBuffer Output buffer
 * @param bufferSize Buffer length in wide characters
 * @param pCtx Formatting context
 */
extern "C" void fn_80212290(Unk80213E14Socket* pObj, u32 msgId, u32 value,
                            wchar_t* pBuffer, u32 bufferSize, void* pCtxArg) {
    u32 ids1[6] = {0x206C, 0x2076, 0x2077, 0x2094, 0x208A, 0x208B};
    u32 ids2[4] = {0x2078, 0x2080, 0x2081, 0x207A};
    wchar_t text[0x80];
    wchar_t bufs[8][0x80];

    Unk80212290Ctx* pCtx = (Unk80212290Ctx*)pCtxArg;
    Unk801F8268* pPlayer = pCtx->mpPlayer;
    s32 sport = pCtx->mSport;
    RPSysKokeshiIcon* pIcon = pCtx->mpIcon;
    Unk80212290Data* pData = (Unk80212290Data*)pCtx->mpUnk10;
    const Unk80201A48Mode* pMode = pCtx->mpMode;

    const wchar_t* pMsg = ((RPSysMessage*)pObj->mpUnk08)->GetMsg(msgId, value);
    RPSysTagProcessor* pTagProcessor = RPSysTagProcessor::instance();

    if (msgId == 0x22C5) {
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, pCtx->mpDate);
        return;
    }

    for (s32 i = 0; i < 6; i++) {
        if (msgId == ids1[i]) {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 2,
                pIcon->GetAdditionalInfo()->name,
                ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22C6, 0));
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (msgId == ids2[i]) {
            if (fn_801F841C(pPlayer)) {
                pTagProcessor->PreProcessEx(
                    pMsg, pBuffer, bufferSize, NULL, 2,
                    pIcon->GetAdditionalInfo()->name,
                    ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22C7, 0));
            } else {
                pTagProcessor->PreProcessEx(
                    pMsg, pBuffer, bufferSize, NULL, 2,
                    pIcon->GetAdditionalInfo()->name,
                    ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22C6, 0));
            }
            return;
        }
    }

    if (msgId == 0x2079) {
        const wchar_t* pText;
        if (sport == 0) {
            pText = fn_801F8D70(
                fn_801F8EEC(lbl_804BF730->mpUnk90, 0));
        }
        if (sport == 1) {
            pText = fn_801F8D70(
                fn_801F8E7C(lbl_804BF730->mpUnk90, 0));
        }
        if (sport == 4) {
            pText = fn_801F8D70(
                fn_801F8E0C(lbl_804BF730->mpUnk90, 0));
        }
        if (fn_801F841C(pPlayer)) {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 3,
                pIcon->GetAdditionalInfo()->name,
                ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22C7, 0), pText);
        } else {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 3,
                pIcon->GetAdditionalInfo()->name,
                ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22C6, 0), pText);
        }
        return;
    }

    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 5) {
        RPSysStringUtility::GetStringHalfSizeNumber(
            (s32)fn_801F8360(pPlayer, 0), text, 0x80, false);
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, text);
        return;
    }
    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 6) {
        AppendDate(pObj, text, fn_801F8244(pPlayer));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, text);
        return;
    }
    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 7) {
        if (sport == 0) {
            s32 count = (u16)fn_801F8118(pPlayer);
            RPSysStringUtility::GetStringHalfSizeNumber(count, bufs[0], 0x80,
                                                        false);
            wcscpy(bufs[1],
                   ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CF, 1 - RPSysStringUtility::IsSingular(
                                                count)));
        } else if (sport == 3) {
            s32 count = (u16)fn_801F8118(pPlayer);
            RPSysStringUtility::GetStringHalfSizeNumber(count, bufs[0], 0x80,
                                                        false);
            wcscpy(bufs[1],
                   ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D0, 1 - RPSysStringUtility::IsSingular(
                                                count)));
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F8118(pPlayer), bufs[0], 0x80, false);
            wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CE, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    if (msgId == 0x207F) {
        if (sport == 2) {
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7AB8(pPlayer),
                                                        bufs[0], 0x80, false);
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7E54(pPlayer),
                                                        bufs[1], 0x80, false);
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7AB0(pPlayer, pMode->mUnkAC), bufs[0], 0x80, true);
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7DE4(pPlayer, pMode->mUnkAC), bufs[1], 0x80, true);
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    if (msgId == 0x2142) {
        if (sport == 2) {
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7E1C(pPlayer),
                                                        bufs[0], 0x80, false);
            wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CE, 0));
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(pCtx->mUnk1E, bufs[0],
                                                        0x80, false);
            wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CE, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    if ((u32)(msgId - 0x2148) <= 1 && value % 10 == 5) {
        AppendDate(pObj, text, fn_801F8218(pPlayer));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, text);
        return;
    }
    if ((u32)(msgId - 0x2148) <= 1 && value % 10 == 6) {
        RPSysStringUtility::GetStringHalfSizeNumber(fn_801F8010(pPlayer), bufs[0],
                                                    0x80, false);
        wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CE, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    if (msgId == 0x2089) {
        Unk801F7308Record record1;
        Unk801F7308Record record2;

        fn_801F7D58(&record1, pPlayer);
        fn_801F7AC0(&record2, pPlayer);

        bool isFirst = false;
        bool isSecond = false;
        if (value == 1) {
            isFirst = true;
        }
        if (value == 2) {
            isSecond = true;
        }
        if (isFirst) {
            s32 count1 = fn_80206A20(&record2, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count1, bufs[0], 0x80,
                                                        false);
            wcscpy(bufs[1],
                   ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                count1)));
            fn_802068A4(&record2, 1, bufs[2], 0x80, 1);
            wcscpy(bufs[3], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D2, 0));

            s32 count2 = fn_80206A20(&record1, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count2, bufs[4], 0x80,
                                                        false);
            wcscpy(bufs[5],
                   ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                count2)));
            fn_802068A4(&record1, 1, bufs[6], 0x80, 1);
            wcscpy(bufs[7], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D2, 0));

            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 8,
                                        bufs[0], bufs[1], bufs[2], bufs[3], bufs[4],
                                        bufs[5], bufs[6], bufs[7]);
        } else if (isSecond) {
            fn_802068A4(&record2, 0, bufs[0], 0x80, 1);
            fn_802068A4(&record1, 0, bufs[1], 0x80, 1);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2,
                                        bufs[0], bufs[1]);
        } else {
            s32 count1 = fn_80206A20(&record2, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count1, bufs[0], 0x80,
                                                        false);
            s32 count2 = fn_80206A20(&record1, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count2, bufs[1], 0x80,
                                                        false);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2,
                                        bufs[0], bufs[1]);
        }
        fn_80206A30(&record2, -1);
        fn_80206A30(&record1, -1);
        return;
    }

    if (msgId == 0x2149 && (u32)(value - 1) <= 2) {
        Unk801F7308Record record;

        fn_801F7D58(&record, pPlayer);

        bool isSecond = false;
        bool isThird = false;
        if (value == 2) {
            isSecond = true;
        }
        if (value == 3) {
            isThird = true;
        }
        if (isSecond) {
            s32 count = fn_80206A20(&record, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count, bufs[0], 0x80,
                                                        false);
            wcscpy(bufs[1],
                   ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                count)));
            fn_802068A4(&record, 1, bufs[2], 0x80, 1);
            wcscpy(bufs[3], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D2, 0));
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 4,
                                        bufs[0], bufs[1], bufs[2], bufs[3]);
        } else if (isThird) {
            fn_802068A4(&record, 0, bufs[0], 0x80, 1);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1,
                                        bufs[0]);
        } else {
            s32 count = fn_80206A20(&record, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count, bufs[0], 0x80,
                                                        false);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1,
                                        bufs[0]);
        }
        fn_80206A30(&record, -1);
        return;
    }

    if (msgId == 0x2095) {
        RPSysStringUtility::GetStringHalfSizeNumber(pData->mUnk00, bufs[0], 0x80,
                                                    false);
        wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D3, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }
    if (msgId == 0x2096) {
        s32 diff = abs(pData->mUnk00 - pData->mUnk04);
        RPSysStringUtility::GetStringHalfSizeNumber(diff, bufs[0], 0x80, false);
        if (RPSysStringUtility::IsSingular(diff)) {
            wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D4, 1));
        } else {
            wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22D4, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    if (msgId == 0x2152 && (u32)(value - 1) <= 1) {
        u16 date = value == 1 ? pData->mUnk0A : pData->mUnk08;
        AppendDate(pObj, text, date);
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, text);
        return;
    }
    if (msgId == 0x2152 && value == 3) {
        RPSysStringUtility::GetStringHalfSizeNumber(pData->mUnk0C, bufs[0], 0x80,
                                                    false);
        wcscpy(bufs[1], ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x22CE, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, bufs[0],
                                    bufs[1]);
        return;
    }

    pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 0);
}

struct Unk80213B60Entry {
    u16 mA;  // at 0x0
    u16 mB;  // at 0x2
    u32 mC;  // at 0x4
    u32 mD;  // at 0x8
    u32 mE;  // at 0xC
};

struct Unk80213B60List {
    u32 mCount;                  // at 0x0
    s32 m4;                      // at 0x4
    Unk80213B60Entry mEntries[]; // at 0x8
};

struct Unk80213B60Obj {
    u8 pad_00[0x28];
    u8 m28; // at 0x28
    u8 m29; // at 0x29
    u8 pad_2A[0x37 - 0x2A];
    u8 m37; // at 0x37
    u8 m38; // at 0x38
};

extern "C" u8 fn_801F7FE4(Unk80213B60Obj* p);

// 0x80213B60
extern "C" void fn_80213B60(u32, Unk80213B60List* pList, Unk80213B60Obj* pObj, u32, u32, s32 flag) {
    pList->m4 = 4 - fn_801F7FE4(pObj);

    if (flag != 0) {
        if (fn_801F7FE4(pObj) == 0) {
            pList->m4 = 0;
        }
    }

    if (pObj->m28 != 0 || flag != 0) {
        if (fn_801F7FE4(pObj) >= 2 || flag != 0) {
            pList->mEntries[pList->mCount].mA = 0;
            pList->mEntries[pList->mCount].mB = 0;
            pList->mEntries[pList->mCount].mC = 0x15;
            pList->mEntries[pList->mCount].mD = 0x15;
            pList->mEntries[pList->mCount].mE = 0x15;
            pList->mCount++;
        }
    }

    if (flag != 0 || (pObj->m37 != 0 && pObj->m38 == 0)) {
        pList->mEntries[pList->mCount].mA = 0;
        pList->mEntries[pList->mCount].mB = 0;
        pList->mEntries[pList->mCount].mC = 0x16;
        pList->mEntries[pList->mCount].mD = -1;
        pList->mEntries[pList->mCount].mE = 0x1E;
        pList->mCount++;
    }

    if (flag != 0 || pObj->m38 != 0) {
        pList->mEntries[pList->mCount].mA = 0;
        pList->mEntries[pList->mCount].mB = 0;
        pList->mEntries[pList->mCount].mC = 0x17;
        pList->mEntries[pList->mCount].mD = -1;
        pList->mEntries[pList->mCount].mE = 0x1F;
        pList->mCount++;
    }

    if ((pObj->m29 != 0 && fn_801F7FE4(pObj) >= 3 &&
         fn_801F8010(pObj) > 1) ||
        flag != 0) {
        pList->mEntries[pList->mCount].mA = 0;
        pList->mEntries[pList->mCount].mB = 0;
        pList->mEntries[pList->mCount].mC = 0x14;
        pList->mEntries[pList->mCount].mD = 0x14;
        pList->mEntries[pList->mCount].mE = 0x14;
        pList->mCount++;
    }
}

