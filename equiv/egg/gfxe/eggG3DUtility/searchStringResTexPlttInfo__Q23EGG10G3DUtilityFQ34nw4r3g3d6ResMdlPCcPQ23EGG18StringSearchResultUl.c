#include <egg/gfxe.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

#include <cstring>

namespace EGG {

// TODO(fork): body taken verbatim from src/egg/gfxe/eggG3DUtility.cpp (not yet byte-matched); the
// equivalent-tier harness compares it against retail over 100 trials.

u16 G3DUtility::searchStringResTexPlttInfo(const nw4r::g3d::ResMdl mdl,
                                           const char* pName,
                                           StringSearchResult* pResultSet,
                                           u32 resultNum) {
    u16 found = 0;

    for (u32 id_info = 0;
         id_info < mdl.GetResTexPlttInfoOffsetFromTexNameNumEntries();
         id_info++) {

        nw4r::g3d::ResTexPlttInfoOffset offset =
            mdl.GetResTexPlttInfoOffsetFromTexName(id_info);

        for (u16 id_ofs = 0; id_ofs < offset.GetNumOffset(); id_ofs++) {
            const nw4r::g3d::ResTexPlttInfo info =
                offset.GetResTexPlttInfo(id_ofs);

            if (pName != NULL &&
                std::strstr(info.GetTexName(), pName) == NULL) {

                continue;
            }

            if (found < resultNum) {
                pResultSet[found].id = id_info;
                pResultSet[found].pName = info.GetTexName();
            }

            found++;
        }
    }

    return found;
}

} // namespace EGG
