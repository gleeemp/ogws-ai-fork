#include <types.h>

#include <Pack/RPKernel.h>

/**
 * @brief Cursor screen object, the fields fn_801F9848 reads and writes
 */
struct Unk801FA014Obj {
    u8 pad_00[0x80];   // at 0x0
    s32 mCursor[3];    // at 0x80: current item per column
    s32 mCount[3];     // at 0x8C: item count per column
    u8 pad_98[0xC4 - 0x98]; // at 0x98
    s32 mUnkC4;        // at 0xC4
    u8 pad_C8[0xCC - 0xC8]; // at 0xC8
    s32 mUnkCC;        // at 0xCC
    u8 pad_D0[0xD5 - 0xD0]; // at 0xD0
    u8 mUnkD5;         // at 0xD5
};

/**
 * @brief Moves the cursor by the held direction buttons
 * @param pObj Cursor object
 * @param index Item the cursor points at
 * @return Item the cursor points at after this frame
 */
extern "C" s32 fn_801F9848(Unk801FA014Obj* pObj, s32 index) {
    s32 dx = 0;
    s32 dy = 0;
    u32 hold;

    if (pObj->mUnkD5 == 1) {
        s32 item = pObj->mUnkCC;

        if (item < 5) {
            dx = 0;
            dy = 0;
        } else if (item < 7) {
            dx = item - 4;
            dy = 0;
        }

        hold = RPSysCoreController::getActiveController()->mCursorHold;

        if (hold & 0x10008) {
            dy -= 1;
        }
        if (hold & 0x40001) {
            dx -= 1;
        }
        if (hold & 0x80002) {
            dx += 1;
        }
        if (hold & 0x20004) {
            dy += 1;
        }

        s32 column = (dx + 3) % 3;
        s32 count = pObj->mCount[column];
        s32 next = (pObj->mCursor[column] + (dy + count)) % count;

        if (column == 0) {
            pObj->mUnkCC = next;
            pObj->mCursor[0] = next;
        } else if (column < 3) {
            pObj->mUnkCC = column + 4;
            pObj->mCursor[1] = 0;
            pObj->mCursor[2] = 0;
        }

        return pObj->mUnkCC;
    }

    hold = RPSysCoreController::getActiveController()->mCursorHold;

    if ((hold & 0x10008) || (hold & 0x20004) || (hold & 0x40001) ||
        (hold & 0x80002)) {
        s32 item = pObj->mUnkC4;

        pObj->mUnkD5 = 1;
        pObj->mUnkCC = item;

        if (item < 5) {
            pObj->mCursor[0] = item;
        } else if (item < 7) {
            pObj->mCursor[1] = 0;
            pObj->mCursor[2] = 0;
        }

        return item;
    }

    return index;
}
