#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Entry of the lane path table read by the movement functions
 */
struct Entry0x24 {
    // total size: 0x24
    nw4r::math::VEC3 v[3]; // offset 0x0, size 0x24
};

// Declarations of data defined in other units
extern f32 lbl_803CA898[]; // 6 floats
extern Entry0x24 lbl_804BD150[];
extern nw4r::math::VEC3 lbl_804BD228[];

//! Lane offsets, one per lane
const f32 lbl_80393168[] = {-16.0f, 17.23f, -33.6f, 33.7f, -49.89f, 51.29f};

/**
 * @brief Fills the lane tables when the unit is loaded
 */
struct LaneTables {
    LaneTables() {
        lbl_804BD150[0].v[0].x = -11.8f;
        lbl_804BD150[0].v[0].y = 0.0f;
        lbl_804BD150[0].v[0].z = 53.0f;
        lbl_804BD150[0].v[1].x = -15.0f;
        lbl_804BD150[0].v[1].y = -1.0f;
        lbl_804BD150[0].v[1].z = 63.0f;
        lbl_804BD150[0].v[2].x = -19.0f;
        lbl_804BD150[0].v[2].y = -1.0f;
        lbl_804BD150[0].v[2].z = 72.0f;
        lbl_804BD150[1].v[0].x = 22.0f;
        lbl_804BD150[1].v[0].y = 0.0f;
        lbl_804BD150[1].v[0].z = 53.0f;
        lbl_804BD150[1].v[1].x = 19.0f;
        lbl_804BD150[1].v[1].y = -1.0f;
        lbl_804BD150[1].v[1].z = 63.0f;
        lbl_804BD150[1].v[2].x = 16.0f;
        lbl_804BD150[1].v[2].y = -1.0f;
        lbl_804BD150[1].v[2].z = 72.0f;
        lbl_804BD150[2].v[0].x = -38.0f;
        lbl_804BD150[2].v[0].y = 0.0f;
        lbl_804BD150[2].v[0].z = 53.0f;
        lbl_804BD150[2].v[1].x = -35.0f;
        lbl_804BD150[2].v[1].y = -1.0f;
        lbl_804BD150[2].v[1].z = 63.0f;
        lbl_804BD150[2].v[2].x = -31.0f;
        lbl_804BD150[2].v[2].y = -1.0f;
        lbl_804BD150[2].v[2].z = 72.0f;
        lbl_804BD150[3].v[0].x = 29.0f;
        lbl_804BD150[3].v[0].y = 0.0f;
        lbl_804BD150[3].v[0].z = 53.0f;
        lbl_804BD150[3].v[1].x = 32.0f;
        lbl_804BD150[3].v[1].y = -1.0f;
        lbl_804BD150[3].v[1].z = 63.0f;
        lbl_804BD150[3].v[2].x = 36.0f;
        lbl_804BD150[3].v[2].y = -1.0f;
        lbl_804BD150[3].v[2].z = 72.0f;
        lbl_804BD150[4].v[0].x = -45.3f;
        lbl_804BD150[4].v[0].y = 0.0f;
        lbl_804BD150[4].v[0].z = 53.0f;
        lbl_804BD150[4].v[1].x = -48.0f;
        lbl_804BD150[4].v[1].y = -1.0f;
        lbl_804BD150[4].v[1].z = 63.0f;
        lbl_804BD150[4].v[2].x = -52.0f;
        lbl_804BD150[4].v[2].y = -1.0f;
        lbl_804BD150[4].v[2].z = 72.0f;
        lbl_804BD150[5].v[0].x = 55.7f;
        lbl_804BD150[5].v[0].y = 0.0f;
        lbl_804BD150[5].v[0].z = 53.0f;
        lbl_804BD150[5].v[1].x = 52.0f;
        lbl_804BD150[5].v[1].y = -1.0f;
        lbl_804BD150[5].v[1].z = 63.0f;
        lbl_804BD150[5].v[2].x = 49.0f;
        lbl_804BD150[5].v[2].y = -1.0f;
        lbl_804BD150[5].v[2].z = 72.0f;
        lbl_804BD228[0].x = -21.0f;
        lbl_804BD228[0].y = 0.0f;
        lbl_804BD228[0].z = 40.0f;
        lbl_804BD228[1].x = 12.0f;
        lbl_804BD228[1].y = 0.0f;
        lbl_804BD228[1].z = 40.0f;
        lbl_804BD228[2].x = -29.0f;
        lbl_804BD228[2].y = 0.0f;
        lbl_804BD228[2].z = 40.0f;
        lbl_804BD228[3].x = 38.0f;
        lbl_804BD228[3].y = 0.0f;
        lbl_804BD228[3].z = 40.0f;
        lbl_804BD228[4].x = -55.0f;
        lbl_804BD228[4].y = 0.0f;
        lbl_804BD228[4].z = 40.0f;
        lbl_804BD228[5].x = 47.0f;
        lbl_804BD228[5].y = 0.0f;
        lbl_804BD228[5].z = 40.0f;
    }
};

//! The linker drops the object and keeps its initialiser
static LaneTables sLaneTables;

/**
 * @brief Averages the three vectors of a lane table entry
 *
 * @param pOut Output vector
 * @param pState Movement state
 */
extern "C" void fn_80346BA4(nw4r::math::VEC3* pOut,
                           const Bowling::NpcMovementState* pState) {
    Entry0x24& rEntry = lbl_804BD150[pState->laneIdx];
    nw4r::math::VEC3 vec = rEntry.v[0] + rEntry.v[1] + rEntry.v[2];
    VEC3Scale(pOut, &vec, 0.33333334f);
}

