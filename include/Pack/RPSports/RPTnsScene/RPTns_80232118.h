#ifndef RP_TNS_SCENE_80232118_H
#define RP_TNS_SCENE_80232118_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Node whose destructor RPTns_80232118 emits, vtable lbl_803C4658
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable (lbl_803C4658) holds this unit's `fn_8023289C` and nothing else, so
 * the class adds no virtual of its own over RP_DEBUG_STUB_2 and has no
 * subclass in the tree; the destructor body is empty in the binary (it calls
 * the base destructor with freeFlag 0 and frees on a positive flag alone).
 */
class Unk803C4658 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4658(); // at 0x8
};

/**
 * @brief Node whose destructor RPTns_80232118 emits, vtable lbl_803C46B0
 *
 * TODO(fork): placeholder name; same evidence as Unk803C4658. Its vtable
 * (lbl_803C46B0) holds this unit's `fn_80233648` and nothing else.
 */
class Unk803C46B0 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C46B0(); // at 0x8
};

//! @}

#endif
