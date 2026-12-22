#include <types.h>

// Declarations of functions defined in other units
extern "C" f32 fn_802A3CF4(f32 value, f32 scale);
extern "C" void fn_802A7A64(void* pObj, void* p1, void* p2, void* p3, f32 f1,
                            f32 f2, f32 f3, f32 f4, f32 f5);

/**
 * @brief Clamps a value, scales it and forwards it
 *
 * @param value Value
 * @param p1 Argument
 * @param p2 Argument
 * @param p3 Argument
 * @param p4 Argument
 * @param p5 Argument
 */
extern "C" void fn_802AFC5C(f32 value, void* p1, void* p2, void* p3, void* p4,
                            void* p5) {
    (void)p3;

    fn_802A7A64(p1, p2, p4, p5,
                fn_802A3CF4(0.64f, value > 1.0f ? 1.0f : value),
                0.01f, 1.28f, 43.0f, 0.0f);
}