/**
 * @brief Sets the lane and seat indices of a movement state
 *
 * @param pState Movement state
 * @param laneIdx Lane index
 * @param npcIdx Seat index of the NPC on its lane
 */
extern "C" void fn_80346B98(Bowling::NpcMovementState* pState, u32 laneIdx,
                           u32 npcIdx) {
    pState->laneIdx = laneIdx;
    pState->npcIdx = npcIdx;
}

/**
 * @brief Gets the entry point of the state's seat, relative to its lane
 *
 * @param pState Movement state
 */
// fabricated
static inline nw4r::math::VEC3 GetLaneEntryPos(const Bowling::NpcMovementState* pState) {
    return lbl_804BD150[pState->laneIdx].v[pState->npcIdx] -
           nw4r::math::VEC3(lbl_80393168[pState->laneIdx], 0.0f, 0.0f);
}

/**
 * @brief Gets the middle point of the state's lane, relative to that lane
 *
 * @param pState Movement state
 */
// fabricated
static inline nw4r::math::VEC3 GetLaneMidPos(const Bowling::NpcMovementState* pState) {
    return lbl_804BD228[pState->laneIdx] -
           nw4r::math::VEC3(lbl_80393168[pState->laneIdx], 0.0f, 0.0f);
}

/**
 * @brief Eases the position of a state from its entry point to a maximum
 *
 * @param pOut Output position
 * @param pState Movement state
 * @param frame Animation frame
 * @param z Height
 * @param pFlag[out] Whether the frame passed the lane's switch frame
 * @param pT[out] Normalized phase, clamped to [0, 1]
 */
extern "C" void fn_803468FC(nw4r::math::VEC3* pOut,
                           Bowling::NpcMovementState* pState, f32 frame,
                           f32 z, u8* pFlag, f32* pT) {
    nw4r::math::VEC3 vEntry = GetLaneEntryPos(pState);
    nw4r::math::VEC3 vMid = GetLaneMidPos(pState);
    nw4r::math::VEC3 vMax(0.0f, 0.0f, 24.0f);

    pState->isMovementComplete = 0;
    if (z > 0.0f) {
        vMid.z = z;
    }

    if (frame < 120.0f) {
        f32 t = frame / 120.0f;
        *pOut = vEntry + (vMid - vEntry) * t;
    } else if (frame < 140.0f) {
        *pOut = vMid;
    } else if (frame < 270.0f) {
        f32 t = (frame - 140.0f) / 130.0f;
        *pOut = (vMax - vMid) * t + vMid;
    } else {
        *pOut = vMax;
        pState->isMovementComplete = 1;
    }

    if (frame < lbl_803CA898[pState->laneIdx]) {
        *pFlag = 0;
    } else {
        *pFlag = 1;
    }

    if (pT != NULL) {
        *pT = (frame - 120.0f) / 30.0f;
        if (*pT < 0.0f) {
            *pT = 0.0f;
        }
        if (*pT > 1.0f) {
            *pT = 1.0f;
        }
    }

    pOut->x += lbl_80393168[pState->laneIdx];
}

/**
 * @brief Eases the return position of a state and reports its phase
 *
 * @param pOut Output position
 * @param pState Movement state
 * @param a Phase frame
 * @param b Height
 * @param pFlag[out] Whether the movement passed its midpoint
 */
extern "C" void fn_803466E4(nw4r::math::VEC3* pOut,
                           Bowling::NpcMovementState* pState, f32 a, f32 b,
                           u8* pFlag) {
    nw4r::math::VEC3 start = pState->returnStartPos;
    nw4r::math::VEC3 delta = GetLaneMidPos(pState);
    nw4r::math::VEC3 vMax(0.0f, 0.0f, 24.0f);

    pState->isMovementComplete = 0;
    if (b > 0.0f) {
        delta.z = b;
    }

    if (a < 120.0f) {
        f32 t = a / 120.0f;
        *pOut = start + (delta - start) * t;
    } else if (a < 130.0f) {
        *pOut = delta;
    } else if (a < 250.0f) {
        f32 t = (a - 130.0f) / 120.0f;
        *pOut = (vMax - delta) * t + delta;
    } else {
        *pOut = vMax;
        pState->isMovementComplete = 1;
    }

    if (a < 130.0f) {
        *pFlag = 0;
    } else {
        *pFlag = 1;
    }

    pOut->x += lbl_80393168[pState->laneIdx];
}

/**
 * @brief Stores a position offset by a lane table entry
 *
 * @param pState Movement state
 * @param pPos Position
 */
extern "C" void fn_803466B0(Bowling::NpcMovementState* pState,
                           const nw4r::math::VEC3* pPos) {
    pState->returnStartPos = *pPos;
    pState->returnStartPos.x -= lbl_80393168[pState->laneIdx];
}

/**
 * @brief Eases a position between the origin and the target of a state
 *
 * @param pOut Output position
 * @param pState Movement state
 * @param frame Animation frame
 */
extern "C" void fn_8034656C(nw4r::math::VEC3* pOut,
                           Bowling::NpcMovementState* pState, f32 frame) {
    nw4r::math::VEC3 vMax(0.0f, 0.0f, 20.0f);
    f32 t = frame / 3.0f / 60.0f;
    pState->isMovementComplete = 0;
    *pOut = GetLaneEntryPos(pState);

    if (t > 1.0f) {
        t = 1.0f;
        pState->isMovementComplete = 1;
    }

    *pOut = (*pOut - pState->returnStartPos) * t + pState->returnStartPos;
    pOut->x += lbl_80393168[pState->laneIdx];
}
