#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>

// Extern Functions
extern "C" void fn_802E5728(IRPGrpModelCallback* pObj);
extern "C" void fn_802E77B4(Unk802E5B24Obj* pObj);

/**
 * @brief Creates the models and effects of the stage's two glove objects
 *
 * @param pObj Boxing stage
 */
extern "C" void fn_802DD520(RPBoxStage* pObj) {
    fn_802E5728(pObj->mpB8);
    fn_802E77B4(pObj->mpBC);
}
