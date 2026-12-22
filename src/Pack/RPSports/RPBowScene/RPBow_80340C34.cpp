#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <revolution/MTX/mtx.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_803154C4(void* pObj, int freeFlag);
extern "C" void fn_80315520(void* pObj, int freeFlag);
extern "C" void fn_803256C4(void* pObj, void* pBuf);
extern "C" void fn_80327558(void* pObj);
extern "C" void fn_80327858(void* pObj, int arg1, int arg2, void* pArg,
                            float fArg);
extern "C" void fn_80340304(void* pUnk);
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline));
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline));
extern "C" void fn_80341504(void* pEntry);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" void fn_8032A7E4(u8* pPin, nw4r::math::VEC3* pPos, f32 a, f32 b, f32 c,
                            f32* d, f32* e, f32* f, f32* h);
extern "C" void fn_8032A404(void* pObj);
extern "C" void fn_8032A0BC(Bowling::PinPhysicsBody* pPin, f32 value);
extern "C" void fn_80328C00(Bowling::PinPhysicsBody* pPin);
extern u8 lbl_803930E8[];
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): R13 kept for the lane's socket destructor. Retail passes freeFlag 0, and
// `pLane->~IRPSysHostIOSocket()` passes -1 (measured: 99.97%); only a generated destructor emits
// the 0. Generating this one needs the two array element types as classes with destructors, whose
// addresses fn_803152F4 in RPBow_80313028 passes to __destroy_arr, and a destructor's address has
// no C++ spelling.
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

namespace Bowling {

// Declarations of functions defined in other units
void fn_80325154(LaneContext* pLane);
void ResetPinSetterState(LaneContext* pLane, u8 arg);
int fn_80324B10(LaneContext* pLane);

/**
 * @brief Header of the lane resource file fn_80341390 keeps
 *
 * The two words are added to the file's own address, so they are offsets inside the file.
 */
struct Unk80341390Res {
    char unk00[0x28];  // at 0x00
    u32 unk28;         // at 0x28, offset from the file base of the block at pUnk_0xC
    u32 unk2C;         // at 0x2C, offset from the file base of the block at pUnk_0x10
    u32 entryCount;    // at 0x30, number of 0x150-byte entries
};

/**
 * @brief Entry of the two arrays built by fn_80341390
 */
struct Unk80341504 {
    // total size: 0x524
    u8 pad_00[0x524];  // offset 0x0, size 0x524
};

/**
 * @brief Object built by fn_80341390
 */
struct Unk80341390 {
    // total size: 0x18
    Unk80341504* pArr_0x0;  // offset 0x0, size 0x4
    Unk80341504* pArr_0x4;  // offset 0x4, size 0x4
    Unk80341390Res* pRes;   // offset 0x8, size 0x4
    u8* pUnk_0xC;           // offset 0xC, size 0x4
    u8* pUnk_0x10;          // offset 0x10, size 0x4
    bool flag_0x14;         // offset 0x14, size 0x1
};

/**
 * @brief Returns the size of the lane resource file, up to the end of its last entry
 *
 * @param pMgr Object that keeps the file
 */
extern "C" u32 fn_80340C34(Unk80341390* pMgr) {
    return pMgr->pRes->entryCount * 0x150 + 0x44;
}

/**
 * @brief The body data of one record, whose vptr a copy leaves untouched
 */
// fabricated: mirrors Bowling::PhysicsBody's layout with its word block opaque
struct Unk80340C48Body {
    virtual void VF();     // at 0x00
    u32 dataB[0xF4 / 4];  // at 0x04
    u8 field_0x51C;       // at 0xF8
};

/**
 * @brief One record copied by fn_80340C48 / fn_80340FEC
 */
struct Unk80340C48Record {
    u8 field_0x00;        // at 0x00
    u32 dataA[0x420 / 4]; // at 0x04
    Unk80340C48Body body; // at 0x424
    f32 field_0x520;      // at 0x520
};

/**
 * @brief The two record arrays of the lane configuration
 */
struct Unk80340C48 {
    Unk80340C48Record* pActive;  // at 0x0
    Unk80340C48Record* pSource;  // at 0x4
};

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline)) {
    Unk80340C48* pCfg = (Unk80340C48*)pObj;

    for (s32 i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief The two record arrays of the second lane configuration
 */
struct Unk80340FEC {
    Unk80340C48Record* pSource;  // at 0x0
    Unk80340C48Record* pActive;  // at 0x4
};

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline)) {
    Unk80340FEC* pCfg = (Unk80340FEC*)pObj;

    for (int i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief Builds the two entry arrays of the manager
 *
 * @param pMgr Manager to build
 * @param pRes Resource the manager works with
 */
extern "C" void fn_80341390(Unk80341390* pMgr, Unk80341390Res* pRes) {
    pMgr->pRes = pRes;
    pMgr->pUnk_0xC = (u8*)(pRes->unk28 + (u32)pRes);
    pMgr->pUnk_0x10 = (u8*)(pRes->unk2C + (u32)pRes);
    pMgr->flag_0x14 = false;

    pMgr->pArr_0x0 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);

    for (int i = 0; i < 0x30; i++) {
        pMgr->pArr_0x0[i].pad_00[0] = 0;
    }

    pMgr->pArr_0x4 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);
}

