#include <Pack/RPKernel.h>

#include <nw4r/ut.h>

#include <cstring>
#include <cwchar>

typedef nw4r::ut::TagProcessorBase<wchar_t> TagProcessorBase;

//! Text colours available to colour tags
nw4r::ut::Color lbl_804A4210[4] = {
    nw4r::ut::Color::BLACK,
    nw4r::ut::Color::RED,
    nw4r::ut::Color::GREEN,
    nw4r::ut::Color::BLUE,
};

//! Handler both virtuals funnel into: a tag character (0x1A) is analyzed,
//! anything else goes to the base class, CalcRect when pRect is set and
//! Process when it is not
extern "C" TagProcessorBase::Operation
fn_8019AC44(RPSysTagProcessor* pProcessor, nw4r::ut::Rect* pRect, u16 ch,
            TagProcessorBase::ContextType* pCtx);

extern "C" void fn_8019A780(RPSysTagProcessor* pProcessor,
                            nw4r::ut::Rect* pRect,
                            TagProcessorBase::ContextType* pCtx, u8 tagLength,
                            void* pParam);

extern "C" void fn_8019AC20(nw4r::ut::Color* pColor, const u8* pSrc)
    __attribute__((never_inline));
extern "C" void fn_801A4014(RPSysSystemWinMgr* pWinMgr, s32 value);

/**
 * @brief Changes the text color, keeping the writer's alpha
 *
 * @param pCtx Tag context
 * @param pParam Color index
 */
// fabricated
static inline void SetTextColor(TagProcessorBase::ContextType* pCtx,
                                const void* pParam) {
    nw4r::ut::Color color = lbl_804A4210[*(const u8*)pParam];
    GXColor oldColor;
    fn_8019AC20((nw4r::ut::Color*)&oldColor,
                (const u8*)pCtx->writer);
    color.a = oldColor.a;
    pCtx->writer->SetTextColor(color);
}

extern "C" TagProcessorBase::Operation
fn_8019AC44(RPSysTagProcessor* pProcessor, nw4r::ut::Rect* pRect, u16 ch,
            TagProcessorBase::ContextType* pCtx) {
    if (ch != 0x1A) {
        if (pRect != NULL) {
            return pProcessor->TagProcessorBase::CalcRect(pRect, ch, pCtx);
        }
        return pProcessor->TagProcessorBase::Process(ch, pCtx);
    }

    u8 tagLength = 0;
    u32 tagID = 0;
    void* pParam = NULL;
    EGG::MsgRes::analyzeTag(ch, pCtx->str, &tagLength, &tagID, &pParam);

    switch (tagID) {
    case 0x00010000: {
        const u8* pStr = (const u8*)pCtx->str;
        u16* pCh = (u16*)(pStr + tagLength);
        u16 c = *pCh;
        if (c >= L'a' && c <= L'z') {
            *pCh = c - 0x20;
        }
        break;
    }
    case 0x00FF0000: {
        SetTextColor(pCtx, pParam);
        break;
    }
    case 0x00FF0001: {
        u16 value = *(u16*)pParam;
        if (value == 0) {
            value = 50;
        }
        f32 scaleH = (f32)value / 100.0f;
        f32 scaleV = (f32)value / 100.0f;
        pCtx->writer->SetScale(scaleH, scaleV);
        break;
    }
    case 0x00FF0007: {
        fn_8019A780(pProcessor, pRect, pCtx, tagLength, pParam);
        break;
    }
    }

    pCtx->str += tagLength / 2;
    return TagProcessorBase::OPERATION_DEFAULT;
}

// TODO(fork): the object at 0x18 is a writer's text colour, private in
// nw4r::ut::CharWriter, and retail has no mangled getter for it
extern "C" void fn_8019AC20(nw4r::ut::Color* pColor, const u8* pSrc)
    __attribute__((never_inline)) {
    nw4r::ut::Color c;
    c.r = pSrc[0x18];
    c.g = pSrc[0x19];
    c.b = pSrc[0x1A];
    c.a = pSrc[0x1B];
    *pColor = c;
}

RPSysTagProcessor::Operation RPSysTagProcessor::Process(u16 ch,
                                                       ContextType* pCtx) {
    return fn_8019AC44(this, NULL, ch, pCtx);
}

RPSysTagProcessor::Operation
RPSysTagProcessor::CalcRect(nw4r::ut::Rect* pRect, u16 ch,
                            ContextType* pCtx) {
    return fn_8019AC44(this, pRect, ch, pCtx);
}

// TODO(fork): 99.92% registers: one commuted add in the 0x20002 branch
void RPSysTagProcessor::PreProcessEx(const wchar_t* pSrc, wchar_t* pDst,
                                     u32 size, int* pWritten, int argc,
                                     std::va_list args) {
    const wchar_t* pSrcCur = pSrc;
    wchar_t* pDstCur = pDst;
    int argIndex = 0;

    while (true) {
        wchar_t ch = *pSrcCur;
        if (ch == L'\0') {
            *pDstCur = L'\0';
            break;
        }

        if (ch == 0x1A) {
            u8 tagLength = 0;
            u32 tagID = 0;
            void* pParam = NULL;

            EGG::MsgRes::analyzeTag(ch, pSrcCur + 1, &tagLength, &tagID,
                                    &pParam);

            if ((tagID & 0xFF0000) == 0) {
                if (argc > argIndex) {
                    const wchar_t* pArg = va_arg(args, const wchar_t*);
                    std::memcpy(pDstCur, pArg,
                                std::wcslen(pArg) * sizeof(wchar_t));
                    argIndex++;
                    pDstCur += std::wcslen(pArg);
                }
            } else {
                if (tagID == 0x20000) {
                    RPSysSystemWinMgr::instance()->mUnk84 = *(u16*)pParam;
                } else if (tagID == 0x20001) {
                    RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
                    u8 value = *(u8*)pParam;
                    pWinMgr->mUnkAF = value;
                    pWinMgr->mUnkB0 = value;
                    pWinMgr->mUnkAB[0] = value;
                    pWinMgr->mUnkAB[1] = value;
                    pWinMgr->mUnkAB[2] = value;
                    pWinMgr->mUnkAB[3] = value;
                } else if (tagID == 0x20002) {
                    u32 idx = *(u8*)pParam;
                    RPSysSystemWinMgr::instance()->mUnkD4[idx] = 1;
                } else if (tagID == 0x20003) {
                    fn_801A4014(RPSysSystemWinMgr::instance(), *(u8*)pParam);
                } else {
                    std::memcpy(pDstCur, pSrcCur, tagLength + 2);
                    pDstCur += ((u32)tagLength >> 1) + 1;
                }
            }

            pSrcCur += ((u32)tagLength >> 1) + 1;
        } else {
            *pDstCur = ch;
            pSrcCur++;
            pDstCur++;
        }

        if (size <= (u32)(pDstCur - pDst)) {
            pDst[size - 1] = L'\0';
            break;
        }
    }

    if (pWritten != NULL) {
        *pWritten = pDstCur - pDst;
    }
}

void RPSysTagProcessor::PreProcessEx(const wchar_t* pSrc, wchar_t* pDst,
                                     u32 size, int* pWritten, int argc, ...) {
    std::va_list args;
    va_start(args, argc);

    PreProcessEx(pSrc, pDst, size, pWritten, argc, args);

    va_end(args);
}

RP_SINGLETON_IMPL(RPSysTagProcessor);

RPSysTagProcessor::RPSysTagProcessor() {}

RPSysTagProcessor::~RPSysTagProcessor() {}
