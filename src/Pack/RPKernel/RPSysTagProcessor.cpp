#include <Pack/RPKernel.h>

#include <nw4r/ut.h>

extern "C" void fn_8019AC44(void* pProcessor, void* pRect, u32 tag, void* pCtx);

extern "C" void fn_8019AC20(u8* pDst, u8* pSrc) {
    nw4r::ut::Color c;
    c.r = pSrc[0x18];
    c.g = pSrc[0x19];
    c.b = pSrc[0x1A];
    c.a = pSrc[0x1B];
    *(nw4r::ut::Color*)pDst = c;
}

extern "C" void fn_8019AE24(void* pProcessor, void* pRect, u32 tag, void* pCtx) {
    fn_8019AC44(pProcessor, pRect, tag, pCtx);
}

extern "C" void fn_8019AE28(void* pProcessor, u32 tag, void* pCtx) {
    fn_8019AC44(pProcessor, NULL, tag, pCtx);
}

extern "C" void
PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
    void* pThis, const wchar_t* pSrc, wchar_t* pDst, u32 size, int* pWritten,
    int argc, std::va_list args);

extern "C" void fn_8019B034(void* pThis, const wchar_t* pSrc, wchar_t* pDst,
                            u32 size, int* pWritten, int argc, ...) {
    std::va_list args;
    va_start(args, argc);

    PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
        pThis, pSrc, pDst, size, pWritten, argc, args);
}

RP_SINGLETON_IMPL(RPSysTagProcessor);

RPSysTagProcessor::RPSysTagProcessor() {}

RPSysTagProcessor::~RPSysTagProcessor() {}
