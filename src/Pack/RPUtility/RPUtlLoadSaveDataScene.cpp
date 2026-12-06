#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <nw4r/lyt.h>

// Retail symbols with no reconstructed declaration yet.
extern "C" {
extern RPSysSceneMgr* spInstance__13RPSysSceneMgr;
extern RPSysSaveDataMgr* spInstance__16RPSysSaveDataMgr;
extern RPSysKokeshiManager* spInstance__19RPSysKokeshiManager;
extern u32 lbl_804BF5A0;
void fn_801A40BC(void* p, int a, int b, int c, int d, ...);
void fn_801BD9F4(void* a, void* b, void* c);
int fn_801CCB70(void* pArr, int index);
int fn_801CCB94(void* pArr, int index);
void fn_801CCBA0(void* pArr, int index, u32 value);
void fn_801CCBB8(void* pArr);
}

/**
 * @brief Reads the value at a byte offset of an unknown object
 */
static inline u32 Read32(void* p, u32 ofs) {
    return *(u32*)((u8*)p + ofs);
}

/**
 * @brief Writes a value at a byte offset of an unknown object
 */
static inline void Write32(void* p, u32 ofs, u32 value) {
    *(u32*)((u8*)p + ofs) = value;
}

/**
 * @brief Stand-in class reproducing the vtable layout of the scene
 * @details Only the virtual function slots are needed; they are never defined.
 */
class VtScene {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
};

/**
 * @brief Field view of the scene object
 */
struct SceneFields {
    u8 pad00[0x8];               // at 0x0
    void* pane;                  // at 0x8
    s32 unkC;                    // at 0xC
    RPSysLytAnmObj* anmObjs[8];   // at 0x10
    s32 unk30;                   // at 0x30
    u8 pad34[0x80];              // at 0x34
    u8 b4;                       // at 0xB4
    u8 b5;                       // at 0xB5
    u8 b6;                       // at 0xB6
    u8 b7;                       // at 0xB7
    u32 b8;                      // at 0xB8
};

/**
 * @brief Field view of a layout animation object
 */
struct AnmObjFields {
    u8 pad00[0x4];  // at 0x0
    u8 unk4;        // at 0x4
    u8 unk5;        // at 0x5
    u16 unk6;       // at 0x6
    s16 unk8;       // at 0x8
    s16 unkA;       // at 0xA
    u16 unkC;       // at 0xC
    u8 pad0E[0x6];  // at 0xE
    f32 frame;      // at 0x14
};

extern "C" void fn_801CB500() {}

extern "C" void fn_801CB504(void* self, u32 flag) {
    u8* p = (u8*)Read32(self, 0x8);
    p[0xB7] = (p[0xB7] & 0xFE) | flag;
}

extern "C" void fn_801CB51C(void* self, int index, u32 value) {
    fn_801CCBA0((u8*)self + 0x74, index, value);
}

extern "C" void fn_801CB524(void* self, int index, u32 value) {
    fn_801CCBA0((u8*)self + 0x34, index, value);
}

extern "C" s32 fn_801CB52C(void* self) {
    s32 index = ((SceneFields*)self)->unkC;
    if (index != -1) {
        u8* p = (u8*)((SceneFields*)self)->anmObjs[index];
        return *(s16*)(p + 0xA) - *(s16*)(p + 8);
    }
    return 0;
}

extern "C" u32 fn_801CB55C(void* self) {
    return Read32(self, 0x4);
}

extern "C" u32 fn_801CB564(void* self) {
    return Read32(self, 0x8);
}

extern "C" void fn_801CB56C(void* self, u32 value) {
    Write32(self, 0x4, value);
}

extern "C" void fn_801CB574(void* self, u32 value) {
    Write32(self, 0x8, value);
}

extern "C" void fn_801CB57C(void* self, int index, u32 value) {
    *(u32*)((u8*)self + index * 4 + 0x10) = value;
}

