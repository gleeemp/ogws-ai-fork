#include <Pack/types_pack.h>

//! Effect object whose virtual release function the effect lists call
//!
//! fabricated: name and body; the fields are the ones the function reads.
class UnkVirtObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

extern "C" void fn_80249068(void* pObj, u32 index, void* pArg);

/**
 * @brief Releases the effect objects owned by this object
 *
 * @param p Object to release
 */
extern "C" void fn_8024C728(u8* p) {
    fn_80249068(*(void**)(p + 0xE8), 0, *(void**)(p + 0x78));
    fn_80249068(*(void**)(p + 0xEC), 1, *(void**)(p + 0x7C));
    fn_80249068(*(void**)(p + 0xF0), 2, *(void**)(p + 0x80));
    fn_80249068(*(void**)(p + 0xF4), 3, *(void**)(p + 0x84));

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 0x10 + j * 4 + 4);

            if (pObj != NULL) {
                pObj->v1();
            }
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 4 + 0x54);

        if (pObj != NULL) {
            pObj->v1();
        }
    }
}
