#include <Pack/RPSports/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlLerp.h>
#include <Pack/RPUtility/RPUtlObject.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>
#include <types.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPUtility/RPUtlBaseSequence.h>

/**
 * @brief Pose object the unit keeps at the scene object's 0x26C
 *
 * TODO(fork): placeholder name; the class is not identified yet.
 */
struct RPBsbCommonPose {
    char unk0[0x8];      // at 0x0
    f32 mUnk08;          // at 0x8
    f32 mUnk0C;          // at 0xC
    f32 mUnk10;          // at 0x10
    char unk14[0x20 - 0x14]; // at 0x14
    f32 mUnk20;          // at 0x20
    f32 mUnk24;          // at 0x24
    f32 mUnk28;          // at 0x28
};

/**
 * @brief Scene object the two functions below initialise
 *
 * TODO(fork): placeholder name; the other functions of the unit still use raw offsets.
 */
struct RPBsbCommonObj {
    char unk0[0x14];                    // at 0x0
    u32 mUnk14;                         // at 0x14 (handle)
    s32 mUnk18;                         // at 0x18
    s32 mUnk1C;                         // at 0x1C
    f32 mUnk20;                         // at 0x20
    s32 mUnk24;                         // at 0x24
    s32 mUnk28;                         // at 0x28
    u8 mUnk2C;                          // at 0x2C
    char unk2D[0x26C - 0x2D];           // at 0x2D
    RPBsbCommonPose* mpUnk26C;          // at 0x26C
    char unk270[0x2AC - 0x270];         // at 0x270
    s32 mUnk2AC;                        // at 0x2AC
    f32 mUnk2B0;                        // at 0x2B0
    char unk2B4[0x2CC - 0x2B4];         // at 0x2B4
    f32 mUnk2CC;                        // at 0x2CC
    f32 mUnk2D0;                        // at 0x2D0
    f32 mUnk2D4;                        // at 0x2D4
    f32 mUnk2D8;                        // at 0x2D8
    f32 mUnk2DC;                        // at 0x2DC
    f32 mUnk2E0;                        // at 0x2E0
    f32 mUnk2E4;                        // at 0x2E4
    f32 mUnk2E8;                        // at 0x2E8
};

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);

// Extern Data
extern "C" const float lbl_804C391C;

extern "C" float lbl_804BE4D4;
extern "C" float lbl_804BE4D8;
extern "C" float lbl_804BE4DC;
extern "C" float lbl_804BE4E0;
extern "C" float lbl_804BE4E4;
extern "C" s32 lbl_804BE4E8;
extern "C" float lbl_804BE444;
extern "C" float lbl_804BE490;
extern "C" float lbl_804BE494;
extern "C" float lbl_804BE498;
extern "C" float lbl_804BE49C;
extern "C" float lbl_804BE4A0;
extern "C" float lbl_804BE4A4;
extern "C" float lbl_804BE4A8;
extern "C" float lbl_804BE4AC;
extern "C" float lbl_804BE4B0;
extern "C" float lbl_804BE4B4;
extern "C" float lbl_804BE4B8;
extern "C" float lbl_804BE4BC;
extern "C" float lbl_804BE4C0;
extern "C" float lbl_804BF820;
extern "C" float lbl_804BE448;
extern "C" float lbl_804BE44C;
extern "C" float lbl_804BE450;
extern "C" float lbl_804BE454;
extern "C" float lbl_804BE458;
extern "C" float lbl_804BE45C;
extern "C" float lbl_804BE460;
extern "C" float lbl_804BE464;
extern "C" float lbl_804BE50C;
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" u8* spInstance__17RPSysProjectLocal;
extern "C" float lbl_804BE4C4;
extern "C" float lbl_804BE4CC;
extern "C" const float lbl_804BE510;
extern "C" float lbl_804BE4EC;
extern "C" Unk8026E440 lbl_804A7EB0[];

// lbl_804A7D00 (0x1B0 bytes, from the retail symbol table) labels the .bss the shot
// table below registers; its interior is the compiler's, so it has no source of its own.

/**
 * @brief Finds a camera shot by its id (fabricated: inlined everywhere)
 *
 * @param id Shot id
 */
static inline const Unk8026E440* FindShot(s32 id) {
    for (s32 i = 0;; i++) {
        if (lbl_804A7EB0[i].mUnk04 == id) {
            return &lbl_804A7EB0[i];
        }
    }
}

extern "C" float lbl_804BE46C;
extern "C" void fn_8024EE1C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8024F080(void* pObj);
extern "C" void fn_801BEB18(float* pQuat);
extern "C" void fn_801BEAF4(float* pOut, float* pIn, float angle);
extern "C" void fn_801BEC50(float* pOut, float* pA, float* pB);
extern "C" float lbl_804BE468;
extern "C" void fn_80258978(float* pOut, void* pObj);
extern "C" float lbl_804BE470;
extern "C" float lbl_804BE474;
extern "C" float lbl_804BE478;
extern "C" float lbl_804BE4C8;
extern "C" float lbl_804BE504;
extern "C" float lbl_804BE47C;
extern "C" float lbl_804BE480;
extern "C" float lbl_804BE484;
extern "C" float lbl_804BE488;
extern "C" float lbl_804BE48C;
extern "C" float lbl_804C392C;
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);
extern "C" int fn_80265074(Unk80265870Models* pObj, s32* pOut);
extern "C" Unk80265870Model* fn_802640B0(Unk80265870Models* pObj, s32 value);

/**
 * @brief Copies a vector into a float array
 */
static inline void LoadVec(const nw4r::math::VEC3& v, float* p) {
    p[0] = v.x;
    p[1] = v.y;
    p[2] = v.z;
}

/**
 * @brief Copies a float array into a vector
 */
static inline void StoreVec(nw4r::math::VEC3& v, const float* p) {
    v.x = p[0];
    v.y = p[1];
    v.z = p[2];
}

// Extern Functions
extern "C" int fn_801C4900(Unk8026F108* pObj, Unk803C69B0* pState);

extern "C" void fn_801C4914(Unk8026F108* pObj);
extern "C" void fn_801C48F4(Unk8026F108* pObj, Unk803C69B0* pState);

// The two halves of this unit call these unnamed vector helpers with their own pointer
// type (float arrays in one, VEC3 in the other), so they take the address of the vector.
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);

extern "C" void fn_801BF308(void* pOut, void* pA, void* pB);

extern "C" void fn_801BF32C(void* pOut, void* pIn, f32 scale);

extern "C" void fn_80254AD0(void* pOut, Unk8026F128Inner* pIn);
extern "C" void fn_80253060(void* pOut, Unk8026F128Inner* pIn);
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos);

extern "C" void fn_8025C0AC(void* pOut, void* pIn, void* pTarget, f32 t);

extern "C" void fn_8024F0E4(Unk803C6148* pObj);
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f);
u8 lbl_804BE3B0 = 1;
float lbl_804BE3B4 = 20.0f;
u8 lbl_804BE3CC = 1;
u8 lbl_804BE3E0 = 1;
u8 lbl_804BE400 = 1;
float lbl_804BE3B8 = 30.0f;
float lbl_804BE3BC = 0.05f;
float lbl_804BE3C0 = 0.015f;
float lbl_804BE3C4 = 0.05f;
float lbl_804BE3C8 = 2.0f;
float lbl_804BE3D0 = 100.0f;
float lbl_804BE3D4 = 400.0f;
float lbl_804BE3D8 = 600.0f;
float lbl_804BE3DC = 800.0f;
float lbl_804BE3E4 = 50.0f;
float lbl_804BE3E8 = 250.0f;
float lbl_804BE3EC = 350.0f;
float lbl_804BE3F0 = 140.0f;
float lbl_804BE3F4 = 400.0f;
float lbl_804BE3F8 = 0.001f;
float lbl_804BE3FC = 0.01f;
float lbl_804BE404 = 0.2f;
float lbl_804BE408 = 6.0f;
float lbl_804BE40C = 10000.0f;
float lbl_804BE410 = 60.0f;
float lbl_804BE414 = 20.0f;
float lbl_804BE418 = 12.0f;
float lbl_804BE41C = 0.3f;
float lbl_804BE420 = 1.5f;
float lbl_804BE424 = 0.1f;
float lbl_804BE428 = 60.0f;
float lbl_804BE42C = 30.0f;
float lbl_804BE430 = 200.0f;
float lbl_804BE434 = 0.001f;
float lbl_804BE438 = 1.0f;
float lbl_804BE43C = 14.0f;
float lbl_804BE440 = 0.0001f;
float lbl_804BE4D0 = 200.0f;
float lbl_804BE4F0 = 21.0f;
float lbl_804BE4F4 = 1.8f;
float lbl_804BE4F8 = 16.0f;
float lbl_804BE4FC = 200.0f;
float lbl_804BE500 = 200.0f;
float lbl_804BE504 = 1.0f;
extern "C" const float lbl_804BE508;
class RPBsbObject;
typedef void (RPBsbObject::*RPBsbCallback)();

/**
 * @brief Object that owns a target and three of its member function pointers
 *
 * Metrowerks stores a member function pointer in twelve bytes, so the three of
 * them follow each other from 0x8 with no padding between them.
 */
class RPBsbObject {
public:
    char unk00[0x4];       // at 0x0
    RPBsbObject* mOwner;   // at 0x4
    RPBsbCallback mCall0;  // at 0x8
    RPBsbCallback mCall1;  // at 0x14
    RPBsbCallback mCall2;  // at 0x20
};

class Unk8026F108;
typedef void (Unk8026F108::*Unk80278CC0Callback)();

/**
 * @brief One of the sequence object's states (0x20 bytes)
 *
 * The table at 0x0 is the state's dispatch table, the owner at 0x4 the object
 * that runs it, and the two callbacks at 0x8 and 0x14 its actions.
 *
 * TODO(fork): placeholder name; the table entries are still unnamed.
 */
struct Unk80278CC0State {
    void* mpVtbl;                  // at 0x0
    Unk8026F108* mpOwner;          // at 0x4
    Unk80278CC0Callback mpCallback; // at 0x8
    Unk80278CC0Callback mpUpdate;   // at 0x14
};

/**
 * @brief The two callbacks one state gets, as the table at 0x74 holds them
 */
struct Unk80278CC0CallbackPair {
    Unk80278CC0Callback mpUpdate;   // at 0x0
    Unk80278CC0Callback mpCallback; // at 0xC
};

/**
 * @brief The callbacks at 0x74 of the unit's first run-time table
 */
struct Unk803C6720 {
    char unk00[0x74];                            // at 0x0
    Unk80278CC0CallbackPair mPairs[14];          // at 0x74
};

// Extern Functions
extern "C" void fn_801C4994(void* pObj);

