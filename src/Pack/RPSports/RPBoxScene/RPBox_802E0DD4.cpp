#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBoxScene.h>

#include <nw4r/snd/snd_SoundHandle.h>

// Extern Data
extern u32 lbl_804BF960;
extern u32 lbl_804BF968;
extern const f32 lbl_804C4FAC;

/**
 * @brief Clears the boxing scene flag
 */
extern "C" void fn_802E0DD4() {
    lbl_804BF960 = 0;
}

/**
 * @brief Sets the boxing scene flag
 */
extern "C" void fn_802E0DE0() {
    lbl_804BF960 = 1;
}

/**
 * @brief Clears the second boxing scene flag
 */
extern "C" void fn_802E1B18() {
    lbl_804BF968 = 0;
}

/**
 * @brief Sets the second boxing scene flag
 */
extern "C" void fn_802E1B24() {
    lbl_804BF968 = 1;
}

/**
 * @brief Returns the scene scale
 */
extern "C" f32 fn_802E1F9C() {
    return lbl_804C4FAC;
}

/**
 * @brief Returns the scene scale
 */
extern "C" f32 fn_802E1FA4() {
    return lbl_804C4FAC;
}

/**
 * @brief Stops the sound of every audio actor in the list
 *
 * @param id Sound ID
 */
extern "C" void fn_802E2928(void*, u32 id) {
    for (RPSndAudioActorBase* pActor = (RPSndAudioActorBase*)
             nw4r::ut::List_GetNext(&RPSndAudioActorBase::getActorList(), NULL);
         pActor != NULL;
         pActor = (RPSndAudioActorBase*)nw4r::ut::List_GetNext(
             &RPSndAudioActorBase::getActorList(), pActor)) {
        pActor->stopSound((unsigned int)id, 0x3C);
    }
}

// Extern Data
extern const f32 lbl_804C4FC0;
extern const f32 lbl_804C4FC8;

/**
 * @brief Inner object of the boxing scene
 */
struct Unk802E2738Inner {
    void* field_0; // at 0x0
};

class Unk802E2738InnerInner {
public:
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
    virtual void v38(int arg, f32 value); // at 0x38
    virtual void v3C(f32 value);       // at 0x3C
    virtual void v40(f32 value);       // at 0x40
};

/**
 * @brief Outer object of the boxing scene
 */
class Unk802E2738Outer {
public:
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
    virtual void v38(int arg, f32 value); // at 0x38
    virtual void v3C(f32 value);       // at 0x3C
    virtual void v40();
    virtual void v44();
    virtual Unk802E2738Inner* v48(); // at 0x48
};

/**
 * @brief Updates the boxing scene effects
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802E2738(Unk802E2738Outer* pObj) {
    Unk802E2738Inner* pInner = pObj->v48();

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(1.0f);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, 0.75f);
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(0.2f);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, 1.0f);
        }
    }
}


/**
 * @brief Outer object of the boxing scene (second variant)
 */
class Unk802E29ACOuter {
public:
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
    virtual Unk802E2738Inner* v3C(); // at 0x3C
};

/**
 * @brief Updates the boxing scene effects
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802E29AC(Unk802E29ACOuter* pObj) {
    Unk802E2738Inner* pInner = pObj->v3C();

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(1.0f);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, 0.75f);
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(0.2f);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, 1.0f);
        }
    }
}


// Extern Data
extern const f32 lbl_804C4FA4;
extern const f32 lbl_804C4FA8;

/**
 * @brief Inner object of the boxing scene (volume variant)
 */
class Unk802E1B30InnerInner {
public:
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
    virtual void v40(f32 value); // at 0x40
};

/**
 * @brief Sets the volume of the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Volume scale
 * @param unk Unknown
 * @param mode Volume mode
 */
