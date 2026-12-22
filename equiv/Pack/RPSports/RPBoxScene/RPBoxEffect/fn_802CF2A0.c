#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggScreen.h>

// Extern Functions
extern "C" void fn_801AF40C();

// Extern Data
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" f32 lbl_804C4D78;

//! @brief Singleton object the function dispatches to
class Unk804BF990 {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
};

//! @brief The singleton at 0x804BF990
extern Unk804BF990* lbl_804BF990;

//! @brief Object tested by the function: a single state word
struct Unk802CF2A0 {
    s32 unk0; // at 0x0
};

//! @brief Flags of the render state the renderer points at
struct Unk802CF2A0_Flags {
    u8 pad00[0x4]; // at 0x0
    u16 flags;     // at 0x4
};

//! @brief Renderer reached through RPGrpRenderer::spCurrent
struct Unk802CF2A0_Renderer {
    u8 pad00[0x24];              // at 0x0
    Unk802CF2A0_Flags* unk24;    // at 0x24
};

//! @brief Draws a black line across the screen height when the state is 1
extern "C" void fn_802CF2A0(Unk802CF2A0* pObj) {
    if (lbl_804BDC0C != 5) {
        return;
    }
    if (lbl_804BF615 != 7) {
        return;
    }

    if (pObj->unk0 == 1) {
        Unk802CF2A0_Renderer* renderer =
            (Unk802CF2A0_Renderer*)RPGrpRenderer::GetCurrent();

        if (renderer->unk24->flags & 1) {
            EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);

            u16 height = EGG::Screen::GetSizeYMax();

            nw4r::math::VEC3 points[2];
            points[0].x = lbl_804C4D78;
            points[0].z = lbl_804C4D78;
            points[1].x = lbl_804C4D78;
            points[1].z = lbl_804C4D78;
            points[0].y = height / 2;
            points[1].y = -height / 2;

            GXColor color = EGG::DrawGX::BLACK;
            EGG::DrawGX::DrawLine(points, 2, color, 8);
        }
    }

    fn_801AF40C();
    lbl_804BF990->v2C();
}
