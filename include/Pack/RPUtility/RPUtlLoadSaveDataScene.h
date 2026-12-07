#ifndef RP_UTILITY_LOAD_SAVE_DATA_SCENE_H
#define RP_UTILITY_LOAD_SAVE_DATA_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

// Forward declarations
class RPSysSaveDataMgr;
class RPSysSystemWinMgr;

/**
 * @brief Base class for scenes which need to load the save file
 * @details Runs the load/save state machine: every step is one virtual
 * function of slots 0x5C..0xE4, which RPUtlLoadSaveDataScene.cpp implements.
 */
class RPUtlLoadSaveDataScene : public RPSysScene {
public:
    /**
     * @brief Gets the current load/save step
     */
    s32 getState() const {
        return mState;
    }

public:
    //! Current load/save step
    s32 mState; // at 0x44
    //! Text of the current message
    const wchar_t* mpMessageText; // at 0x48
    //! Save file manager
    RPSysSaveDataMgr* mpSaveDataMgr; // at 0x4C
    //! System window manager
    RPSysSystemWinMgr* mpWinMgr; // at 0x50
};

/**
 * @brief Virtual functions of a load/save data scene, from slot 0x5C on
 * @details TODO(fork): placeholder name. RPUtlLoadSaveDataScene's own virtual
 * functions cannot be declared on the class itself: every scene that derives
 * from it and is instantiated (RPSportsPackTitleScene) would then need a
 * definition for each one, while retail keeps the class's own vtable out of
 * the image and defines the slots only as the functions of this unit. Slots
 * are named by their vtable offset; the implementations are this unit's
 * fn_801CC0BC..fn_801CC9E8, one load/save step each. Slot 0x5C is overridden
 * by RPSportsPackTitleScene (fn_801EB9CC).
 */
class RPUtlLoadSaveDataSceneVt : public RPUtlLoadSaveDataScene {
public:
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual void unkD4();
    virtual void unkD8();
    virtual void unkDC();
    virtual void unkE0();
    virtual void unkE4();
};

#endif