extern "C" void fn_802E1B30(Unk802E2738Outer* pObj, f32 value, int, s32 mode) {
    if (value < 0.002f) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v48();
    if (pInner == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        if (((Unk802E1B30InnerInner**)pInner)[0] != NULL) {
            ((Unk802E1B30InnerInner**)pInner)[0]->v40(0.0f);
        }
        break;
    case 1:
        if (((Unk802E1B30InnerInner**)pInner)[0] != NULL) {
            ((Unk802E1B30InnerInner**)pInner)[0]->v40(-1.0f);
        }
        break;
    case 2:
        if (((Unk802E1B30InnerInner**)pInner)[0] != NULL) {
            ((Unk802E1B30InnerInner**)pInner)[0]->v40(1.0f);
        }
        break;
    }
}


// Extern Data
extern const f32 lbl_804C4FA4;
extern const f32 lbl_804C4FCC;

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 */
extern "C" void fn_802E2810(Unk802E2738Outer* pObj, f32 value) {
    Unk802E2738Inner* pInner = pObj->v48();

    if (pInner == NULL) {
        return;
    }

    value = lbl_804C4FCC * value + lbl_804C4FCC;
    if (value < lbl_804C4FA4) {
        value = lbl_804C4FA4;
    }
    if (value > lbl_804C4FAC) {
        value = lbl_804C4FAC;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FAC);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, value);
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FC8);
        }
        f32 scaled = lbl_804C4FCC * value;
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, scaled);
        }
    }
}


// Extern Data
extern const f32 lbl_804C4F74;
extern const f32 lbl_804C4F78;
extern const f32 lbl_804C4F84;

/**
 * @brief Prefix of the boxing scene objects: the base subobject before the vtable
 */
struct Unk802EObjectPrefix {
    u8 pad_00[0x88];  // at 0x0
};

/**
 * @brief Object of the boxing scene
 * @details The vtable pointer sits at 0x88, after the non-polymorphic prefix.
 */
class Unk802E1A3CObject : public Unk802EObjectPrefix {
public:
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
    virtual Unk802E2738Inner* v5C(int arg, int arg2); // at 0x5C
};

/**
 * @brief Holder object of the boxing scene
 */
struct Unk802E1A3CHolder {
    Unk802E1A3CObject field_00[1]; // at 0x0
};




#include <nw4r/snd/snd_SeqSound.h>

// Extern Data
extern const f32 lbl_804C4F70;
extern const f32 lbl_804C4F7C;
extern const f32 lbl_804C4F80;
extern const f32 lbl_804C4F88;

/**
 * @brief Object of the boxing scene (sound variant)
 * @details The vtable pointer sits at 0x88, after the non-polymorphic prefix.
 */
class Unk802E0DECObject : public Unk802EObjectPrefix {
public:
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
    virtual Unk802E2738Inner* v7C(int arg, int arg2); // at 0x7C
};

/**
 * @brief Holder object of the boxing scene (sound variant)
 */
struct Unk802E0DECHolder {
    Unk802E0DECObject field_00[1];  // at 0x0
    u8 pad_after[0x10];             // after the object
};








/**
 * @brief Updates the boxing scene effect volume
 *
 * @param pObj Unknown object
 * @param mode Volume mode
 */
extern "C" void fn_802E25C8(Unk802E29ACOuter* pObj, int, s32 mode) {
    Unk802E2738Inner* pInner = pObj->v3C();

    if (pInner == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA4);
        }
        break;
    case 1:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA8);
        }
        break;
    case 2:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FAC);
        }
        break;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FAC);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, lbl_804C4FC0);
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FC8);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, lbl_804C4FAC);
        }
    }
}

// Extern Data
extern const f32 lbl_804C4FA0;
extern const f32 lbl_804C4FC4;

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E2250(Unk802E29ACOuter* pObj, f32 value, int, s32 mode) {
    if (value < lbl_804C4FA0) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v3C();

    if (pInner == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA4);
        }
        break;
    case 1:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA8);
        }
        break;
    case 2:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FAC);
        }
        break;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FC4 * value +
                                                      lbl_804C4FC0);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4FC0 * (lbl_804C4FC0 * value + lbl_804C4FC4));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(
                lbl_804C4FC8 * (lbl_804C4FC4 * value + lbl_804C4FC0));
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4FC0 * value + lbl_804C4FC4);
        }
    }
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param value Scale value
 * @param mode Scale mode
 */
