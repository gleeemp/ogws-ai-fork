#ifndef RP_SPORTS_TNS_8024792C_H
#define RP_SPORTS_TNS_8024792C_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Widget whose vtable is lbl_803C4DC0
 *
 * Unk8023F968's constructor builds the widget's object prefix, and the unit's
 * deleting destructor calls RP_DEBUG_STUB_2's destructor with freeFlag 0, so
 * this class carries the widget's polymorphic part and its destructor. The
 * unit's other functions read the same object through their own layout view.
 */
class Unk803C4DC0 : public Unk8023F968 {
public:
    virtual ~Unk803C4DC0(); // at 0x8
};

//! @}

#endif
