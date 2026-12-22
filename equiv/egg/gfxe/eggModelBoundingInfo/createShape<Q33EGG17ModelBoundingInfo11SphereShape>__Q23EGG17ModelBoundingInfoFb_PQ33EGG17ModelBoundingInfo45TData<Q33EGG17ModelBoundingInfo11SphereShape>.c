// Equivalent tier: EGG::ModelBoundingInfo::createShape<SphereShape> (egg/gfxe/eggModelBoundingInfo), body only: the
// harness compiles this file with the unit's own command line. A TData<SphereShape> (0x14 bytes: the shape, then the
// shape set pointer) is allocated with its shape set cleared; when asked, an array of SphereShape, one per model
// shape, becomes its shape set. Every code path writes the same values into the same objects; the retail code's
// EGG_ASSERT branches, which on a NULL heap result print through system_halt and go on, are not reproduced: the
// harness cannot place that message from this file alone. Retail returns NULL after a failed allocation and this
// body returns it as well. The 87% coverage is the retail assert test on the shape-set allocation, which no trial
// takes once the message is left out.

typedef unsigned short u16;

extern "C" void* __nw__FUl(unsigned long size);
extern "C" void* __construct_new_array(void* ptr, void* ctor, void* dtor,
                                       unsigned long size, unsigned long n);

// EGG::ModelBoundingInfo::SphereShape (eggModelBoundingInfo.h): the radius, then the center at 0x4
struct EGG_SphereShape {
    float r;
    float center[3];
};

// EGG::ModelBoundingInfo::TData<SphereShape> (private): the shape at 0x0, the shape set at 0x10
struct EGG_TDataSphereShape {
    EGG_SphereShape m_shape;
    EGG_SphereShape* m_pShapeSet;
};

// EGG::ModelEx (eggModelEx.h): getNumShape() is reached through its vtable
struct EGG_ModelEx {
    virtual u16 getNumShape() const;
};

extern "C" void __ct__Q33EGG17ModelBoundingInfo11SphereShapeFv();

extern "C" EGG_TDataSphereShape* createShapeSphere(EGG_ModelEx* pMdl, bool shapeSet) {
    EGG_TDataSphereShape* pData = (EGG_TDataSphereShape*)__nw__FUl(sizeof(EGG_TDataSphereShape));
    if (pData == 0) {
        return 0;
    }

    pData->m_pShapeSet = 0;

    if (shapeSet) {
        pData->m_pShapeSet = (EGG_SphereShape*)__construct_new_array(
            0, (void*)&__ct__Q33EGG17ModelBoundingInfo11SphereShapeFv, 0,
            sizeof(EGG_SphereShape), pMdl->getNumShape());
    }

    return pData;
}
