#include <egg/gfxe.h>

namespace EGG {

LightObject::LightObject()
    : mAmbIndex(0), mAt(0.0f, 0.0f, 0.0f), mPos(-10000.0f, 10000.0f, 10000.0f),
      mDir(0.0f, -1.0f, 0.0f), mBrightnessColor(DrawGX::WHITE),
      mIntensity(1.0f), mLightType(cLightType_Pos), mDistance(1.0f),
      mDarknessColor(DrawGX::BLACK), unk40(1), mCutoff(90.0f),
      mRefDistance(0.5f), mRefBrightness(0.5f), mSpotFn(GX_SP_OFF),
      mDistAttnFn(GX_DA_OFF), mShininess(16.0f), mFlags(0x661) {}

void LightObject::CopyToG3D_World(nw4r::g3d::LightObj& rLightObj) const {
    if ((mFlags & cFlag_0) && (mFlags & cFlag_6)) {
        rLightObj.Clear();
        if (!(mFlags & cFlag_9)) {
            rLightObj.DisableColor();
        }
        if (!(mFlags & cFlag_10)) {
            rLightObj.DisableAlpha();
        }
        rLightObj.Enable();
    } else {
        rLightObj.Disable();
    }
}

void LightObject::CalcDirDist() {
    mDir.x = mAt.x - mPos.x;
    mDir.y = mAt.y - mPos.y;
    mDir.z = mAt.z - mPos.z;

    mDistance = VEC3Len(&mDir);
    if (mDistance > 0.0f) {
        VEC3Scale(&mDir, &mDir, 1.0f / mDistance);
    } else {
        mDir.z = 0.0f;
        mDir.y = 0.0f;
        mDir.x = 0.0f;
    }
}

void LightObject::CalcAt() {
    mAt.x = mPos.x + mDir.x * mDistance;
    mAt.y = mPos.y + mDir.y * mDistance;
    mAt.z = mPos.z + mDir.z * mDistance;
}

static const struct {
    char pad[0x56];
    char type[5];
} sLightObjectType = {{0}, "LOBJ"};

const char* LightObject::GetBinaryType() const {
    return sLightObjectType.type;
}

u8 LightObject::GetVersion() const {
    return VERSION;
}

} // namespace EGG
