// Equivalent tier: EGG::LightTextureManager::SetBinaryInner (egg/gfxe/eggLightTextureManager), body only: the
// harness compiles this file with the unit's own command line. A version-0 stream walks its LightTexture bindata
// entries, finds the manager's texture of the same name and hands it the entry.

#include <egg/gfxe.h>
#include <egg/prim.h>

#include <cstring>

namespace EGG {

void LightTextureManager::SetBinaryInner(const Bin& rBinary) {
    switch (rBinary.version) {
    case 0: {
        int j;
        u8* pEntry = (u8*)&rBinary + 0x20;
        for (int i = 0; i < rBinary.data.num; i++) {
            for (j = 0; j < mTexNum; j++) {
                if (std::strcmp((const char*)(pEntry + 0x14),
                                mppLightTextures[j]->getName()) == 0) {
                    mppLightTextures[j]->SetBinary(pEntry);
                    break;
                }
            }
            pEntry += ((IBinary<LightTexture>::Bin*)pEntry)->size;
        }
        break;
    }
    }
}

} // namespace EGG
