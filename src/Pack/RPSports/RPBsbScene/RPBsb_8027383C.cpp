#include <Pack/types_pack.h>

#include <nw4r/snd.h>

/**
 * @brief Sound actor of the game
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk8027383C {
public:
    virtual void unk08(); // at 0x08
    virtual void unk0C(); // at 0x0C
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    //! Starts a sound
    virtual nw4r::snd::SoundHandle* unk3C(u32 id); // at 0x3C
    virtual void unk40();                          // at 0x40
    virtual void unk44();                          // at 0x44
    virtual void unk48();                          // at 0x48
    //! Holds a sound
    virtual nw4r::snd::SoundHandle* unk4C(u32 id); // at 0x4C

    char unk04[0x6C - 0x04]; // at 0x04
    f32 mUnk6C;              // at 0x6C
    f32 mUnk70;              // at 0x70
    s32 mUnk74;              // at 0x74
};

/**
 * @brief Starts one of two sequences and sets its first variable
 */
extern "C" void fn_80273950(Unk8027383C* pObj, s8 arg) {
    nw4r::snd::SoundHandle* pHandle;

    if (arg == 0) {
        pHandle = pObj->unk3C(0x40);
    } else {
        pHandle = pObj->unk3C(0x3F);
    }

    if (pHandle != NULL) {
        nw4r::snd::SeqSoundHandle handle(pHandle);
        handle.WriteVariable(0, arg);
    }
}

/**
 * @brief Moves the volume of the held sound towards a value
 */
extern "C" void fn_8027384C(Unk8027383C* pObj, f32 value) {
    if (value != pObj->mUnk6C) {
        pObj->mUnk70 = pObj->mUnk6C;
        pObj->mUnk74 = 1;
    }

    f32 volume = 1.0f;
    f32 frame = 0.0f;

    if (pObj->mUnk74 != 0) {
        pObj->mUnk74++;
        frame = pObj->mUnk74;
        volume = pObj->mUnk70 + (value - pObj->mUnk70) / 60.0f * frame;
    } else {
        volume = value;
    }
    if (pObj->mUnk74 > 60) {
        pObj->mUnk74 = 0;
    }
    pObj->mUnk6C = value;

    nw4r::snd::SoundHandle* pHandle = pObj->unk4C(0x32);

    if (pHandle != NULL) {
        if (volume < 0.0f) {
            volume = 0.0f;
        }
        if (volume > 1.0f) {
            volume = 1.0f;
        }
        pHandle->SetVolume(volume, 0);
    }
}

extern "C" void fn_8027383C(Unk8027383C* pObj, u32 id) {
    pObj->unk3C(id);
}
