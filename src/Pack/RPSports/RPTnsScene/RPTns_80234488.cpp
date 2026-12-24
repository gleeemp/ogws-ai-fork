#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/types_pack.h>

/**
 * @brief Constructor, creates the states and the objects they work on
 */
Unk803C475C::Unk803C475C() {
    mpUnk1A4 = new Unk803C4750();
    mpUnk1A8 = new Unk803C4744();
    mpUnk1AC = new Unk803C4738();
    mpUnk1B0 = new Unk803C472C();
    mpUnk1B4 = new Unk803C4720();

    mpStates[0] = &mpUnk1A4->mUnk04;
    mpStates[1] = &mpUnk1A4->mUnk08;
    mpStates[2] = &mpUnk1A4->mUnk0C;
    mpStates[3] = &mpUnk1A4->mUnk10;
    mpStates[4] = &mpUnk1A4->mUnk14;
    mpStates[5] = &mpUnk1A4->mUnk18;
    mpStates[6] = &mpUnk1A8->mUnk04;
    mpStates[7] = &mpUnk1A8->mUnk08;
    mpStates[8] = &mpUnk1A8->mUnk0C;
    mpStates[9] = &mpUnk1A8->mUnk10;
    mpStates[10] = &mpUnk1A8->mUnk14;
    mpStates[11] = &mpUnk1A8->mUnk18;
    mpStates[12] = &mpUnk1A8->mUnk1C;
    mpStates[13] = &mpUnk1A8->mUnk20;
    mpStates[14] = &mpUnk1AC->mUnk04;
    mpStates[15] = &mpUnk1AC->mUnk08;
    mpStates[16] = &mpUnk1AC->mUnk0C;
    mpStates[17] = &mpUnk1AC->mUnk10;
    mpStates[18] = &mpUnk1AC->mUnk14;
    mpStates[19] = &mpUnk1B0->mUnk04;
    mpStates[20] = &mpUnk1B0->mUnk08;
    mpStates[21] = &mpUnk1B0->mUnk0C;
    mpStates[22] = &mpUnk1B0->mUnk10;
    mpStates[23] = &mpUnk1B0->mUnk14;
    mpStates[24] = &mpUnk1B4->mUnk04;
    mpStates[25] = &mpUnk1B4->mUnk08;
    mpStates[26] = &mpUnk1B4->mUnk0C;
    mpStates[27] = &mpUnk1B4->mUnk10;
    mpStates[28] = &mpUnk1B4->mUnk14;

    mpUnk178 = new Unk80227C3C();
    mpUnk180 = new Unk803C45E0();
    mpUnk184 = new Unk803C4638();
    mpUnk188 = new Unk803C48D0();

    mpUnk18C = mpUnk178;
    mpUnk194 = mpUnk180;
    mpUnk198 = mpUnk184;
    mpUnk19C = mpUnk188;
    mpUnk1A0 = mpUnk178;
}
