#include <Pack/types_pack.h>

extern "C" {
// Extern Functions
void fn_8029BA28(void* pObj);

// Extern Data
extern u8 lbl_804C3F76;
extern u8 lbl_804C3F7D;
extern f32 lbl_804C45D4;
extern f32 lbl_804C45D8;
extern const char lbl_8038EC38[];
}

/**
 * @brief Object with a virtual table at 0x44
 */
struct Unk802B0310Inner {
    // total size: 0x48
    u8 pad_0x00[0x44];  // at 0x0
    u32* mpVtbl;        // at 0x44
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802B0310 {
    // total size: 0x58
    u8 pad_0x00[0x4];            // at 0x0
    Unk802B0310Inner* pInner;    // at 0x4
    u8 pad_0x08[0x4C];           // at 0x8
    u8 field_0x54;               // at 0x54
};

/**
 * @brief Object holding the drawn text of a balloon
 */
struct Unk802B0394Inner {
    // total size: 0x8
    u8 pad_0x00[0x3];  // at 0x0
    u8 field_0x03;     // at 0x3
    u8 field_0x04;     // at 0x4
};

/**
 * @brief Object of the balloon text setter
 */
struct Unk802B0394 {
    // total size: 0x8
    u8 pad_0x00[0x4];             // at 0x0
    Unk802B0394Inner* pText;      // at 0x4
};

//! Signature of the face lookup called by this unit
typedef u32 (*Unk802B0310FaceFn)(void* pObj, const char* pName);

//! Signature of the face setter called by this unit
typedef void (*Unk802B0310SetFaceFn)(void* pObj, u16 face);

/**
 * @brief Sets the size and face of the balloon
 *
 * @param pObj Object
 * @param pSize Output size values
 */
extern "C" void fn_802B0310(Unk802B0310* pObj, s32, s32, f32* pSize) {
    f32 value = pObj->field_0x54 != 0 ? lbl_804C45D4 : lbl_804C45D8;

    pSize[10] = value;
    pSize[0] = value;

    Unk802B0310Inner* pInner = pObj->pInner;

    // The face of the balloon is selected by name
    u16 face = ((Unk802B0310FaceFn)pInner->mpVtbl[0x58 / 4])(
        pInner, lbl_8038EC38 + 0x6F);
    ((Unk802B0310SetFaceFn)pInner->mpVtbl[0x24 / 4])(pInner, face);
}

/**
 * @brief Applies the vertical offset of the balloon text
 *
 * @param pObj Object
 * @param offset Offset to add to the text position
 */
extern "C" void fn_802B0394(Unk802B0394* pObj, s32 offset) {
    pObj->pText->field_0x03 = lbl_804C3F76 + offset;
    pObj->pText->field_0x04 = lbl_804C3F7D + offset;
}

/**
 * @brief Destroys the object through the virtual table
 *
 * @param pObj Base of the object
 */
extern "C" void fn_802B0898(void* pObj) {
    fn_8029BA28((u8*)pObj - 0x50);
}

/**
 * @brief Releases the balloon through the virtual table
 *
 * @param pObj Base of the object
 */
extern "C" void fn_802B0890(void* pObj) {
    void (*fn)(void*) = (void (*)(void*))fn_802B0310;
    fn((u8*)pObj - 0x50);
}

// Extern Functions
extern "C" u32 createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int mode,
                            u8 drawScene, u32 viewNo, u32 arg7, u32 arg8,
                            u32 unused);
extern "C" void fn_8028FD84(void* pObj, void* pArg, void* pColor);
extern "C" void fn_8028FBFC(void* pObj, void* pArg, void* pRes);


// Extern Data
extern "C" const char* lbl_804BE870;
extern "C" const char* lbl_804BE878;
extern "C" u8 lbl_8038EC28[];
extern "C" u8* lbl_804BF8D0;

//! Interface object whose virtual table pointer sits at 0x44
class Unk802B0310HookBase {
public:
    u8 pad_0x00[0x44]; // at 0x0
};

//! Interface object extended with the dispatch functions of this unit
class Unk802B0310Hook : public Unk802B0310HookBase {
public:
    virtual void v0();              // at 0x8
    virtual void v1();              // at 0xC
    virtual void v2();              // at 0x10
    virtual void v3();              // at 0x14
    virtual void v4(void* pArg);    // at 0x18
};

/**
 * @brief Creates the models of one player's balloon and binds its textures
 *
 * @param pObj Object
 * @param idx Player index
 */
extern "C" void fn_802B0798(Unk802B0310* pObj, s32 idx) {
    u32 model = createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
        lbl_804BE870, 0);
    fn_802908E8((void*)pObj, (u16)model, lbl_804BE878, 1, 0, 1, 0x109, 0, 1);

    u16 color[4];
    color[0] = lbl_8038EC28[idx * 4 + 0];
    color[1] = lbl_8038EC28[idx * 4 + 1];
    color[2] = lbl_8038EC28[idx * 4 + 2];
    color[3] = lbl_8038EC28[idx * 4 + 3];
    fn_8028FD84((void*)pObj, NULL, color);

    fn_8028FBFC((void*)pObj, (void*)(lbl_8038EC38 + 0xAF),
                *(void**)(lbl_804BF8D0 + idx * 0xCC + 0x30));

    void* pArg = pObj;
    if (pObj != NULL) {
        pArg = (void*)((u8*)pObj + 0x50);
    }
    ((Unk802B0310Hook*)pObj->pInner)->v4(pArg);
}