/**
 * @brief Sets up the lane and its context
 *
 * @param pLane Lane context
 */
extern "C" void fn_803415A4(LaneContext* pLane) {
    fn_80325154(pLane);
    fn_80340304(pLane->unkPtr_0x20C8);
}

/**
 * @brief Builds a pin body's transform from the lane's physics data
 *
 * @param pOut Transform of the pin, written for the renderer
 * @param pLane Lane the pin belongs to
 * @param pBody Pin body the lane keeps
 */
// TODO(fork): 40.85% big: frame 0x380 against 0x3B0, and the temporary matrix copies
// and pin body copy order are not modeled yet.
extern "C" void fn_803415D8(nw4r::math::MTX34* pOut, LaneContext* pLane,
                            PinPhysicsBody* pBody) {
    PinPhysicsBody body;
    nw4r::math::VEC3 vec(0.0f, 0.0f, 0.0f);

    fn_8032A7E4((u8*)&body, &vec, gBowlingPhysicsData.field_8C,
                gBowlingPhysicsData.field_90, gBowlingPhysicsData.field_94,
                &gBowlingPhysicsData.field_184, &gBowlingPhysicsData.field_1C4,
                &gBowlingPhysicsData.field_158, &gBowlingPhysicsData.field_1A4);
    fn_8032A404(&body);

    // TODO(fork): the matrix built here is copied into a second local in the retail
    // code before the loop; only the first one is modeled.
    nw4r::math::MTX34 mtxPrev(
        body.basisX.x, body.basisY.x, body.basisZ.x, body.position.x,
        body.basisX.y, body.basisY.y, body.basisZ.y, body.position.y,
        body.basisX.z, body.basisY.z, body.basisZ.z, body.position.z);

    body = *pBody;

    body.linearDamping = gBowlingPhysicsData.field_74;
    body.angularDamping = gBowlingPhysicsData.field_78;
    body.interactionRadius = gBowlingPhysicsData.field_7C;
    body.angularResponseScale = gBowlingPhysicsData.field_80;

    if (pBody->position.z > -210.0f && pBody->position.y > -10.0f) {
        for (int i = 0; i < 4; i++) {
            fn_8032A0BC(&body, 1.0f);

            nw4r::math::MTX34 mtx(
                body.basisX.x, body.basisY.x, body.basisZ.x, body.position.x,
                body.basisX.y, body.basisY.y, body.basisZ.y, body.position.y,
                body.basisX.z, body.basisY.z, body.basisZ.z, body.position.z);
            nw4r::math::MTX34 mtxInv;
            PSMTXInverse(mtx, mtxInv);

            pLane->VF_0x34(&body, &gBowlingPhysicsData);
            pLane->VF_0x24(&body, &gBowlingPhysicsData, NULL, &mtx, &mtxPrev,
                           &mtxInv, false);
            fn_80328C00(&body);
        }
    }

    *pBody = body;

    pOut->m[0][0] = body.basisX.x;
    pOut->m[0][1] = body.basisY.x;
    pOut->m[0][2] = body.basisZ.x;
    pOut->m[0][3] = body.position.x;
    pOut->m[1][0] = body.basisX.y;
    pOut->m[1][1] = body.basisY.y;
    pOut->m[1][2] = body.basisZ.y;
    pOut->m[1][3] = body.position.y;
    pOut->m[2][0] = body.basisX.z;
    pOut->m[2][1] = body.basisY.z;
    pOut->m[2][2] = body.basisZ.z;
    pOut->m[2][3] = body.position.z;
}