extern "C" bool fn_801CB58C(void* self, s32 index, RPSysLayout* pLayout) {
    SceneFields* p = (SceneFields*)self;
    if (p->unkC == index) {
        return false;
    }
    for (int i = 0; i < 8; i++) {
        if (p->anmObjs[i] != NULL) {
            ((AnmObjFields*)p->anmObjs[i])->frame = 0.0f;
            ((AnmObjFields*)p->anmObjs[i])->unk6 = 0;
        }
    }
    s32 old = p->unkC;
    p->unkC = index;
    if (index == 2 || index == 6) {
        pLayout->unbindAnmObj(p->anmObjs[index]);
        ((AnmObjFields*)p->anmObjs[index])->unk4 = 1;
        ((AnmObjFields*)p->anmObjs[index])->frame = -1.0f;
        p->anmObjs[index]->play(
            (s16)(int)(p->anmObjs[index]->getFrameMax() - 1.0f));
        if (p->b6 == 1) {
            s32 frame;
            if (old == 1) {
                frame = (s32)((AnmObjFields*)p->anmObjs[1])->frame;
            } else if (old == 5) {
                frame = (s32)((AnmObjFields*)p->anmObjs[5])->frame;
            }
            ((AnmObjFields*)p->anmObjs[index])->frame = (f32)frame;
        } else if (fn_801CCB94((u8*)self + 0x74, index)) {
            ((AnmObjFields*)p->anmObjs[index])->frame =
                (f32)fn_801CCB70((u8*)self + 0x74, index);
        }
        if (p->b5) {
            RPSysLayout::forceBindAnmObjToPane(
                p->anmObjs[index], (nw4r::lyt::Pane*)p->pane, true);
        } else {
            RPSysLayout::bindAnmObjToPane(
                p->anmObjs[index], (nw4r::lyt::Pane*)p->pane, true);
        }
        return true;
    }
    pLayout->unbindAnmObj(p->anmObjs[index]);
    if (fn_801CCB94((u8*)self + 0x34, index)) {
        ((AnmObjFields*)p->anmObjs[index])->unkC =
            (u16)fn_801CCB70((u8*)self + 0x34, index);
        ((AnmObjFields*)p->anmObjs[index])->unk4 = 2;
    } else {
        ((AnmObjFields*)p->anmObjs[index])->unk4 = 0;
    }
    ((AnmObjFields*)p->anmObjs[index])->frame =
        (f32)((AnmObjFields*)p->anmObjs[index])->unk8;
    ((AnmObjFields*)p->anmObjs[index])->unk5 = 0;
    ((AnmObjFields*)p->anmObjs[index])->unk6 = 1;
    if (p->b6 == 1) {
        s32 frame;
        if (old == 2 && index == 1) {
            frame = (s32)((AnmObjFields*)p->anmObjs[2])->frame;
        } else if (old == 6 && index == 5) {
            frame = (s32)((AnmObjFields*)p->anmObjs[6])->frame;
        }
        ((AnmObjFields*)p->anmObjs[index])->frame = (f32)frame;
    } else if (fn_801CCB94((u8*)self + 0x74, index)) {
        ((AnmObjFields*)p->anmObjs[index])->frame =
            (f32)fn_801CCB70((u8*)self + 0x74, index);
    } else {
        ((AnmObjFields*)p->anmObjs[index])->frame = 0.0f;
    }
    if (p->b5) {
        RPSysLayout::forceBindAnmObjToPane(
            p->anmObjs[index], (nw4r::lyt::Pane*)p->pane, true);
    } else {
        RPSysLayout::bindAnmObjToPane(p->anmObjs[index],
                                      (nw4r::lyt::Pane*)p->pane, true);
    }
    if (p->b4 == 1) {
        RPSysLayout::becomeYoungestChild((nw4r::lyt::Pane*)p->pane);
    }
    return true;
}

extern "C" void lbl_803C1B88();

extern "C" bool fn_801CB9A0(void* self, EGG::Vector2f* pPoint,
                           RPSysLayout* pLayout) {
    if (pLayout == NULL) {
        return false;
    }
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)Read32(self, 0x4);
    if (pPane == NULL) {
        return false;
    }
    return pLayout->isInsideBounding(RPSysLayout::castToBounding(pPane),
                                     *pPoint);
}

extern "C" void fn_801CBA0C(void* self, RPSysLayout* pLayout) {
    SceneFields* p = (SceneFields*)self;
    if (p->anmObjs[p->unk30] != NULL) {
        p->unkC = p->unk30;
        pLayout->unbindAnmObj(p->anmObjs[p->unk30]);
        ((AnmObjFields*)p->anmObjs[p->unk30])->frame = (f32)p->b8;
        *(u16*)((u8*)p->anmObjs[p->unk30] + 6) = 0;
        if (p->b5) {
            RPSysLayout::forceBindAnmObjToPane(
                p->anmObjs[p->unk30], (nw4r::lyt::Pane*)Read32(self, 8),
                true);
        } else {
            RPSysLayout::bindAnmObjToPane(
                p->anmObjs[p->unk30], (nw4r::lyt::Pane*)Read32(self, 8),
                true);
        }
    }
}

