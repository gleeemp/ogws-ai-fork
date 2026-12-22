// Behaviour-equivalent tier: a manual S/T scale overrides the texture's own scale in the
// texcoord register pair and is pushed to the BP.
#include <revolution/GX.h>

void GXSetTexCoordScaleManually(GXTexCoordID coord, GXBool enable, u16 ss,
                                u16 ts) {
    u32 mask = 1 << coord;

    gxdt->texCoordScale =
        (gxdt->texCoordScale & ~mask) | ((u32)enable << coord);

    if (!enable) {
        return;
    }

    gxdt->txcRegs[coord] = GX_BITSET(gxdt->txcRegs[coord], 16, 16, ss - 1);
    gxdt->txcRegsT[coord] = GX_BITSET(gxdt->txcRegsT[coord], 16, 16, ts - 1);

    GX_BP_LOAD_REG(gxdt->txcRegs[coord]);
    GX_BP_LOAD_REG(gxdt->txcRegsT[coord]);
    gxdt->lastWriteWasXF = GX_FALSE;
}
