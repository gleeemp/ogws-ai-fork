#ifndef RP_SPORTS_COMMON_BASE_SCENE_H
#define RP_SPORTS_COMMON_BASE_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class Unk801FE230Part;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Base class for Sports Pack scenes
 */
class RPSportsBaseScene : public RPSysScene {
public:
    virtual void Configure() override;
    virtual void LoadResource() override;
    virtual void Reset() override;
    virtual void Calculate() override;
    virtual void Exit() override;

    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    virtual void UserDraw() override;
    virtual void DebugDraw() override;

public:
    //! Gets the menu layout part at 0x7C
    Unk801FE230Part* GetUnk7C() const {
        return unk7C;
    }

public:
    //! Scene state the exit path switches on
    s32 unk44; // at 0x44
    //! Game mode selected when the scene is configured
    s32 unk48; // at 0x48
    //! Fade direction state (nonzero while the fade-in runs)
    s32 unk4C; // at 0x4C
    //! Fade progress, 0.0f to 1.0f
    f32 unk50; // at 0x50
    //! Sport ID this scene was configured for
    s32 unk54; // at 0x54
    //! Fade flag written by the exit path
    //! Fade flag written by the exit path
    s32 unk58; // at 0x58
    //! Fade flag, cleared by the draw update
    s32 unk5C; // at 0x5C
    //! Message object this scene's text layers draw through
    RPSysMessage* mpMessage; // at 0x60

public:
    void* unk64; // at 0x64

public:
    void* unk68; // at 0x68
    //! Sound object the scene's sound effect wrappers play through
    void* mpUnk6C; // at 0x6C
    void* unk70; // at 0x70
    void* unk74; // at 0x74
    void* unk78; // at 0x78
    //! Menu layout part (Unk801FE230Part), operated on by the fn_801FF9xx functions
    Unk801FE230Part* unk7C; // at 0x7C
    void* unk80; // at 0x80
    void* unk84; // at 0x84
    void* unk88; // at 0x88

private:
    char unk8C[0x90 - 0x8C]; // at 0x8C

public:
    //! Player data table configured by fn_801EEC88
    void* unk90; // at 0x90
    void* unk94; // at 0x94
    void* unk98; // at 0x98
};

//! @}

#endif