extern "C" void fn_802E240C(Unk802E2738Outer* pObj, f32 value, int, s32 mode) {
    if (value < lbl_804C4FA0) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v48();

    if (pInner == NULL) {
        return;
    }

    switch (mode) {
    case 0:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA4);
        }
        break;
    case 1:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FA8);
        }
        break;
    case 2:
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v40(lbl_804C4FAC);
        }
        break;
    }

    if (lbl_804BF968 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4FC4 * value +
                                                      lbl_804C4FC0);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4FC0 * (lbl_804C4FC0 * value + lbl_804C4FC4));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(
                lbl_804C4FC8 * (lbl_804C4FC4 * value + lbl_804C4FC0));
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4FC0 * value + lbl_804C4FC4);
        }
    }
}

// Extern Data
extern const f32 lbl_804C4F98;



/**
 * @brief Updates the boxing scene sound effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E0DEC(Unk802E0DECObject* pObj, f32 value, int arg) {
    if (value < lbl_804C4F70) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v7C(arg, 0);

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F74);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F84);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F80 * value + lbl_804C4F7C);
        }
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Updates the boxing scene effect scale
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 * @param value Scale value
 */
extern "C" void fn_802E1118(Unk802E1A3CObject* pObj, u32 arg, f32 value) {
    if (value < lbl_804C4F70) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v5C(arg, 0);

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F74);
        }
        if (arg == 0x4C) {
            if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
                ((Unk802E2738InnerInner**)pInner)[0]->v38(
                    0, lbl_804C4F78 * (lbl_804C4F98 * value + lbl_804C4F98));
            }
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F84);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F80 * value + lbl_804C4F7C);
        }
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param rHolder Holder object
 * @param arg Unknown argument
 * @param value Effect scale
 */
extern "C" void fn_802E17C4(Unk802E1A3CObject& rHolder, int arg, f32 value) {
    if (value < lbl_804C4F70) {
        return;
    }

    Unk802E2738Inner* pInner = rHolder.v5C(arg, 0);

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F7C * value +
                                                      lbl_804C4F80);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F78 *
                       (lbl_804C4F7C * value + lbl_804C4F80));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(
                lbl_804C4F84 * (lbl_804C4F7C * value + lbl_804C4F80));
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F7C * value + lbl_804C4F80);
        }
    }
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param value Effect scale
 * @param arg Unknown argument
 */
extern "C" void fn_802E18F0(Unk802E0DECObject* pObj, f32 value, int arg) {
    if (value < lbl_804C4F70) {
        return;
    }

    Unk802E2738Inner* pInner = pObj->v7C(arg, 0);

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F7C * value +
                                                      lbl_804C4F80);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(
                lbl_804C4F84 * (lbl_804C4F7C * value + lbl_804C4F80));
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F80 * value + lbl_804C4F7C);
        }
    }

    nw4r::snd::detail::SeqSound::WriteGlobalVariable(
        1, (s16)(lbl_804C4F88 * value));
}

/**
 * @brief Updates the boxing scene effect
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 */
extern "C" void fn_802E1A3C(Unk802E1A3CObject* pObj, int arg) {
    Unk802E2738Inner* pInner = pObj->v5C(arg, 0);

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F74);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, lbl_804C4F78);
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F84);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(0, lbl_804C4F74);
        }
    }
}

/**
 * @brief Item of the boxing scene object list
 */
struct Unk802E0F20Item {
    u8 pad_00[0x78];  // at 0x0
    u32 field_78;     // at 0x78
};

/**
 * @brief Prefix of the boxing scene object list
 */
