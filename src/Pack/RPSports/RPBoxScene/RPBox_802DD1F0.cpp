#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802E5728(void* pObj);
extern "C" void fn_802E77B4(void* pObj);

/**
 * @brief Destroys the objects this unit owns
 *
 * @param pObj Object
 */
extern "C" void fn_802DD520(u8* pObj) {
    fn_802E5728(*(void**)(pObj + 0xB8));
    fn_802E77B4(*(void**)(pObj + 0xBC));
}
