#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

extern "C" {
// Extern Functions
void fn_80290D50(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_8029C0A0(void* pObj);

// Extern Data
void* lbl_804BF868;
void* lbl_804BF870;
u32 lbl_803C81B8[];
}

/**
 * @brief Object operated on by this unit
 */
struct Unk802B697C {
    // total size: 0x54
    u32 field_0x00;             // at 0x0
    u32 field_0x04;             // at 0x4
    EGG::Vector3f mMtx[4];     // at 0x8
    u8 pad_0x38[0xC];           // at 0x38
    RPGrpCamera* pCamera;       // at 0x44
    nw4r::g3d::ResAnmScn mAnmScn;  // at 0x48
    s32 field_0x4C;             // at 0x4C
    s32 field_0x50;             // at 0x50
};

/**
 * @brief Object with a virtual table
 */
struct Unk802B6A58 {
    // The first two entries of the table are the destructor
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
};

/**
 * @brief Object with a virtual table at the start of the object
 */
struct Unk802B6AC4 {
    // The first two entries of the table are the destructor
    virtual void VF_0x08();  // vtable index 2 (offset 0x8)
    virtual void VF_0x0C();  // vtable index 3 (offset 0xC)
    virtual void VF_0x10();  // vtable index 4 (offset 0x10)
    virtual void VF_0x14();  // vtable index 5 (offset 0x14)
    virtual void VF_0x18();  // vtable index 6 (offset 0x18)
    virtual void VF_0x1C();  // vtable index 7 (offset 0x1C)

    // Re-declare access specifier
public:
    u8 pad_0x04[0x48]; // at 0x4
    s32 field_0x4C;    // at 0x4C
};


/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802B6B70(RPGolCamera* pObj, int freeFlag) {
    if (pObj != NULL) {
        pObj->RPGolCamera::~RPGolCamera();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk802B697C* fn_802B6B20(Unk802B697C* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x00 = (u32)lbl_803C81B8;
    pObj->mAnmScn = nw4r::g3d::ResAnmScn(NULL);
    pObj->field_0x04 = 9;
    pObj->field_0x50 = 0;
    return pObj;
}

/**
 * @brief Resets the camera animation of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802B6AC4(Unk802B6AC4* pObj) {
    pObj->field_0x4C = 0;
    pObj->VF_0x1C();
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
    fn_80290D50(lbl_804BF868);
}

/**
 * @brief Sets up the camera animation of this object
 *
 * @param pObj Object
 * @param handle Handle of the file resource
 * @param pName Name of the camera animation
 * @param frameEnd Last frame of the animation
 */
extern "C" void fn_802B6A68(Unk802B697C* pObj, RPGrpHandle handle,
                            const char* pName, s32 frameEnd) {

    pObj->field_0x50 = frameEnd;
    pObj->mAnmScn = RPGrpModelResManager::GetCurrent()
                        ->GetData<RPGrpModelResManager::Type_ResAnmScn>(handle,
                                                                      pName);
}

/**
 * @brief Calls the fifth virtual function of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_802B6A58(Unk802B6A58* pObj) {
    pObj->VF_0x14();
}

/**
 * @brief Loads the specified frame of the camera animation
 *
 * @param pObj Object
 */
extern "C" void fn_802B697C(Unk802B697C* pObj) {
    if (pObj->field_0x4C < pObj->field_0x50) {
        pObj->pCamera->LoadScnCameraMatrix(pObj->mAnmScn, 0,
                                           (f32)pObj->field_0x4C++);

        nw4r::math::MTX34& rMtx = pObj->pCamera->mWorldMtx;
        pObj->mMtx[0].set(rMtx._00, rMtx._10, rMtx._20);
        pObj->mMtx[1].set(rMtx._01, rMtx._11, rMtx._21);
        pObj->mMtx[2].set(rMtx._02, rMtx._12, rMtx._22);
        pObj->mMtx[3].set(rMtx._03, rMtx._13, rMtx._23);
    }
}