struct Unk802E0F20Prefix {
    u8 pad_00[0x20];           // at 0x0
    u8 field_20;               // at 0x20
    u8 pad_21[0x2F];           // at 0x21
    s32 count;                 // at 0x50
    u8 pad_54[0x4];            // at 0x54
    Unk802E0F20Item* items[12]; // at 0x58
};

/**
 * @brief Object holding the boxing scene item list
 * @details The vtable pointer sits at 0x88, after the non-polymorphic prefix.
 */
class Unk802E0F20 : public Unk802E0F20Prefix {
public:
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
    virtual void vB8();
    virtual void vBC();
    virtual void vC0(Unk802E0F20Item** ppItem, u32 id, int arg); // at 0xC0
};

/**
 * @brief Finds the item slot holding an item with a given id
 *
 * @param pObj Object holding the item list
 * @param id Item id
 * @return The matching item slot, or NULL
 */
static inline Unk802E0F20Item** Unk802E0F20FindById(Unk802E0F20* pObj, u32 id) {
    for (s32 i = 0; i < pObj->count; i++) {
        if (pObj->items[i] != NULL &&
            (pObj->items[i] ? pObj->items[i]->field_78 : (u32)-1) == id) {
            return &pObj->items[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds the first free item slot
 *
 * @param pObj Object holding the item list
 * @return The free item slot, or NULL
 */
static inline Unk802E0F20Item** Unk802E0F20FindFree(Unk802E0F20* pObj) {
    for (s32 i = 0; i < pObj->count; i++) {
        if (pObj->items[i] == NULL) {
            return &pObj->items[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds an item of the boxing scene list by id and updates it
 *
 * @param pObj Object holding the item list
 * @param id Item id
 * @param arg3 Unknown argument
 * @return The found item entry, or NULL
 */
extern "C" Unk802E0F20Item** fn_802E0F20(Unk802E0F20* pObj, u32 id, int arg3) {
    Unk802E0F20Item** ppItem = Unk802E0F20FindById(pObj, id);
    if (ppItem == NULL) {
        if (pObj->field_20 != 0) {
            return NULL;
        }
        ppItem = Unk802E0F20FindFree(pObj);
    }
    if (ppItem != NULL) {
        pObj->vC0(ppItem, id, arg3);
        return ppItem;
    }
    return NULL;
}

// Extern Functions
extern "C" void*
detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);
extern "C" void* GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
    void* pPlayer);
extern "C" u32
getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(void* pMgr,
                                                            void* pArchive,
                                                            u32 id);
extern "C" void
setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
    void* pMgr, void* pHandle, u32 value, f32 a, f32 b, f32 c);

extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spInstance__15RPSndSpeakerMgr;
extern "C" void* spSoundArchivePlayer__12RPSndUtility;

/**
 * @brief Object holding the sound startables of the boxing scene
 */
struct Unk802E1030Start {
    u8 pad00[0x90]; // at 0x00
    u32 field_90;   // at 0x90
};

/**
 * @brief Object the sound startables are read from
 */
struct Unk802E1030 {
    u32 startables[1]; // at 0x0
};

/**
 * @brief Holds a sound of the boxing scene and sends it to the remotes
 *
 * @param pObj Object holding the sound startables
 * @param pHandle Sound handle to fill
 * @param id Sound id
 * @param index Index of the startable
 */
extern "C" void fn_802E1030(Unk802E1030* pObj, void* pHandle, u32 id,
                           s32 index) {
    detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        (void*)pObj->startables[index], pHandle, id, NULL, NULL, NULL);

    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pHandle,
            ((Unk802E1030Start*)pObj)->field_90, fA, fC, fB);
    }
}

// Extern Functions
extern "C" void
detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* pStartable, void* pHandle, u32 id, void* pAmbient, void* pPlayer,
    void* pStartInfo);

// Extern Data
extern u32 lbl_804BE900;

/**
 * @brief Object of the boxing scene with a random selection state
 */
class Unk802E15ACObj : public Unk802EObjectPrefix {
public:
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
    virtual Unk802E2738Inner* v5C(int arg, int arg2); // at 0x5C

    u8 pad_8C[0x8]; // at 0x8C
    s32 field_94;   // at 0x94
    s32 field_98;   // at 0x98
    s32 field_9C;   // at 0x9C
};

/**
 * @brief Updates the boxing scene sound effect scale
 *
 * @param pObj Unknown object
 * @param arg Unknown argument
 * @param value Scale value
 */
extern "C" void fn_802E15AC(Unk802E15ACObj* pObj, s32 arg, f32 value) {
    Unk802E2738Inner* pInner = NULL;

    if (value < lbl_804C4F70) {
        return;
    }

    u32 rnd = lbl_804BE900 * 0x19660D + 0x3C6EF35F;
    lbl_804BE900 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;
    s32 sel;

    if ((pObj->field_94 & 1) == 1) {
        if ((u16)r == 3 && pObj->field_98 == 0 && pObj->field_9C == 0) {
            sel = 0;
            pObj->field_98 = 1;
        } else {
            sel = 1;
            pObj->field_98 = 0;
        }
    } else {
        if ((u16)r == 3 && pObj->field_98 == 0 && pObj->field_9C == 0) {
            sel = 2;
            pObj->field_9C = 1;
        } else {
            sel = 3;
            pObj->field_9C = 0;
        }
    }
    pObj->field_94++;

    switch (arg) {
    case 0:
        pInner = pObj->v5C(sel + 0x44, 0);
        break;
    case 1:
        pInner = pObj->v5C(sel + 0x48, 0);
        break;
    }

    if (pInner == NULL) {
        return;
    }

    if (lbl_804BF960 == 0) {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F74);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F78 * (lbl_804C4F80 * value + lbl_804C4F7C));
        }
    } else {
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v3C(lbl_804C4F84);
        }
        if (((Unk802E2738InnerInner**)pInner)[0] != NULL) {
            ((Unk802E2738InnerInner**)pInner)[0]->v38(
                0, lbl_804C4F80 * value + lbl_804C4F7C);
        }
    }
}

