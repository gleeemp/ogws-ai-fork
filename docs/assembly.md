# Functions that use assembly

Everything not listed here is C or C++. Assembly is kept for what the original compiler cannot produce from C: special registers, cache and exception handling, the debugger monitor, and the paired-single maths of the SDK and NW4R.

122 functions are written wholly in assembly, and 63 C or C++ functions have an inline block. A star marks a function whose assembly this fork added (26 whole, 9 inline); the rest is upstream's, at `e5a4d3690`.

The list is generated from the source, not kept by hand.

## Written wholly in assembly

| File | Functions |
| --- | --- |
| `src/MetroTRK/debugger/Os/dolphin/dolphin_trk.c` | `InitMetroTRK`\*, `InitMetroTRK_BBA`\* |
| `src/MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.c` | `TRKLoadContext`\* |
| `src/MetroTRK/debugger/Processor/__exception.c` | `gTRKInterruptVectorTable`\* |
| `src/MetroTRK/debugger/Processor/flush_cache.c` | `TRK_flush_cache`\* |
| `src/MetroTRK/debugger/Processor/mpc_7xx_603e.c` | `TRKSaveExtended1Block`\*, `TRKRestoreExtended1Block`\* |
| `src/MetroTRK/debugger/Processor/targimpl.c` | `__TRK_get_MSR`\*, `__TRK_set_MSR`\*, `TRK_ppc_memcpy`\*, `TRKInterruptHandler`\*, `TRKExceptionHandler`\*, `TRKSwapAndGo`\*, `TRKInterruptHandlerEnableInterrupts`\*, `ReadFPSCR`\*, `WriteFPSCR`\* |
| `src/MetroTRK/debugger/Processor/targsupp.c` | `TRKAccessFile`\*, `TRKOpenFile`\*, `TRKCloseFile`\*, `TRKPositionFile`\* |
| `src/nw4r/g3d/g3d_calcview.cpp` | `GetModelLocalAxisY2`, `GetModelLocalAxisY3` |
| `src/nw4r/math/math_types.cpp` | `MTX34InvTranspose` |
| `src/revolution/AI/ai.c` | `__AICallbackStackSwitch` |
| `src/revolution/BASE/PPCArch.c` | `PPCMfmsr`, `PPCMtmsr`, `PPCMfhid0`, `PPCMthid0`, `PPCMfl2cr`, `PPCMtl2cr`, `PPCMtdec`, `PPCSync`, `PPCHalt`, `PPCMtmmcr0`, `PPCMtmmcr1`, `PPCMtpmc1`, `PPCMtpmc2`, `PPCMtpmc3`, `PPCMtpmc4`, `PPCMfhid2`, `PPCMthid2`, `PPCMfwpar`, `PPCMtwpar`, `PPCSetFpNonIEEEMode` |
| `src/revolution/DB/db.c` | `__DBExceptionDestination` |
| `src/revolution/MTX/mtx.c` | `PSMTXCopy`\*, `PSMTXConcat`\*, `PSMTXInverse`\*, `PSMTXInvXpose`\*, `PSMTXTransApply`\*, `PSMTXScaleApply`\* |
| `src/revolution/MTX/mtxvec.c` | `PSMTXMultVec` |
| `src/revolution/MTX/vec.c` | `PSVECAdd`, `PSVECDotProduct`, `PSVECCrossProduct` |
| `src/revolution/OS/OS.c` | `__OSFPRInit`, `__OSDBIntegrator`, `__OSDBJump`, `OSExceptionVector`, `OSDefaultExceptionHandler` |
| `src/revolution/OS/OSAlarm.c` | `DecrementerExceptionHandler` |
| `src/revolution/OS/OSCache.c` | `DCEnable`, `DCInvalidateRange`, `DCFlushRange`, `DCStoreRange`, `DCFlushRangeNoSync`, `DCStoreRangeNoSync`, `DCZeroRange`, `ICInvalidateRange`, `ICFlashInvalidate`, `ICEnable`, `__LCEnable`, `LCDisable`, `LCLoadBlocks`, `LCStoreBlocks`, `LCQueueLength`, `LCQueueWait` |
| `src/revolution/OS/OSContext.c` | `__OSLoadFPUContext`, `__OSSaveFPUContext`, `OSSaveFPUContext`, `OSSetCurrentContext`, `OSSaveContext`, `OSLoadContext`, `OSGetStackPointer`, `OSSwitchFiber`, `OSSwitchFiberEx`, `OSInitContext`, `OSSwitchFPUContext` |
| `src/revolution/OS/OSInterrupt.c` | `OSDisableInterrupts`, `OSEnableInterrupts`, `OSRestoreInterrupts`, `ExternalInterruptHandler` |
| `src/revolution/OS/OSMemory.c` | `ConfigMEM1_24MB`, `ConfigMEM1_48MB`, `ConfigMEM2_52MB`, `ConfigMEM2_56MB`, `ConfigMEM2_64MB`, `ConfigMEM2_112MB`, `ConfigMEM2_128MB`, `ConfigMEM_ES1_0`, `RealMode` |
| `src/revolution/OS/OSSync.c` | `SystemCallVector` |
| `src/revolution/OS/OSTime.c` | `OSGetTime`, `OSGetTick` |
| `src/revolution/OS/__ppc_eabi_init.c` | `__init_hardware`, `__flush_cache`, `__init_user` |
| `src/revolution/OS/__start.c` | `__start`, `__init_registers` |
| `src/runtime/ptmf.c` | `__ptmf_test`, `__ptmf_scall` |
| `src/runtime/runtime.c` | `__cvt_fp2unsigned`, `__save_fpr`, `__restore_fpr`, `__save_gpr`, `__restore_gpr`, `__div2u`, `__div2i`, `__mod2u`, `__mod2i`, `__shl2i`, `__cvt_dbl_ull` |

