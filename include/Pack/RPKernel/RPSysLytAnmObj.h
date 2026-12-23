#ifndef RP_KERNEL_LYT_ANM_OBJ_H
#define RP_KERNEL_LYT_ANM_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysFrameCtrl.h>

#include <nw4r/lyt.h>
#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Layout animation object
 */
class RPSysPauseMenu;

extern "C" void fn_801A0CE0(RPSysPauseMenu* pMenu);
extern "C" void fn_801A0E30(RPSysPauseMenu* pMenu);
extern "C" void fn_801A1130(RPSysPauseMenu* pMenu);
extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu);
extern "C" void fn_801A1A5C(RPSysPauseMenu* pMenu);

class RPSysLytAnmObj {
    friend class RPSysLayout;
    friend void fn_801A0CE0(RPSysPauseMenu* pMenu);
    friend void fn_801A0E30(RPSysPauseMenu* pMenu);
    friend void fn_801A1130(RPSysPauseMenu* pMenu);
    friend u8 fn_801A16BC(RPSysPauseMenu* pMenu);
    friend void fn_801A1A5C(RPSysPauseMenu* pMenu);

public:
    /**
     * @brief Constructor
     */
    RPSysLytAnmObj();

    /**
     * @brief Updates the layout animation
     */
    void calc();

    /**
     * @brief Resets the layout animation
     */
    void reset();

    /**
     * @brief Resets the animation position and flags
     */
    void resetFrame() { // fabricated
        mFrameCtrl.reset();
    }

    /**
     * @brief Rewinds to the start frame and enables the animation
     */
    void restart() {
        mFrameCtrl.restart();
    }

    /**
     * @brief Gets the current animation position
     */
    f32 getFrame() const {
        return mFrameCtrl.getFrame();
    }

    /**
     * @brief Starts playing the animation from the specified frame
     *
     * @param frame Starting frame (-1 to play from the current frame)
     */
    void play(s16 frame);

    /**
     * @brief Initializes the layout animation
     *
     * @param frame Starting frame
     * @param frameNum Number of frames to animate
     * @param playMode Animation policy
     */
    void init(s16 frame, s16 frameNum, RPSysFrameCtrl::EPlayMode playMode);

    /**
     * @brief Stops playing the animation
     */
    void stop() {
        mFrameCtrl.stop();
    }

    /**
     * @brief Gets the number of frames in this animation
     */
    f32 getFrameMax();

    /**
     * @brief Tests whether this animation has finished
     */
    bool isFinished() const {
        return mFrameCtrl.isFinished();
    }

    /**
     * @brief Tests whether this animation has looped at least once
     */
    bool isLooped() const {
        return mFrameCtrl.isLooped();
    }

    /**
     * @brief Sets the animation play policy
     *
     * @param playMode New play policy
     */
    void setPlayMode(RPSysFrameCtrl::EPlayMode playMode) {
        mFrameCtrl.setPlayMode(playMode);
    }

    /**
     * @brief Sets the current animation position
     *
     * @param frame New frame
     */
    void setFrame(f32 frame) {
        mFrameCtrl.setFrame(frame);
    }

    /**
     * @brief Gets the last frame of the animation
     */
    s16 getEndFrame() const { // fabricated
        return mFrameCtrl.getEndFrame();
    }

    /**
     * @brief Accesses the animation controller
     */
    RPSysFrameCtrl& getFrameCtrl() { // fabricated: name not recovered
        return mFrameCtrl;
    }

    /**
     * @brief Sets the animation update rate
     *
     * @param rate New update rate
     */
    void setRate(f32 rate) {
        mFrameCtrl.setRate(rate);
    }

private:
    /**
     * @brief Animation result flags
     */
    enum {
        EFlag_Finished = 1 << 0, //!< Non-looping animation has finished
        EFlag_Looped = 1 << 1,   //!< Animation has looped at least once
    };

public:
    //! Animation transform
    nw4r::lyt::AnimTransform* mpAnimTrans; // at 0x0
    //! Animation controller
    RPSysFrameCtrl mFrameCtrl; // at 0x4

    //! Number of animation contents
    u16 mNumAnimContent; // at 0x18
    //! Animation contents
    nw4r::lyt::AnimationLink* mpAnimContent; // at 0x1C

public:
    //! Linked-list node
    NW4R_UT_LIST_LINK_DECL(); // at 0x20
};

//! @}

#endif
