// Behaviour-equivalent tier: re-initialise the Sports training menu scene (menu objects, state, cursor, stream sound).
#include <Pack/types_pack.h>

#ifdef __cplusplus
#define EXTC extern "C"
#else
#define EXTC extern
#endif

typedef struct TrainingMenuScene {
    void** vt;                  // 0x00
    u8 pad04[0x44 - 0x04];
    u32 unk44;                  // 0x44
    u32 unk48;                  // 0x48
    u32 mState;                 // 0x4C
    s32 mUnk50;                 // 0x50
    s32 mTimer;                 // 0x54
    void* mpScreen;             // 0x58
    void* mpAccessor;           // 0x5C
    void* mpMenuFrame;          // 0x60
    void* mp64;                 // 0x64
    void* mp68;                 // 0x68
    void* mpTrainingMenu;       // 0x6C
    void* mp70;                 // 0x70
    void* mpLayout;             // 0x74
} TrainingMenuScene;

// Calls the virtual method at byte offset `off` of the object `obj`.
static void* vslot(void* obj, u32 off) { return ((void**)*(void**)obj)[off / 4]; }

EXTC void fn_801D5888(void* pObj);
EXTC void fn_801EA890(void* pObj);
EXTC s32 fn_801EC6D4(void);
EXTC void startDpdCheck__18RPSysCursorDrawMgrFv(void* self);
EXTC void createActiveCursor__18RPSysCursorDrawMgrFv(void* self);
EXTC u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(void* self, const char* name);
EXTC void system_halt(const char* file, s32 line, const char* fmt, ...);
EXTC u32 OSGetTick(void);

EXTC void* spInstance__18RPSysCursorDrawMgr;
EXTC void* spInstance__13RPSndAudioMgr;
EXTC u8* lbl_804BF708;
EXTC char lbl_803876FC[];
EXTC u16 sTVModeWidths__Q23EGG6Screen[];

// The two literals retail halts with (named @STRING@ in its map; see --alias).
EXTC char sndNameFile[] = "RPSndAudioMgr.h";
EXTC char sndNameFmt[] = "Wrong Sound Name < %s >\n";

EXTC void fn_801EC510(TrainingMenuScene* pObj) {
    ((void (*)(void*))vslot(pObj->mpMenuFrame, 0x0C))(pObj->mpMenuFrame);
    ((void (*)(void*))vslot(pObj->mpTrainingMenu, 0x10))(pObj->mpTrainingMenu);
    ((void (*)(void*))vslot(pObj->mp68, 0x10))(pObj->mp68);

    *(u32*)(lbl_804BF708 + 8) = 0;
    pObj->unk44 = 0;
    pObj->unk48 = 0;
    pObj->mState = 2;
    pObj->mUnk50 = sTVModeWidths__Q23EGG6Screen[fn_801EC6D4()];

    startDpdCheck__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    createActiveCursor__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    fn_801D5888(pObj->mp64);
    fn_801EA890(pObj->mp70);

    u8* audio = (u8*)spInstance__13RPSndAudioMgr;
    const char* name = lbl_803876FC + 0x14B;
    u32 id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(*(void**)(audio + 0x100), name);
    if (id == 0xFFFFFFFF) {
        system_halt(sndNameFile, 0xCE, sndNameFmt, name);
    }

    void** handle = (void**)(audio + 0x924);
    void* pSnd = *handle;
    if (pSnd != NULL && id == *(u32*)((u8*)pSnd + 0x78)) {
        return;
    }
    if (*(u8*)(audio + 0x970) != 0) {
        return;
    }
    if (pSnd != NULL) {
        ((void (*)(void*, s32))vslot(pSnd, 0x18))(pSnd, 0);
    }
    *(u32*)(audio + 0x940) = OSGetTick();
    *(u32*)(audio + 0x944) = 0;
    id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(*(void**)(audio + 0x100), name);
    if (id == 0xFFFFFFFF) {
        system_halt(sndNameFile, 0xCE, sndNameFmt, name);
    }
    ((void (*)(void*, void*, u32))vslot(audio, 0xB4))(audio, audio + 0x924, id);
}
