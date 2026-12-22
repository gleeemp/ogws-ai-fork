// Behaviour-equivalent tier: the (handle, pName, viewNo, typeOption, bufferOption) constructor of RPGrpModelG3D. It runs
// the base RPGrpModel constructor for the view, stores its three interface vtable handles, looks the resource file up by
// handle, resolves the model in it by name, builds a ScnObj for it (ScnMdlSimple when no buffers are wanted and
// TypeOption_NoSimple is clear, ScnMdl otherwise) and wraps it in a new EGG::ModelEx. RPGrpModelG3D and RPGrpModel are
// abstract without their own source, so the object is laid out by hand, and the three interface vtable handles are the
// only stores without a named field. Not linked to the build.
#include <Pack/RPGraphics.h>

#include <nw4r/g3d.h>

//! fabricated
struct RPGrpModelG3DLayout {
    u8 unk00[0x40];
    EGG::ModelEx* mpModelEx; // at 0x40
    void* mpVtbl0;           // at 0x44
    void* mpVtbl1;           // at 0x48
    void* mpVtbl2;           // at 0x4C
};

//! fabricated: the class's IScnObjCallback/ICalcWorldCallback vtable handles, which retail builds from lbl_803BA2F0
extern "C" u8 lbl_803BA2F0[];

extern "C" void __ct__10RPGrpModelFUc(u8* pThis, u8 viewNo);

extern "C" RPGrpModelG3DLayout*
__ct__13RPGrpModelG3DFUsPCcUcUlUl(RPGrpModelG3DLayout* pThis, RPGrpHandle handle,
                                  const char* pName, u8 viewNo, u32 typeOption,
                                  u32 bufferOption) {
    __ct__10RPGrpModelFUc((u8*)pThis, viewNo);

    pThis->mpVtbl0 = lbl_803BA2F0;
    pThis->mpVtbl1 = lbl_803BA2F0 + 0x9C;
    pThis->mpVtbl2 = lbl_803BA2F0 + 0xBC;

    const nw4r::g3d::ResFile file =
        RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResFile>(handle);

    const nw4r::g3d::ResMdl mdl = file.GetResMdl(pName);

    nw4r::g3d::ScnObj* pScnObj;
    u32 size;

    if (bufferOption == 0 && !(typeOption & RPGrpModel::TypeOption_NoSimple)) {
        pScnObj = nw4r::g3d::ScnMdlSimple::Construct(
            RPGrpModel::GetAllocator(), &size, mdl, viewNo);
    } else {
        pScnObj = nw4r::g3d::ScnMdl::Construct(RPGrpModel::GetAllocator(), &size,
                                               mdl, bufferOption, viewNo);
    }

    pThis->mpModelEx = new EGG::ModelEx(pScnObj);

    return pThis;
}
