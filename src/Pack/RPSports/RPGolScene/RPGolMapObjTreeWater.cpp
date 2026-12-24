#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

// Extern Functions
extern "C" {
extern void* lbl_804BF918;
char* fn_802AAD34(void* pManager, int index, const char* pFormat, ...);
void fn_802902CC(void* pMapObj);
void fn_80290778(void* pMapObj, void* pArg1, void* pArg2, u16 model, const char* pEnvName, int arg5,
                 int arg6, int arg7, int arg8, int arg9);
}


/**
 * @brief Creates the water tree's model and environment map and registers the object
 *
 * @param pMapObj Map object
 * @param pArg1 First registration parameter
 * @param pArg2 Second registration parameter
 * @param index Tree index
 */
extern "C" void fn_80296EAC(void* pMapObj, void* pArg1, void* pArg2, int index) {
    const char* pModelName = fn_802AAD34(lbl_804BF918, 0, "G3D/glf_tree%d.brres", index);
    RPGrpHandle model =
        RPGolResourceManager::createModel(pModelName, RPGolResourceManager::EArchive_GameCommon);

    const char* pEnvName = fn_802AAD34(lbl_804BF918, 0, "glf_tree%d_env", index);

    fn_80290778(pMapObj, pArg1, pArg2, model, pEnvName, 0, 0, 1, 0, 0);
}

/**
 * @brief Updates the water tree's model and submits it for drawing
 *
 * @param pMapObj Map object
 */
extern "C" void fn_80296EA8(void* pMapObj) {
    fn_802902CC(pMapObj);
}
