#ifndef EGG_CORE_IBINARY_H
#define EGG_CORE_IBINARY_H
#include <egg/types_egg.h>

#include <egg/prim.h>
#include <decomp/decomp.h>

namespace EGG {

template <typename T> class IBinary {
public:
#pragma pack(push, 1)
    struct BinHeader {
        u8 magic[4]; // at 0x0
        u32 size;      // at 0x4
        u8 version;    // at 0x8
        u8 unk9[0x10 - 0x9];
    };

    struct Bin : BinHeader {
        typename T::BinData data;
    };
#pragma pack(pop)

    virtual void SetBinaryInner(const Bin& rBinary) = 0; // at 0x8
    virtual void GetBinaryInner(Bin* pBinary) const = 0; // at 0xC

    virtual const char* GetBinaryType() const = 0; // at 0x10
    virtual u32 GetBinarySize() const {
        return sizeof(T::Bin);
    }; // at 0x14

    virtual u8 GetVersion() const = 0; // at 0x18

    // The blank comment lines below keep the original line numbering of this
    // header: the asserts in SetBinary are at the same lines as the retail
    // build, so __LINE__ in the assert messages matches.















































    void SetBinary(const void* bin) DECOMP_DONT_INLINE;

    void GetBinary(void* bin) const DECOMP_DONT_INLINE;

    static void SetBinaryExtension(const char* pExtension) {
        spExtension = pExtension;
    }

private:
    static const char* spExtension;
};

// Outside the class on purpose: retail pools the strings of its asserts with
// those of the file that uses it, which it does not do for an inline function.
template <typename T> void IBinary<T>::SetBinary(const void* bin) {
#line 86
    EGG_ASSERT_MSG(bin, "bin");
    Bin* pBinary = (Bin*)bin;

    EGG_ASSERT_MSG(GetBinaryType()[0] == pBinary->magic[0]
            && GetBinaryType()[1] == pBinary->magic[1]
            && GetBinaryType()[2] == pBinary->magic[2]
            && GetBinaryType()[3] == pBinary->magic[3],
            "Not for this class.");

    SetBinaryInner(*pBinary);
}

// Outside the class on purpose: retail pools the strings of its asserts with
// those of the file that uses it, which it does not do for an inline function.
// TODO(fork): 99.96% other: the pool has no "LGHT" (GetBinaryType returns
// sLightManagerType.type), so the file and "bin" strings sit 5 bytes early.
template <typename T> void IBinary<T>::GetBinary(void* bin) const {
#line 105
    EGG_ASSERT(bin);
    Bin* pBinary = (Bin*)bin;

    pBinary->version = GetVersion();
    pBinary->size = GetBinarySize();

    for (int i = 0; i < 4; i++) {
        pBinary->magic[i] = GetBinaryType()[i];
    }

    GetBinaryInner(pBinary);
}

} // namespace EGG

#endif
