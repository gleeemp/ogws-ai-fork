#ifndef EGG_GFXE_LIGHT_MANAGER_H
#define EGG_GFXE_LIGHT_MANAGER_H
#include <egg/types_egg.h>

#include <egg/core/eggIBinary.h>
#include <egg/prim.h>

#include <nw4r/g3d.h>

namespace EGG {

// Forward declarations
class LightObject;

class LightManager : IBinary<LightManager> {
public:
    struct BinData {};

public:
    LightManager(u32 lightNum, u32 ambientNum, u8 viewNum);
    virtual void SetBinaryInner(const IBinary::Bin&); // at 0x8
    virtual void GetBinaryInner(IBinary::Bin*) const; // at 0xC
    virtual const char* GetBinaryType() const;        // at 0x10
    virtual u32 GetBinarySize() const;                // at 0x14
    virtual u8 GetVersion() const;                    // at 0x18
    virtual ~LightManager();                          // at 0x1C

    void Reset();
    void Calc(nw4r::g3d::ScnRoot*);
    void CalcView(const nw4r::math::MTX34&, u8, nw4r::g3d::ScnRoot*);
    void CopyToG3D_World(nw4r::g3d::ScnRoot*) const;
    void CopyToG3D_View(nw4r::g3d::ScnRoot*, const nw4r::math::MTX34&) const;

    void DoneDraw();

    void LoadObjIndxGX() const;
    void LoadLightSetGD(int, u32*, u32*, u32*, u32*, GXColor*) const;

    void LoadScnLightInner(nw4r::g3d::ResAnmScn, f32, u32);

    LightObject* GetLightObj(u16 index) const {
#line 157
        EGG_ASSERT(index < GetNum());
        return m_ppLightSet[index];
    }

    LightObject* GetLightSet(u16 index) const {
#line 166
        EGG_ASSERT(index < GetNum());
        return m_ppLightSet[index];
    }

    u16 GetNum() const {
        return m_numLight;
    }
    u8 GetCurrentView() const {
        return m_currentView;
    }
    LightTextureManager* GetLightTextureManager() const {
        return m_pLightTextureManager;
    }

private:
    u16 m_numLight; // at 0x4
    u16 m_numLightObj;   // at 0x6
    u16 m_numLightSet;   // at 0x8
    u16 m_numAmbientSet; // at 0xA
    LightObject** m_ppLightSet; // at 0xC
    struct AmbientData {
        union {
            GXColor color;                 // at 0x0
            nw4r::g3d::AmbLightObj ambObj; // at 0x0
        };
        u32 unk4; // at 0x4
    };
    AmbientData* m_pAmbientSet; // at 0x10
    GXColor m_ambientColor;     // at 0x14
    u8 m_viewNum;     // at 0x18
    u8 m_currentView; // at 0x19
    u16 m_flags;      // at 0x1A
    _GXLightObj* m_pGXLightObjSet; // at 0x1C
    LightTextureManager* m_pLightTextureManager; // at 0x20
    nw4r::g3d::ResAnmScn m_resAnmScn; // at 0x24
    s16 m_resIndex;                  // at 0x28
};

} // namespace EGG

#endif
