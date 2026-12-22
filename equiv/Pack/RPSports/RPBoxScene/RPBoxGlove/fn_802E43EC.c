// Behaviour-equivalent tier: refreshes the visibility of the four glove entries. Each entry gets a
// draw byte and a show bit, decided from the scene's state and the glove's draw-path flag byte.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Scene object the glove is bound to
struct GloveScene {
    u8 pad00[0xC0];  // at 0x0
    void* mpUnkC0;   // at 0xC0
};

// One of the four entries the glove refreshes
struct GloveVisEntry {
    u8 pad00[0x2];   // at 0x0
    u8 mDrawFlag;    // at 0x2
    u8 pad03[0x8 - 0x3]; // at 0x3
    u16 mFlags;      // at 0x8
};

// Object whose four entry pointers are refreshed
struct GloveVisObj {
    u8 pad00[0x4];                  // at 0x0
    GloveScene* mpScene;            // at 0x4
    GloveVisEntry* mpEntry[4];      // at 0x8
};

// Global that holds the flag word the scene reads
struct BoxSceneGlobal {
    u8 pad00[0xFC];  // at 0x0
    s32 mUnkFC;      // at 0xFC
};

// Draw path of the model manager's current scene
struct DrawPathBody {
    u8 pad00[0x7D];  // at 0x0
    u8 mFlag7D;      // at 0x7D
};

struct DrawPathSlot {
    u8 pad00[0xC];         // at 0x0
    DrawPathBody* mpBody;  // at 0xC
};

struct DrawPathHolder {
    u8 pad00[0x20];        // at 0x0
    DrawPathSlot* mpSlot;  // at 0x20
};

// Extern Functions
extern "C" s32 fn_802D9830(void* pObj);
extern "C" s32 fn_802D9818(void* pObj);
extern "C" s32 fn_802D97B8(void* pObj);
extern "C" s32 fn_802D97CC(void* pObj, s32 index);
extern "C" void fn_802E9774(void* pObj, u8* pOut);
extern "C" u8* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj, u8 index);

// Extern Data
extern void* spCurrent__17RPGrpModelManager;
extern void* lbl_804BF958;

extern "C" void fn_802E43EC(GloveVisObj* pObj) {
    s32 a;
    s32 b;
    s32 c;
    u8 tmp;
    s32 i;

    a = fn_802D9830(pObj->mpScene);
    b = fn_802D9818(pObj->mpScene);
    c = fn_802D97B8(pObj->mpScene);

    fn_802E9774(pObj->mpScene->mpUnkC0, &tmp);

    {
        DrawPathHolder* pHolder = (DrawPathHolder*)GetDrawPathManager__17RPGrpModelManagerCFUc(
            spCurrent__17RPGrpModelManager, 0);
        pHolder->mpSlot->mpBody->mFlag7D = tmp;
    }

    for (i = 0; i <= 3; i++) {
        bool drawEntry = false;
        bool showEntry = true;
        bool okEntry = true;
        GloveVisEntry* pEntry = pObj->mpEntry[i];

        if (a != 0) {
            if (c == 0 && i <= 1 && ((BoxSceneGlobal*)lbl_804BF958)->mUnkFC != 0) {
                showEntry = false;
            }

            if (i > 1) {
                okEntry = fn_802D97CC(pObj->mpScene, i - 2) != 0;
            }

            if (b != 0 && tmp < 0xFF && okEntry) {
                drawEntry = true;
            }
        }

        pEntry->mDrawFlag = drawEntry;
        if (showEntry) {
            pEntry->mFlags |= 1;
        } else {
            pEntry->mFlags &= ~1;
        }
    }
}
