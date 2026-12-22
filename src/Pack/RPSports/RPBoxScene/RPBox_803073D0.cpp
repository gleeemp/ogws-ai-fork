#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

// Extern Data
extern Unk803075A4* lbl_804BF990;

/**
 * @brief Creates the four layout screens of the boxing HUD and initialises them
 *
 * @param pSelf Boxing HUD singleton
 */
extern "C" void fn_803073D0(Unk803075A4* pSelf) {
    pSelf->mp58 = new Unk803CA028;

    pSelf->mp60 = new Unk803C9FA0;

    pSelf->mp64 = new Unk803C9EC8;

    pSelf->mp68 = new Unk803CA120;

    pSelf->mp58->unk0C();
    pSelf->mp60->unk0C();
    pSelf->mp64->unk0C();
    pSelf->mp68->unk0C();
}

/**
 * @brief Destructor of the boxing HUD singleton
 */
Unk803075A4::~Unk803075A4() {}

/**
 * @brief Destroys the boxing HUD singleton
 */
extern "C" void fn_80307560() {
    delete lbl_804BF990;
    lbl_804BF990 = NULL;
}

/**
 * @brief Creates the boxing HUD singleton
 */
extern "C" void fn_803075A4() {
    lbl_804BF990 = new Unk803075A4;
}
