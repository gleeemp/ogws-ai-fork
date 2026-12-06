#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

struct AnimCurveChild {
    EmitterInheritSetting inherit; // at 0x0
    u16 nameIdx;                   // at 0x8
};

void createChild(u8* pCmdList, u16 idx, AnimCurveHeader* pHeader,
                 AnimCurveNameTable* pNameTable,
                 AnimCurveRandomTable* pRandomTable, Particle* pParticle,
                 u32 random) {
    AnimCurveChild* pChild;
    u8 flag = pCmdList[2];

    if (flag == 0) {
        pChild = reinterpret_cast<AnimCurveChild*>(pCmdList + 0xC);
    } else {
        u16 key = *reinterpret_cast<u16*>(pCmdList + 0xC);

        u32 hash = idx * 0x3F81F635;

        hash += pHeader->randomSeed * 0x30A74193;
        hash += 0x4BF53;
        hash += random * 0x7B929;
        hash += key * 0x371097E7;

        u8* pByte = reinterpret_cast<u8*>(&hash);
        pByte[2] ^= pByte[3];
        pByte[1] ^= pByte[2];
        pByte[0] ^= pByte[1];

        if (flag & 2) {
            u16 count = pRandomTable->count;

            if (count == 0) {
                return;
            }

            pChild = reinterpret_cast<AnimCurveChild*>(
                pRandomTable->datas + ((hash >> 16) % count) * 0xA);
        }
    }

    u32 work = pNameTable->datas[pChild->nameIdx].work;

    if (work != 0) {
        if (pChild->inherit.type == 0) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(
                    &pChild->inherit, pParticle,
                    reinterpret_cast<EmitterResource*>(work),
                    pParticle->mCalcRemain);
        } else {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(
                    &pChild->inherit, pParticle,
                    reinterpret_cast<EmitterResource*>(work),
                    pParticle->mCalcRemain);
        }
    }
}

} // namespace ef
} // namespace nw4r
