#include <Pack/RPUtility.h>

//! Signature of the deleting destructor the table below points at
typedef void* (*DeletingDtor)(void*, int);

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

/**
 * @brief Vtable of the stub object whose deleting destructor is fn_801C2EB4
 *
 * Two words of vtable header, then the one virtual the class has.
 */
DeletingDtor lbl_803C1900[4] = { NULL, NULL, fn_801C2EB4, NULL };
