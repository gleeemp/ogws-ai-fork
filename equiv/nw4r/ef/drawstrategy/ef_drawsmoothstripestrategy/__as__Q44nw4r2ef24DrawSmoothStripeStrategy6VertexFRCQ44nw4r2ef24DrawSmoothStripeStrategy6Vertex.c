// Behaviour-equivalent tier (plan 96): the Vertex copy-assignment the class
// never declares, so retail's is the compiler's memberwise copy over
// mVertex0, mVertex1 and mTexCoord (0x0..0x1C, no tail padding).
#include <nw4r/ef/drawstrategy/ef_drawsmoothstripestrategy.h>

using namespace nw4r;

extern "C" void __as__Q44nw4r2ef24DrawSmoothStripeStrategy6VertexFRCQ44nw4r2ef24DrawSmoothStripeStrategy6Vertex(
    ef::DrawSmoothStripeStrategy::Vertex* self,
    const ef::DrawSmoothStripeStrategy::Vertex& rOther) {
    *self = rOther;
}
