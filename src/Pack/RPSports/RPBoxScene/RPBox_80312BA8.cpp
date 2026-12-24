#include <revolution/MTX/mtx.h>
#include <types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

// Extern Data
// The two values the reset needs are the ones the previous file keeps in its pool.
extern const f32 lbl_804C5A50;
extern const f32 lbl_804C5A5C;
extern const char* lbl_804C5A30;
extern const char* lbl_804C5A34;
extern const char* lbl_804C5A38;
extern const char* lbl_804C5A3C;
extern const char* lbl_804C5A40;
extern const char* lbl_804C5A44;
extern const char* lbl_804C5A48;
extern const char* lbl_804C5A4C;

/**
 * @brief Destructor
 */
Unk80311DB8::~Unk80311DB8() {}

/**
 * @brief Destructor
 */
Unk80311DB8Sub::~Unk80311DB8Sub() {}

/**
 * @brief Creates the effects held by the specified object
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effects
 * @param kind Which set of effects to create
 */
void Unk80311DB8Sub::init(u32 drawGroup, s32 kind) {
    mpp6C = new RPSysEffect*[2];
    mp70 = new RPSysEffect*[2];

    if (kind == 1) {
        const char* names0[2] = {lbl_804C5A30, lbl_804C5A34};

        for (int i = 0; i < 2; i++) {
            mpp6C[i] = new RPSysEffect(names0[i], drawGroup, 0);
        }

        const char* names1[2] = {lbl_804C5A38, lbl_804C5A3C};

        for (int i = 0; i < 2; i++) {
            mp70[i] = new RPSysEffect(names1[i], drawGroup, 0);
        }
    } else {
        const char* names2[2] = {lbl_804C5A40, lbl_804C5A44};

        for (int i = 0; i < 2; i++) {
            mpp6C[i] = new RPSysEffect(names2[i], drawGroup, 0);
        }

        const char* names3[2] = {lbl_804C5A48, lbl_804C5A4C};

        for (int i = 0; i < 2; i++) {
            mp70[i] = new RPSysEffect(names3[i], drawGroup, 0);
        }
    }
}

/**
 * @brief Resets the state of the specified object
 */
extern "C" void fn_80312D0C(Unk80311DB8Sub* pObj) {
    pObj->m38.x = lbl_804C5A5C;
    pObj->m38.y = lbl_804C5A5C;
    pObj->m38.z = lbl_804C5A5C;
    pObj->m44.x = lbl_804C5A5C;
    pObj->m44.y = lbl_804C5A5C;
    pObj->m44.z = lbl_804C5A5C;
    pObj->m50 = 0xFF;
    pObj->m58 = 2;
    pObj->m54 = lbl_804C5A50;
    pObj->m34 = 0;

    PSMTXIdentity(pObj->m4);

    for (u8 i = 0; i < 2; i++) {
        pObj->mpp6C[i]->forceKill();
    }
}

/**
 * @brief Updates the effects held by the specified object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80312BA8(Unk80311DB8Sub* pObj) {
    f32 scale1;
    f32 scale0;
    nw4r::math::VEC3 vec0;
    nw4r::math::VEC3 vec1;

    scale0 = 55.0f;
    scale1 = 50.0f;

    for (u8 i = 0; i < 2; i++) {
        if (i == 0) {
            f32 scale = scale0 * pObj->m54;

            vec0.x = scale;
            vec0.y = scale;
            vec0.z = scale;

            pObj->mp70[i]->setScale(vec0);
        } else {
            f32 scale = scale1 * pObj->m54;

            vec1.x = scale;
            vec1.y = scale;
            vec1.z = scale;

            pObj->mp70[i]->setScale(vec1);
        }

        if (i == 0) {
            pObj->mp70[i]->setPos(pObj->m38);
        } else {
            pObj->mp70[i]->setPos(pObj->m60);
        }

        pObj->mp70[i]->setDisableDraw(pObj->m34 == 0);
        pObj->mp70[i]->update();
    }
}
