// Equivalent tier: EGG::ShadowTexture::ResetModel (egg/gfxe/eggShadowTexture), body only: the harness compiles this
// file with the unit's own command line. ModelSnapshot::InitList(), then CapTexture::setVFilter(VFILTER_BLUR).

typedef unsigned char u8;
typedef unsigned short u16;

extern "C" void InitList__Q23EGG13ModelSnapshotFv(void* pSnapshot);

extern const u8 VFILTER_BLUR__Q23EGG10CapTexture[7];

// EGG::CapTexture: flags at 0x00, vertical filter at 0x24 (eggCapTexture.h).
class CapTexture {
public:
    u16 mFlags;
    u8 unk02[0x24 - 0x02];
    u8 mVerticalFilter[7];
};

extern "C" void ResetModel__Q23EGG13ShadowTextureFv(CapTexture* pTexture);
extern "C" void ResetModel__Q23EGG13ShadowTextureFv(CapTexture* pTexture);

extern "C" void ResetModel__Q23EGG13ShadowTextureFv(CapTexture* pTexture) {
    int i;

    InitList__Q23EGG13ModelSnapshotFv(pTexture);
    pTexture->mFlags |= 0x40;
    for (i = 0; i < 7; i++) {
        pTexture->mVerticalFilter[i] = VFILTER_BLUR__Q23EGG10CapTexture[i];
    }
}
