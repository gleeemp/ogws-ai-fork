// Behaviour-equivalent tier: the tennis scene's start function. Clean C from the
// disassembly; the harness decides, the build does not link it.
#include <types.h>

struct SportsContext;
struct SportsSystem;
struct TennisScene;
struct TennisObject;
struct TennisChild;
struct TennisState;

extern struct SportsContext* lbl_804BF768; // Sports Pack context
extern struct SportsSystem* lbl_804BF730;  // Sports Pack system

extern "C" void fn_8022A740(void* pObject, s32 id);
extern "C" s32 fn_802341BC(void* pObject, s32 id);
extern "C" s32 fn_80234160(void* pObject, s32 id);
extern "C" void fn_80234130(void* pObject, s32 id);
extern "C" void fn_80234128(void* pObject, s32 id);
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318E0(void* pObject);
extern "C" s32 fn_801FBE98(void* pObject);
extern "C" void fn_801FBEB4(void* pObject);

struct SportsContext {
    u8 pad_00[0x14];
    struct TennisObject* field_0x14;
    struct TennisScene* field_0x18;
    u8 pad_1C[0x8];
    void* field_0x24;
    u8 pad_28[0x14];
    void* field_0x3C;
};

struct SportsSystem {
    u8 pad_00[0x74];
    void* field_0x74;
};

struct TennisScene {
    u8 pad_00[0x4];
    s32 field_0x4;
};

struct TennisState {
    u8 pad_00[0x60];
    s32 field_0x60;
};

struct TennisChild {
    u8 pad_00[0x60];
    struct TennisState* state;
};

struct TennisObject {
    u8 pad_00[0x18];
    struct TennisChild* child;
};

extern "C" void fn_80237BCC(void) {
    struct SportsContext* ctx = lbl_804BF768;
    struct TennisScene* scene = ctx->field_0x18;

    fn_8022A740(ctx->field_0x3C, 0x33);

    if (fn_802341BC(ctx->field_0x24, 0x1DF)) {
        struct TennisChild* child = ctx->field_0x14->child;

        child->state->field_0x60 = scene->field_0x4;
        fn_802287E4(child, 4, 0);
        fn_801FBEB4(lbl_804BF730->field_0x74);
        fn_802318E0(ctx->field_0x14);
    }

    if (fn_80234160(ctx->field_0x24, 0x1E2)) {
        if (fn_801FBE98(lbl_804BF730->field_0x74) == 0) {
            return;
        }

        fn_80234130(ctx->field_0x24, 0x1E2);
    }

    fn_80234128(ctx->field_0x24, 4);
}
