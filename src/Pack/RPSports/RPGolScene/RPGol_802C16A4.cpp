#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>
#include <nw4r/math/math_types.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Data
extern f32 lbl_804BF950;
extern f32 lbl_804BF954;
extern const f32 lbl_804C4B00;
extern const f32 lbl_804C4B04;
extern const f32 lbl_804C4B08;

/**
 * @brief Initializes two global floats
 */
extern "C" void fn_802C4408(void) {
    lbl_804BF950 = lbl_804C4B00;
    lbl_804BF954 = lbl_804C4B04;
}

/**
 * @brief Sets an object's field and clears its float
 *
 * @param pObj Object
 * @param value Value stored in the object
 */
extern "C" void fn_802C441C(void* pObj, s32 value) {
    *(s32*)((u8*)pObj + 0x78) = value;
    *(f32*)((u8*)pObj + 0x7C) = lbl_804C4B08;
}

// Extern Functions
extern "C" s32 fn_8029CE58(void);
extern "C" s32 fn_8029CC54(s32, s32);
extern "C" s32 fn_8029CE04(s32);
extern "C" u8* fn_801F9390(u8*, s32);
extern "C" u8 fn_801F7DA8(u8*);
extern "C" void fn_801F7D8C(u8*, u8);
extern "C" void fn_801F7D74(u8*, s32, s32);
extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" void fn_802C2494(void*);
extern "C" void fn_801F813C(u8*, s32);
extern "C" void fn_802C23BC(void*);
extern "C" void fn_801EE840(void*);

// Extern Data
extern "C" u8* lbl_804BF8D0;
extern "C" u8* lbl_804BF740;
extern "C" u8* lbl_804BF920;
extern "C" u8* lbl_804BF730;

/**
 * @brief Refreshes every entry's visibility
 */
extern "C" void fn_802C23BC(void* pObj) {
    (void)pObj;

    s32 entryCount = *(s32*)(lbl_804BF8D0 + 0x338);

    fn_8029CE58();

    for (s32 i = 0; i < entryCount; i++) {
        u8* pEntry = fn_801F9390(lbl_804BF740, i);

        for (s32 j = 0; j < fn_8029CE58(); j++) {
            if (fn_8029CC54(j, i) == 1) {
                u32 value = fn_801F7DA8(pEntry);

                if ((u8)value < 0xFF) {
                    fn_801F7D8C(pEntry, (u8)(value + 1));
                }

                fn_801F7D74(pEntry, fn_8029CE04(j) + 1, 1);
            }
        }
    }
}

/**
 * @brief Updates the golf scene's player entries
 *
 * @param pObj Object
 */
extern "C" void fn_802C2D3C(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB230(pObj, 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) == 0) {
        return;
    }

    if (fn_802AB2B8(pObj) == 0) {
        return;
    }

    fn_802C2494(*(u8**)(lbl_804BF920 + 0x8));

    s32 i;
    u16 value;
    s32 entryCount = *(s32*)(lbl_804BF8D0 + 0x338);

    value = fn_8029CE58();

    for (i = 0; i < entryCount; i++) {
        fn_801F813C(fn_801F9390(lbl_804BF740, i), value);
    }

    fn_802C23BC(*(u8**)(lbl_804BF920 + 0x8));
    fn_801EE840(lbl_804BF730);
}

// Extern Functions used by fn_802C2604
extern "C" void fn_802BABE8(u8*, s32, s32);
extern "C" u8 fn_8029D0C8(s32);
extern "C" s32 fn_8029CC54(s32, s32);
extern "C" s32 fn_8029CCBC(s32, s32);
extern "C" s32 fn_801F7DE4(u8*, s32);
extern "C" void fn_801F7DC4(u8*, s32, s32);

// Extern Data used by fn_802C2604
extern "C" u8* lbl_804BF948;
extern "C" u8* lbl_804BF708;


extern const f32 lbl_804C4B38;

extern "C" void fn_802C442C(EGG::Vector3f* pOut, const EGG::Vector3f* pA,
                           const EGG::Vector3f* pB) {
    nw4r::math::VEC3Lerp(pOut, pA, pB, lbl_804C4B38);
}

extern "C" s32 fn_80297088(void*);

extern "C" s32 fn_802C4348(u8* pThis) {
    if (fn_80297088(pThis) != 0) {
        return 0;
    }

    s32 value = *(s32*)(pThis + 0x98);
    if (value == 2) {
        return 5;
    }
    if (value == 3) {
        return 5;
    }
    if (value == 1) {
        return 6;
    }

    switch (*(u16*)(pThis + 0x90)) {
    default:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 9:
        return 1;
    case 4:
        return 5;
    case 16:
        return 5;
    }
}

extern "C" u8* lbl_804BF948;
extern "C" u8* lbl_804BF8C4;
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF850;
extern "C" s32 fn_8029D0E0(void);
extern "C" s32 fn_8029D0B8(void);
extern "C" void fn_8029CE74(void*, s32*, s32*);
extern "C" void fn_80290F98(void*, s32, s32);
extern "C" void fn_8029D100(void*);
extern "C" void fn_802937C8(void*);
extern "C" void fn_8028E2EC(void*, s32);
extern "C" void fn_802AC2A0(void*);

