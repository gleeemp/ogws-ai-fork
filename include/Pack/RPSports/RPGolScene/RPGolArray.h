#ifndef RP_GOL_ARRAY_H
#define RP_GOL_ARRAY_H
#include <Pack/types_pack.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Small heap array with a count and a read cursor
 *
 * fabricated name: the binary has no class name for it. The four functions
 * from 0x8029AEAC to 0x8029AFF8 in RPGolMapObjBall.cpp are its constructor
 * instantiations for four element types, and the 4-entry array at
 * RPGolSimulateManagerObj::0xA0 plus the globals lbl_804BF880/884/888 are its
 * instances.
 */
template <typename T>
class RPGolArray {
public:
    RPGolArray(s32 count);

    //! Sets every element to one value and rewinds the cursor
    void Fill(const T& rValue) {
        for (s32 i = 0; i < mCount; i++) {
            mpData[i] = rValue;
        }
        mIndex = 0;
    }

    //! Stores a value and moves to the next entry, back to the first at the end
    void Push(const T& rValue) {
        mpData[mIndex] = rValue;
        mIndex++;
        if (mIndex >= mCount) {
            mIndex = 0;
        }
    }

    //! Gets the entry stored a number of pushes ago
    T& GetPrevious(s32 age) {
        return mpData[(mIndex - age + mCount) % mCount];
    }

    T* mpData;  // at 0x0
    s32 mCount; // at 0x4
    s32 mIndex; // at 0x8
};

template <typename T> RPGolArray<T>::RPGolArray(s32 count) {
    if (count > 0) {
        mpData = new T[count];
    }
    mCount = count;
    mIndex = 0;
}

//! @}

#endif
