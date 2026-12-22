// Behaviour-equivalent tier (plan 96, pilot 2): the filter and LOD fields of a texture object, read back.
#include <revolution/GX.h>

static u8 HW2GXFiltConv[] = {
    GX_NEAR,          // 0
    GX_NEAR_MIP_NEAR, // 1
    GX_NEAR_MIP_LIN,  // 2
    GX_NEAR,          // 3
    GX_LINEAR,        // 4
    GX_LIN_MIP_NEAR,  // 5
    GX_LIN_MIP_LIN,   // 6
    GX_LINEAR,        // 7
};

void GXGetTexObjLODAll(GXTexObj* obj, GXTexFilter* min_filt,
                       GXTexFilter* mag_filt, f32* minLod, f32* maxLod,
                       f32* lodBias, GXBool* biasClampEnable,
                       GXBool* edgeLodEnable, GXAnisotropy* anisotropy) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u32 mode0 = t->mode0;
    u32 mode1 = t->mode1;
    s8 bias;

    *min_filt = (GXTexFilter)HW2GXFiltConv[(mode0 & 0xE0) >> 5];
    *mag_filt = (GXTexFilter)((mode0 & 0x10) >> 4);
    *minLod = (mode1 & 0xFF) / 16.0f;
    *maxLod = ((mode1 & 0xFF00) >> 8) / 16.0f;
    bias = (s8)((mode0 & 0x1FE00) >> 9);
    *lodBias = bias / 32.0f;
    *biasClampEnable = (GXBool)((mode0 & 0x200000) >> 21);
    *edgeLodEnable = (GXBool)!((mode0 & 0x100) >> 8);
    *anisotropy = (GXAnisotropy)((mode0 & 0x180000) >> 19);
}
