#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void fn_8032889C(void* pObj, f32* pVec);

// Declarations of data defined in this unit
extern f32 lbl_804C62BC;

/**
 * @brief Object operated on by fn_80338724
 */
struct Unk80338724 {
    // total size: 0x74
    u8 pad_00[0x70];  // offset 0x0, size 0x70
    f32 field_0x70;   // offset 0x70, size 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_8033871C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80338720() {}

/**
 * @brief Passes a vector built around one float of the object to another function
 *
 * @param pUnk Unknown, not read
 * @param pObj Object to pass on
 * @param pData Object the vector reads
 */
extern "C" void fn_80338724(void* /* unused */, void* pObj, Unk80338724* pData) {
    f32 vec[3];

    vec[1] = pData->field_0x70;
    vec[0] = lbl_804C62BC;
    vec[2] = lbl_804C62BC;
    fn_8032889C(pObj, vec);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_803394BC() {}

// Extern Data
extern f32 lbl_804C62E4;
extern f32 lbl_804C6304;

// Extern Functions
extern "C" void fn_8033C3B0(void* p1, void* p2, void* p3, void* p4, void* p5,
                            void* p6, void* p7, f32 f);

/**
 * @brief Object whose virtual method reads a float
 */
class Unk803394C0V {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual f32* get();
};

/**
 * @brief Object operated on by fn_803394C0
 */
struct Unk803394C0 {
    u8 pad_00[0x18];       // at 0x0
    Unk803394C0V* pVtbl;  // at 0x18
};

/**
 * @brief Third argument of fn_803394C0
 */
struct Unk803394C0Arg5 {
    u8 pad_00[0x14];  // at 0x0
    f32 field_0x14;   // at 0x14
    u8 pad_18[0x74];  // at 0x18
    f32 field_0x8C;   // at 0x8C
    f32 field_0x90;   // at 0x90
    u8 pad_94[0x7C];  // at 0x94
    f32 field_0x110;  // at 0x110
};

/**
 * @brief Chooses the easing value from the object's range
 *
 * @param pObj Object
 * @param p2 Second argument
 * @param p5 Object with the range
 * @param p4 Fourth argument
 * @param p5a Fifth argument
 * @param p6 Sixth argument
 * @param p7 Seventh argument
 * @param f Easing value
 */
extern "C" void fn_803394C0(Unk803394C0* pObj, void* p2,
                            Unk803394C0Arg5* pRange, void* p4, void* p5a,
                            void* p6, void* p7, f32 f) {
    f32 span = lbl_804C62E4 * pRange->field_0x14 -
               (pRange->field_0x8C - pRange->field_0x90) - lbl_804C6304 -
               pRange->field_0x110;

    if (*pObj->pVtbl->get() < -span || *pObj->pVtbl->get() > span) {
        fn_8033C3B0(pObj, p2, pRange, p4, p5a, p6, p7, lbl_804C62BC);
    } else {
        fn_8033C3B0(pObj, p2, pRange, p4, p5a, p6, p7, f);
    }
}
