#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysNWC24Manager.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPKernel/RPSysSystem.h>
#include <Pack/RPKernel/RPSysTagProcessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>

#include <MSL/internal/wstring.h>
#include <revolution/OS.h>
#include <stdlib.h>
#include <string.h>

struct Unk801F7308Record;

// Declarations of functions defined in other units
extern "C" {
void fn_80212160(Unk80213E14Socket* pObj, wchar_t* pBuffer, u32 maxLen,
                 u16 date16, u32 date32);
void fn_80212290(Unk80213E14Socket* pObj, u32 msgId, s32 value,
                 wchar_t* pBuffer, u32 bufferSize, void* pCtx);
void fn_802095E0(s32* pOut, u16 date);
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
void fn_801F8E0C(void* pObj, s32 arg);
void fn_801F8E7C(void* pObj, s32 arg);
void fn_801F8EEC(void* pObj, s32 arg);
const wchar_t* fn_801F8D70(void);
void fn_802068A4(Unk801F7308Record* pRecord, s32 a, wchar_t* pBuffer,
                 u32 maxLen, s32 b);
u16 fn_80206A20(Unk801F7308Record* pRecord, s32 a);
void fn_80206A30(Unk801F7308Record* pRecord, s32 a);
}

// Declarations of data defined in other units
extern "C" void* lbl_804BF730;

// Declarations of data defined in this unit
extern "C" const s32 lbl_8038B170[4] = {0x16, 0x17, 0x0E, 0};
extern "C" const s32 lbl_8038B180[6] = {0x206C, 0x2076, 0x2077,
                                       0x2094, 0x208A, 0x208B};
extern "C" const s32 lbl_8038B198[4] = {0x2078, 0x2080, 0x2081, 0x207A};
extern "C" const wchar_t lbl_804BDDC8[] = L" \n";

// fabricated: the context fn_802131C8 fills and fn_80212290 reads
struct Unk80212290Ctx {
    Unk801F8268* mpPlayer;    // at 0x0
    s32 mSubState;           // at 0x4
    s32 mSport;              // at 0x8
    RPSysKokeshiIcon* mpIcon; // at 0xC
    void* mpUnk10;           // at 0x10
    wchar_t* mpDate;         // at 0x14
    void* mpUnk18;           // at 0x18
    s16 mUnk1C;              // at 0x1C
    s16 mUnk1E;              // at 0x1E
};

// fabricated: the record read through ctx->mpUnk10
struct Unk80212290Data {
    s32 mUnk00; // at 0x0
    s32 mUnk04; // at 0x4
    s32 mUnk08; // at 0x8
    s16 mUnk0A; // at 0xA
    s32 mUnk0C; // at 0xC
};

// fabricated: the record fn_801F7D58/fn_801F7AC0 fill; its fields are private
// to RPSports_801F72D4.cpp
struct Unk801F7308Record {
    u8 unk[0x24];
};

// fabricated: the event record fn_802131C8 receives; only the fields it reads
// are named
struct Unk802131C8Arg {
    u8 unk00[0xA];   // at 0x0
    u16 mUnk0A;      // at 0xA
    u8 unk0C[0x10];  // at 0xC
    void* mpUnk10;   // at 0x10
};

