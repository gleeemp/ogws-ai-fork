// Behaviour-equivalent tier: RPSysFontManager::LoadResFonts, the loader the matching
// rounds left open. Every font the pack needs is loaded from the resource manager's
// font archive by the class's own loop (RPSysFontManager.cpp), with LoadResFont
// inlined:
//
//     for (u8 i = 0; i < ResFontType_Max; i++) {
//         if (!sIsNeedResFont[i]) continue;
//         LoadResFont(i, pFontArchive);
//     }
//
// and the inlined body fetches the file, keeps it in the manager's data slot, and gives
// it to the resource font unless that font already manages it - then '?' stands for
// the characters it cannot draw. Retail walks the tables by a byte offset (the index
// shifted into the row stride) and reaches both through the object moved by it, so the
// loop carries that offset and the row is this view of the manager's declared members.
#include <Pack/RPSystem/RPSysFontManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/core.h>

#include <nw4r/ut.h>

extern "C" {
extern const char* RES_FONT_NAMES__16RPSysFontManager
    [RPSysFontManager::ResFontType_Max];
extern const BOOL sIsNeedResFont__16RPSysFontManager
    [RPSysFontManager::ResFontType_Max];
}

//! The manager's declared layout (RPSysFontManager.h): the ROM font at 0x4, the
//! resource font the row's index finds, then the serialized font data at 0x24.
namespace {

struct RPSysFontManagerLayout {
    u32 unk0; // at 0x0, the singleton's critical section
    u32 unk4; // at 0x4 mpRomFont
    nw4r::ut::ResFont* mpResFonts; // at 0x8, mpResFonts[i] for the row
    u32 unkC[6]; // at 0xC..0x24, the other resource fonts
    void* mpResFontData; // at 0x24, mpResFontData[i] for the row
};

} // namespace

extern "C" void LoadResFonts__16RPSysFontManagerFv(RPSysFontManager* self) {
    EGG::Archive* pFontArchive =
        RPSysResourceManager::instance()->GetFontArchive();

    u8 i = 0;
    u32 offset = 0;

    do {
        if (sIsNeedResFont__16RPSysFontManager[i]) {
            void* pResFontData = RPSysResourceManager::GetFileFromArchive(
                pFontArchive, RES_FONT_NAMES__16RPSysFontManager[i]);

            RPSysFontManagerLayout* pManager =
                reinterpret_cast<RPSysFontManagerLayout*>(
                    reinterpret_cast<u8*>(self) + offset);

            pManager->mpResFontData = pResFontData;

            if (!pManager->mpResFonts->IsManaging(pResFontData)) {
                pManager->mpResFonts->SetResource(pResFontData);
                //! 0x3F is the alternate character, '?'
                pManager->mpResFonts->SetAlternateChar('?');
            }
        }

        i++;
        offset = (offset + 4) & 0x3FC; // the byte offset the table row sits at
    } while (i < RPSysFontManager::ResFontType_Max);
}