extern "C" void* fn_801CBB00(void* self) {
    Write32(self, 0, (u32)&lbl_803C1B88);
    fn_801CCBB8((u8*)self + 0x34);
    fn_801CCBB8((u8*)self + 0x74);
    Write32(self, 0x10, 0);
    Write32(self, 0x14, 0);
    Write32(self, 0x18, 0);
    Write32(self, 0x1C, 0);
    Write32(self, 0x20, 0);
    Write32(self, 0x24, 0);
    Write32(self, 0x28, 0);
    Write32(self, 0x2C, 0);
    Write32(self, 0x4, 0);
    Write32(self, 0x8, 0);
    Write32(self, 0xC, (u32)-1);
    *(u8*)((u8*)self + 0xB6) = 0;
    *(u8*)((u8*)self + 0xB4) = 1;
    *(u8*)((u8*)self + 0xB5) = 1;
    Write32(self, 0x30, 2);
    Write32(self, 0xB8, 0);

    return self;
}

extern "C" void fn_801CBAF0() {}
extern "C" void fn_801CBAF4() {}
extern "C" void fn_801CBAF8() {}
extern "C" void fn_801CBAFC() {}
extern "C" void fn_801CBE70() {}

extern "C" s32 fn_801CBE74(f32* a, f32* b, f32* m, f32* ext, f32* pOut) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];
    f32 t1 = m[2] * dz + (m[0] * dx + m[1] * dy);
    f32 t2 = m[5] * dz + (m[3] * dx + m[4] * dy);
    f32 t3 = m[8] * dz + (m[6] * dx + m[7] * dy);
    f32 sp8, spC, sp10;
    f32 tMin;
    if (t1 >= ext[0]) {
        return 0;
    }
    if (t1 <= -ext[0]) {
        return 0;
    }
    if (t2 >= ext[1]) {
        return 0;
    }
    if (t2 <= -ext[1]) {
        return 0;
    }
    if (t3 >= ext[2]) {
        return 0;
    }
    if (t3 <= -ext[2]) {
        return 0;
    }
    if (t1 >= 0.0f) {
        tMin = ext[0] - t1;
        sp8 = 1.0f;
    } else {
        tMin = ext[0] + t1;
        sp8 = -1.0f;
    }
    f32 tY;
    if (t2 >= 0.0f) {
        tY = ext[1] - t2;
        spC = 1.0f;
    } else {
        tY = ext[1] + t2;
        spC = -1.0f;
    }
    f32 tZ;
    if (t3 >= 0.0f) {
        tZ = ext[2] - t3;
        sp10 = 1.0f;
    } else {
        tZ = ext[2] + t3;
        sp10 = -1.0f;
    }
    if (tMin <= tY) {
        spC = 0.0f;
        if (tMin <= tZ) {
            sp10 = 0.0f;
        } else {
            tMin = tZ;
            sp8 = 0.0f;
        }
    } else {
        tMin = tY;
        sp8 = 0.0f;
        if (tY <= tZ) {
            sp10 = 0.0f;
        } else {
            spC = 0.0f;
            tMin = tZ;
        }
    }
    fn_801BD9F4(pOut, m, &sp8);
    pOut[3] = tMin;
    return 1;
}

extern "C" void fn_801CC0BC() {
    spInstance__13RPSysSceneMgr->returnToMenu(false);
}

extern "C" void fn_801CC0C8(void* self) {
    void* pMgr = (void*)Read32(self, 0x50);
    if ((s32)Read32(pMgr, 0x90) != 6) {
        return;
    }
    ((VtScene*)self)->v38();
}

extern "C" void fn_801CC0EC(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((VtScene*)self)->v29();
        break;
    case 3:
        ((VtScene*)self)->v35();
        break;
    }
}

extern "C" void fn_801CC12C(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((RPSysSaveDataMgr*)Read32(self, 0x4C))->setSaveDisable(true);
        ((VtScene*)self)->v26();
        break;
    case 3:
        ((VtScene*)self)->v38();
        break;
    }
}

extern "C" void fn_801CC1A8(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((VtScene*)self)->v38();
        break;
    case 3:
        ((VtScene*)self)->v35();
        break;
    }
}

extern "C" void fn_801CC1E8(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((VtScene*)self)->v38();
        break;
    case 3:
        ((VtScene*)self)->v35();
        break;
    }
}

