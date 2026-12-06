#include <types.h>

// Data left in the retail binary, not yet reproduced from source
struct Unk804BF768;
struct Unk804BF730;

extern Unk804BF768* lbl_804BF768; // Sports Pack context
extern Unk804BF730* lbl_804BF730; // Sports Pack system
extern u8* lbl_804BF770;

// Declarations of functions defined in other units
extern "C" void fn_8022A740(void* pObject, s32 id);
extern "C" bool fn_802341BC(void* pObject, s32 id);
extern "C" bool fn_80234160(void* pObject, s32 id);
extern "C" void fn_80234130(void* pObject, s32 id);
extern "C" void fn_80234128(void* pObject, s32 id);
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318E0(void* pObject);
extern "C" s32 fn_801FBE98(void* pObject);
extern "C" void fn_801FBEB4(void* pObject);
extern "C" int fn_80234204(void* pObject, s32 id, s32 value);
extern "C" void fn_802318A4(void* pObject);
extern "C" void fn_801F5634(void* pObject, int a, int b, void* pColor);
extern u8 lbl_804C2B50;
extern u8 lbl_804C2B51;
extern u8 lbl_804C2B52;
extern u8 lbl_804C2B53;
extern f32 lbl_804C2B54;
extern f32 lbl_804C2B58;
extern s32 sTVMode__Q23EGG6Screen;

/**
 * @brief Sports Pack context, as seen by this unit
 */
struct Unk804BF768 {
    u8 pad_00[0x14];  // offset 0x0, size 0x14
    u8* field_0x14;   // offset 0x14, size 0x4
    u8* field_0x18;   // offset 0x18, size 0x4
    u8 pad_1C[0x8];   // offset 0x1C, size 0x8
    u8* field_0x24;   // offset 0x24, size 0x4
    u8 pad_28[0x14];  // offset 0x28, size 0x14
    u8* field_0x3C;   // offset 0x3C, size 0x4
};

/**
 * @brief Sports Pack system, as seen by this unit
 */
struct Unk804BF730 {
    u8 pad_00[0x74]; // offset 0x0, size 0x74
    u8* field_0x74;  // offset 0x74, size 0x4
};

/**
 * @brief Updates the tennis scene
 */
extern "C" void fn_80237A28(void) {
    u8* pBase = (u8*)lbl_804BF768;

    if (fn_802341BC(*(void**)(pBase + 0x24), 0x1F8)) {
        u8 color[4];

        color[0] = lbl_804C2B50;
        color[1] = lbl_804C2B51;
        color[2] = lbl_804C2B52;
        color[3] = lbl_804C2B53;
        fn_801F5634(*(void**)((u8*)lbl_804BF730 + 0x6C), 7, 1, color);
    }

    if (fn_80234204(*(void**)((u8*)lbl_804BF768 + 0x24), 0x1F9, 1) == 0) {
        if (fn_802341BC(*(void**)((u8*)lbl_804BF768 + 0x24), 0x216)) {
            u8* p18 = *(u8**)(*(u8**)(pBase + 0x14) + 0x18);
            f32 value = lbl_804C2B54;

            fn_802287E4(p18, 0, 0);
            *(s32*)(*(u8**)(p18 + 0x50) + 0x70) = 0;

            u8* p = *(u8**)(*(u8**)(*(u8**)(pBase + 0x18) + 4) + 0x38);

            if (*(s32*)(p + 0x14) != 0 && sTVMode__Q23EGG6Screen == 0 &&
                *(s32*)((u8*)lbl_804BF770 + 0x8) == 2) {
                value = lbl_804C2B58;
            }

            *(f32*)(*(u8**)(p18 + 0x50) + 0x5C) = value;
            fn_802318A4(*(void**)(pBase + 0x14));
        }

        if (fn_80234204(*(void**)((u8*)lbl_804BF768 + 0x24), 0x219, 0x1E) == 0) {
            switch (*(s32*)((u8*)lbl_804BF770 + 0x8)) {
            case 1:
                fn_80234128(*(void**)((u8*)lbl_804BF768 + 0x24), 0xF);
                break;
            case 2:
                fn_80234128(*(void**)((u8*)lbl_804BF768 + 0x24), 0x14);
                break;
            case 3:
                fn_80234128(*(void**)((u8*)lbl_804BF768 + 0x24), 0x19);
                break;
            }
        }
    }
}

/**
 * @brief Starts the tennis scene
 */
extern "C" void fn_80237BCC(void) {
    Unk804BF768* pContext = lbl_804BF768;
    u8* pScene = lbl_804BF768->field_0x18;

    fn_8022A740(pContext->field_0x3C, 0x33);

    if (fn_802341BC(lbl_804BF768->field_0x24, 0x1DF)) {
        u8* pObject = pContext->field_0x14;
        u8* pChild = *(u8**)(pObject + 0x18);
        u8* pState = *(u8**)(pChild + 0x60);

        *(s32*)(pState + 0x60) = *(s32*)(pScene + 0x4);

        fn_802287E4(*(u8**)(pContext->field_0x14 + 0x18), 4, 0);
        fn_801FBEB4(lbl_804BF730->field_0x74);
        fn_802318E0(pContext->field_0x14);
    }

    if (fn_80234160(lbl_804BF768->field_0x24, 0x1E2)) {
        bool isFinished = fn_801FBE98(lbl_804BF730->field_0x74) == 0;

        if (isFinished) {
            return;
        }

        fn_80234130(lbl_804BF768->field_0x24, 0x1E2);
    }

    fn_80234128(lbl_804BF768->field_0x24, 4);
}
