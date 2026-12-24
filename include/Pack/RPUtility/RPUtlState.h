#ifndef RP_UTILITY_STATE_H
#define RP_UTILITY_STATE_H
#include <Pack/types_pack.h>

/**
 * @brief State value with the states around it and two timers
 *
 * TODO(fork): placeholder names; the class is not named in symbols.txt.
 *
 * The state type is an enum in most users: with an integer the compiler
 * compares the states in another order.
 *
 * @tparam T State type
 */
template <typename T> class RPUtlStateBase {
public:
    T mState;       // current state
    T mNextState;   // state to go to with the next update
    T mLastState;   // state of the last update
    T mPrevState;   // state before the current one
    f32 mTimer;     // frames in the current state
    f32 mLastTimer; // timer of the last update
    s32 mUnk18;     // at 0x18 with a word-sized state

public:
    //! Sets every state to none
    void Clear() {
        mNextState = static_cast<T>(-1);
        mPrevState = static_cast<T>(-1);
        mLastState = static_cast<T>(-1);
        mState = static_cast<T>(-1);
        mLastTimer = 0.0f;
        mTimer = 0.0f;
        mUnk18 = 0;
    }

    //! Gets the current state
    T GetState() const {
        return mState;
    }

    //! Gets the frames spent in the current state
    f32 GetTimer() const {
        return mTimer;
    }

    //! Starts over in a state
    void Reset(T state = static_cast<T>(0)) {
        mPrevState = static_cast<T>(-1);
        mLastState = static_cast<T>(-1);
        mLastTimer = 0.0f;
        mTimer = 0.0f;
        mUnk18 = 0;
        mNextState = state;
        mState = state;
    }

    //! Goes to the requested state, or counts the step in this one
    void Calc(f32 step) {
        mLastTimer = mTimer;

        if (mNextState != static_cast<T>(-1)) {
            if (mNextState != mState) {
                mLastState = mState;
                mState = mNextState;
            }
            mNextState = static_cast<T>(-1);
        }

        if (mState != mLastState) {
            mPrevState = mLastState;
            mLastTimer = 0.0f;
            mTimer = 0.0f;
            mUnk18 = 0;
        } else {
            mTimer += step;
        }

        mLastState = GetState();
    }
};

/**
 * @brief State with a virtual destructor
 *
 * Each instantiation has its own vtable (lbl_803C1900, lbl_803CA154 and
 * lbl_803CA160 are three of them), behind the members of the base.
 *
 * @tparam T State type
 */
template <typename T> class RPUtlState : public RPUtlStateBase<T> {
public:
    RPUtlState() {
        Clear();
    }

    virtual ~RPUtlState() {}
};

#endif
