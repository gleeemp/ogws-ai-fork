#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! Frames to wait before the fielders go on
f32 lbl_804BE798 = 50.0f;

struct RPBsbVec {
    f32 x;
    f32 y;
    f32 z;
};

//! Retail runs an empty initialiser for this file; what it built is not known
static nw4r::math::VEC3 sUnused;

// Declarations of functions defined in other units
extern "C" void fn_802573EC(void* pOut, void* pA, u32 b);
extern "C" void fn_801BEB18(void* pOut);
extern "C" void fn_80262D54(void* pObj, f32 arg);
extern "C" void fn_8024F074(void* pObj);
extern "C" void fn_8024F00C(void* pObj);
extern "C" void fn_80263158(void* pObj);
extern "C" s32 fn_802628DC(void* pObj);
extern "C" s32 fn_80262930(void* pObj);
extern "C" void fn_802629F0(void* pObj);
extern "C" void fn_802630E8(void* pObj, void* pArg);

/**
 * @brief Initializes the batting state data
 */
Unk803C7548::Unk803C7548() {
    f32 zero = 0.0f;

    mUnk4 = 0;
    mUnk8 = 0;
    mUnkC = zero;
    mUnk10 = 0;
    mpUnk38 = 0;
    mpUnk3C = 0;
    mpUnk14[0] = 0;
    mpUnk14[1] = 0;
    mpUnk14[2] = 0;
    mpUnk14[3] = 0;
    mpUnk14[4] = 0;
    mpUnk14[5] = 0;
    mpUnk14[6] = 0;
    mpUnk14[7] = 0;
    mpUnk14[8] = 0;
}

/**
 * @brief Destructor
 */
Unk803C7548::~Unk803C7548() {}

extern "C" void fn_80289FE8(Unk803C7548* pObj, u32 arg) {
    pObj->mpUnk38 = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80289FD8(Unk803C7548* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk14[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80289FCC(Unk803C7548* pObj) {
    pObj->mUnk4 = 0;
}

/**
 * @brief Resets every pane's batting vector
 */
extern "C" void fn_80289F24(Unk803C7548* pObj) {
    f32 zero = 0.0f;
    RPBsbVec v;

    v.x = zero;
    v.y = zero;
    v.z = zero;
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        ((RPBsbBattingSubObjVt*)pInner)->unk2C();
        pInner->mUnk170.x = v.x;
        pInner->mUnk170.y = v.y;
        pInner->mUnk170.z = v.z;
    }
    pObj->mUnk10 = 0;
}

/**
 * @brief Updates every pane and advances the batting state machine
 */
void Unk803C7548::calc(f32 step) {
    s32 flag = 0;

    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = mpUnk14[i];
        fn_80262D54(pInner, step);
        if (fn_802628DC(pInner) != 0) {
            flag = 1;
        }
    }
    switch (mUnk4) {
    case 0:
        if (flag != 0) {
            fn_8024F074(mpUnk3C);
            mUnk4++;
        }
        break;
    case 1:
        if (flag == 0) {
            f32 value = 0.0f;
            mUnk4++;
            mUnkC = value;
        }
        break;
    case 2:
        if (mUnkC > lbl_804BE798) {
            fn_8024F00C(mpUnk3C);
            mUnk10 = 0;
            mUnk4 = 0;
        }
        break;
    }
    mUnkC = mUnkC + step;
}

/**
 * @brief Releases each attached pane
 */
void Unk803C7548::draw() {
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = mpUnk14[i];
        if (pInner != NULL && fn_80262930(pInner) != 0) {
            fn_802629F0(pInner);
        }
    }
}

/**
 * @brief Copies the batting matrix into each pane
 */
extern "C" void fn_80289CC0(Unk803C7548* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, pObj->mpUnk38, pObj->mUnk8);
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        for (int j = 0; j < 12; j++) {
            pInner->mUnk7C[j] = mtx[j];
        }
        fn_80263158(pInner);
    }
}

/**
 * @brief Finds the pane with the given id and hands it the argument
 */
extern "C" void fn_80289B44(Unk803C7548* pObj, s32 arg, void* pArg, s32 group) {
    RPBsbBattingSubObj* pSlot = NULL;

    pObj->mUnk10 = 1;
    for (int i = 0; i < 9; i++) {
        pSlot = pObj->mpUnk14[i];
        if (arg == pSlot->mUnk10C) {
            break;
        }
    }
    fn_802630E8(pSlot, pArg);

    if (group != 0) {
        for (s32 id = 1; id <= 3; id++) {
            bool found = false;
            for (int i = 0; i < 9; i++) {
                RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
                if (id == pInner->mUnk40C) {
                    fn_802630E8(pInner, pArg);
                    found = true;
                    break;
                }
            }
            if (!found) {
                break;
            }
        }
    } else {
        for (int i = 0; i < 9; i++) {
            RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
            if (fn_80262930(pInner) != 0) {
                fn_802630E8(pInner, pArg);
            }
        }
    }
}

/**
 * @brief Tests whether any pane is visible
 */
extern "C" s32 fn_80289ACC(Unk803C7548* pObj) {
    RPBsbBattingSubObj* pInner;
    for (int i = 0; i < 9; i++) {
        pInner = pObj->mpUnk14[i];
        if (fn_802628DC(pInner) != 0 && pInner->mUnk3FF != 0) {
            return 1;
        }
    }
    return 0;
}
