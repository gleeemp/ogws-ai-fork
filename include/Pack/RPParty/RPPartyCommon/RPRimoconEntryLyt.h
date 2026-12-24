#ifndef RP_PARTY_COMMON_RIMOCON_ENTRY_LYT_H
#define RP_PARTY_COMMON_RIMOCON_ENTRY_LYT_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
namespace EGG {
class Archive;
} // namespace EGG
namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
namespace math {
struct VEC2;
} // namespace math
} // namespace nw4r

/**
 * @brief Player count / remote entry layout
 * @details Size 0x10C. Only the virtual base slots, the methods this unit calls and the
 * member layout are declared; the animation binding is not modelled yet.
 */
class RPRimoconEntryLyt {
public:
    explicit RPRimoconEntryLyt(bool countSelect);

    virtual void Load(EGG::Archive* pArchive); // at 0x8
    virtual void Reset();                      // at 0xC
    virtual void Calculate();                  // at 0x10
    virtual void Draw();                       // at 0x14
    virtual void VF_0x18();                    // at 0x18

    void PlaySceneAnim(s32 anim);
    bool IsSceneAnimPlaying() const;
    bool IsEntryAnimPlaying() const;
    void PlayEntryOutAnim();
    bool AreButtonAnimsDone() const;
    void SetButtonState(s32 button, s32 state);
    void ResetButton6Anim();
    nw4r::lyt::Pane* GetButtonPane(s32 button) const;
    bool IsPointOnButton(s32 button, const nw4r::math::VEC2& rPos) const;
    void SetRemoteState(s32 player, s32 state);

private:
    RPSysLytResAccessor* mpResAccessor; // at 0x4
    bool mCountSelect;                  // at 0x8
    s32 mButtonStates[6];               // at 0xC
    s32 mEntryAnims[4];                 // at 0x24
    s32 unk34[4];                       // at 0x34
    RPSysLayout* mpLayout;              // at 0x44
    RPSysLytAnmObj* mpAnmObjs[49];      // at 0x48
};

#endif
