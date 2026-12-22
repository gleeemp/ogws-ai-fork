#include <Pack/RPGraphics.h>

#include <nw4r/g3d.h>

//! fabricated: RPGrpProjectionObject's members are private and the tier
//! compiles this one function alone, so the object is laid out by hand: the
//! same two members, at the offsets include/Pack/RPGraphics/
//! RPGrpProjectionObject.h gives them.
struct RPGrpProjectionObjectLayout {
    u8 mViewNo;                  // at 0x0
    u8 unk01[3];                 // at 0x1
    RPGrpCamera mCamera;         // at 0x4
    RPGrpScreen mScreen;         // at 0x17C
};

extern "C" void
LoadScnCamera__21RPGrpProjectionObjectFUsPCcf(RPGrpProjectionObjectLayout* pThis,
                                              u16 handle, const char* pName,
                                              f32 frame) {
    const nw4r::g3d::ResAnmScn scn =
        RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResAnmScn>(handle, pName);

    pThis->mCamera.LoadScnCameraMatrix(scn, pThis->mViewNo, frame);
    pThis->mScreen.LoadScnCamera(scn, pThis->mViewNo, frame);
}
