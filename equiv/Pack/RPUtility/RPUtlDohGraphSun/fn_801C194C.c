// Behaviour-equivalent tier: scales the world matrix of one sun node when the graph lists it.
#include <Pack/types_pack.h>
#include <nw4r/math.h>

extern "C" {
// The resource slot the matrix is fetched from.
extern char lbl_803837E8[];
}

namespace {

// Any graph node the sun can be scaled through (0x44 bytes of opaque state here).
class RPUtlDohGraphSunNode {
public:
    u8 unk00[0x44]; // at 0x00

    virtual nw4r::math::MTX34* v3C(u32 index); // at 0x44
    virtual void v40();                        // at 0x48
    virtual void v44();                        // at 0x4C
    virtual void v48();                        // at 0x50
    virtual void v4C();                        // at 0x54
    virtual u32 v50(void* pData);              // at 0x58
};

// One entry of a sun graph (0x38 bytes).
struct RPUtlDohGraphSunEntry {
    u8 unk00[0x4];                   // at 0x00
    RPUtlDohGraphSunNode* pNode;     // at 0x04
    u8 unk08[0x38 - 0x08];           // at 0x08
};

// A sun set-up graph: a count byte and its entries.
struct RPUtlDohGraphSun {
    u8 unk00[0x4];                        // at 0x00
    u8 count;                             // at 0x04
    u8 unk05[0x8 - 0x5];                  // at 0x05
    RPUtlDohGraphSunEntry* entries;       // at 0x08
    u8 unk0C[0x50 - 0x0C];                // at 0x0C
    f32 scale;                            // at 0x50
};

} // namespace

/**
 * @brief Scales the world matrix of the specified node, if the graph lists it
 *
 * @param pGraph Sun graph
 * @param pNode Node to scale
 */
extern "C" void fn_801C194C(RPUtlDohGraphSun* pGraph, RPUtlDohGraphSunNode* pNode) {
    for (int i = 0; i < pGraph->count; i++) {
        RPUtlDohGraphSunEntry* pEntry = &pGraph->entries[i];

        if (pEntry->pNode == pNode) {
            nw4r::math::MTX34* pMtx = pNode->v3C(pNode->v50(lbl_803837E8));
            f32 scale = pGraph->scale;

            pMtx->_00 *= scale;
            pMtx->_10 *= scale;
            pMtx->_20 *= scale;
            pMtx->_01 *= scale;
            pMtx->_11 *= scale;
            pMtx->_21 *= scale;
            pMtx->_02 *= scale;
            pMtx->_12 *= scale;
            pMtx->_22 *= scale;
        }
    }
}
