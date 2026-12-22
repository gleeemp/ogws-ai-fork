#ifndef RP_SPORTS_BSB_RESULTS_H
#define RP_SPORTS_BSB_RESULTS_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLytBase.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Results screen layout object
 * @details Extends the layout base RPUtlLytBase: its constructor fn_801C4074
 * stores the base vtable and creates the resource accessor at 0x4, and the
 * vtable of this class overrides create/reset/calc/draw and adds a destructor.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class, and
 * create/reset/calc/draw are still defined as the fn_ functions of
 * RPBsbResults.cpp instead of members of this class.
 */
class Unk8027B300 : public RPUtlLytBase {
public:
    virtual void create(EGG::Archive* pArchive); // at 0x8
    virtual void reset();                        // at 0xC
    virtual void calc();                         // at 0x10
    virtual void draw();                         // at 0x14
    virtual ~Unk8027B300();                      // at 0x1C

public:
    RPSysLytResAccessor* mpAccessor; // at 0x4 (stored by fn_801C4074)
    s32 mInitialized;                // at 0x8
    RPSysLayout* mpLayout;           // at 0xC
    RPSysLytAnmObj* mpAnm0;          // at 0x10
    RPSysLytAnmObj* mpAnm1;          // at 0x14
    RPSysLytAnmObj* mpAnm2;          // at 0x18
    RPSysLayout* mpLayout2;          // at 0x1C
    RPSysLytAnmObj* mpAnm3;          // at 0x20
};

//! @}

#endif