extern "C" void fn_801CC228(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((RPSysSaveDataMgr*)Read32(self, 0x4C))->setSaveDisable(true);
        ((VtScene*)self)->v26();
        break;
    case 3:
        ((VtScene*)self)->v38();
        break;
    }
}

extern "C" void fn_801CC2A4(void* self) {
    if ((s32)Read32((void*)Read32(self, 0x50), 0x90) != 6) {
        return;
    }
    ((VtScene*)self)->v38();
}

extern "C" void fn_801CC2C8(void* self) {
    if ((s32)Read32((void*)Read32(self, 0x50), 0x90) != 6) {
        return;
    }
    ((VtScene*)self)->v26();
}

extern "C" void fn_801CC2EC(void* self) {
    if (!((RPSysSaveDataMgr*)Read32(self, 0x4C))->isNandAccessFinish()) {
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isPackFileExist()) {
        ((VtScene*)self)->v30();
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isErrorOccured()) {
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -3) {
            ((VtScene*)self)->v37();
            return;
        }
        ((VtScene*)self)->v32();
        return;
    }
    ((VtScene*)self)->v32();
}

extern "C" void fn_801CC3B0(void* self) {
    switch ((s32)Read32((void*)Read32(self, 0x50), 0x90)) {
    case 2:
        ((VtScene*)self)->v29();
        break;
    case 3:
        ((VtScene*)self)->v35();
        break;
    }
}

extern "C" void fn_801CC3F0(void* self) {
    if (!((RPSysSaveDataMgr*)Read32(self, 0x4C))->isNandAccessFinish()) {
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isNandMemoryExist()) {
        ((VtScene*)self)->v28();
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isErrorOccured()) {
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -3) {
            ((VtScene*)self)->v37();
            return;
        }
        ((VtScene*)self)->v32();
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getNandCheckAnswer() & 1 ||
        ((RPSysSaveDataMgr*)Read32(self, 0x4C))->getNandCheckAnswer() & 4) {
        ((VtScene*)self)->v33();
        return;
    }
    ((VtScene*)self)->v34();
}

extern "C" void fn_801CC4EC(void* self) {
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isSaveFileBroken()) {
        ((VtScene*)self)->v36();
    } else {
        ((VtScene*)self)->v26();
    }
}

extern "C" void fn_801CC550(void* self) {
    if (!((RPSysSaveDataMgr*)Read32(self, 0x4C))->isNandAccessFinish()) {
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isErrorOccured()) {
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -3) {
            ((VtScene*)self)->v37();
            return;
        }
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -4) {
            ((VtScene*)self)->v32();
            return;
        }
        ((VtScene*)self)->v36();
    } else {
        ((VtScene*)self)->v25();
    }
}

extern "C" void fn_801CC614(void* self) {
    if (!((RPSysSaveDataMgr*)Read32(self, 0x4C))->isNandAccessFinish()) {
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isPackFileExist()) {
        ((VtScene*)self)->v24();
        return;
    }
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->isErrorOccured()) {
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -3) {
            ((VtScene*)self)->v37();
            return;
        }
        if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->getErrorCode() == -4) {
            ((VtScene*)self)->v32();
            return;
        }
        ((VtScene*)self)->v36();
        return;
    }
    ((VtScene*)self)->v27();
}

extern "C" void fn_801CC700(void* self) {
    u32 state = Read32(spInstance__19RPSysKokeshiManager, 0x40);
    switch (state) {
    case 0:
        ((VtScene*)self)->v23();
        break;
    case 1:
        ((VtScene*)self)->v31();
        break;
    case 2:
        ((VtScene*)self)->v37();
        break;
    }
}

extern "C" void fn_801CC760(void* self) {
    Write32(self, 0x44, 0x10);
}

extern "C" void fn_801CC76C(void* self) {
    Write32(self, 0x44, 0xF);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0xAA, 0, 0);
}

extern "C" void fn_801CC790(void* self) {
    Write32(self, 0x44, 0xE);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0x64, 0, 0);
}

extern "C" void fn_801CC7B4(void* self) {
    Write32(self, 0x44, 0xD);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0x65, 0, 0);
}

extern "C" void fn_801CC7D8(void* self) {
    Write32(self, 0x44, 0xC);
    u32 num = ((RPSysSaveDataMgr*)Read32(self, 0x4C))->getSaveFileNum();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(num, buffer, 0x10, 0);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0x6E, 0, 1, buffer);
}

