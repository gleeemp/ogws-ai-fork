#include <revolution/GX.h>

GXTexRegion* __GXDefaultTexRegionCallback(const GXTexObj* pObj,
                                          GXTexMapID map) {
    GXTexFmt fmt = GXGetTexObjFmt(pObj);
    GXBool mipmap = GXGetTexObjMipMap(pObj);
    map = (GXTexMapID)(map % 8);

    switch (fmt) {
    case GX_TF_RGBA8:
        return mipmap ? &gxdt->texRegionRGBA8Mipmap[map]
                      : &gxdt->texRegionMipmap[map];
    case GX_TF_C4:
    case GX_TF_C8:
    case GX_TF_C14X2:
        return &gxdt->texRegion[map];
    default:
        return mipmap ? &gxdt->texRegionMipmap[map] : &gxdt->texRegion[map];
    }
}


GXTlutRegion* __GXDefaultTlutRegionCallback(u32 id) {
    if (id >= GX_MAX_TLUT_ALL) {
        return NULL;
    }

    return &gxdt->tlutRegion[id];
}
