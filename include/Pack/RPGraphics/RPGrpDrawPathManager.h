#ifndef RP_GRAPHICS_DRAW_PATH_MANAGER_H
#define RP_GRAPHICS_DRAW_PATH_MANAGER_H
#include <Pack/types_pack.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpDrawPathBloom;
class RPGrpDrawPathDOF;
class RPGrpDrawPathHDR;
class RPGrpDrawPathLightMap;
class RPGrpDrawPathShadowTexture;
class RPGrpDrawPathSV;
class RPGrpDrawPathXluSnap;
class RPGrpModelScene;

/**
 * @brief Draw path manager
 */
class RPGrpDrawPathManager : public EGG::IScnProc {
public:
    /**
     * @brief Flags to enable draw path types with Construct
     */
    enum {
        EFlag_DrawPathLightMap = 1 << 0,
        EFlag_DrawPathShadowTexture = 1 << 1,
        EFlag_DrawPathXluSnap = 1 << 2,
        EFlag_DrawPathSV = 1 << 3,
        EFlag_DrawPathHDR = 1 << 4,
        EFlag_DrawPathBloom = 1 << 5,
        EFlag_DrawPathDOF = 1 << 6,
    };

public:
    static RPGrpDrawPathManager* Construct(u32 pathFlags,
                                           RPGrpModelScene* pModelScene);

    virtual ~RPGrpDrawPathManager() override; // at 0x8

    virtual void scnProcDraw(u16 idx) override; // at 0xC

    RPGrpDrawPathLightMap* GetDrawPathLightMap() const {
        return mpDrawPathLightMap;
    }

    /**
     * @brief Sets the scene procedure this manager's draw calls are forwarded
     * to
     *
     * TODO(fork): the setter is fabricated: the retail build stores it from a
     * free function of RPGrpRenderer.cpp, which an accessor is the only way to
     * write as source.
     *
     * @param pScnProc Scene procedure
     */
    void SetScnProc(EGG::IScnProc* pScnProc) {
        unk14 = pScnProc;
    }

    RPGrpDrawPathShadowTexture* GetDrawPathShadowTexture() const {
        return mpDrawPathShadowTexture;
    }

    RPGrpDrawPathXluSnap* GetDrawPathXluSnap() const {
        return mpDrawPathXluSnap;
    }

    RPGrpDrawPathSV* GetDrawPathSV() const {
        return mpDrawPathSV;
    }

    // fabricated: the bloom path's own accessor, the pair of the two above
    RPGrpDrawPathBloom* GetDrawPathBloom() const {
        return mpDrawPathBloom;
    }

    // fabricated: the DOF path's own accessor, the pair of the two above
    RPGrpDrawPathDOF* GetDrawPathDOF() const {
        return mpDrawPathDOF;
    }

private:
    RPGrpDrawPathManager(u32 pathFlags, RPGrpModelScene* pModelScene);

private:
    u16 unkA;
    u16 unkC;
    RPGrpModelScene* mpModelScene; // at 0x10
    EGG::IScnProc* unk14;
    RPGrpDrawPathLightMap* mpDrawPathLightMap;           // at 0x18
    RPGrpDrawPathShadowTexture* mpDrawPathShadowTexture; // at 0x1C
    RPGrpDrawPathXluSnap* mpDrawPathXluSnap;             // at 0x20
    RPGrpDrawPathSV* mpDrawPathSV;                       // at 0x24
    RPGrpDrawPathHDR* mpDrawPathHDR;                     // at 0x28
    RPGrpDrawPathBloom* mpDrawPathBloom;                 // at 0x2C
    RPGrpDrawPathDOF* mpDrawPathDOF;                     // at 0x30
};

//! @}

#endif
