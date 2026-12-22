// Behaviour-equivalent tier: every field of a texture object, read back.
#include <revolution/GX.h>

void GXGetTexObjAll(GXTexObj* obj, void** image_ptr, u16* width, u16* height,
                    GXTexFmt* format, GXTexWrapMode* wrap_s,
                    GXTexWrapMode* wrap_t, GXBool* mipmap) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u32 image0 = t->image0;
    u32 mode0 = t->mode0;
    u32 imageBase = (t->image3 & 0xFFFFFF) << 5;

    *image_ptr = (void*)imageBase;
    *width = (u16)((image0 & 0x3FF) + 1);
    *height = (u16)(((image0 & 0xFFC00) >> 10) + 1);
    *format = t->fmt;
    *wrap_s = (GXTexWrapMode)(mode0 & 0x3);
    *wrap_t = (GXTexWrapMode)((mode0 & 0xC) >> 2);
    *mipmap = (GXBool)((t->flags & 1) == 1);
}
