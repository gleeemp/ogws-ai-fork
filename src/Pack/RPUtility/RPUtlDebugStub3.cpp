#include <Pack/RPUtility.h>

/**
 * @brief Frees the specified block if it was allocated with a positive size
 *
 * @param pBlock Memory block
 * @param size Size of the allocation
 * @return The memory block
 */
extern "C" void* fn_801C2EB4(void* pBlock, int size) {
    if (pBlock != NULL) {
        if (size > 0) {
            operator delete(pBlock);
        }
    }

    return pBlock;
}