extern "C" void fn_801CC840(void* self) {
    Write32(self, 0x44, 0xB);
    u32 size = ((RPSysSaveDataMgr*)Read32(self, 0x4C))->getUserBlockSize();
    wchar_t buffer[16];
    RPSysStringUtility::GetStringHalfSizeNumber(size, buffer, 0x10, 0);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0x68, 0, 1, buffer);
}

extern "C" void fn_801CC8A8(void* self) {
    Write32(self, 0x44, 0xA);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0x35, 0, 0);
}

extern "C" void fn_801CC8CC(void* self) {
    Write32(self, 0x44, 9);
    fn_801A40BC((void*)Read32(self, 0x50), 1, 0xA0, 0, 0);
}

extern "C" void fn_801CC8F0(void* self) {
    Write32(self, 0x44, 8);
    fn_801A40BC((void*)Read32(self, 0x50), 0, 0x6B, 0, 0);
}

extern "C" void fn_801CC914(void* self) {
    Write32(self, 0x44, 7);
    if (((RPSysSaveDataMgr*)Read32(self, 0x4C))->existPackFileSync() &&
        ((RPSysSaveDataMgr*)Read32(self, 0x4C))->isPackFileExist()) {
        ((RPSysSaveDataMgr*)Read32(self, 0x4C))->deletePackFileSync();
    }
    ((RPSysSaveDataMgr*)Read32(self, 0x4C))->createPackFileAsync();
}

extern "C" void fn_801CC974(void* self) {
    Write32(self, 0x44, 6);
    fn_801A40BC((void*)Read32(self, 0x50), 0, 0x69, 0, 1,
                (void*)Read32(self, 0x48));
}

extern "C" void fn_801CC9A0(void* self) {
    Write32(self, 0x44, 5);
    ((RPSysSaveDataMgr*)Read32(self, 0x4C))->existNandMemoryAsync();
}

extern "C" void fn_801CC9B0(void* self) {
    Write32(self, 0x44, 4);
}

extern "C" void fn_801CC9BC(void* self) {
    Write32(self, 0x44, 3);
}

extern "C" void fn_801CC9C8(void* self) {
    Write32(self, 0x44, 2);
    ((RPSysSaveDataMgr*)Read32(self, 0x4C))->loadAsync();
}

extern "C" void fn_801CC9D8(void* self) {
    Write32(self, 0x44, 1);
    ((RPSysSaveDataMgr*)Read32(self, 0x4C))->existPackFileAsync();
}

extern "C" void fn_801CC9E8(void* self) {
    Write32(self, 0x44, 0);
}

extern "C" void fn_801CC9F4(void* self) {
    ((VtScene*)self)->v22();
}

extern "C" void fn_801CCA04() {}
extern "C" void fn_801CCA08() {}

extern "C" void fn_801CCA0C(void* self) {
    switch (Read32(self, 0x44)) {
    case 0:
        ((VtScene*)self)->v39();
        break;
    case 1:
        ((VtScene*)self)->v40();
        break;
    case 2:
        ((VtScene*)self)->v41();
        break;
    case 3:
        ((VtScene*)self)->v42();
        break;
    case 4:
        ((VtScene*)self)->v43();
        break;
    case 5:
        ((VtScene*)self)->v44();
        break;
    case 6:
        ((VtScene*)self)->v45();
        break;
    case 7:
        ((VtScene*)self)->v46();
        break;
    case 8:
        ((VtScene*)self)->v47();
        break;
    case 9:
        ((VtScene*)self)->v48();
        break;
    case 10:
        ((VtScene*)self)->v49();
        break;
    case 11:
        ((VtScene*)self)->v50();
        break;
    case 12:
        ((VtScene*)self)->v51();
        break;
    case 13:
        ((VtScene*)self)->v52();
        break;
    case 14:
        ((VtScene*)self)->v53();
        break;
    case 15:
        ((VtScene*)self)->v54();
        break;
    case 16:
        ((VtScene*)self)->v55();
        break;
    default:
        return;
    }
}

extern "C" void fn_801CCB44() {}
extern "C" void fn_801CCB48() {}

extern "C" void fn_801CCB4C(void* self) {
    RPSysSaveDataMgr* pMgr = spInstance__16RPSysSaveDataMgr;
    Write32(self, 0x4C, (u32)pMgr);
    Write32(self, 0x50, lbl_804BF5A0);
    Write32(self, 0x48, 0);
    pMgr->setSaveDisable(false);
}
