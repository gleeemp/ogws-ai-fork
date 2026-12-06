#include <Pack/RPSports/RPBowScene/bowling.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8034C1AC {
    // total size: 0x24
    u8 pad_00[0x8];  // offset 0x0, size 0x8
    void* pObjA;     // offset 0x8, size 0x4
    void* pObjB;     // offset 0xC, size 0x4
    u8 pad_10[0x14]; // offset 0x10, size 0x14
};

/**
 * @brief Object set up by fn_8034C8D4
 */
struct Unk8034C8D4 {
    // total size: 0x24
    u8 pad_00[0x8];    // offset 0x0, size 0x8
    u32 field_0x08;    // offset 0x8, size 0x4
    u32 field_0x0C;    // offset 0xC, size 0x4
    u32 field_0x10;    // offset 0x10, size 0x4
    u32 field_0x14;    // offset 0x14, size 0x4
    u32 field_0x18;    // offset 0x18, size 0x4
    u32 field_0x1C;    // offset 0x1C, size 0x4
    s32 field_0x20;    // offset 0x20, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_8031641C(void* pObj, f32 value);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_80348158(void* pObj);
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);
extern "C" void* fn_8034C8F8(void* pObj,
                             int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Forwards state changes to the objects of the scene
 *
 * @param pObj Unknown object
 * @param arg0 Unknown
 * @param state New state
 */
extern "C" void fn_8034C1AC(Unk8034C1AC* pObj, u32 arg0, s32 state) {
    if (state == 2) {
        fn_8031641C(pObj->pObjA, 1.0f);
    }

    if (arg0 == 1 && state == 3) {
        fn_803165D8(pObj->pObjA);
    }

    if (arg0 == 3 && state == 3) {
        fn_80348158(pObj->pObjB);
    }
}

/**
 * @brief Unused
 */
extern "C" void fn_8034C6AC() {}

/**
 * @brief Sets up the identifier list of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8034C8D4(Unk8034C8D4* pObj, u32 a, u32 b, u32 c, u32 d,
                            u32 e, u32 f) {
    pObj->field_0x08 = a;
    pObj->field_0x0C = b;
    pObj->field_0x14 = c;
    pObj->field_0x10 = d;
    pObj->field_0x18 = e;
    pObj->field_0x1C = f;
    pObj->field_0x20 = 1;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8034C8F8(void* pObj,
                              int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8034C8F8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)((u8*)pObj + 4), 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the socket sub-object of the specified object
 *
 * @param pSocket Socket sub-object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8034C954(IRPSysHostIOSocket* pSocket, int freeFlag) {
    return fn_8034C8F8((u8*)pSocket - 4, freeFlag);
}

// Declarations of functions defined in other units
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);

namespace Bowling {
void fn_80327330(LaneContext* pCtx, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pCtx, u8 state);
} // namespace Bowling

/**
 * @brief Resets the pins of a lane
 *
 * @param pThis Unknown object
 * @param pArg Unknown
 * @param count Number of pins
 */
extern "C" void fn_8034C6B0(u8* pThis, u32, u32, u8* pArg, u32, s32 count) {
    if (count < 0) {
        count = 9;
    }

    if (count >= 10) {
        count = 9;
    }

    fn_8031FDC4(*(void**)(pThis + 0x18), 0, 1);
    fn_80316B08(*(void**)(pThis + 0x8), 0, *pArg);
    *(u32*)(*(u8**)(pThis + 0x18) + 0x8) = 0;

    Bowling::PinStatus status;
    status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
    status.pinCount = 10;

    s32 total = 0;
    for (s32 i = 1; i <= count + 3; i++) {
        total += i;
    }

    status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
    status.pinCount = total;

    *(u32*)(*(u8**)(pThis + 0x1C) + 0x294C) = count + 3;
    Bowling::fn_80327330((Bowling::LaneContext*)*(void**)(pThis + 0x1C), &status);
    Bowling::ResetPinSetterState((Bowling::LaneContext*)*(void**)(pThis + 0x1C), 0);
    fn_80316C04(*(void**)(pThis + 0x8), 1);
}

// Declarations of functions defined in other units
extern "C" void fn_803484C0(void* pObj);
extern "C" void CalcMatrix__11RPGrpCameraFv(void* pCamera);
extern "C" void fn_8031663C(void* pObj, void* pAngle, void* pCamera);
extern "C" void fn_8033A558(void* pObj);
extern "C" void fn_8033FE5C(void* pDraw, s32 index, void* pMtx);
extern "C" void fn_8033FD0C(void* pDraw, s32 count);
extern "C" void SinCosFIdx__Q24nw4r4mathFPfPff(f32* pSin, f32* pCos, f32 fidx);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" u8 gBowlingPhysicsData__7Bowling[];
extern f32 lbl_804BCE80[];
extern f32 lbl_804C67CC;
extern f32 lbl_804C67D0;
extern f32 lbl_804C67D4;
extern f32 lbl_804C67D8;