// TODO(fork): 86.89% big: the message-building loop is ported; the register
// allocation and stack layout differ from retail (it saves r16-r31, this
// saves r14-r31).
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
                            s32 playerIndex, void* pMode, void* pArg) {
    Unk80213E14Entry* pEntry = (Unk80213E14Entry*)(pRing + 2);
    Unk802131C8Arg* pRecord = (Unk802131C8Arg*)pArg;
    s32 work = pRing[1];

    s32 subState = 0;
    if (pMode != NULL) {
        s32 state = *(s32*)((u8*)pMode + 0xAC);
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

    u16 date16 = RPSysSystem::instance()->getCalendarTime16();
    u32 date32 = RPSysSystem::instance()->getCalendarTime32();

    wchar_t msg[0x80];
    wchar_t date[0x80];
    wchar_t tmp[0x400];
    wchar_t text[0x1000];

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
    ctx.mpUnk18 = pMode;

    // TODO(fork): the field at 0xC of the icon is checked but not named yet
    if (*(s32*)((u8*)ctx.mpIcon + 0xC) != 0) {
        return;
    }

    s32 sport10 = sport * 10;
    s32 value1 = playerIndex + sport10;
    s32 value2 = sport * 0x14 + work + playerIndex * 4;

    for (s32 i = 0; i < pRing[0]; i++, pEntry++) {
        memset(text, 0, sizeof(text));
        memset(msg, 0, sizeof(msg));
        memset(tmp, 0, sizeof(tmp));

        ctx.mUnk1C = *(s16*)((u8*)pEntry + 0x0);
        ctx.mUnk1E = *(s16*)((u8*)pEntry + 0x2);

        s32 msgId = pEntry->mUnk04;
        s32 value = 0;
        if ((u32)(msgId + 0x1FA4) == 0x1FB9) {
            value = work;
        }
        if ((u32)(msgId + 0x1FA4) == 0x1FB2) {
            value = sport10;
        }
        fn_80212290(pSocket, msgId, value, msg, 0x80, &ctx);

        if (msgId != 0x1E) {
            fn_80212290(pSocket, 0x22C4, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, lbl_804BDDC8);
        }

        s32 msgId2 = pEntry->mUnk08;
        if (msgId2 != -1) {
            s32 value3 = 0;
            u32 id = msgId2 + 0x2008;
            if ((u32)(id - 0x2012) <= 3) {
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
            wcscat(text, lbl_804BDDC8);
        }

        if (msgId != 0x1E) {
            fn_80212290(pSocket, 0x22C5, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            for (s32 j = 0; j < 2; j++) {
                wcscat(text, lbl_804BDDC8);
            }
        }

        s32 msgId3 = pEntry->mUnk0C;
        s32 value4 = 0;
        u32 id = msgId3 + 0x206C;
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
                value4 = *(s16*)((u8*)pEntry + 0x0) + 0x1E;
            }
        }
        if (id == 0x2078) {
            value4 = 0x14;
            if (sport != 2) {
                value4 = subState + 0x1E;
            }
        }

        if (msgId3 >= 0x2A && msgId3 <= 0x2E) {
            fn_80212290(pSocket, 0x2094, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            for (s32 j = 0; j < 2; j++) {
                wcscat(text, lbl_804BDDC8);
            }
            fn_80212290(pSocket, 0x2095, 0, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, lbl_804BDDC8);
            if (msgId3 != 0x2E) {
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, 0x2096, msgId3 - 0x2A, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
        } else {
            fn_80212290(pSocket, id, value4, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, lbl_804BDDC8);

            if (msgId3 == 0xC) {
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, 0x207F, 0, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
            if (msgId3 == 0x14) {
                wcscat(text, lbl_804BDDC8);
                value4 = 0;
                if (sport == 1 && playerIndex == 0) {
                    value4 = 1;
                }
                if (sport == 3 && playerIndex == 1) {
                    value4 = 2;
                }
                fn_80212290(pSocket, 0x2089, value4, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
        }

        if (msgId != 0 && msgId != 0x16 && msgId != 0x17) {
            wcscat(text, lbl_804BDDC8);

            s32 id = msgId + 0x2134;
            s32 value5 = 0;
            if ((u32)(id - 0x213E) <= 3) {
                value5 = sport10;
            }
            if (id == 0x2142) {
                value5 = sport == 2;
            }
            fn_80212290(pSocket, id, value5, tmp, 0x400, &ctx);
            wcscat(text, tmp);
            wcscat(text, lbl_804BDDC8);

            if ((u32)(id - 0x213E) <= 2) {
                fn_80212290(pSocket, id, value5 + 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, value5 + 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, value5 + 7, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
            if (id == 0x2141) {
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
            if (id == 0x2148) {
                fn_80212290(pSocket, id, work + 1, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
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
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 5, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 6, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
            if (id == 0x2152) {
                fn_80212290(pSocket, id, 1, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 2, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
                fn_80212290(pSocket, id, 3, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                for (s32 j = 0; j < 2; j++) {
                    wcscat(text, lbl_804BDDC8);
                }
                fn_80212290(pSocket, id, 4, tmp, 0x400, &ctx);
                wcscat(text, tmp);
                wcscat(text, lbl_804BDDC8);
            }
        }

        s32 game = 0;
        if (msgId == lbl_8038B170[0]) {
            game = 1;
        }
        if (msgId == lbl_8038B170[1]) {
            game = 1;
        }
        if (msgId == lbl_8038B170[2]) {
            game = 1;
        }
        if (pSocket->mUnk0C != 0) {
            game = 2;
        }

        fn_801CEBF0(pSocket->mpNwc24Mgr, msg, text, date16, ctx.mpIcon, game,
                    0);
    }
}


// TODO(fork): 95.76% layout/types: cal and display swap stack slots (retail
// keeps cal at 0x20 and display at 0x48), the instance load is scheduled late,
// and GetStringHalfSizeTime's fourth (default) argument is missing.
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
    RPSysSystem* pSystem = RPSysSystem::instance();
    OSCalendarTime cal;
    wchar_t buf[0x80];

    pBuffer[0] = 0;
    fn_802095E0((s32*)&cal, date16);

    OSCalendarTime display = cal;
    display.month = cal.month + 1;

    RPSysStringUtility::GetStringHalfSizeDate(display.year, display.month,
                                              display.mday, buf, 0x80, 4);
    wcscat(pBuffer, buf);
    wcscat(pBuffer, lbl_804BDDC8);
    wcscat(pBuffer,
           ((RPSysMessage*)pObj->mpUnk08)->GetMsg(0x698D, display.wday));
    wcscat(pBuffer, lbl_804BDDC8);

    RPTime32 time32 = date32;
    u32 year, mon, mday, hour, min;
    pSystem->getCalendarTime(&time32, year, mon, mday, hour, min);
    RPSysStringUtility::GetStringHalfSizeTime(hour, min, buf);
    wcscat(pBuffer, buf);
}

// TODO(fork): 87.45% big: the message-id chain and every formatting branch are
// ported; the stack frame (0x22C0 here, 0xDF0 in retail) and the register
// allocation differ.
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
extern "C" void fn_80212290(Unk80213E14Socket* pObj, u32 msgId, s32 value,
                            wchar_t* pBuffer, u32 bufferSize, void* pCtxArg) {
    Unk80212290Ctx* pCtx = (Unk80212290Ctx*)pCtxArg;
    RPSysMessage* pMessage = (RPSysMessage*)pObj->mpUnk08;
    RPSysTagProcessor* pTagProcessor = RPSysTagProcessor::instance();
    Unk801F8268* pPlayer = pCtx->mpPlayer;
    s32 sport = pCtx->mSport;
    RPSysKokeshiIcon* pIcon = pCtx->mpIcon;
    Unk80212290Data* pData = (Unk80212290Data*)pCtx->mpUnk10;
    wchar_t* pDate = pCtx->mpDate;

    const wchar_t* pMsg = pMessage->GetMsg(msgId, value);

    if (msgId == 0x22C5) {
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, pDate);
        return;
    }

    for (s32 i = 0; i < 6; i++) {
        if (msgId == (u32)lbl_8038B180[i]) {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 2,
                pIcon->GetAdditionalInfo()->name,
                pMessage->GetMsg(0x22C6, 0));
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (msgId == (u32)lbl_8038B198[i]) {
            if (fn_801F841C(pPlayer)) {
                pTagProcessor->PreProcessEx(
                    pMsg, pBuffer, bufferSize, NULL, 2,
                    pIcon->GetAdditionalInfo()->name,
                    pMessage->GetMsg(0x22C7, 0));
            } else {
                pTagProcessor->PreProcessEx(
                    pMsg, pBuffer, bufferSize, NULL, 2,
                    pIcon->GetAdditionalInfo()->name,
                    pMessage->GetMsg(0x22C6, 0));
            }
            return;
        }
    }

    if (msgId == 0x2079) {
        const wchar_t* pText = NULL;
        if (sport == 0) {
            fn_801F8EEC(*(void**)((u8*)lbl_804BF730 + 0x90), 0);
            pText = fn_801F8D70();
        }
        if (sport == 1) {
            fn_801F8E7C(*(void**)((u8*)lbl_804BF730 + 0x90), 0);
            pText = fn_801F8D70();
        }
        if (sport == 4) {
            fn_801F8E0C(*(void**)((u8*)lbl_804BF730 + 0x90), 0);
            pText = fn_801F8D70();
        }
        if (fn_801F841C(pPlayer)) {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 3,
                pIcon->GetAdditionalInfo()->name,
                pMessage->GetMsg(0x22C7, 0), pText);
        } else {
            pTagProcessor->PreProcessEx(
                pMsg, pBuffer, bufferSize, NULL, 3,
                pIcon->GetAdditionalInfo()->name,
                pMessage->GetMsg(0x22C6, 0), pText);
        }
        return;
    }

    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 5) {
        wchar_t buf[0x80];
        RPSysStringUtility::GetStringHalfSizeNumber(
            (s32)fn_801F8360(pPlayer, 0), buf, 0x80, false);
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, buf);
        return;
    }
    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 6) {
        wchar_t num[0x80];
        wchar_t dateBuf[0x80];
        num[0] = 0;

        OSCalendarTime cal;
        fn_802095E0((s32*)&cal, fn_801F8244(pPlayer));
        OSCalendarTime display = cal;
        display.month = cal.month + 1;
        RPSysStringUtility::GetStringHalfSizeDate(
            display.year, display.month, display.mday, dateBuf, 0x80, 4);

        wcscat(num, dateBuf);
        wcscat(num, lbl_804BDDC8);
        wcscat(num, pMessage->GetMsg(0x698D, display.wday));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, num);
        return;
    }
    if (msgId >= 0x213E && msgId <= 0x2141 && value % 10 == 7) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        if (sport == 0) {
            u16 count = fn_801F8118(pPlayer);
            RPSysStringUtility::GetStringHalfSizeNumber(count, num, 0x80,
                                                        false);
            wcscpy(msgBuf,
                   pMessage->GetMsg(0x22CF, 1 - RPSysStringUtility::IsSingular(
                                                (s32)count)));
        } else if (sport == 3) {
            u16 count = fn_801F8118(pPlayer);
            RPSysStringUtility::GetStringHalfSizeNumber(count, num, 0x80,
                                                        false);
            wcscpy(msgBuf,
                   pMessage->GetMsg(0x22D0, 1 - RPSysStringUtility::IsSingular(
                                                (s32)count)));
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F8118(pPlayer), num, 0x80, false);
            wcscpy(msgBuf, pMessage->GetMsg(0x22CE, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }

    if (msgId == 0x207F) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        if (sport == 2) {
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7AB8(pPlayer),
                                                        num, 0x80, false);
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7E54(pPlayer),
                                                        msgBuf, 0x80, false);
        } else {
            s32 course = *(s32*)((u8*)pCtx->mpUnk18 + 0xAC);
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7AB0(pPlayer, course), num, 0x80, true);
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7DE4(pPlayer, course), msgBuf, 0x80, true);
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }

    if (msgId == 0x2142) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        if (sport == 2) {
            RPSysStringUtility::GetStringHalfSizeNumber(fn_801F7E1C(pPlayer),
                                                        num, 0x80, false);
            wcscpy(msgBuf, pMessage->GetMsg(0x22CE, 0));
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(pCtx->mUnk1E, num,
                                                        0x80, false);
            wcscpy(msgBuf, pMessage->GetMsg(0x22CE, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }

    if ((u32)(msgId - 0x2148) <= 1 && value % 10 == 5) {
        wchar_t num[0x80];
        wchar_t dateBuf[0x80];
        num[0] = 0;

        OSCalendarTime cal;
        fn_802095E0((s32*)&cal, fn_801F8218(pPlayer));
        OSCalendarTime display = cal;
        display.month = cal.month + 1;
        RPSysStringUtility::GetStringHalfSizeDate(
            display.year, display.month, display.mday, dateBuf, 0x80, 4);

        wcscat(num, dateBuf);
        wcscat(num, lbl_804BDDC8);
        wcscat(num, pMessage->GetMsg(0x698D, display.wday));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, num);
        return;
    }
    if ((u32)(msgId - 0x2148) <= 1 && value % 10 == 6) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        RPSysStringUtility::GetStringHalfSizeNumber(fn_801F8010(pPlayer), num,
                                                    0x80, false);
        wcscpy(msgBuf, pMessage->GetMsg(0x22CE, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }

    if (msgId == 0x2089) {
        Unk801F7308Record record1;
        Unk801F7308Record record2;
        wchar_t num1[0x80];
        wchar_t text1[0x80];
        wchar_t fmt1[0x80];
        wchar_t label1[0x80];
        wchar_t num2[0x80];
        wchar_t text2[0x80];
        wchar_t fmt2[0x80];
        wchar_t label2[0x80];

        fn_801F7D58(&record1, pPlayer);
        fn_801F7AC0(&record2, pPlayer);

        if (value == 1) {
            u16 count1 = fn_80206A20(&record2, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count1, num1, 0x80,
                                                        false);
            wcscpy(text1,
                   pMessage->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                (s32)count1)));
            fn_802068A4(&record2, 1, fmt1, 0x80, 1);
            wcscpy(label1, pMessage->GetMsg(0x22D2, 0));

            u16 count2 = fn_80206A20(&record1, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count2, num2, 0x80,
                                                        false);
            wcscpy(text2,
                   pMessage->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                (s32)count2)));
            fn_802068A4(&record1, 1, fmt2, 0x80, 1);
            wcscpy(label2, pMessage->GetMsg(0x22D2, 0));

            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 8,
                                        num1, text1, fmt1, label1, num2,
                                        text2, fmt2, label2);
        } else if (value == 2) {
            fn_802068A4(&record2, 0, num1, 0x80, 1);
            fn_802068A4(&record1, 0, text1, 0x80, 1);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2,
                                        num1, text1);
        } else {
            u16 count1 = fn_80206A20(&record2, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count1, num1, 0x80,
                                                        false);
            u16 count2 = fn_80206A20(&record1, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count2, text1, 0x80,
                                                        false);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2,
                                        num1, text1);
        }
        fn_80206A30(&record2, -1);
        fn_80206A30(&record1, -1);
        return;
    }

    if (msgId == 0x2149 && (u32)(value - 1) <= 2) {
        Unk801F7308Record record;
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        wchar_t fmt[0x80];
        wchar_t label[0x80];

        fn_801F7D58(&record, pPlayer);

        if (value == 2) {
            u16 count = fn_80206A20(&record, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count, num, 0x80,
                                                        false);
            wcscpy(msgBuf,
                   pMessage->GetMsg(0x22D1, 1 - RPSysStringUtility::IsSingular(
                                                (s32)count)));
            fn_802068A4(&record, 1, fmt, 0x80, 1);
            wcscpy(label, pMessage->GetMsg(0x22D2, 0));
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 4,
                                        num, msgBuf, fmt, label);
        } else if (value == 3) {
            fn_802068A4(&record, 0, num, 0x80, 1);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1,
                                        num);
        } else {
            u16 count = fn_80206A20(&record, 0);
            RPSysStringUtility::GetStringHalfSizeNumber(count, num, 0x80,
                                                        false);
            pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1,
                                        num);
        }
        fn_80206A30(&record, -1);
        return;
    }

    if (msgId == 0x2095) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        RPSysStringUtility::GetStringHalfSizeNumber(pData->mUnk00, num, 0x80,
                                                    false);
        wcscpy(msgBuf, pMessage->GetMsg(0x22D3, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }
    if (msgId == 0x2096) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        s32 diff = abs(pData->mUnk00 - pData->mUnk04);
        RPSysStringUtility::GetStringHalfSizeNumber(diff, num, 0x80, false);
        if (RPSysStringUtility::IsSingular(diff)) {
            wcscpy(msgBuf, pMessage->GetMsg(0x22D4, 1));
        } else {
            wcscpy(msgBuf, pMessage->GetMsg(0x22D4, 0));
        }
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
        return;
    }

    if (msgId == 0x2152 && (u32)(value - 1) <= 1) {
        wchar_t num[0x80];
        wchar_t dateBuf[0x80];
        num[0] = 0;

        u16 date = value == 1 ? pData->mUnk0A : pData->mUnk08;
        OSCalendarTime cal;
        fn_802095E0((s32*)&cal, date);
        OSCalendarTime display = cal;
        display.month = cal.month + 1;
        RPSysStringUtility::GetStringHalfSizeDate(
            display.year, display.month, display.mday, dateBuf, 0x80, 4);

        wcscat(num, dateBuf);
        wcscat(num, lbl_804BDDC8);
        wcscat(num, pMessage->GetMsg(0x698D, display.wday));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 1, num);
        return;
    }
    if (msgId == 0x2152 && value == 3) {
        wchar_t num[0x80];
        wchar_t msgBuf[0x80];
        RPSysStringUtility::GetStringHalfSizeNumber(pData->mUnk0C, num, 0x80,
                                                    false);
        wcscpy(msgBuf, pMessage->GetMsg(0x22CE, 0));
        pTagProcessor->PreProcessEx(pMsg, pBuffer, bufferSize, NULL, 2, num,
                                    msgBuf);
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