/**
 * @brief Startable object whose virtual table starts at 0x3C
 */
class Unk802E1C08Startable {
public:
    virtual f32 v00(); // at 0x8
    virtual f32 v01(); // at 0xC
};

/**
 * @brief Sound handle with setters at vtable offsets 0x38 and 0x3C
 */
class Unk802E1C08Sound {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v38(u32 arg, f32 value); // at 0x38
    virtual void v3C(f32 value);          // at 0x3C

    u8 pad_04[0x74]; // at 0x4
    u32 mId;         // at 0x78
};

/**
 * @brief Object holding the boxing scene sound list
 */
struct Unk802E1C08Obj {
    u8 pad_00[0x10];                // at 0x0
    u8 mFlag;                       // at 0x10
    u8 pad_11[0x2B];                // at 0x11
    Unk802E1C08Startable mStartable; // at 0x3C
    s32 mCount;                     // at 0x40
    u8 pad_44[0x4];                 // at 0x44
    Unk802E1C08Sound* mpItems[1];   // at 0x48
};

/**
 * @brief Finds the first free sound list slot
 *
 * @param pObj Object holding the item list
 * @return The free slot, or NULL
 */
static inline Unk802E1C08Sound** Unk802E1C08FindFree(Unk802E1C08Obj* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] == NULL) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds a sound list entry by id
 *
 * @param pObj Object holding the item list
 * @param id Sound id
 * @return The found entry, or NULL
 */
static inline Unk802E1C08Sound** Unk802E1C08FindById(Unk802E1C08Obj* pObj,
                                                     u32 id) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mpItems[i] != NULL &&
            (pObj->mpItems[i] ? pObj->mpItems[i]->mId : (u32)-1) == id) {
            return &pObj->mpItems[i];
        }
    }
    return NULL;
}

