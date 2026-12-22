#ifndef RP_SPORTS_COMMON_UNK_8020A110_H
#define RP_SPORTS_COMMON_UNK_8020A110_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlModel.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Title screen object, allocated with 0x48 bytes
 *
 * Evidence: RPSportsPackTitleScene.cpp allocates it with `::operator new(0x48)`
 * and keeps it at 0x8C; its constructor is fn_8020A110, which runs
 * Unk803C17E8's constructor and stores the vtable lbl_803C34F8, and its deleting
 * destructor is the function that vtable carries at 0x8, written here as the
 * class's own. No function of this unit reads the word at 0x44.
 *
 * TODO(fork): placeholder name, taken from the constructor, which is the only
 * place the object is named. The constructor is declared here but stays the C
 * function fn_8020A110, because the scene and this unit build the object by
 * that name: giving it the class's own body renames the symbol.
 */
class Unk8020A110 : public Unk803C17E8 {
public:
    Unk8020A110();
    virtual ~Unk8020A110(); // at 0x8

    char unk44[0x48 - 0x44]; // at 0x44
};

//! @}

#endif
