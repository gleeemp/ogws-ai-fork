#ifndef RP_SPORTS_TNS_SCENE_H
#define RP_SPORTS_TNS_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_tns
//! @{

class Unk803C3870;

/**
 * @brief Sports Pack Tennis scene
 */
class RPTnsScene : public RPSportsBaseScene {
public:
    virtual ~RPTnsScene();

    virtual void pauseCallBack(bool /* enter */);
    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    //! Sports context this scene drives, the object at lbl_804BF768
    Unk803C3870* mpContext; // at 0x9C
};

/**
 * @brief Tennis game state object at lbl_804BF770, vtable lbl_803C38C8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 * fn_80216B64 allocates it with `::operator new(0x2C)` and stores it there,
 * and RPTns_8021462C deletes it again through the slot of the vtable at 0x8,
 * so its only virtual function is the destructor. The constructor also fills
 * the words at 0x4, 0x8, 0xC, 0x1C and 0x24 from the game mode; they stay
 * placeholders until a recovered function reads them, except 0x24, which
 * fn_80249068 bounds a player number with. RPTns_80219F5C holds the
 * aim on its target while the word at 0x10 is nonzero, and fn_8021A110 takes
 * its other branch while it is zero.
 */
class Unk803C38C8 {
public:
    /**
     * @brief Constructor
     */
    Unk803C38C8();

    /**
     * @brief Destructor
     */
    virtual ~Unk803C38C8(); // at 0x8

public:
    s32 mUnk04;              // at 0x4
    s32 mUnk08;              // at 0x8
    s32 mUnk0C;              // at 0xC
    s32 mUnk10;              // at 0x10
    s32 mUnk14;              // at 0x14
    s32 mUnk18;              // at 0x18
    s32 mUnk1C;              // at 0x1C
    //! Court variant of the match: fn_802168AC sets it from the state word and
    //! the connected controllers, and RPTns_8021462C loads tns_Field_a.carc
    //! while it is 0 and tns_Field_b.carc while it is 1.
    s32 mUnk20;              // at 0x20
    //! Number of players the match holds: fn_80249068 loads a player's record
    //! only while the player number is below it, and RPTns_80244D94 copies it
    //! into the scene's entry count at 0x14C.
    s32 mNumPlayers;         // at 0x24
    s32 mUnk28;              // at 0x28
};

//! @}

#endif