/**
 * @brief Finds a sound list entry by id and starts its sound
 *
 * @param pObj Object holding the item list
 * @param id Sound id
 * @return The found item entry, or NULL
 */
extern "C" Unk802E1C08Sound** fn_802E1C08(Unk802E1C08Obj* pObj, u32 id) {
    void* pMgr;
    Unk802E1C08Sound** ppFound = Unk802E1C08FindById(pObj, id);

    if (ppFound == NULL) {
        if (pObj->mFlag != 0) {
            return NULL;
        }
        ppFound = Unk802E1C08FindFree(pObj);
    }

    if (ppFound != NULL) {
        detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), ppFound,
            id, NULL, NULL, NULL);

        pMgr = spInstance__13RPSndAudioMgr;
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr,
            GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
                spSoundArchivePlayer__12RPSndUtility),
            id);

        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, ppFound,
                *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
        }

        return ppFound;
    }
    return NULL;
}

/**
 * @brief Starts a sound in the first free handle
 *
 * @param pObj Object holding the item list
 * @param id Sound id
 * @return Handle slot, or NULL
 */
extern "C" void* fn_802E1DC0(Unk802E1C08Obj* pObj, u32 id) {
    if (pObj->mFlag != 0) {
        return NULL;
    }
    Unk802E1C08Sound** pHandle = Unk802E1C08FindFree(pObj);
    if (pHandle != NULL) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
            (void*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0xC), pHandle,
            id, NULL, NULL, NULL);
        if (pHandle != NULL) {
            f32 value = lbl_804C4FAC * pObj->mStartable.v00();
            if (*(void**)pHandle != NULL) {
                ((Unk802E1C08Sound*)*(void**)pHandle)->v38(0, value);
            }
        }
        if (pHandle != NULL) {
            f32 value = lbl_804C4FAC * pObj->mStartable.v01();
            if (*(void**)pHandle != NULL) {
                ((Unk802E1C08Sound*)*(void**)pHandle)->v3C(value);
            }
        }
        void* pMgr = spInstance__13RPSndAudioMgr;
        void* pArchive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility);
        u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
            pMgr, pArchive, id);
        if ((param & 0xFFFF0000) != 0) {
            f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
            f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
            f32 fC = (f32)(param >> 24) / 127.0f;
            setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
                spInstance__15RPSndSpeakerMgr, pHandle,
                *(u32*)((u8*)pObj + 0x88), fA, fC, fB);
        }
        return pHandle;
    }
    return NULL;
}

/**
 * @brief Starts a sound of the boxing scene and sends it to the remotes
 *
 * @param pObj Object holding the sound startables
 * @param pHandle Sound handle to fill
 * @param id Sound id
 * @param index Index of the startable
 */
extern "C" void fn_802E1490(Unk802E1030* pObj,
                           nw4r::snd::SoundHandle* pHandle, u32 id,
                           s32 index) {
    if (pHandle->IsAttachedSound()) {
        pHandle->Stop(0);
    }

    detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerPCQ44nw4r3snd14SoundStartable9StartInfo(
        (void*)pObj->startables[index], pHandle, id, NULL, NULL, NULL);

    void* pMgr = spInstance__13RPSndAudioMgr;
    u32 param = getUserParam__13RPSndAudioMgrFRCQ34nw4r3snd12SoundArchiveUl(
        pMgr,
        GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(
            spSoundArchivePlayer__12RPSndUtility),
        id);

    if ((param & 0xFFFF0000) != 0) {
        f32 fA = (f32)((param >> 16) & 0x7F) / 127.0f;
        f32 fB = (f32)((param >> 8) & 0x7F) / 127.0f;
        f32 fC = (f32)(param >> 24) / 127.0f;
        setRemoteSend__15RPSndSpeakerMgrFPQ34nw4r3snd11SoundHandleUlfff(
            spInstance__15RPSndSpeakerMgr, pHandle,
            ((Unk802E1030Start*)pObj)->field_90, fA, fC, fB);
    }
}

