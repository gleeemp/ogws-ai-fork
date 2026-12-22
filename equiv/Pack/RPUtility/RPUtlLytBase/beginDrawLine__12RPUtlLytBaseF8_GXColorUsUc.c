// Behaviour-equivalent tier: sets a line's GX state - identity position matrix, a channel draw, its material
// colour, its width - then opens a quad list for num vertices. Clean C for one function of RPUtlLytBase; not a
// match, not linked.
//
// The harness cannot certify this body: retail passes GXSetChanMatColor the address of a GXColor folded from the
// argument's bytes into frame slots 0xC..0xF, and the candidate build spills it to 0x8..0xB instead. Frame layout
// is not behaviour, but the harness records a frame address only when a word-sized store reaches the slot (it
// ignores a stb), so it compares retail's colour against the frame's seeded fill. The compile of `src/`'s
// RPUtlLytBase.cpp with this body is byte-identical to retail from 0x798 to 0x868 (52 instructions).
#include <Pack/types_pack.h>

#include <egg/gfxe.h>

#include <revolution/GX.h>

/**
 * @brief Prepares GX to draw a line list of num vertices
 *
 * @param color Line colour
 * @param num Vertex count
 * @param width Line width
 */
extern "C" void beginDrawLine__12RPUtlLytBaseF8_GXColorUsUc(GXColor color, u16 num, u8 width) {
    Mtx mtx = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXSetLineWidth(width, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, (u16)num);
}