## C and C++ with an inline block

A header row means every caller of that inline function contains its instructions.

| File | Functions |
| --- | --- |
| `include/nw4r/g3d/platform/g3d_cpu.h` | `S7_8ToF32`, `S10_5ToF32`, `F32ToS10_5` |
| `include/nw4r/math/math_arithmetic.h` | `FAbs`, `FInv`, `FSelect` |
| `include/nw4r/math/math_types.h` | `VEC3Add`, `VEC3Dot`, `VEC3LenSq`, `VEC3Lerp`, `VEC3Scale`, `VEC3ScaleReg`\*, `VEC3Sub` |
| `include/nw4r/ut/ut_algorithm.h` | `Abs` |
| `include/revolution/OS/OSFastCast.h` | `OSInitFastCast`, `OSSetGQR6`, `OSSetGQR7`, `__OSu8tof32`, `__OSu16tof32`, `__OSs16tof32`, `__OSf32tou8`, `__OSf32tou16`, `__OSf32tos16` |
| `src/nw4r/g3d/g3d_calcview.cpp` | `SetMdlViewMtxSR` |
| `src/nw4r/g3d/g3d_calcvtx.cpp` | `CalcVtx` |
| `src/nw4r/g3d/g3d_calcworld.cpp` | `CalcSkinning` |
| `src/nw4r/g3d/g3d_fog.cpp` | `Fog::CopyTo` |
| `src/nw4r/g3d/platform/g3d_cpu.cpp` | `Copy32ByteBlocks`, `ZeroMemory32ByteBlocks` |
| `src/nw4r/math/math_arithmetic.cpp` | `FrSqrt` |
| `src/nw4r/math/math_types.cpp` | `MTX33Identity`, `MTX34ToMTX33`, `MTX34Zero`, `MTX34Scale`, `MTX34Trans`, `MTX44Identity`, `MTX44Copy` |
| `src/revolution/BASE/PPCArch.c` | `PPCMffpscr`, `PPCMtfpscr`, `PPCMthid4` |
| `src/revolution/GX/GXLight.c` | `WriteLightObj` |
| `src/revolution/GX/GXTransform.c` | `LoadProjPS`, `WriteProjPS`, `Copy6Floats`, `WriteMTXPS4x3`, `WriteMTXPS3x3`, `WriteMTXPS4x2` |
| `src/revolution/MTX/mtx.c` | `PSMTXIdentity`\*, `PSMTXConcatArray`\*, `PSMTXTranspose`\*, `PSMTXRotTrig`\*, `__PSMTXRotAxisRadInternal`\*, `PSMTXTrans`\*, `PSMTXScale`\*, `PSMTXQuat`\* |
| `src/revolution/MTX/quat.c` | `PSQUATMultiply`, `PSQUATNormalize` |
| `src/revolution/MTX/vec.c` | `PSVECScale`, `PSVECNormalize`, `PSVECMag`, `PSVECSquareDistance` |
| `src/revolution/OS/OS.c` | `__OSPSInit` |
| `src/runtime/__init_cpp_exceptions.cpp` | `GetTOC` |

Back to the [documentation index](README.md).
