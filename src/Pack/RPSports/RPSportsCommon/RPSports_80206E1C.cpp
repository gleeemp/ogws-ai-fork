#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" void fn_80206A30(void* pObj, int freeFlag);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);

/**
 * @brief Destroys the array at offset 0x8 and optionally frees the object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802086DC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr(static_cast<u8*>(pObj) + 0x8, (void*)fn_80206A30, 0x24, 5);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
