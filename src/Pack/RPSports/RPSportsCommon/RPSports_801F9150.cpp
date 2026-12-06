#include <Pack/types_pack.h>

// Extern Functions
extern "C" const wchar_t* fn_801F72D4(f32 value);
extern "C" void* fn_801F6F2C(void* pObj, void* arg);
extern "C" u32 getChannel__14RPSysPlayerMgrCFl(void* pMgr, int channel);
extern "C" void fn_801F803C(void* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_801F704C();
extern "C" void __dl__FPv(void* pBlock);

// Extern Data
extern "C" u8* spInstance__14RPSysPlayerMgr;
extern "C" u8* spInstance__16RPSysQueuedScene;
extern "C" u32 lbl_803C2E58[];
extern "C" u32 lbl_80388608[];
extern "C" u8* lbl_804BF740;

//! Stand-in for the objects whose virtuals are called
class RPSportsDummy {
public:
    virtual void v0(int arg);
    virtual void v1();
    virtual void v2();
};

//! Small object allocated by fn_801F94C8
struct RPSportsCtor12 {
    u32* mVt; // at 0x0
    u8* mp4;  // at 0x4
    u8* mp8;  // at 0x8
};

/**
 * @brief Formats a value as a message
 *
 * @param value Value to test
 */
extern "C" const wchar_t* fn_801F938C(f32 value) {
    return fn_801F72D4(value);
}

/**
 * @brief Gets a field of this object
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F93FC(u8* pObj) {
    return *(u32*)(pObj + 8);
}

/**
 * @brief Gets the player manager's channel count
 */
extern "C" u32 fn_801F9404() {
    return *(u32*)(spInstance__14RPSysPlayerMgr + 0xC);
}

/**
 * @brief Gets the player manager's player count
 */
extern "C" u32 fn_801F9410() {
    return *(u32*)(spInstance__14RPSysPlayerMgr + 8);
}

/**
 * @brief Calls the virtual at 0x10 on the object at this+4
 *
 * @param pObj Object
 */
extern "C" void fn_801F941C(u8* pObj) {
    ((RPSportsDummy*)*(void**)(pObj + 4))->v2();
}

/**
 * @brief Calls the virtual at 0xC on the object at this+4
 *
 * @param pObj Object
 */
extern "C" void fn_801F9430(u8* pObj) {
    ((RPSportsDummy*)*(void**)(pObj + 4))->v1();
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Free flag
 */
extern "C" void* fn_801F9444(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Releases the queued scene object
 */
extern "C" void fn_801F9484() {
    if (lbl_804BF740 != NULL) {
        ((RPSportsDummy*)lbl_804BF740)->v0(1);
    }
    lbl_804BF740 = NULL;
}

/**
 * @brief Gets the entry at the specified index
 *
 * @param pObj Object
 */
extern "C" void fn_801F935C(u8* pObj) {
    fn_801F803C(fn_801F6F2C(*(void**)(pObj + 4), *(void**)(pObj + 8)));
}

/**
 * @brief Gets the entry at the specified index, clamped
 *
 * @param pObj Object
 * @param index Entry index
 */
extern "C" void* fn_801F9390(u8* pObj, int index) {
    if (index < 0) {
        return fn_801F6F2C(*(void**)(pObj + 4), *(void**)(pObj + 8));
    }
    if (*(s32*)(spInstance__14RPSysPlayerMgr + 8) <= index) {
        index = 0;
    }
    return fn_801F6F2C(*(void**)(pObj + 4), (void*)index);
}

/**
 * @brief Gets the controller channel of the specified player
 *
 * @param player Player index
 */
extern "C" u8 fn_801F93C4(void*, int player) {
    if (*(s32*)(spInstance__14RPSysPlayerMgr + 8) <= player) {
        player = 0;
    }
    return (u8)getChannel__14RPSysPlayerMgrCFl(spInstance__14RPSysPlayerMgr, player);
}

/**
 * @brief Creates the queued scene object
 */
extern "C" void fn_801F94C8() {
    RPSportsCtor12* pObj = (RPSportsCtor12*)__nw__FUl(0xC);

    if (pObj != NULL) {
        pObj->mVt = lbl_803C2E58;
        pObj->mp4 = NULL;
        pObj->mp8 = NULL;

        u8* pChild = (u8*)__nw__FUl(0x10);
        if (pChild != NULL) {
            pChild = (u8*)fn_801F704C();
        }
        pObj->mp4 = pChild;
    }
    lbl_804BF740 = (u8*)pObj;
}

/**
 * @brief Maps the queued scene's state to a scene index
 */
extern "C" u32 fn_801F9534() {
    switch (*(u32*)(spInstance__16RPSysQueuedScene + 8)) {
    case 6:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
    case 14:
        return 3;
    case 7:
        return 4;
    case 10:
        return 5;
    case 11:
    case 12:
    case 13:
        return 6;
    default:
        return 0;
    }
}

/**
 * @brief Sets a field of this object
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_801F96B4(u8* pObj, u32 value) {
    *(u32*)(pObj + 0x5A0) = value;
}

/**
 * @brief Tests whether this object is in state 2
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96FC(u8* pObj) {
    return *(u32*)(pObj + 4) == 2;
}

/**
 * @brief Applies the selected queued scene
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96BC(u8* pObj) {
    s32 idx = *(s32*)(pObj + 0xD0);
    if (idx < 0 && idx >= 7) {
        *(s32*)(pObj + 0xD0) = 0;
    }
    *(u32*)(spInstance__16RPSysQueuedScene + 8) = lbl_80388608[*(u32*)(pObj + 0xD0)];
    return 1;
}