/**
 * @brief Unused
 */
extern "C" void fn_80341CD4() {}

/**
 * @brief Passes the global bowling physics data to another function
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D00(LaneContext* pLane) {
    fn_803256C4(pLane, &gBowlingPhysicsData);
}

/**
 * @brief Resets the lane's shot state and clears its scratch buffer
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D0C(LaneContext* pLane) {
    fn_80327558(pLane);

    pLane->flag_0x20D0 = false;
    memset(&pLane->pad_0x20D1[0], 0, 0x30);
}

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D50(LaneContext* pLane) {
    fn_80340C48(pLane->unkPtr_0x20C8);
}

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D58(LaneContext* pLane) {
    fn_80340FEC(pLane->unkPtr_0x20C8);
}

/**
 * @brief Initializes the lane's ball physics parameters
 *
 * @param pLane Lane context
 * @param pArg Unknown argument
 */
extern "C" void fn_80342D60(LaneContext* pLane, void* pArg) {
    fn_80327858(pLane, 2, 10, pArg, 0.0f);

    pLane->field_0x2080 = 0.05f;
    pLane->field_0x2084 = 1.0f;
    pLane->field_0x2088 = 0.9f;
    pLane->field_0x208C = 0.9f;
    pLane->field_0x2090 = 8.0f;
    pLane->field_0x2094 = 0.5f;
    pLane->field_0x20B0 = 1.0f;
    pLane->field_0x20A8 = 0.05f;
    pLane->field_0x20B4 = 5.0f;
    pLane->field_0x20AC = 0.1f;
    pLane->field_0x2098 = 1.0f;
    pLane->field_0x20A0 = 0.8f;
    pLane->field_0x209C = 5.0f;
    pLane->field_0x20A4 = 0.2f;
    pLane->field_0x20B8 = 0.2f;
    pLane->field_0x20BC = 0.5f;
    pLane->field_0x20C0 = 0.6f;
    pLane->field_0x20C4 = 1.0f;
}

/**
 * @brief Flags object reached from Unk80342E9C::p04
 */
struct Unk80342E9CFlags {
    char unk00[0x7];         // at 0x00
    u8 field_07;             // at 0x07
    char unk08[0x17 - 0x08];  // at 0x08
    u8 field_17;             // at 0x17
    char unk18[0x19 - 0x18];  // at 0x18
    u8 field_19;             // at 0x19
    u8 field_1A;             // at 0x1A
    char unk1B[0x22 - 0x1B];  // at 0x1B
    u8 field_22;             // at 0x22
};

/**
 * @brief Animation state object reached from Unk80342E9C::p10
 */
struct Unk80342E9CState {
    char unk00[0x328];        // at 0x00
    s32 field_328;           // at 0x328
    s32 field_32C;           // at 0x32C
    char unk330[0x334 - 0x330]; // at 0x330
    u8 field_334;            // at 0x334
};