extern "C" void fn_802C425C(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        u8* pObj = *(u8**)(lbl_804BF948 + 0xBC);
        s32 a = fn_8029D0E0();
        s32 b = fn_8029D0B8();

        *(s32*)(pObj + 0x5C) = b;
        *(s32*)(pObj + 0x60) = a;
        *(s32*)(pObj + 0x34) = 3;

        s32 y;
        s32 x;
        fn_8029CE74(lbl_804BF8C4, &x, &y);
        fn_80290F98(lbl_804BF868, x, y);
        fn_8029D100(lbl_804BF8C4);
        fn_802937C8(lbl_804BF868);
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_8028E2EC(lbl_804BF850, 0);
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0x18);
}

extern "C" u8* lbl_804BF890;
extern "C" void fn_802AB144(void*);
extern "C" void fn_802977C8(void*);
extern "C" void fn_8028EBCC(void);
extern "C" s32 fn_802AB138(void*);
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_8029CFF0(u8*);
extern "C" s32 fn_802ABD08();

extern "C" void fn_802C3060(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0 &&
        fn_8029CFF0(lbl_804BF8C4) == 0) {
        fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0xB8);
    }

    if (fn_802AB198(pThis, fn_802ABD08() < 0x102, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        RPSndObjMgr::stopAllActorSound(0x50);
    }

    if (fn_802AB230(pThis, 0x28, 0) != 0) {
        return;
    }

    RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
}

extern "C" void fn_802C3148(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AB144(pThis);
    }

    if (fn_802AB230(pThis, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        u8* pObj = *(u8**)(lbl_804BF890 + 0x6B4);
        if (*(u8*)(pObj + 0x5C) != 0) {
            fn_802977C8(pObj);
        }
        fn_8028E2EC(lbl_804BF850, 0);
        if (*(s32*)(lbl_804BF8D0 + 0x338) != 1) {
            fn_8028EBCC();
        }
    }

    if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0x2C);
}

extern "C" s32 fn_802BAACC(u8*, s32);
extern "C" void fn_8028EB20(void);
extern "C" void fn_8029E644(void*);

extern "C" void fn_802C3E4C(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        u8* pObj = *(u8**)(lbl_804BF948 + 0xBC);

        *(s32*)pObj =
            (*(s32*)(lbl_804BF8D0 + 0x334) - (s32)(lbl_804BF8D0 + 4)) / 204;
        *(s32*)(pObj + 0x6C) = *(s32*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x78);
        fn_802BABE8(lbl_804BF948, 0, 1);
    }

    u32 state = fn_802BAACC(lbl_804BF948, 0);
    if (fn_802AB198(pThis, state == 0, 0) != 0) {
        return;
    }

    if (*(s32*)(lbl_804BF8D0 + 0x338) != 1) {
        if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
            fn_802AB144(pThis);
        }
        if (fn_802AB230(pThis, 1, 0) != 0) {
            return;
        }
        if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
            fn_8028EB20();
        }
        if (fn_802AB198(pThis, fn_802AB138(pThis) == 0, 0) != 0) {
            return;
        }
    }

    fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0x40);
}

extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" const u8* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void*, u32);
extern "C" s32 fn_802A25EC(void*);



extern "C" u8* lbl_804BF860;
extern "C" u8* spActiveController__19RPSysCoreController;
extern "C" void fn_8028EC84(void*);
extern "C" s32 fn_8029CB74(void);
extern "C" u32 OSGetTick(void);
extern "C" s32 fn_8028ED30(void*);
extern "C" void fn_8028EBCC(void);

extern "C" s32 fn_8029D0E0(void);

// fabricated: RPSndAudioMgr's vtable is only partially declared in its header
struct SndAudioMgrVt {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8(void*, unsigned int);
};

extern "C" void fn_802C3240(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        u8* p = lbl_804BF948;
        fn_802BABE8(p, 8, 1);

        *(s32*)(*(u8**)(p + 0xBC) + 0x74) = fn_8029D0E0() * 3 - fn_8029D0E0();

        u8* pSnd = spInstance__13RPSndAudioMgr;

        const u8* name;
        if (*(u8*)(pSnd + 0x970) != 0) {
            name = (const u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
                *(void**)(pSnd + 0x100), 0x3D);

            if (name[7] == 'B' && name[8] == 'G' && name[9] == 'M') {
                goto skip;
            }
        }

        ((SndAudioMgrVt*)pSnd)->vB8(pSnd + 0x928, 0x3D);

    skip:
        fn_8029E644(*(void**)(lbl_804BF8D0 + 0x334));
    }

    s32 state = fn_802BAACC(lbl_804BF948, 8);
    if (fn_802AB198(pThis, state == 0, 0) != 0) {
        return;
    }

    if (fn_802A25EC(lbl_804BF8D0) != 0) {
        fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0xA4);
    } else {
        fn_802AC2A0(*(u8**)(lbl_804BF920 + 0x8) + 0x90);
    }
}


