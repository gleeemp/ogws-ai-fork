#ifndef RP_UTILITY_LYT_BASE_H
#define RP_UTILITY_LYT_BASE_H

#include <Pack/types_pack.h>

#include <revolution/GX.h>

namespace EGG {
class Archive;
}

class RPUtlLytBase {

public:
    virtual void create(EGG::Archive* pArchive); // at 0x8
    virtual void reset();                        // at 0xC
    virtual void calc();                         // at 0x10
    virtual void draw();                         // at 0x14
    virtual void vfn_18();                       // at 0x18

    static void beginDrawLine(GXColor color, u16 num, u8 width);
};

#endif
