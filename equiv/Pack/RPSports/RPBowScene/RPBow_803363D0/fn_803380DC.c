#include <types.h>
#include <Pack/RPKernel.h>

// Declarations of functions defined in other units
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);
extern "C" void __ct__17RPSndMoveValueF32Fv(void* pObj);
extern "C" void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                           void* pObj);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);

// Data defined in other units
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 sActorList__19RPSndAudioActorBase[];
extern u8 lbl_803C3FF8[];
extern u8 lbl_803CA588[];

/**
 * @brief Object this function fills in: the eight arguments and the actor
 */
struct SceneState {
    u8 pad_00[0x4];         // offset 0x0, size 0x4
    u32 field_0x04;        // offset 0x4, size 0x4 (arg3)
    u32 field_0x08;        // offset 0x8, size 0x4 (arg2)
    u32 field_0x0C;        // offset 0xC, size 0x4 (arg4)
    u32 field_0x10;        // offset 0x10, size 0x4 (arg5)
    u32 field_0x14;        // offset 0x14, size 0x4 (arg6)
    u32 field_0x18;        // offset 0x18, size 0x4 (arg7)
    u32 field_0x1C;        // offset 0x1C, size 0x4 (arg8)
    u32 field_0x20;        // offset 0x20, size 0x4 (arg9)
    u32 field_0x24;        // offset 0x24, size 0x4 (arg1)
    u32 field_0x28;        // offset 0x28, size 0x4 (arg0)
    void* pActor;           // offset 0x2C, size 0x4
};

/**
 * @brief Sound actor this function allocates (0x6C bytes)
 */
struct SoundActor {
    void* vtbl;             // offset 0x0, size 0x4
    u8 pad_04[0x0C];        // offset 0x4, size 0xC (disposer)
    u8 isSilenced;          // offset 0x10, size 0x1
    u8 pad_11[0x3];         // offset 0x11, size 0x3
    u32 field_0x14;         // offset 0x14, size 0x4
    u8 pad_18[0x24];        // offset 0x18, size 0x24 (move value, gap)
    void* pTable3C;         // offset 0x3C, size 0x4
    u32 field_0x40;         // offset 0x40, size 0x4
    u32 field_0x44;         // offset 0x44, size 0x4
    u8 handles[0x20];       // offset 0x48, size 0x20 (8 x SoundHandle, 4 bytes each)
};

/**
 * @brief Stores the given fields and creates an audio actor for the object
 *
 * @param pThis Unknown object
 */
extern "C" void fn_803380DC(SceneState* pThis, u32 arg0, u32 arg1, u32 arg2,
                            u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7,
                            u32 arg8, u32 arg9) {
    pThis->field_0x08 = arg2;
    pThis->field_0x04 = arg3;
    pThis->field_0x0C = arg4;
    pThis->field_0x10 = arg5;
    pThis->field_0x14 = arg6;
    pThis->field_0x18 = arg7;
    pThis->field_0x1C = arg8;
    pThis->field_0x20 = arg9;
    pThis->field_0x24 = arg1;
    pThis->field_0x28 = arg0;

    SoundActor* pActor = (SoundActor*)::operator new(0x6C);
    if (pActor != NULL) {
        __ct__Q23EGG8DisposerFv(pActor);
        pActor->vtbl = __vt__19RPSndAudioActorBase;
        __ct__17RPSndMoveValueF32Fv((u8*)pActor + 0x20);
        pActor->isSilenced = 0;
        pActor->field_0x14 = 1;
        List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(
            sActorList__19RPSndAudioActorBase, pActor);
        pActor->pTable3C = lbl_803C3FF8;
        __construct_array(pActor->handles,
                          (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
        pActor->field_0x40 = 8;
        pActor->field_0x44 = 8;
        pActor->vtbl = lbl_803CA588;
        pActor->pTable3C = lbl_803CA588 + 0x24;
    }
    pThis->pActor = pActor;
}
