// Behaviour-equivalent tier: push a TLUT object and its region's TLUT register into
// the FIFO, then give the object and the region's copy of it the TMEM location the
// palette was loaded to.
#include <revolution/GX.h>
#include <revolution/GX/GXInternal.h>
#include <revolution/GX/GXHardware.h>

void GXLoadTlut(GXTlutObj* tlut_obj, u32 tlut_name) {
    GXTlutObjImpl* t = (GXTlutObjImpl*)tlut_obj;
    GXTlutRegionImpl* r;
    u32 tlut;
    u32 loadTlut0;
    u32 numEntries;

    r = (GXTlutRegionImpl*)(gxdt->tlutRegionCallback)(tlut_name);

    __GXFlushTextureState();

    GX_BP_LOAD_REG(t->loadTlut0);
    GX_BP_LOAD_REG(r->loadTlut1);

    __GXFlushTextureState();

    // The object keeps the TMEM address its region loaded it to (the TLUT
    // register's index field), and the region keeps the whole object.
    tlut = (t->tlut & 0xFFFFFC00) | (r->loadTlut1 & 0x3FF);
    loadTlut0 = t->loadTlut0;
    numEntries = *(u32*)&t->numEntries;
    r->tlutObj.tlut = tlut;
    r->tlutObj.loadTlut0 = loadTlut0;
    *(u32*)&r->tlutObj.numEntries = numEntries;
    t->tlut = tlut;
}
