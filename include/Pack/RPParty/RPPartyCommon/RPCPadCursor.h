#ifndef RP_PARTY_COMMON_CPAD_CURSOR_H
#define RP_PARTY_COMMON_CPAD_CURSOR_H
#include <Pack/types_pack.h>

// Forward declarations
namespace EGG {
class Archive;
} // namespace EGG
namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

/**
 * @brief Corner-bracket cursor for D-pad selection
 * @details Only the virtual base slots and the methods this unit calls are declared;
 * the cursor's own state is not modelled yet.
 */
class RPCPadCursor {
public:
    virtual void Load(EGG::Archive* pArchive); // at 0x8
    virtual void Reset();                      // at 0xC
    virtual void Calculate();                  // at 0x10
    virtual void Draw();                       // at 0x14
    virtual void VF_0x18();                    // at 0x18

    void SetTarget(nw4r::lyt::Pane* pPane);
    BOOL IsActive() const;
    void SetActive(s32 active);
};

#endif
