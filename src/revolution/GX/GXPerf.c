#include <revolution/GX.h>

/**
 * @brief Clears the current performance metrics
 */
void GXClearGPMetric(void) {
    __cpReg[2] = 4;
}
