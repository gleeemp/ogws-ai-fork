// Behaviour-equivalent tier: builds the boxing HUD's judge layout, its 16
// animation objects, 9 panes, 5 message text boxes and 4 text boxes, written
// from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt.h>

// Extern Data
extern "C" char* lbl_803C9EF0[];
extern "C" u32 lbl_80391B38[];
extern "C" wchar_t lbl_804BE940[];
extern Unk803075A4* lbl_804BF990;

/**
 * @brief Creates the judge screen's layout objects and binds its panes and text
 *
 * @param pPoint Layout point to fill in
 * @param pName Binary layout file name
 */
extern "C" void fn_803093C4(Unk803C9FA0* pPoint, const char* pName) {
    u16 i;

    pPoint->mpLayout = RPSysLayout::create(NULL, lbl_804BF990->mp08, pName);

    for (i = 0; i < 0x10; i++) {
        pPoint->mppAnmObjs[i] = pPoint->mpLayout->createAnmObj(
            NULL, lbl_804BF990->mp08, lbl_803C9EF0[i]);
    }

    for (i = 0; i < 0x9; i++) {
        pPoint->mppPanes[i] = pPoint->mpLayout->findPane(lbl_803C9EF0[0x10 + i]);
    }

    for (i = 0; i < 0x5; i++) {
        pPoint->mpLayout->findTextBox(lbl_803C9EF0[0x19 + i])
            ->setMessage(lbl_804BF990->mp0C, lbl_80391B38[i * 2],
                         lbl_80391B38[i * 2 + 1], 0);
    }

    for (i = 0; i < 0x4; i++) {
        pPoint->mppTextBoxes[i] =
            pPoint->mpLayout->findTextBox(lbl_803C9EF0[0x1E + i]);
        pPoint->mppTextBoxes[i]->setText(lbl_804BE940, 0);
    }
}