/**
 * @brief Selection object reached from Unk80342E9C::p14
 */
struct Unk80342E9CSelect {
    char unk00[0xAC];        // at 0x00
    u8 unk_AC;               // at 0xAC
    u8 unk_AD;               // at 0xAD
    char unkAE[0xAF - 0xAE];  // at 0xAE
    u8 unk_AF;               // at 0xAF
    u8 unk_B0;               // at 0xB0
    char unkB1[0xD0 - 0xB1];  // at 0xB1
    u32 field_D0;            // at 0xD0
};

/**
 * @brief Object fn_80342E9C updates
 *
 * The same object the scene state machine in RPBow_803433E4.cpp drives; only the
 * members this function touches are modeled here.
 */
struct Unk80342E9C {
    char unk00[0x4];             // at 0x00
    Unk80342E9CFlags* p04;       // at 0x04
    char unk08[0x8];             // at 0x08
    Unk80342E9CState* p10;      // at 0x10
    Unk80342E9CSelect* p14;     // at 0x14
    char unk18[0x4];             // at 0x18
    LaneContext* p1C;            // at 0x1C
    char unk20[0x4];             // at 0x20
    RPBowObstacleManager* p24;   // at 0x24
    void* p28;                   // at 0x28
    char unk2C[0x1C7D4 - 0x2C];   // at 0x2C
    s32 field_1C7D4;             // at 0x1C7D4
    s32 field_1C7D8;             // at 0x1C7D8
    u8 field_1C7DC;              // at 0x1C7DC
    char unk1C7DD[0x1C7EC - 0x1C7DD]; // at 0x1C7DD
    u8 field_1C7EC;              // at 0x1C7EC
    u8 field_1C7ED;              // at 0x1C7ED
    u8 field_1C7EE;              // at 0x1C7EE
    char unk1C7EF[0x1C808 - 0x1C7EF]; // at 0x1C7EF
    u8 field_1C808;              // at 0x1C808
};

/**
 * @brief Updates the lane's pin state machine, obstacle checks and sound
 *
 * @param p Object the scene state machine drives
 */
