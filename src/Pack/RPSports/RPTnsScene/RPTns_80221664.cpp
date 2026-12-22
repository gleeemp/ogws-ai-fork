#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80221664.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022EBA4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023EF24.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024DFCC.h>
#include <Pack/RPAudio/RPTnsSndObject.h>

// Extern Data
extern "C" void* lbl_803C40A8[];

// Extern Functions
extern "C" {
RPTnsSndObject* fn_8021DB80(RPTnsSndObject* pObj, s32 index);
Unk803C3D08* fn_8021B98C(Unk803C3D08* pObj);
Unk803C3CA8* fn_8021A5E4(Unk803C3CA8* pObj);
Unk803C4438* fn_8022E310(Unk803C4438* pObj);
Unk803C4478* fn_8022EE0C(Unk803C4478* pObj);
Unk8022EEB4* fn_8022F144(Unk8022EEB4* pObj);
Unk803C4390* fn_8022C400(Unk803C4390* pObj);
Unk803C49A0* fn_8023BCD0(Unk803C49A0* pObj);
Unk8023EF24* fn_8023F524(Unk8023EF24* pObj);
Unk8024DFCC* fn_8024E250(Unk8024DFCC* pObj);
}

// TODO(fork): 87.85% registers: the instructions match retail; MWCC puts this, pSnd, i
// and the three strength-reduced index values in rotated callee-saved registers.
/**
 * @brief Constructs the tennis scene object
 */
Unk803C40A8::Unk803C40A8() {
    for (s32 i = 3; i >= 0; i--) {
        RPTnsSndObject* pSnd = (RPTnsSndObject*)::operator new(0x100);
        if (pSnd != NULL) {
            pSnd = fn_8021DB80(pSnd, i);
        }
        this->mpSndObjects[i] = pSnd;

        Unk803C3D08* p3D08 = (Unk803C3D08*)::operator new(0x78);
        if (p3D08 != NULL) {
            p3D08 = fn_8021B98C(p3D08);
        }
        this->mSlotsA[i].mp3D08 = p3D08;
        p3D08->mpUnk04 = pSnd;

        Unk803C3CA8* p3CA8 = (Unk803C3CA8*)::operator new(0x20);
        if (p3CA8 != NULL) {
            p3CA8 = fn_8021A5E4(p3CA8);
        }
        this->mSlotsA[i].mp3CA8 = p3CA8;
        p3CA8->mpUnk04 = pSnd;

        Unk803C4438* p4438 = (Unk803C4438*)::operator new(0x80);
        if (p4438 != NULL) {
            p4438 = fn_8022E310(p4438);
        }
        this->mp4438[i] = p4438;
        this->mSlotsA[i].mp4438 = p4438;
        p4438->mpUnk04 = pSnd;

        Unk803C4478* p4478 = (Unk803C4478*)::operator new(0x35C);
        if (p4478 != NULL) {
            p4478 = fn_8022EE0C(p4478);
        }
        this->mSlotsB[i].mp4478 = p4478;
        p4478->mpSound = pSnd;

        Unk8022EEB4* pEEB4 = (Unk8022EEB4*)::operator new(0x35C);
        if (pEEB4 != NULL) {
            pEEB4 = fn_8022F144(pEEB4);
        }
        this->mpEEB4[i] = pEEB4;
        this->mSlotsB[i].mpEEB4 = pEEB4;
        ((Unk803C38F8*)pEEB4)->mpSound = pSnd;

        Unk803C4390* p4390 = (Unk803C4390*)::operator new(0x50);
        if (p4390 != NULL) {
            p4390 = fn_8022C400(p4390);
        }
        this->mSlotsB[i].mp4390 = p4390;
        p4390->mpUnk04 = (Unk8021BE50*)pSnd;

        Unk803C49A0* p49A0 = (Unk803C49A0*)::operator new(0x35C);
        if (p49A0 != NULL) {
            p49A0 = fn_8023BCD0(p49A0);
        }
        this->mSlotsB[i].mp49A0 = p49A0;
        p49A0->mpSound = pSnd;

        Unk8023EF24* pEF24 = (Unk8023EF24*)::operator new(0xA4);
        if (pEF24 != NULL) {
            pEF24 = fn_8023F524(pEF24);
        }
        this->mpEF24[i] = pEF24;
        this->mSlotsB[i].mpEF24 = pEF24;
        pEF24->mpSound = pSnd;

        Unk8024DFCC* pDFCC = (Unk8024DFCC*)::operator new(0x4C);
        if (pDFCC != NULL) {
            pDFCC = fn_8024E250(pDFCC);
        }
        this->mSlotsB[i].mpDFCC = pDFCC;
        pDFCC->mpSound = pSnd;

        Unk803C40B8* pTrail = new Unk803C40B8();
        this->mpTrails[i] = pTrail;
        pTrail->mpSound = pSnd;
    }

    this->mpEffectOwner = new Unk803C4F48();
}

Unk803C40A8::~Unk803C40A8() {}

/**
 * @brief Clears this object's sound id
 *
 * @param pObj Object
 */
extern "C" void fn_802218FC(Unk803C40B8* pObj) {
    pObj->mUnk64 = 0;
}