extern "C" void fn_801BFE4C(void* pObj);
extern "C" u8 lbl_803C68E8[];
extern "C" u8 lbl_803C69B0[];
extern "C" u8 lbl_803C1A4C[];
extern "C" f32 lbl_804BE4FC;
extern "C" Unk803C6720 jumptable_803C6720;
extern "C" Unk80278CC0Callback __ptmf_null;
extern "C" void fn_8027895C(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" void* fn_80278964(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" s32 fn_8027896C(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_80278C98(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_80278CB8(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_80278CBC(Unk8026F108* pThis) DECOMP_DONT_INLINE;
extern "C" void* fn_801F9390(void* pMgr, int index);
extern "C" s32 fn_801F8470(void* pPad);
extern "C" s32 fn_801F8494(void* pPad);
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" RPBsbInputMode* lbl_804BF708;
extern "C" void* lbl_804BF740;

/**
 * @brief The sequence object (Unk8026F108) as the class that destroys its shots
 *
 * TODO(fork): placeholder name; merge with Unk8026F108 when that is a class.
 */
class Unk80278CC0 : public RPUtlBaseSequence, public Unk803C17F8 {
public:
    virtual ~Unk80278CC0(); // at 0x8

    char unk40[0x31C - 0x40]; // at 0x40
    Unk8026E440 mUnk31C;      // at 0x31C
    Unk8026E440 mUnk354;      // at 0x354
};

//! Camera shots of the scene; the last one ends the table
Unk8026E440 lbl_804A7EB0[36] = {
    Unk8026E440(0, RPUtlVec3(-19.7f, 11.0f, -22.5f),
                RPUtlVec3(483.9f, -57.7f, 483.5f), 39.0f),
    Unk8026E440(1, RPUtlVec3(-20.2f, 18.6f, -22.0f),
                RPUtlVec3(461.1f, -201.8f, 462.0f), 39.5f),
    Unk8026E440(2, RPUtlVec3(-24.2f, 14.9f, -21.6f),
                RPUtlVec3(509.2f, -111.3f, 440.8f), 32.5f),
    Unk8026E440(3, RPUtlVec3(-20.5f, 9.5f, -24.0f),
                RPUtlVec3(492.0f, -15.3f, 477.0f), 36.5f),
    Unk8026E440(4, RPUtlVec3(-20.5f, 18.2f, -20.5f),
                RPUtlVec3(469.7f, -165.8f, 469.7f), 39.0f),
    Unk8026E440(5, RPUtlVec3(-19.7f, 11.0f, -22.5f),
                RPUtlVec3(483.9f, -57.7f, 483.5f), 62.4f),
    Unk8026E440(6, RPUtlVec3(300.1f, 14.9f, 248.7f),
                RPUtlVec3(-261.2f, -1.8f, -197.4f), 4.5f),
    Unk8026E440(7, RPUtlVec3(159.1f, 14.6f, 144.3f),
                RPUtlVec3(-385.3f, -18.1f, -321.5f), 22.0f),
    Unk8026E440(8, RPUtlVec3(321.2f, 19.6f, 280.9f),
                RPUtlVec3(-223.7f, -3.4f, -184.9f), 3.5f),
    Unk8026E440(9, RPUtlVec3(188.8f, 14.6f, 166.0f),
                RPUtlVec3(-364.9f, -5.6f, -289.4f), 12.5f),
    Unk8026E440(10, RPUtlVec3(154.0f, 8.6f, 137.6f),
                RPUtlVec3(-424.2f, 42.4f, -285.6f), 19.8f),
    Unk8026E440(11, RPUtlVec3(140.4f, 16.0f, 127.7f),
                RPUtlVec3(-408.0f, -84.8f, -323.4f), 35.5f),
    Unk8026E440(12, RPUtlVec3(-59.8f, 73.0f, -59.8f),
                RPUtlVec3(400.0f, -223.3f, 400.0f), 39.0f),
    Unk8026E440(14, RPUtlVec3(-46.3f, 112.4f, -46.3f),
                RPUtlVec3(362.1f, -308.3f, 362.1f), 54.0f),
    Unk8026E440(13, RPUtlVec3(-92.0f, 83.4f, -92.0f),
                RPUtlVec3(375.2f, -188.9f, 375.2f), 44.0f),
    Unk8026E440(20, RPUtlVec3(-120.0f, 126.0f, -120.0f),
                RPUtlVec3(345.5f, -153.5f, 345.5f), 39.0f),
    Unk8026E440(19, RPUtlVec3(-24.9f, 3.4f, 14.5f),
                RPUtlVec3(8.6f, 8.5f, -6.8f), 29.0f),
    Unk8026E440(15, RPUtlVec3(89.1f, 9.4f, 100.7f),
                RPUtlVec3(753.4f, 69.2f, 364.2f), 56.0f),
    Unk8026E440(16, RPUtlVec3(88.7f, 9.2f, 102.6f),
                RPUtlVec3(756.0f, 71.7f, 357.6f), 55.5f),
    Unk8026E440(17, RPUtlVec3(11.7f, 4.6f, 11.7f),
                RPUtlVec3(-227.6f, 114.3f, -655.4f), 66.0f),
    Unk8026E440(18, RPUtlVec3(3.8f, 5.0f, 21.9f),
                RPUtlVec3(-397.1f, 99.3f, -565.2f), 64.5f),
    Unk8026E440(21, RPUtlVec3(-112.7f, 89.0f, 171.5f),
                RPUtlVec3(589.5f, -37.4f, 98.9f), 21.0f),
    Unk8026E440(22, RPUtlVec3(112.7f, 89.0f, -171.5f),
                RPUtlVec3(589.5f, -37.4f, 98.9f), 21.0f),
    Unk8026E440(23, RPUtlVec3(106.0f, 104.6f, 871.9f),
                RPUtlVec3(-74.8f, 35.5f, 181.3f), 23.5f),
    Unk8026E440(24, RPUtlVec3(8.4f, 4.2f, 16.5f),
                RPUtlVec3(7.4f, 6.8f, -23.3f), 57.1f),
    Unk8026E440(25, RPUtlVec3(-211.0f, 129.0f, -211.0f),
                RPUtlVec3(290.0f, 26.5f, 290.0f), 39.0f),
    Unk8026E440(26, RPUtlVec3(-71.0f, 71.0f, -71.0f),
                RPUtlVec3(395.0f, -207.8f, 395.0f), 39.0f),
    Unk8026E440(27, RPUtlVec3(104.0f, 7.6f, 91.9f),
                RPUtlVec3(305.8f, 136.5f, 768.0f), 62.0f),
    Unk8026E440(28, RPUtlVec3(103.2f, 17.4f, 92.6f),
                RPUtlVec3(340.6f, -252.7f, 713.1f), 62.0f),
    Unk8026E440(29, RPUtlVec3(13.9f, 4.0f, 10.4f),
                RPUtlVec3(-268.1f, 123.3f, -638.1f), 62.0f),
    Unk8026E440(30, RPUtlVec3(13.1f, 15.0f, 8.7f),
                RPUtlVec3(-245.2f, -292.5f, -585.5f), 62.0f),
    Unk8026E440(31, RPUtlVec3(-223.3f, 145.0f, -223.3f),
                RPUtlVec3(275.0f, 11.6f, 275.0f), 39.0f),
    Unk8026E440(32, RPUtlVec3(293.0f, 335.0f, 293.0f),
                RPUtlVec3(775.0f, 111.2f, 775.0f), 39.0f),
    Unk8026E440(33, RPUtlVec3(42.8f, 7.2f, 42.8f),
                RPUtlVec3(530.5f, 298.3f, 530.5f), 59.0f),
    Unk8026E440(34, RPUtlVec3(-10.2f, 7.2f, -10.2f),
                RPUtlVec3(477.5f, 298.3f, 477.5f), 59.0f),
    Unk8026E440(-1, RPUtlVec3(0.0f, 0.0f, 0.0f),
                RPUtlVec3(0.0f, 0.0f, 0.0f), 0.0f),
};

// Static vectors of the unit
RPUtlVec3 lbl_804A869C(-50.0f, 0.0f, -50.0f);

RPUtlVec3 lbl_804A86B4(500.0f, 700.0f, 500.0f);
RPUtlVec3 lbl_804A86CC(106.0f, 104.6f, 871.9f);
RPUtlVec3 lbl_804A86E4(-74.8f, 35.5f, 181.3f);

/**
 * @brief Configures the timer object from the session's input state
 */
extern "C" void fn_8027A3C4(void* /* unused */, RPBsbTimer* pTimer) {
    s32 state;
    void* pMgr;
    s32 mode;

    pMgr = lbl_804BF740;
    if (lbl_804BF708 != NULL) {
        state = lbl_804BF708->mMode;
        mode = lbl_804BF708->mUnk0C;
        pTimer->mEntries[0].mUnk04 = fn_801F8470(fn_801F9390(pMgr, 0));
        pTimer->mEntries[0].mUnk05 = fn_801F8494(fn_801F9390(pMgr, 0));
        pTimer->mEntries[1].mUnk04 = fn_801F8470(fn_801F9390(pMgr, 1));
        pTimer->mEntries[1].mUnk05 = fn_801F8494(fn_801F9390(pMgr, 1));
        switch (state) {
        case 2:
            pTimer->mUnk10 = 0;
            if (fn_801F9410(pMgr) <= 1) {
                pTimer->mEntries[0].mUnk06 = 0;
                pTimer->mUnk14 = 1;
                pTimer->mEntries[1].mUnk06 = 1;
                return;
            }
            pTimer->mUnk14 = 0;
            pTimer->mEntries[0].mUnk06 = 0;
            pTimer->mEntries[1].mUnk06 = 0;
            break;
        case 0:
        case 1:
            switch (mode) {
            case 0:
                pTimer->mUnk10 = 1;
                break;
            case 1:
                pTimer->mUnk10 = 3;
                break;
            case 2:
                pTimer->mUnk10 = 2;
                break;
            default:
                pTimer->mUnk10 = 1;
                break;
            }
            break;
        }
    }
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3B4(u8* p) {
    fn_80278CBC((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3AC(u8* p) {
    fn_80278CB8((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3A4(u8* p) {
    fn_80278C98((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A39C(u8* p) {
    fn_8027896C((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A394(u8* p) {
    fn_80278964((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A38C(u8* p) {
    fn_8027895C((Unk8026F108*)(p - 0x2c));
}

/**
 * @brief Runs the second callback
 */
extern "C" void fn_80279690(RPBsbObject* pThis) {
    (pThis->mOwner->*pThis->mCall1)();
}

/**
 * @brief Runs the first callback
 */
extern "C" void fn_80279660(RPBsbObject* pThis) {
    (pThis->mOwner->*pThis->mCall0)();
}

/**
 * @brief Releases the object when it has a positive size
 */
extern "C" void* fn_80279620(void* pBlock, s32 size) {
    if (pBlock != NULL && size > 0) {
        ::operator delete(pBlock);
    }

    return pBlock;
}

/**
 * @brief Constructs the sequence object at the scene object's 0x108
 *
 * The fourteen states at 0x40 are one member's default construction, which
 * the compiler unrolled: each gets its table pointer, a NULL owner and two
 * null member pointers. The table pointer at 0x28 and the one at 0x2C pair up
 * as the two virtual tables of the bases.
 *
 * The frame is right (0x190) and no float register is saved, because the zero
 * and one are literal stores: retail reloads 0.0f on both sides of the two
 * Unk8026E440 constructors, and names the callback table's address at the top
 * of the body.
 *
 * The callback table the states read is the unit's first run-time table at
 * 0x803C6720, whose 0x74-byte prefix holds its own switch data; naming that
 * prefix as a member of the table is what lets the callback pairs be reached
 * as offsets of the symbol itself, as retail reaches them from r30.
 *
 * TODO(fork): 83.44% scheduling: every instruction is in place, and the last
 * points are the schedule of the fourteen state writes. Retail copies each
 * state's two member pointers into its own 0x18-byte stack slot (0x8-0x158 of
 * the frame) and takes the pair's address as a separate register before the
 * six loads, so a group of addresses is hoisted and `this` and the three
 * arguments hold r26-r29; this body keeps one table base, folds the offset
 * into each load and reuses the same stack slot offsets from 0x10 up. That
 * shape is an inlined setter taking the two twelve-byte pointers by value,
 * which needs the state to be RPUtlSequenceState; the members here are still
 * written by offset, as the class's name is not in the binary (R7).
 */
extern "C" void fn_80278D34(u8* pThis, void* arg1, const nw4r::math::VEC3* pVec, void* arg3) {
    Unk80278CC0State* pStates;

    fn_801C4994(pThis);
    fn_801BFE4C(pThis + 0x2C);
    *(u8**)(pThis + 0x28) = lbl_803C68E8;
    *(u8**)(pThis + 0x2C) = lbl_803C68E8 + 0x18;

    pStates = (Unk80278CC0State*)(pThis + 0x40);
    pStates[0].mpVtbl = lbl_803C69B0;
    pStates[0].mpOwner = NULL;
    pStates[0].mpCallback = __ptmf_null;
    pStates[0].mpUpdate = __ptmf_null;
    pStates[1].mpVtbl = lbl_803C69B0;
    pStates[1].mpOwner = NULL;
    pStates[1].mpCallback = __ptmf_null;
    pStates[1].mpUpdate = __ptmf_null;
    pStates[2].mpVtbl = lbl_803C69B0;
    pStates[2].mpOwner = NULL;
    pStates[2].mpCallback = __ptmf_null;
    pStates[2].mpUpdate = __ptmf_null;
    pStates[3].mpVtbl = lbl_803C69B0;
    pStates[3].mpOwner = NULL;
    pStates[3].mpCallback = __ptmf_null;
    pStates[3].mpUpdate = __ptmf_null;
    pStates[4].mpVtbl = lbl_803C69B0;
    pStates[4].mpOwner = NULL;
    pStates[4].mpCallback = __ptmf_null;
    pStates[4].mpUpdate = __ptmf_null;
    pStates[5].mpVtbl = lbl_803C69B0;
    pStates[5].mpOwner = NULL;
    pStates[5].mpCallback = __ptmf_null;
    pStates[5].mpUpdate = __ptmf_null;
    pStates[6].mpVtbl = lbl_803C69B0;
    pStates[6].mpOwner = NULL;
    pStates[6].mpCallback = __ptmf_null;
    pStates[6].mpUpdate = __ptmf_null;
    pStates[7].mpVtbl = lbl_803C69B0;
    pStates[7].mpOwner = NULL;
    pStates[7].mpCallback = __ptmf_null;
    pStates[7].mpUpdate = __ptmf_null;
    pStates[8].mpVtbl = lbl_803C69B0;
    pStates[8].mpOwner = NULL;
    pStates[8].mpCallback = __ptmf_null;
    pStates[8].mpUpdate = __ptmf_null;
    pStates[9].mpVtbl = lbl_803C69B0;
    pStates[9].mpOwner = NULL;
    pStates[9].mpCallback = __ptmf_null;
    pStates[9].mpUpdate = __ptmf_null;
    pStates[10].mpVtbl = lbl_803C69B0;
    pStates[10].mpOwner = NULL;
    pStates[10].mpCallback = __ptmf_null;
    pStates[10].mpUpdate = __ptmf_null;
    pStates[11].mpVtbl = lbl_803C69B0;
    pStates[11].mpOwner = NULL;
    pStates[11].mpCallback = __ptmf_null;
    pStates[11].mpUpdate = __ptmf_null;
    pStates[12].mpVtbl = lbl_803C1A4C;
    // @bug state 12 is given the template's table over the base one
    pStates[12].mpVtbl = lbl_803C69B0;
    pStates[12].mpOwner = NULL;
    pStates[12].mpCallback = __ptmf_null;
    pStates[12].mpUpdate = __ptmf_null;
    pStates[13].mpVtbl = lbl_803C69B0;
    pStates[13].mpOwner = NULL;
    pStates[13].mpCallback = __ptmf_null;
    pStates[13].mpUpdate = __ptmf_null;

    f32 x = pVec->x;
    f32 y = pVec->y;
    f32 z = pVec->z;

    *(void**)(pThis + 0x200) = arg3;
    *(s32*)(pThis + 0x204) = 0;
    *(s32*)(pThis + 0x208) = 0;
    *(u8*)(pThis + 0x20C) = 0;
    *(u8*)(pThis + 0x20D) = 0;
    *(u8*)(pThis + 0x20E) = 0;
    *(u8*)(pThis + 0x20F) = 0;
    *(f32*)(pThis + 0x214) = 1.0f;
    *(void**)(pThis + 0x26C) = arg1;
    *(s32*)(pThis + 0x270) = 0;
    *(s32*)(pThis + 0x274) = 0;
    *(s32*)(pThis + 0x278) = 0;
    *(s32*)(pThis + 0x27C) = 0;
    *(s32*)(pThis + 0x280) = 0;
    *(f32*)(pThis + 0x290) = x;
    *(f32*)(pThis + 0x294) = y;
    *(f32*)(pThis + 0x298) = z;
    u8 flag = 1;
    *(u8*)(pThis + 0x2A8) = flag;
    *(s32*)(pThis + 0x2AC) = 0;
    *(f32*)(pThis + 0x2B0) = 0.0f;
    *(f32*)(pThis + 0x2F0) = 0.0f;
    *(f32*)(pThis + 0x2F4) = 0.0f;
    *(f32*)(pThis + 0x2F8) = 0.0f;
    *(f32*)(pThis + 0x2FC) = 0.0f;
    *(f32*)(pThis + 0x300) = 0.0f;
    *(f32*)(pThis + 0x304) = 0.0f;
    new (pThis + 0x31C) Unk8026E440();
    new (pThis + 0x354) Unk8026E440();
    *(s32*)(pThis + 0x3B0) = 0;
    *(f32*)(pThis + 0x38C) = 0.0f;
    *(f32*)(pThis + 0x390) = 0.0f;
    *(f32*)(pThis + 0x394) = 0.0f;
    *(f32*)(pThis + 0x398) = 0.0f;
    *(f32*)(pThis + 0x39C) = 0.0f;
    *(f32*)(pThis + 0x3A0) = 0.0f;
    *(u8*)(pThis + 0x20C) = 0;
    *(s32*)(pThis + 0x208) = 0;
    *(f32*)(pThis + 0x3AC) = lbl_804BE4FC;

    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[0].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[0].mpCallback;

        pStates[0].mpOwner = (Unk8026F108*)pThis;
        pStates[0].mpCallback = enter;
        pStates[0].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[1].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[1].mpCallback;

        pStates[1].mpOwner = (Unk8026F108*)pThis;
        pStates[1].mpCallback = enter;
        pStates[1].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[2].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[2].mpCallback;

        pStates[2].mpOwner = (Unk8026F108*)pThis;
        pStates[2].mpCallback = enter;
        pStates[2].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[3].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[3].mpCallback;

        pStates[3].mpOwner = (Unk8026F108*)pThis;
        pStates[3].mpCallback = enter;
        pStates[3].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[4].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[4].mpCallback;

        pStates[4].mpOwner = (Unk8026F108*)pThis;
        pStates[4].mpCallback = enter;
        pStates[4].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[5].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[5].mpCallback;

        pStates[5].mpOwner = (Unk8026F108*)pThis;
        pStates[5].mpCallback = enter;
        pStates[5].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[6].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[6].mpCallback;

        pStates[6].mpOwner = (Unk8026F108*)pThis;
        pStates[6].mpCallback = enter;
        pStates[6].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[7].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[7].mpCallback;

        pStates[7].mpOwner = (Unk8026F108*)pThis;
        pStates[7].mpCallback = enter;
        pStates[7].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[8].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[8].mpCallback;

        pStates[8].mpOwner = (Unk8026F108*)pThis;
        pStates[8].mpCallback = enter;
        pStates[8].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[9].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[9].mpCallback;

        pStates[9].mpOwner = (Unk8026F108*)pThis;
        pStates[9].mpCallback = enter;
        pStates[9].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[10].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[10].mpCallback;

        pStates[10].mpOwner = (Unk8026F108*)pThis;
        pStates[10].mpCallback = enter;
        pStates[10].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[11].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[11].mpCallback;

        pStates[11].mpOwner = (Unk8026F108*)pThis;
        pStates[11].mpCallback = enter;
        pStates[11].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[12].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[12].mpCallback;

        pStates[12].mpOwner = (Unk8026F108*)pThis;
        pStates[12].mpCallback = enter;
        pStates[12].mpUpdate = calc;
    }
    {
        Unk80278CC0Callback calc = jumptable_803C6720.mPairs[13].mpUpdate;
        Unk80278CC0Callback enter = jumptable_803C6720.mPairs[13].mpCallback;

        pStates[13].mpOwner = (Unk8026F108*)pThis;
        pStates[13].mpCallback = enter;
        pStates[13].mpUpdate = calc;
    }

}

/**
 * @brief Destructor
 */
Unk80278CC0::~Unk80278CC0() {}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CBC(Unk8026F108*) DECOMP_DONT_INLINE {}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CB8(Unk8026F108*) DECOMP_DONT_INLINE {}

/**
 * @brief Resets the ball state
 */
extern "C" void fn_80278C98(Unk8026F108* pThis) DECOMP_DONT_INLINE {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    pThis->mUnk210 = zero;
    pThis->mUnk3AC = zero;
    pThis->mUnk278 = 0;
    fn_801C4914(pThis);
}

/**
 * @brief Stops the swing
 */
extern "C" void fn_80278C80(Unk8026F108* pThis) {
    pThis->mUnk20C = 0;
    pThis->mUnk208 = 0;
    pThis->mUnk3AC = lbl_804BE4FC;
}

/**
 * @brief Starts the swing
 */
extern "C" void fn_80278C6C(Unk8026F108* pThis) {
    pThis->mUnk208 = 1;
    pThis->mUnk3AC = lbl_804BE500;
}

/**
 * @brief Sets the draw path for the current model state
 */
extern "C" void fn_80278AF4(Unk8026F108* pThis, u32 state) {
    pThis->mUnk20D = 0;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->Off();
    pThis->mUnk20E = 0;
    pThis->mUnk204 = state;
    switch (state) {
    case 3:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 1:
        fn_801C48F4(pThis, &pThis->mStates[9]);
        return;
    case 2:
        fn_801C48F4(pThis, &pThis->mStates[9]);
        return;
    case 4:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 5:
        fn_801C48F4(pThis, &pThis->mStates[3]);
        return;
    case 6:
        fn_801C48F4(pThis, &pThis->mStates[1]);
        return;
    case 7:
        fn_801C48F4(pThis, &pThis->mStates[5]);
        return;
    case 8:
        fn_801C48F4(pThis, &pThis->mStates[0]);
        return;
    case 11:
        fn_801C48F4(pThis, &pThis->mStates[7]);
        return;
    case 9:
        fn_801C48F4(pThis, &pThis->mStates[4]);
        return;
    case 10:
        fn_801C48F4(pThis, &pThis->mStates[6]);
        return;
    case 12:
        fn_801C48F4(pThis, &pThis->mStates[10]);
        return;
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        fn_801C48F4(pThis, &pThis->mStates[11]);
        return;
    case 20:
        fn_801C48F4(pThis, &pThis->mStates[13]);
        return;
    case 14:
    case 21:
        fn_801C48F4(pThis, &pThis->mStates[12]);
        // fallthrough
    default:
        return;
    }
}

/**
 * @brief Tests whether the swing is active
 */
extern "C" int fn_80278AA0(Unk8026F108* pThis) {
    if (fn_801C4900(pThis, &pThis->mStates[10]) && pThis->mUnk2B0 > lbl_804BE4D0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Updates the aim guide
 */
extern "C" s32 fn_8027896C(Unk8026F108* pThis) DECOMP_DONT_INLINE {
    pThis->Unk0C();
    if (fn_801C4900(pThis, &pThis->mState0) == 0) {
        RPGrpDrawPathDOF* pPath =
            RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
        if (pThis->mUnk20E != 0) {
            pPath->mpDOF->SetFocusDepth(lbl_804BE4F8);
            if (lbl_804BE4F0 <= 0.0f) {
                lbl_804BE4F0 = 0.1f;
            }
            pPath->mpDOF->SetFocusRange(lbl_804BE4F0);
            pPath->mpDOF->SetBlurRadius(lbl_804BE4F4);
        }
        if (lbl_804BE3B0 != 0) {
            fn_8026E440(pThis->mpUnk26C, pThis->mUnk214);
        }
    }
    return 0;
}

/**
 * @brief Unknown
 */
extern "C" void* fn_80278964(Unk8026F108*) DECOMP_DONT_INLINE {
    return NULL;
}

/**
 * @brief Unknown
 */
extern "C" void fn_8027895C(Unk8026F108* pThis) DECOMP_DONT_INLINE {
    return fn_801BFD20(&pThis->mNode);
}

/**
 * @brief Unknown
 */
extern "C" void fn_80278958() {}

/**
 * @brief Applies the current shot parameters
 */
extern "C" void fn_802787B0(Unk8026F108* pThis) {
    Unk8026F120* p274;
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    const Unk8026E440* pFound = FindShot(0);
    switch (pThis->mUnk208) {
    case 0:
        pThis->mUnk3AC = lbl_804BE4FC;
        pFound = FindShot(0);
        break;
    case 1:
        pThis->mUnk3AC = lbl_804BE500;
        if (pThis->mUnk20F != 0) {
            pFound = FindShot(8);
        } else {
            pFound = FindShot(0xA);
        }
        break;
    }
    float f28;
    float f20;
    float f10;
    float f08;
    f08 = pFound->mUnk08.x;
    p274 = pThis->mpUnk274;
    pThis->mUnk218.x = f08;
    pThis->mUnk218.y = pFound->mUnk08.y;
    f10 = pFound->mUnk08.z;
    pThis->mUnk218.z = f10;
    pThis->mUnk224.x = pFound->mUnk14.x;
    pThis->mUnk224.y = pFound->mUnk14.y;
    pThis->mUnk224.z = pFound->mUnk14.z;
    f20 = pFound->mUnk20.x;
    pThis->mUnk230.x = f20;
    pThis->mUnk230.y = pFound->mUnk20.y;
    f28 = pFound->mUnk20.z;
    pThis->mUnk230.z = f28;
    pThis->mUnk23C = pFound->mUnk2C;
    if (p274->mUnkF5 != 0 && pThis->mUnk208 == 0) {
        pThis->mUnk218.x = f10;
        pThis->mUnk218.z = f08;
        pThis->mUnk230.x = f28;
        pThis->mUnk230.z = f20;
    }
    if (pThis->mpUnk27C != NULL) {
        fn_8024F0E4(pThis->mpUnk27C);
        return;
    }
}

/**
 * @brief Interpolates the shot aim angles
 */
extern "C" void fn_8027867C(Unk8026F108* pThis) {
    switch (pThis->mUnk2AC) {
    case 0:
        pThis->mUnk2AC++;
        break;
    case 1: {
        Unk8026E440* pObj = pThis->mpUnk26C;
        pObj->mUnk08.x = pThis->mUnk218.x;
        pObj->mUnk08.y = pThis->mUnk218.y;
        pObj->mUnk08.z = pThis->mUnk218.z;
        pObj = pThis->mpUnk26C;
        pObj->mUnk14.x = pThis->mUnk224.x;
        pObj->mUnk14.y = pThis->mUnk224.y;
        pObj->mUnk14.z = pThis->mUnk224.z;
        pObj = pThis->mpUnk26C;
        pObj->mUnk20.x = pThis->mUnk230.x;
        pObj->mUnk20.y = pThis->mUnk230.y;
        pObj->mUnk20.z = pThis->mUnk230.z;
        pThis->mpUnk26C->mUnk2C = pThis->mUnk23C;
        nw4r::math::VEC3 out1;
        fn_8025C0AC(&out1, &pThis->mpUnk26C->mUnk08, &pThis->mUnk218,
                    lbl_804BE508);
        pObj = pThis->mpUnk26C;
        pObj->mUnk08.x = out1.x;
        pObj->mUnk08.y = out1.y;
        pObj->mUnk08.z = out1.z;
        nw4r::math::VEC3 out2;
        fn_8025C0AC(&out2, &pThis->mpUnk26C->mUnk20, &pThis->mUnk230,
                    lbl_804BE508);
        pObj = pThis->mpUnk26C;
        pObj->mUnk20.x = out2.x;
        pObj->mUnk20.y = out2.y;
        pObj->mUnk20.z = out2.z;
        pObj = pThis->mpUnk26C;
        float pitch = pObj->mUnk2C;
        float rate = lbl_804BE508;
        float target = pThis->mUnk23C;
        pObj->mUnk2C = (target - pitch) * rate + pitch;
        break;
    }
    }
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_80278668(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Updates the shot aim from the controller
 */
extern "C" void fn_80278528(Unk8026F108* pThis) {
    Vec pos;
    Vec dir;
    fn_80254AD0(&pos, pThis->mpUnk270->mpUnk08);
    fn_80253060(&dir, pThis->mpUnk270->mpUnk08);
    float mag = PSVECMag(&dir);
    float zero = 0.0f;
    if (zero != dir.x || zero != dir.y || zero != dir.z) {
        PSVECNormalize(&dir, &dir);
    }
    if (pThis->mUnk208 == 0) {
        if (dir.y > lbl_804BE404 && mag > lbl_804BE408) {
            fn_801C48F4(pThis, &pThis->mStates[3]);
        } else if (pThis->mUnk2B0 > lbl_804BE3B4) {
            fn_801C48F4(pThis, &pThis->mStates[8]);
        } else if (fn_80275AB8((u8*)pThis, (float*)&pos) == 0) {
            fn_801C48F4(pThis, &pThis->mStates[0]);
        }
    } else if (pThis->mUnk2B0 > lbl_804BE3B4) {
        fn_801C48F4(pThis, &pThis->mStates[8]);
    }
    pThis->mUnk2B0 += lbl_804BE504;
}

/**
 * @brief Resets the shot state and the aim angles
 */
extern "C" void fn_80278508(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk28C = zero;
    pThis->mUnk288 = zero;
    pThis->mUnk284 = zero;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Updates the shot pitch state machine
 */
// TODO(fork): 99.96% registers: the y factor's final fmadds swaps its two multiply operands.
// Neither operand order, a named previous value, nor an inlined division moves it. An inline ratio
// (value - min) / (max - min) at that one site matches, but the same helper refutes itself at the
// three sibling ramps (7 to 11 differing instructions), so the original's help was a different one.
extern "C" void fn_802780E4(Unk8026F108* pThis) {
    nw4r::math::VEC3 pos;    // at 0x8c
    nw4r::math::VEC3 vec80;  // at 0x80
    nw4r::math::VEC3 vec74;  // at 0x74
    nw4r::math::VEC3 v68;    // at 0x68
    nw4r::math::VEC3 v5C;    // at 0x5c
    nw4r::math::VEC3 v50;    // at 0x50
    nw4r::math::VEC3 v44;    // at 0x44
    nw4r::math::VEC3 v38;    // at 0x38
    nw4r::math::VEC3 v2C;    // at 0x2c
    nw4r::math::VEC3 v20;    // at 0x20
    nw4r::math::VEC3 v14;    // at 0x14
    nw4r::math::VEC3 v8;     // at 0x8

    fn_80254AD0((Vec*)&pos, pThis->mpUnk270->mpUnk08);
    vec80 = pThis->mpUnk26C->mUnk08;
    vec74 = pThis->mpUnk26C->mUnk20;
    float var = pThis->mpUnk26C->mUnk2C;

    switch (pThis->mUnk2AC) {
    case 0:
        fn_801BF1CC(&v5C, &pos, &vec74);
        fn_801BF32C(&v50, &v5C, lbl_804BE3BC);
        fn_801BF308(&v44, &vec74, &v50);
        vec74 = v44;
        if (pThis->mpUnk270->mpUnk08->mUnkB8 > lbl_804BE3B8) {
            pThis->mUnk2A8 = 1;
            pThis->mUnk210 = 0.0f;
            pThis->mUnk2AC++;
        }
        break;
    case 1:
        if (pThis->mpUnk270->mpUnk08->mUnkAA != 0) {
            s32 kind = pThis->mpUnk270->mpUnk7C->mUnk0C;
            if (kind == 9 || kind == 0xC || kind == 0xA) {
                pThis->mUnk2A8 = 0;
            }
        }
        if (pThis->mUnk2A8 != 0) {
            fn_80254AD0((Vec*)&v38, pThis->mpUnk270->mpUnk08);
            pThis->mUnk29C = v38;
        }
        pos = pThis->mUnk29C;
        fn_801BF1CC(&v2C, &pos, &vec74);
        fn_801BF32C(&v20, &v2C, lbl_804BE3BC);
        fn_801BF308(&v14, &vec74, &v20);
        vec74 = v14;
        fn_801BF1CC(&v8, &pos, &pThis->mUnk290);
        v68 = v8;
        float mag = PSVECMag((const Vec*)&v68);
        float target = vec80.y;
        if (mag > lbl_804BE3F4) {
            target = lbl_804BE3EC;
        } else if (mag > lbl_804BE3F0) {
            f32 t = (mag - lbl_804BE3F0) / (lbl_804BE3F4 - lbl_804BE3F0);
            target = (lbl_804BE3EC - target) * t + target;
        }
        float time = pThis->mUnk210 + lbl_804BE3F8;
        pThis->mUnk210 = time;
        if (time > lbl_804BE3FC) {
            pThis->mUnk210 = lbl_804BE3FC;
        }
        vec80.y = pThis->mUnk210 * (target - vec80.y) + vec80.y;
        float factorY = 1.0f;
        float py = pos.y;
        if (py <= lbl_804BE3D0) {
            factorY = lbl_804BE3C4;
        } else if (py <= lbl_804BE3D4) {
            factorY = ((py - lbl_804BE3D0) / (lbl_804BE3D4 - lbl_804BE3D0)) *
                          (1.0f - lbl_804BE3C4) + lbl_804BE3C4;
        } else if (py > lbl_804BE3DC) {
            factorY = lbl_804BE3C8;
        } else if (py > lbl_804BE3D8) {
            f32 t = (factorY - lbl_804BE3D8) / (lbl_804BE3DC - lbl_804BE3D8);
            factorY = (lbl_804BE3C8 - 1.0f) * t + 1.0f;
        }
        float factorMag = 1.0f;
        if (mag > lbl_804BE3E8) {
            factorMag = lbl_804BE3C4;
        } else if (mag > lbl_804BE3E4) {
            f32 t = (mag - lbl_804BE3E4) / (lbl_804BE3E8 - lbl_804BE3E4);
            factorMag = 1.0f - (1.0f - lbl_804BE3C4) * t;
        }
        float factor = factorY > factorMag ? factorY : factorMag;
        if (lbl_804BE3CC == 0) {
            factor = factorMag;
        }
        if (lbl_804BE3E0 == 0) {
            factor = factorY;
        }
        if (lbl_804BE3E0 == 0 && lbl_804BE3CC == 0) {
            factor = 1.0f;
        }
        float pitch = pThis->mUnk23C;
        var = lbl_804BE3C0 * (pitch * factor - var) + var;
        float max = pitch * lbl_804BE3C8;
        float min = pitch * lbl_804BE3C4;
        if (var > max) {
            var = max;
        } else if (var < min) {
            var = min;
        }
        break;
    }

    pThis->mpUnk26C->mUnk08 = vec80;
    pThis->mpUnk26C->mUnk20 = vec74;
    pThis->mpUnk26C->mUnk2C = var;
    pThis->mUnk2B0 = pThis->mUnk2B0 + lbl_804BE504;
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_802780D0(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
}

/**
 * @brief Updates the shot aim state machine
 */
extern "C" void fn_80277D0C(Unk8026F108* pThis) {
    nw4r::math::VEC3 pos;    // at 0xc8
    nw4r::math::VEC3 vecBC;  // at 0xbc
    nw4r::math::VEC3 vecB0;  // at 0xb0
    nw4r::math::VEC3 vecA4;  // at 0xa4
    nw4r::math::VEC3 tmp;    // at 0x98
    nw4r::math::VEC3 v8C;    // at 0x8c
    nw4r::math::VEC3 v80;    // at 0x80
    nw4r::math::VEC3 v74;    // at 0x74
    nw4r::math::VEC3 v68;    // at 0x68
    nw4r::math::VEC3 v5C;    // at 0x5c
    nw4r::math::VEC3 v50;    // at 0x50
    nw4r::math::VEC3 v44;    // at 0x44
    nw4r::math::VEC3 v38;    // at 0x38
    nw4r::math::VEC3 v2C;    // at 0x2c
    nw4r::math::VEC3 v20;    // at 0x20
    nw4r::math::VEC3 v14;    // at 0x14
    nw4r::math::VEC3 v8;     // at 0x8

    fn_80254AD0((Vec*)&pos, pThis->mpUnk270->mpUnk08);
    fn_80253060((Vec*)&vecBC, pThis->mpUnk270->mpUnk08);

    vecB0 = pThis->mpUnk26C->mUnk08;
    vecA4 = pThis->mpUnk26C->mUnk20;
    float var = pThis->mpUnk26C->mUnk2C;

    fn_801BF1CC(&tmp, &pos, &vecB0);

    switch (pThis->mUnk2AC) {
    case 0:
        if (pThis->mUnk2B0 > lbl_804BE414) {
            float zero = 0.0f;
            pThis->mUnk2AC++;
            pThis->mUnk28C = zero;
            pThis->mUnk288 = zero;
            pThis->mUnk284 = zero;
        }
        if (fn_80275AB8((u8*)pThis, (float*)&pos) == 0) {
            fn_801C48F4(pThis, &pThis->mStates[0]);
        }
        break;
    case 1:
        fn_801BF1CC(&v8C, &pos, &pThis->mUnk290);
        v8C.y = 0.0f;
        PSVECNormalize((const Vec*)&v8C, (Vec*)&v8C);
        fn_801BF32C(&v74, &v8C, lbl_804BE418);
        fn_801BF1CC(&v68, &pThis->mUnk290, &v74);
        pThis->mUnk2B4 = v68;
        pThis->mUnk2B4.y = lbl_804BE420;
        v80 = v8C;
        v80.y = lbl_804BE41C;
        fn_801BF32C(&v5C, &v80, lbl_804BE430);
        fn_801BF308(&v50, &pThis->mUnk2B4, &v5C);
        pThis->mUnk2C0 = v50;
        pThis->mUnk268 = lbl_804BE428;
        pThis->mUnk2B0 = 0.0f;
        pThis->mUnk2AC++;
        // fallthrough
    case 2: {
        float t = pThis->mUnk2B0 / lbl_804BE42C;
        if (t < 1.0f) {
            t = 1.0f;
        }
        fn_801BF1CC(&v44, &pThis->mUnk2B4, &vecB0);
        fn_801BF32C(&v38, &v44, lbl_804BE424);
        fn_801BF308(&v2C, &vecB0, &v38);
        vecB0 = v2C;
        fn_801BF1CC(&v20, &pThis->mUnk2C0, &vecA4);
        fn_801BF32C(&v14, &v20, lbl_804BE424);
        fn_801BF308(&v8, &vecA4, &v14);
        vecA4 = v8;
        var = lbl_804BE424 * (pThis->mUnk268 - var) + var;
        if (lbl_804BE400 != 0) {
            if (pThis->mUnk204 == 6) {
                if (pThis->mUnk2B0 > lbl_804BE410) {
                    fn_801C48F4(pThis, &pThis->mStates[8]);
                }
            } else if ((vecBC.y < 0.0f && pos.y < lbl_804BE40C) ||
                       pThis->mUnk20D != 0) {
                pThis->mUnk2A8 = 1;
                pThis->mUnk210 = 0.0f;
                pThis->mUnk2AC++;
            }
        }
        break;
    }
    case 3: {
        float time = pThis->mUnk210 + lbl_804BE440;
        pThis->mUnk210 = time;
        if (time > lbl_804BE3FC) {
            pThis->mUnk210 = lbl_804BE3FC;
        }
        vecB0.y = pThis->mUnk210 * (lbl_804BE43C - vecB0.y) + vecB0.y;
        var = lbl_804BE434 * (pThis->mUnk23C * lbl_804BE438 - var) + var;
        break;
    }
    }

    pThis->mpUnk26C->mUnk08 = vecB0;
    pThis->mpUnk26C->mUnk20 = vecA4;
    pThis->mpUnk26C->mUnk2C = var;
    pThis->mUnk2B0 = pThis->mUnk2B0 + lbl_804BE504;
}

/**
 * @brief Resets the ball state from the current object
 */
extern "C" void fn_80277CB8(RPBsbCommonObj* pThis) {
    pThis->mUnk2AC = 0;
    RPBsbCommonPose* pObj = pThis->mpUnk26C;
    pThis->mUnk2B0 = 0.0f;
    pThis->mUnk2E8 = lbl_804BE444;
    pThis->mUnk2E4 = 0.0f;
    pThis->mUnk2CC = pObj->mUnk08;
    pThis->mUnk2D0 = pObj->mUnk0C;
    pThis->mUnk2D4 = pObj->mUnk10;
    pThis->mUnk2D8 = pObj->mUnk20;
    pThis->mUnk2DC = pObj->mUnk24;
    pThis->mUnk2E0 = pObj->mUnk28;
}

/**
 * @brief Updates the camera position from the current shot state
 */
extern "C" void fn_80277990(Unk8026F108* pThis) {
    float v80[3];
    float v74[3];
    float v68[3];
    float v5C[3];
    float v50[3];
    float v44[3];
    float v38[3];
    float v2C[3];
    float v20[3];
    float v14[3];
    float v08[3];

    Unk8026E440* pObj = pThis->mpUnk26C;
    v80[0] = pObj->mUnk08.x;
    v80[1] = pObj->mUnk08.y;
    v80[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    v74[0] = pObj->mUnk20.x;
    v74[1] = pObj->mUnk20.y;
    v74[2] = pObj->mUnk20.z;
    float pitch = pObj->mUnk2C;

    switch (pThis->mUnk2AC) {
    case 0:
        if (pThis->mUnk2B0 > lbl_804BE460) {
            pThis->mUnk2AC += 1;
            pThis->mUnk2EC = 0.0f;
            pThis->mUnk2B0 = 0.0f;
        }
        break;
    case 1:
        lbl_804A86B4.x = pThis->mUnk230.x;
        lbl_804A86B4.z = pThis->mUnk230.z;
        pThis->mUnk2E8 -= lbl_804BE44C;
        if (pThis->mUnk2E8 < lbl_804BE448) {
            pThis->mUnk2E8 = lbl_804BE448;
        }
        fn_801BF1CC(v68, &lbl_804A86B4, (float*)&pThis->mUnk2D8);
        fn_801BF32C(v5C, v68, pThis->mUnk2EC);
        fn_801BF308(v50, (float*)&pThis->mUnk2D8, v5C);
        v74[0] = v50[0];
        v74[1] = v50[1];
        v74[2] = v50[2];
        fn_801BF1CC(v44, (float*)&pThis->mUnk218, (float*)&pThis->mUnk2CC);
        fn_801BF32C(v38, v44, pThis->mUnk2EC);
        fn_801BF308(v2C, (float*)&pThis->mUnk2CC, v38);
        v80[0] = v2C[0];
        v80[1] = v2C[1];
        v80[2] = v2C[2];
        pitch = lbl_804BE454 * (lbl_804BE45C - pitch) + pitch;
        {
            float t = pThis->mUnk2EC + pThis->mUnk2E8;
            pThis->mUnk2EC = t;
            if (t > 1.0f) {
                pThis->mUnk2B0 = 0.0f;
                pThis->mUnk2AC += 1;
            }
        }
        break;
    case 2:
        if (pThis->mUnk2B0 > lbl_804BF820) {
            pThis->mUnk2AC += 1;
            pThis->mUnk2E4 = 0.0f;
            pThis->mUnk2B0 = 0.0f;
        }
        break;
    case 3:
        pThis->mUnk2E4 += lbl_804BE450;
        v74[1] = v74[1] - pThis->mUnk2E4;
        if (v74[1] < pThis->mUnk230.y) {
            v74[1] = pThis->mUnk230.y;
        }
        v74[0] = lbl_804BE50C * (pThis->mUnk230.x - v74[0]) + v74[0];
        v74[2] = lbl_804BE50C * (pThis->mUnk230.z - v74[2]) + v74[2];
        fn_801BF1CC(v20, (float*)&pThis->mUnk218, v80);
        fn_801BF32C(v14, v20, lbl_804BE50C);
        fn_801BF308(v08, v80, v14);
        v80[0] = v08[0];
        v80[1] = v08[1];
        v80[2] = v08[2];
        pitch = pitch - pThis->mUnk2E4 * lbl_804BE458;
        if (pitch < pThis->mUnk23C) {
            pitch = pThis->mUnk23C;
        }
        if (pThis->mUnk2B0 > lbl_804BE464) {
            pThis->mUnk2AC += 1;
        }
        break;
    case 4:
        break;
    }

    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = v80[0];
    pObj->mUnk08.y = v80[1];
    pObj->mUnk08.z = v80[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v74[0];
    pObj->mUnk20.y = v74[1];
    pObj->mUnk20.z = v74[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = pitch;
    pThis->mUnk2B0 += lbl_804BE504;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027798C() {}

/**
 * @brief Copies the camera transform from the current entry
 */
extern "C" void fn_8027788C(Unk8026F108* pThis) {
    float pos[3];
    float rot[3];
    LoadVec(pThis->mpUnk26C->mUnk08, pos);
    LoadVec(pThis->mpUnk26C->mUnk20, rot);
    const Unk8026E440* pEntry = FindShot(0x14);
    float out1[3];
    fn_8025C0AC(out1, pos, (float*)&pEntry->mUnk08, lbl_804BE468);
    StoreVec(pThis->mpUnk26C->mUnk08, out1);
    float out2[3];
    fn_8025C0AC(out2, rot, (float*)&pEntry->mUnk20, lbl_804BE468);
    StoreVec(pThis->mpUnk26C->mUnk20, out2);
}

/**
 * @brief Updates the camera from the current entry
 */
extern "C" void fn_8027764C(Unk8026F108* pThis) {
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = lbl_804C391C;
    pThis->mUnk268 = lbl_804BE46C;
    pThis->mUnk264 = pThis->mpUnk26C->mUnk2C;
    const Unk8026E440* e = FindShot(0x13);
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk240.x = pThis->mpUnk26C->mUnk08.x;
    pThis->mUnk240.y = pThis->mpUnk26C->mUnk08.y;
    pThis->mUnk240.z = pThis->mpUnk26C->mUnk08.z;
    f32 ey;
    f32 ex;
    f32 ez;
    ex = e->mUnk08.x;
    pThis->mUnk2B4.x = ex;
    ey = e->mUnk08.y;
    pThis->mUnk2B4.y = ey;
    ez = e->mUnk08.z;
    pThis->mUnk2B4.z = ez;
    if (p274->mUnkF5 != 0) {
        pThis->mUnk2B4.x = ez;
        pThis->mUnk2B4.z = ex;
    }
    f32 n[6];
    f32 vec[6];
    vec[3] = lbl_804C392C * lbl_804BE474;
    vec[4] = lbl_804C391C * lbl_804BE474;
    vec[5] = lbl_804C392C * lbl_804BE474;
    fn_80258978(vec, p274);
    vec[1] += lbl_804BE470;
    vec[0] += vec[3];
    vec[1] += vec[4];
    vec[2] += vec[5];
    {
        f32 out[3];
        f32 res[3];
        fn_801BF1CC(out, vec, (float*)&pThis->mUnk2B4);
        n[0] = out[0];
        n[1] = out[1];
        n[2] = out[2];
        PSVECNormalize((const Vec*)n, (Vec*)n);
        f32 k = lbl_804BE478;
        n[0] *= k;
        n[1] *= k;
        n[2] *= k;
        fn_801BF308(res, (float*)&pThis->mUnk2B4, n);
        pThis->mUnk2C0.x = res[0];
        pThis->mUnk2C0.y = res[1];
        pThis->mUnk2C0.z = res[2];
    }
    {
        f32 out[3];
        f32 res[3];
        Unk8026E440* pObj = pThis->mpUnk26C;
        fn_801BF1CC(out, (float*)&pObj->mUnk20, (float*)&pObj->mUnk08);
        n[0] = out[0];
        n[1] = out[1];
        n[2] = out[2];
        PSVECNormalize((const Vec*)n, (Vec*)n);
        f32 k = lbl_804BE478;
        n[0] *= k;
        n[1] *= k;
        n[2] *= k;
        fn_801BF308(res, (float*)&pThis->mpUnk26C->mUnk08, n);
        pThis->mUnk258.x = res[0];
        pThis->mUnk258.y = res[1];
        pThis->mUnk258.z = res[2];
    }
}

/**
 * @brief Updates the camera rotation and position
 */
extern "C" void fn_80277408(Unk8026F108* pThis) {
    Unk8026E440* pObj = pThis->mpUnk26C;
    s32 state = pThis->mUnk2AC;
    nw4r::math::VEC3 pos;
    pos.x = pObj->mUnk08.x;
    pos.y = pObj->mUnk08.y;
    pos.z = pObj->mUnk08.z;
    nw4r::math::VEC3 rot;
    rot.x = pObj->mUnk20.x;
    rot.y = pObj->mUnk20.y;
    rot.z = pObj->mUnk20.z;
    float pitch = pObj->mUnk2C;
    switch (state) {
    case 0: {
        float a = pThis->mUnk2B0 / lbl_804BE47C;
        float b = (pThis->mUnk2B0 - lbl_804BE484) / lbl_804BE488;
        if (a > lbl_804C392C) {
            a = lbl_804C392C;
        } else if (a < lbl_804C391C) {
            a = lbl_804C391C;
        }
        if (b > lbl_804C392C) {
            b = lbl_804C392C;
        } else if (b < lbl_804C391C) {
            b = lbl_804C391C;
        }
        nw4r::math::VEC3 v;
        fn_8025C0AC((float*)&v, (float*)&pThis->mUnk258, (float*)&pThis->mUnk2C0, a);
        rot = v;
        nw4r::math::VEC3 w;
        fn_8025C0AC((float*)&w, (float*)&pThis->mUnk240, (float*)&pThis->mUnk2B4, a);
        pos = w;
        f32 target = b * (pThis->mUnk268 - pThis->mUnk264) + pThis->mUnk264;
        pitch = target;
        pThis->mUnk2B0 += lbl_804BE504;
        if (pThis->mUnk2B0 > lbl_804BE480) {
            pThis->mpUnk274->mUnk124 = 1;
            pThis->mpUnk274->mUnk148 = pos;
        }
        if (pThis->mUnk2B0 > lbl_804BE484 + lbl_804BE488) {
            pThis->mUnk2B0 = lbl_804C391C;
            pThis->mUnk2AC += 1;
        }
        break;
    }
    case 1:
        pThis->mUnk2B0 += lbl_804BE504;
        if (pThis->mUnk2B0 > lbl_804BE48C) {
            fn_801C48F4(pThis, &pThis->mStates[6]);
        }
        break;
    }
    pObj = pThis->mpUnk26C;
    pObj->mUnk08 = pos;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20 = rot;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = pitch;
    pThis->mUnk2B0 += lbl_804BE504;
}

/**
 * @brief Looks up the current camera entry and copies its transform
 */
extern "C" void fn_80277340(Unk8026F108* pThis) {
    const Unk8026E440* pEntry;
    if (sTVMode__Q23EGG6Screen == 0) {
        pEntry = FindShot(0xE);
    } else {
        pEntry = FindShot(0xC);
    }
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = pEntry->mUnk08.x;
    pObj->mUnk08.y = pEntry->mUnk08.y;
    pObj->mUnk08.z = pEntry->mUnk08.z;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = pEntry->mUnk20.x;
    pObj->mUnk20.y = pEntry->mUnk20.y;
    pObj->mUnk20.z = pEntry->mUnk20.z;
    pThis->mpUnk26C->mUnk2C = pEntry->mUnk2C;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027733C() {}

/**
 * @brief Places the camera at the current pitch entry
 */
extern "C" void fn_8027721C(Unk8026F108* pThis) {
    float zero = 0.0f;
    pThis->mUnk2B0 = zero;
    pThis->mUnk2AC = 0;
    pThis->mUnk308 = zero;
    float pos[3];
    fn_80254AD0(pos, pThis->mpUnk270->mpUnk08);
    const Unk8026E440* pEntry;
    if (pos[0] > pos[2]) {
        pEntry = FindShot(0x15);
    } else {
        pEntry = FindShot(0x16);
    }
    pThis->mpUnk26C->mUnk08 = pEntry->mUnk08;
    StoreVec(pThis->mpUnk26C->mUnk20, pos);
    if (pThis->mpUnk27C != NULL) {
        fn_8024EE1C((void*)pThis->mpUnk27C, 0, 1);
    }
}

/**
 * @brief Updates the camera from the current pitch data
 */
extern "C" void fn_80276E98(Unk8026F108* pThis) {
    float v90[3];
    float v84[3];
    float v78[3];
    float v6C[3];
    float v60[3];
    float v54[3];
    float v48[3];
    float v3C[3];
    float v30[3];
    float v24[3];
    float v18[3];
    float v0C[3];
    s32 v8;

    Unk8026F128* p270 = pThis->mpUnk270;
    fn_80254AD0(v90, p270->mpUnk08);
    fn_80253060(v84, pThis->mpUnk270->mpUnk08);

    v78[0] = v90[0];
    v78[2] = v90[2];
    v78[1] = lbl_804BE498;

    Unk80265870Models* p280 = pThis->mpUnk280;
    Unk8026E440* pObj = pThis->mpUnk26C;
    v60[0] = pObj->mUnk20.x;
    v60[1] = pObj->mUnk20.y;
    v60[2] = pObj->mUnk20.z;

    if (v84[1] > 0.0f && 0.0f == pThis->mUnk308) {
        v6C[0] = v90[0];
        v6C[1] = v90[1];
        v6C[2] = v90[2];
    } else {
        fn_801BF1CC(v54, v78, v90);
        fn_801BF32C(v48, v54, pThis->mUnk308);
        fn_801BF308(v3C, v90, v48);
        v6C[0] = v3C[0];
        v6C[1] = v3C[1];
        v6C[2] = v3C[2];
        float t = pThis->mUnk308 + lbl_804BE494;
        pThis->mUnk308 = t;
        if (t > 1.0f) {
            pThis->mUnk308 = 1.0f;
        }
    }

    v78[1] = 0.0f;
    float t2 = (PSVECMag((const Vec*)v78) - lbl_804BE4AC) /
               (lbl_804BE4B0 - lbl_804BE4AC);
    if (t2 > 1.0f) {
        t2 = 1.0f;
    } else if (t2 < 0.0f) {
        t2 = 0.0f;
    }

    u8 b20D = pThis->mUnk20D;
    float f31;
    if (b20D != 0) {
        f31 = pThis->mpUnk26C->mUnk2C;
        f31 += lbl_804BE4A4;
        if (f31 > lbl_804BE4A8) {
            f31 = lbl_804BE4A8;
        }
    } else {
        f31 = t2 * (lbl_804BE4A0 - lbl_804BE49C) + lbl_804BE49C;
    }

    switch (pThis->mUnk2AC) {
    case 0:
        if (b20D == 0) {
            Unk8026F128Inner* pEntry = pThis->mpUnk270->mpUnk08;
            if (pEntry->mUnkA9 != 0) {
                pThis->mUnk2B0 = 0.0f;
                pThis->mUnk2F8 = 0.0f;
                pThis->mUnk2FC = 1.5707964f;
                pThis->mUnk300 = nw4r::math::SinFIdx(0.0f);
                pThis->mUnk304 = nw4r::math::SinFIdx(64.0f);
                pThis->mUnk2F0 = 0.0f;
                pThis->mUnk2AC += 1;
            }
        }
        break;
    case 1: {
        float pitch = pThis->mpUnk26C->mUnk2C;
        float factor = lbl_804BE4BC;
        float product = f31 * lbl_804BE4B4;
        f31 = factor * (product - pitch) + pitch;

        if (p280 != NULL) {
            if (fn_80265074(p280, &v8) != 0) {
                pThis->mUnk278 = fn_802640B0(p280, v8);
                pThis->mUnk2AC += 1;
            }
        }
        break;
    }
    case 2: {
        Unk80265870Model* p278 = pThis->mUnk278;
        if (p278->mUnk408 != 0) {
            float pitch = pThis->mpUnk26C->mUnk2C;
            float factor = lbl_804BE4BC;
            float product = f31 * lbl_804BE4B8;
            f31 = factor * (product - pitch) + pitch;

            fn_80258978(v30, p278);
            v6C[0] = v30[0];
            v6C[2] = v30[2];
            v6C[1] = v30[1] + lbl_804BE4C0;
        } else {
            float pitch = pThis->mpUnk26C->mUnk2C;
            float factor = lbl_804BE4BC;
            float product = f31 * lbl_804BE4B4;
            f31 = factor * (product - pitch) + pitch;
        }
        break;
    }
    default:
        break;
    }

    fn_801BF1CC(v24, v6C, v60);
    fn_801BF32C(v18, v24, lbl_804BE490);
    fn_801BF308(v0C, v60, v18);
    v60[0] = v0C[0];
    v60[1] = v0C[1];
    v60[2] = v0C[2];
    pThis->mUnk2B0 += lbl_804BE504;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v60[0];
    pObj->mUnk20.y = v60[1];
    pObj->mUnk20.z = v60[2];
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = f31;
}

/**
 * @brief Updates the camera matrix from the current pitch entry
 */
extern "C" void fn_80276BB0(Unk8026F108* pThis) {
    Unk8026F120* p274 = pThis->mpUnk274;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = 0.0f;
    s32 state = pThis->mUnk204;
#define COPY_CAMERA_ENTRY(id)                                                \
    do {                                                                     \
        const Unk8026E440* e = FindShot(id);                                                                    \
        pThis->mUnk218.x = e->mUnk08.x;                       \
        pThis->mUnk218.y = e->mUnk08.y;                       \
        pThis->mUnk218.z = e->mUnk08.z;                       \
        pThis->mUnk224.x = e->mUnk14.x;                       \
        pThis->mUnk224.y = e->mUnk14.y;                       \
        pThis->mUnk224.z = e->mUnk14.z;                       \
        pThis->mUnk230.x = e->mUnk20.x;                       \
        pThis->mUnk230.y = e->mUnk20.y;                       \
        pThis->mUnk230.z = e->mUnk20.z;                       \
        pThis->mUnk23C = e->mUnk2C;                       \
    } while (0)
    switch (state) {
    case 1:
        if (p274 != NULL && p274->mUnkF5 != 0) {
            COPY_CAMERA_ENTRY(0x10);
        } else {
            COPY_CAMERA_ENTRY(0x0F);
        }
        break;
    case 2:
        if (p274 != NULL && p274->mUnkF5 != 0) {
            COPY_CAMERA_ENTRY(0x12);
        } else {
            COPY_CAMERA_ENTRY(0x11);
        }
        break;
    }
#undef COPY_CAMERA_ENTRY
    pThis->mpUnk26C->mUnk08 = pThis->mUnk218;
    pThis->mpUnk26C->mUnk14 = pThis->mUnk224;
    pThis->mpUnk26C->mUnk20 = pThis->mUnk230;
    pThis->mpUnk26C->mUnk2C = pThis->mUnk23C;
}

/**
 * @brief Computes the camera pose from the current object transform
 */
// TODO(fork): 96.08% layout/types: the seven 3-float vectors are in the right slots now but the
// frame is still 0x90 against retail's 0x80, which shifts every r1 offset.
extern "C" void fn_80276A88(Unk8026F108* pThis) {
    float pos[3];
    float rot[3];
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos[0] = pObj->mUnk08.x;
    pos[1] = pObj->mUnk08.y;
    pos[2] = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot[0] = pObj->mUnk20.x;
    rot[1] = pObj->mUnk20.y;
    rot[2] = pObj->mUnk20.z;
    float pitch = pThis->mpUnk26C->mUnk2C;
    float v44[3];
    fn_801BF1CC(v44, (float*)&pThis->mUnk218, pos);
    float v38[3];
    fn_801BF32C(v38, v44, lbl_804BE510);
    float v2C[3];
    fn_801BF308(v2C, pos, v38);
    pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = v2C[0];
    pObj->mUnk08.y = v2C[1];
    pObj->mUnk08.z = v2C[2];
    float v20[3];
    fn_801BF1CC(v20, (float*)&pThis->mUnk230, rot);
    float v14[3];
    fn_801BF32C(v14, v20, lbl_804BE510);
    float v8[3];
    fn_801BF308(v8, rot, v14);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = v8[0];
    pObj->mUnk20.y = v8[1];
    pObj->mUnk20.z = v8[2];
    float f1 = pThis->mUnk23C;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = lbl_804BE510 * (f1 - pitch) + pitch;
}

/**
 * @brief Builds the camera matrix from the static orientation vectors
 */
extern "C" void fn_80276964(u8* pThis) {
    *(s32*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = lbl_804C391C;
    *(float*)(pThis + 0x30C) = lbl_804BE4CC;
    Unk8026E440 shot;
    shot.mUnk08.x = lbl_804A86CC.x;
    shot.mUnk08.y = lbl_804A86CC.y;
    shot.mUnk08.z = lbl_804A86CC.z;
    shot.mUnk14.x = lbl_804C391C;
    shot.mUnk14.y = lbl_804C392C;
    shot.mUnk14.z = lbl_804C391C;
    shot.mUnk20.x = lbl_804A86E4.x;
    shot.mUnk20.y = lbl_804A86E4.y;
    shot.mUnk20.z = lbl_804A86E4.z;
    shot.mUnk2C = lbl_804BE4C4;
    u8* pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x08) = shot.mUnk08.x;
    *(float*)(pObj + 0x0C) = shot.mUnk08.y;
    *(float*)(pObj + 0x10) = shot.mUnk08.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x14) = shot.mUnk14.x;
    *(float*)(pObj + 0x18) = shot.mUnk14.y;
    *(float*)(pObj + 0x1C) = shot.mUnk14.z;
    pObj = *(u8**)(pThis + 0x26C);
    *(float*)(pObj + 0x20) = shot.mUnk20.x;
    *(float*)(pObj + 0x24) = shot.mUnk20.y;
    *(float*)(pObj + 0x28) = shot.mUnk20.z;
    *(float*)(*(u8**)(pThis + 0x26C) + 0x2C) = shot.mUnk2C;
    if (*(u32*)(pThis + 0x27C) != 0) {
        fn_8024EE1C((void*)*(u32*)(pThis + 0x27C), 0, 1);
    }
}

/**
 * @brief Interpolates the camera pose from the ball object
 */
extern "C" void fn_8027685C(Unk8026F108* pThis) {
    nw4r::math::MTX34 rotation;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 rot;
    Unk8026E440* pObj = pThis->mpUnk26C;
    pos.x = pObj->mUnk08.x;
    pos.y = pObj->mUnk08.y;
    pos.z = pObj->mUnk08.z;
    pObj = pThis->mpUnk26C;
    rot.x = pObj->mUnk20.x;
    rot.y = pObj->mUnk20.y;
    rot.z = pObj->mUnk20.z;
    nw4r::math::VEC3 mtx;
    fn_801BF1CC((float*)&mtx, (float*)&rot, (float*)&pos);
    nw4r::math::VEC3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_801BEAF4((float*)&rotation, (float*)&up, pThis->mUnk30C);
    nw4r::math::VEC3 mtx2;
    fn_801BEC50((float*)&mtx2, (float*)&rotation, (float*)&mtx);
    mtx = mtx2;
    pThis->mUnk30C *= lbl_804BE4C8;
    pThis->mUnk2B0 += lbl_804BE504;
    nw4r::math::VEC3 out;
    fn_801BF308((float*)&out, (float*)&pos, (float*)&mtx);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = out.x;
    pObj->mUnk20.y = out.y;
    pObj->mUnk20.z = out.z;
}

/**
 * @brief Updates the swing camera matrix by state
 */
extern "C" void fn_8027632C(Unk8026F108* pThis) {
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = 0.0f;
    s32 flag = 1;
    Unk8026E440 shot;
#define COPY_ENTRY(id)                                                        \
    do {                                                                      \
        const Unk8026E440* pShot = FindShot(id);                               \
        shot.mUnk04 = pShot->mUnk04;                                           \
        shot.mUnk08 = pShot->mUnk08;                                           \
        shot.mUnk14 = pShot->mUnk14;                                           \
        shot.mUnk20 = pShot->mUnk20;                                           \
        shot.mUnk2C = pShot->mUnk2C;                                           \
        shot.mpUnk30 = pShot->mpUnk30;                                         \
        shot.mpUnk34 = pShot->mpUnk34;                                         \
    } while (0)

    switch (pThis->mUnk204 - 13) {
    case 0:
        COPY_ENTRY(0x18);
        break;
    case 1:
        break;
    case 2:
        COPY_ENTRY(0x1B);
        break;
    case 3:
        COPY_ENTRY(0x1C);
        break;
    case 4:
        COPY_ENTRY(0x1D);
        break;
    case 5:
        COPY_ENTRY(0x1E);
        break;
    case 6:
        COPY_ENTRY(0x1F);
        flag = 0;
        break;
    }
#undef COPY_ENTRY

    if (flag != 0) {
        shot.mUnk2C *= lbl_804BE4D4;
        pThis->mUnk314 = lbl_804BE4D8;
        pThis->mUnk318 = lbl_804BE4DC;
    } else {
        pThis->mUnk314 = 0.0f;
        pThis->mUnk318 = 0.0f;
    }

    if (pThis->mpUnk274->mUnkF5 != 0) {
        float t0 = shot.mUnk08.x;
        float t1 = shot.mUnk20.x;
        shot.mUnk08.x = shot.mUnk08.z;
        shot.mUnk08.z = t0;
        shot.mUnk20.x = shot.mUnk20.z;
        shot.mUnk20.z = t1;
    }

    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08 = shot.mUnk08;
    pObj = pThis->mpUnk26C;
    pObj->mUnk14 = shot.mUnk14;
    pObj = pThis->mpUnk26C;
    pObj->mUnk20 = shot.mUnk20;
    pObj = pThis->mpUnk26C;
    pObj->mUnk2C = shot.mUnk2C;

    if (pThis->mpUnk27C != NULL) {
        fn_8024F080((void*)pThis->mpUnk27C);
    }
}

/**
 * @brief Advances the timer and updates the pitch angle
 */
extern "C" void fn_802762F0(Unk8026F108* pThis) {
    float zero = 0.0f;
    float angle = pThis->mUnk314 + pThis->mUnk318;
    Unk8026E440* pObj = pThis->mpUnk26C;
    float pitch = pObj->mUnk2C;
    pThis->mUnk314 = angle;
    if (angle < zero) {
        pThis->mUnk314 = zero;
    }
    pitch -= pThis->mUnk314;
    pThis->mpUnk26C->mUnk2C = pitch;
}

/**
 * @brief Updates the shot camera curve state
 */
extern "C" void fn_80275F38(Unk8026F108* pThis) {
#define COPY_ENTRY(id, dst)                                                   \
    do {                                                                      \
        const Unk8026E440* pShot = FindShot(id);                               \
        (dst).mKind = pShot->mUnk04;                                           \
        (dst).mPos = pShot->mUnk08;                                            \
        (dst).mUnk10 = pShot->mUnk14;                                          \
        (dst).mRot = pShot->mUnk20;                                            \
        (dst).mUnk28 = pShot->mUnk2C;                                          \
        (dst).mpUnk2C = pShot->mpUnk30;                                        \
        (dst).mpUnk30 = pShot->mpUnk34;                                        \
    } while (0)

    pThis->mUnk2B0 = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk394 = -1.5707964f;
    pThis->mUnk398 = 1.5707964f;
    pThis->mUnk39C = nw4r::math::SinFIdx(-64.0f);
    pThis->mUnk3A0 = nw4r::math::SinFIdx(64.0f);
    pThis->mUnk38C = 0.0f;

    switch (pThis->mUnk204) {
    case 0xE:
        COPY_ENTRY(0x19, pThis->mShotA);
        COPY_ENTRY(0x1A, pThis->mShotB);
        pThis->mUnk390 = lbl_804BE4E0;
        break;
    case 0x15:
        COPY_ENTRY(0x21, pThis->mShotA);
        COPY_ENTRY(0x22, pThis->mShotB);
        pThis->mUnk390 = lbl_804BE4E4;
        for (s32 i = 0; i < lbl_804BE4E8; i++) {
            float t = pThis->mUnk38C + pThis->mUnk390;
            pThis->mUnk38C = t;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            pThis->mUnk38C = t;
        }
        break;
    }
#undef COPY_ENTRY

    pThis->mpUnk26C->mUnk08 = pThis->mShotA.mPos;
    pThis->mpUnk26C->mUnk14 = pThis->mShotA.mUnk10;
    pThis->mpUnk26C->mUnk20 = pThis->mShotA.mRot;
    pThis->mpUnk26C->mUnk2C = pThis->mShotA.mUnk28;
}

/**
 * @brief Interpolates the camera pose along the shot curve
 */
extern "C" void fn_80275E34(Unk8026F108* pThis) {
    pThis->mUnk38C += pThis->mUnk390;
    pThis->mUnk38C = RPUtlClamp(pThis->mUnk38C, 0.0f, 1.0f);
    float f = RPUtlLerp(pThis->mUnk394, pThis->mUnk398, pThis->mUnk38C);
    f = nw4r::math::SinFIdx(f * 40.743664f);
    float ratio = (f - pThis->mUnk39C) / (pThis->mUnk3A0 - pThis->mUnk39C);
    float pos[3];
    fn_8025C0AC(pos, (float*)&pThis->mShotA.mPos, (float*)&pThis->mShotB.mPos, ratio);
    Unk8026E440* pObj = pThis->mpUnk26C;
    pObj->mUnk08.x = pos[0];
    pObj->mUnk08.y = pos[1];
    pObj->mUnk08.z = pos[2];
    float rot[3];
    fn_8025C0AC(rot, (float*)&pThis->mShotA.mRot, (float*)&pThis->mShotB.mRot, ratio);
    pObj = pThis->mpUnk26C;
    pObj->mUnk20.x = rot[0];
    pObj->mUnk20.y = rot[1];
    pObj->mUnk20.z = rot[2];
}

/**
 * @brief Builds the camera matrix from the current pitch entry
 */
extern "C" void fn_80275C80(Unk8026F108* pThis) {
    f32 zero = 0.0f;
    pThis->mUnk2AC = 0;
    pThis->mUnk2B0 = zero;
    pThis->mUnk3A4 = zero;
    pThis->mUnk3A8 = zero;
    Unk8026E440 shot;
    switch (pThis->mUnk204) {
    case 0x14: {
        const Unk8026E440* pShot = FindShot(0x20);
        shot.mUnk04 = pShot->mUnk04;
        shot.mUnk08 = pShot->mUnk08;
        shot.mUnk14 = pShot->mUnk14;
        shot.mUnk20 = pShot->mUnk20;
        shot.mUnk2C = pShot->mUnk2C;
        shot.mpUnk30 = pShot->mpUnk30;
        shot.mpUnk34 = pShot->mpUnk34;
        break;
    }
    }
    pThis->mpUnk26C->mUnk08 = shot.mUnk08;
    pThis->mpUnk26C->mUnk14 = shot.mUnk14;
    pThis->mpUnk26C->mUnk20 = shot.mUnk20;
    pThis->mpUnk26C->mUnk2C = shot.mUnk2C;
    pThis->mUnk218 = shot.mUnk08;
    pThis->mUnk224 = shot.mUnk14;
    pThis->mUnk230 = shot.mUnk20;
    pThis->mUnk23C = shot.mUnk2C;
}

/**
 * @brief Updates the camera orbit angle and applies it
 */
extern "C" void fn_80275BA4(Unk8026F108* pThis) {
    nw4r::math::VEC3 dir;
    fn_801BF1CC((float*)&dir, (float*)&pThis->mUnk230, (float*)&pThis->mUnk218);
    pThis->mUnk3A4 += lbl_804BE4EC;
    if (pThis->mUnk3A4 > 6.2831855f) {
        pThis->mUnk3A4 -= 6.2831855f;
    }
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    fn_801BEB18((float*)&mtx);
    fn_801BEAF4((float*)&mtx, (float*)&up, pThis->mUnk3A4);
    nw4r::math::VEC3 rotated;
    fn_801BEC50((float*)&rotated, (float*)&mtx, (float*)&dir);
    dir = rotated;
    nw4r::math::VEC3 at;
    fn_801BF308((float*)&at, (float*)&pThis->mUnk218, (float*)&dir);
    pThis->mpUnk26C->mUnk20 = at;
}

/**
 * @brief Tests whether the ball is inside the field bounds
 */
extern "C" s32 fn_80275AB8(u8* pThis, float* pPos) {
    static RPUtlVec3 sOffset(-5.0f, 0.0f, -5.0f);
    float v[3];
    float scale;
    float sum;
    float z;
    float x;
    float f2;
    float f1;
    fn_801BF308(v, (float*)(pThis + 0x290), (float*)&sOffset);
    scale = -1.0f;
    x = pPos[0];
    z = pPos[2];
    sum = x + z;
    f2 = scale * v[0] + sum;
    f1 = scale * v[2] + f2;
    if (f1 < 0.0f) {
        return 0;
    }
    if (x < lbl_804A869C.x || z < lbl_804A869C.z) {
        return 0;
    }
    return 1;
}

/**
 * @brief Sets the draw path of the scene object
 */
extern "C" void fn_80275A44(Unk8026F108* pThis, s32 path) {
    RPGrpDrawPathManager* pMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    RPGrpDrawPathDOF* pObj = pMgr->GetDrawPathDOF();
    if (path != 0) {
        pObj->On();
    } else {
        pObj->Off();
    }
    pThis->mUnk20E = path;
}
