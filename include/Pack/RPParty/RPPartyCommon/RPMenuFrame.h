#ifndef RP_PARTY_COMMON_MENU_FRAME_H
#define RP_PARTY_COMMON_MENU_FRAME_H
#include <Pack/types_pack.h>

// Forward declarations
namespace EGG {
class Archive;
} // namespace EGG

/**
 * @brief Menu frame: back button and caption control of a menu screen
 * @details Only the virtual base slots and the back-button methods this unit calls are
 * declared; the frame's other panels are not modelled yet.
 */
class RPMenuFrame {
public:
    virtual void Load(EGG::Archive* pArchive); // at 0x8
    virtual void Reset();                      // at 0xC
    virtual void Calculate();                  // at 0x10
    virtual void Draw();                       // at 0x14
    virtual void VF_0x18();                    // at 0x18

    BOOL ShowBackButton();
    BOOL HideBackButton();
    BOOL IsBackPushDone() const;
    BOOL IsBackButtonIdle() const;
    void PushBackButton(u32 remote);
};

#endif