// TODO(fork): 97.77% registers: the sound block allocates r27-r31 differently; the
// structure matches up to instruction 195 of 338.
extern "C" void fn_80342E9C(Unk80342E9C* p) {
    u8* q;
    int flag;

    if (p->field_1C7D8 == 0) {
        if (p->field_1C7EE == 0) {
            LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }
        q = (u8*)p->p04;
        q[7] = 1;
        q[0x22] = 0;
        p->field_1C808 = 0;
    }

    ResetPinSetterState(p->p1C, 0);
    flag = 0;

    if (p->field_1C7EE != 0) {
        if (p->field_1C7D8 == 0) {
            q = (u8*)p->p04;
            q[0x1A] = 1;
            q[0x22] = 0;
        }
        if (p->field_1C7D8 > 0xB4) {
            flag = 1;
        }
        goto L_803431C0;
    } else if (p->p14->unk_AF != 0) {
        if (p->field_1C7D8 == 0) {
            if (p->field_1C7EC == 0) {
                Unk80342E9CState* pState = p->p10;
                if (pState->field_328 != 0x11) {
                    pState->field_328 = 0x11;
                    pState->field_32C = -1;
                    pState->field_334 = 0;
                }
            } else {
                Unk80342E9CState* pState = p->p10;
                if (pState->field_328 != 0x10) {
                    pState->field_328 = 0x10;
                    pState->field_32C = -1;
                    pState->field_334 = 0;
                }
            }
            LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        } else if (p->p1C->throwContext.flag_0xF9 != 0) {
            q = (u8*)p->p04;
            q[0x17] = 1;
            q[0x22] = 0;
        }
    } else if (p->field_1C7D8 == 0) {
        if (p->field_1C7EC == 0) {
            Unk80342E9CState* pState = p->p10;
            if (pState->field_328 != 0x11) {
                pState->field_328 = 0x11;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        } else {
            Unk80342E9CState* pState = p->p10;
            if (pState->field_328 != 0x10) {
                pState->field_328 = 0x10;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        }
        LaneContext* pLane = p->p1C;
        pLane->throwContext.flag_0xAC = 1;
        pLane->throwContext.flag_0x58 = 0;
        pLane->throwContext.field_0x104 = 0;
        q = (u8*)p->p04;
        q[0x1A] = 1;
        q[0x22] = 0;
    }

L_803430AC:
    if (fn_80324B10(p->p1C) != 0 && p->field_1C7D8 > 0x78) {
        flag = 1;
    }

    nw4r::math::VEC3 vec(p->p1C->throwContext.ballMtx.m[0][3],
                         p->p1C->throwContext.ballMtx.m[1][3],
                         p->p1C->throwContext.ballMtx.m[2][3]);
    int r29 = p->p24->CheckObstacleCollision(p->p14->field_D0, &vec);
    p->p1C->throwContext.flag_0xD0 = (u8)r29;

    if (p->field_1C808 != 0 && r29 == 0) {
        if (p->p14->unk_AF != 0) {
            nw4r::math::VEC3 vec2(p->p1C->throwContext.ballMtx.m[0][3],
                                  p->p1C->throwContext.ballMtx.m[1][3],
                                  p->p1C->throwContext.ballMtx.m[2][3]);
            if (p->p24->CheckObstaclePassed(p->p14->field_D0, &vec2) != 0) {
                q = (u8*)p->p04;
                q[0x17] = 1;
                q[0x22] = 0;
            }
        }
    }

    if (p->field_1C808 == 0 && r29 != 0) {
        // TODO(fork): the sound object's slot 0x60; its class is not modeled yet
        u8* s = (u8*)p->p1C->pBallSound;
        ((void (*)(void*, int, int)) * (u32*)(*(u32*)(s + 0x78) + 0x60))(s, 0, 0);
    }
    p->field_1C808 = (u8)r29;

L_803431C0:
    if (p->field_1C7DC != 0) {
        flag = 0;
    }

    if (p->field_1C7D8 > 5 && fn_80347AC4(p->p28) != 0) {
        u32 remote = fn_80347B0C(p->p28);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (const char*)lbl_803930E8, remote);
        remote = fn_80347B0C(p->p28);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (const char*)lbl_803930E8 + 0x23, remote);
        flag = 1;
    }

    if (flag != 0) {
        if (p->p14->unk_AC != 0) {
            if (p->p14->unk_B0 != 0) {
                p->field_1C7D4 = 5;
                p->field_1C7D8 = -1;
            } else {
                p->field_1C7D4 = 6;
                p->field_1C7D8 = -1;
            }
        } else if (p->p14->unk_AD != 0) {
            p->field_1C7D4 = 1;
            p->field_1C7D8 = -1;
        } else {
            p->field_1C7D4 = 2;
            p->field_1C7D8 = -1;
        }
        q = (u8*)p->p04;
        q[7] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x19] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x17] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1A] = 0;
        q[0x22] = 0;
        p->field_1C7ED = 0;
    }
}

/**
 * @brief Destroys and optionally frees the specified lane
 *
 * @param pLane Lane to destroy
 * @param freeFlag Whether the lane should be freed
 * @return Destroyed lane
 */
extern "C" LaneContext* fn_80342E0C(LaneContext* pLane, int freeFlag) {
    if (pLane != NULL) {
        // The destructor this wraps tests the pointer it receives a second time
        if (pLane != NULL) {
            __destroy_arr(pLane->unkDB8, (void*)fn_803154C4, 0x108, 0xF);
            __destroy_arr(pLane->unk20, (void*)fn_80315520, 0xE8, 0xF);
            __dt__18IRPSysHostIOSocketFv(pLane, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pLane);
        }
    }

    return pLane;
}

} // namespace Bowling
