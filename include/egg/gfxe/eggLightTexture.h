#ifndef EGG_GFXE_LIGHT_TEXTURE_H
#define EGG_GFXE_LIGHT_TEXTURE_H
#include "eggCapTexture.h"
#include "eggIBinary.h"
#include "eggScreen.h"
#include "types_egg.h"

namespace EGG {
class LightTexture : public CapTexture, public IBinary<LightTexture> {
public:
    struct BinData {};

public:
    static void initialize(u16, Heap*);
    static void initDrawSetting(u16, u16, u16, u16);
    static void getDrawSetting(u16*, u16*, u16*, u16*, u16);

    LightTexture(u16, const char*, const LightTextureManager*);
    virtual ~LightTexture();
    virtual void configure();                  // at 0xC
    virtual void SetBinaryInner(const Bin&);   // at 0x8
    virtual void GetBinaryInner(Bin*) const;   // at 0xC
    virtual const char* GetBinaryType() const; // at 0x10
    virtual u32 GetBinarySize() const;         // at 0x14
    virtual u8 GetVersion() const;             // at 0x18

    void draw(int);
    void capture(const GXColor&, bool);
    void addLight(const LightObject&);

    const char* getName() const {
        return mName;
    }

private:
    static const int MAX_NAME_LEN = 32;

    static u16 sTextureSize;
    static u16 sDrawPosX;
    static u16 sDrawPosY;
    static u16 sTexWidth;
    static u16 sTexHeight;
    static u16 sDrawNumX;

    u8 unk30; // at 0x30
    char UNK_0x31[0x32 - 0x31];
    u16 mLightNum; // at 0x32
    f32 unk34;     // at 0x34
    f32 unk38;     // at 0x38
    f32 unk3C;     // at 0x3C
    u16 unk40;     // at 0x40
    u16 unk42;     // at 0x42
    u16 unk44;     // at 0x44
    char UNK_0x46[0x48 - 0x46];
    u32 unk48;      // at 0x48
    f32* mpEffectScale; // at 0x4C
    LightObject** mpPttrn; // at 0x50
    char mName[MAX_NAME_LEN]; // at 0x54
    const LightTextureManager* mpManager; // at 0x74
    u8 unk78; // at 0x78
    char UNK_0x79[0x84 - 0x79];
};
} // namespace EGG

#endif
