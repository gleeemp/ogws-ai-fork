#include <Pack/RPUtility.h>

/**
 * @brief Unused stub
 */
extern "C" void fn_801C2970() {}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pBlock Object to destroy
 * @param size Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_801C2974(void* pBlock, int size) {
    if (pBlock != NULL) {
        if (size > 0) {
            ::operator delete(pBlock);
        }
    }

    return pBlock;
}
