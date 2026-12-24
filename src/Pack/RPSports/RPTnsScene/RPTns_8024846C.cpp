#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <types.h>

#include <nw4r/math.h>

// Declarations of data used by fn_8024846C
extern "C" nw4r::math::MTX33 lbl_804A61B8[10];
extern "C" const f32 lbl_804C2F54;
extern "C" nw4r::math::VEC3 lbl_804A6320[10];

/**
 * @brief Stores one matrix row
 *
 * fabricated: file-local row store the table below is written with.
 */
static inline void SetRow(UnkRow& rRow, f32 x, f32 y, f32 z) {
    UnkRow row;
    row.x = x;
    row.y = y;
    row.z = z;
    rRow = row;
}

extern "C" void fn_8024846C(void) {
    SetRow(((UnkRow*)lbl_804A61B8)[0], lbl_804C2F54, 0.0f, 0.132883f);
    SetRow(((UnkRow*)lbl_804A61B8)[1], -0.004954f, 0.999305f, -0.036947f);
    SetRow(((UnkRow*)lbl_804A61B8)[2], -0.13279f, -0.037278f, -0.990443f);
    SetRow(((UnkRow*)lbl_804A61B8)[3], -0.81585f, 0.0f, -0.578263f);
    SetRow(((UnkRow*)lbl_804A61B8)[4], -0.014128f, 0.999701f, 0.019933f);
    SetRow(((UnkRow*)lbl_804A61B8)[5], 0.578091f, 0.024432f, -0.815607f);
    SetRow(((UnkRow*)lbl_804A61B8)[6], 0.784435f, 0.0f, -0.620212f);
    SetRow(((UnkRow*)lbl_804A61B8)[7], 0.132797f, 0.976808f, 0.16796f);
    SetRow(((UnkRow*)lbl_804A61B8)[8], 0.605828f, -0.214116f, 0.766242f);
    SetRow(((UnkRow*)lbl_804A61B8)[9], -0.859773f, 0.0f, 0.510676f);
    SetRow(((UnkRow*)lbl_804A61B8)[10], 0.051043f, 0.994992f, 0.085936f);
    SetRow(((UnkRow*)lbl_804A61B8)[11], -0.508119f, 0.099952f, -0.855468f);
    SetRow(((UnkRow*)lbl_804A61B8)[12], 0.792867f, 0.0f, -0.609395f);
    SetRow(((UnkRow*)lbl_804A61B8)[13], -0.011699f, 0.999816f, -0.015221f);
    SetRow(((UnkRow*)lbl_804A61B8)[14], 0.609283f, 0.019198f, 0.792721f);
    SetRow(((UnkRow*)lbl_804A61B8)[15], 0.906308f, 0.0f, -0.422618f);
    SetRow(((UnkRow*)lbl_804A61B8)[16], -0.055163f, 0.991445f, -0.118297f);
    SetRow(((UnkRow*)lbl_804A61B8)[17], 0.419003f, 0.130526f, 0.898554f);
    SetRow(((UnkRow*)lbl_804A61B8)[18], 1.0f, 0.0f, 0.0f);
    SetRow(((UnkRow*)lbl_804A61B8)[19], 0.0f, 0.999848f, 0.017452f);
    SetRow(((UnkRow*)lbl_804A61B8)[20], 0.0f, -0.017452f, 0.999848f);
    SetRow(((UnkRow*)lbl_804A61B8)[21], 0.5f, 0.0f, -0.866026f);
    SetRow(((UnkRow*)lbl_804A61B8)[22], -0.030224f, 0.999391f, -0.01745f);
    SetRow(((UnkRow*)lbl_804A61B8)[23], 0.865498f, 0.034899f, 0.499695f);
    SetRow(((UnkRow*)lbl_804A61B8)[24], -0.859773f, 0.0f, 0.510676f);
    SetRow(((UnkRow*)lbl_804A61B8)[25], 0.051043f, 0.994992f, 0.085936f);
    SetRow(((UnkRow*)lbl_804A61B8)[26], -0.508119f, 0.099952f, -0.855468f);
    SetRow(((UnkRow*)lbl_804A61B8)[27], 0.792867f, 0.0f, -0.609395f);
    SetRow(((UnkRow*)lbl_804A61B8)[28], -0.011699f, 0.999816f, -0.015221f);
    SetRow(((UnkRow*)lbl_804A61B8)[29], 0.609283f, 0.019198f, 0.792721f);

    lbl_804A6320[0].x = -109.69576f;
    lbl_804A6320[0].y = 15.162841f;
    lbl_804A6320[0].z = -155.32607f;
    lbl_804A6320[1].x = 62.9697f;
    lbl_804A6320[1].y = 21.137291f;
    lbl_804A6320[1].z = -494.11465f;
    lbl_804A6320[2].x = 126.24172f;
    lbl_804A6320[2].y = 10.936904f;
    lbl_804A6320[2].z = -274.10696f;
    lbl_804A6320[3].x = -75.75381f;
    lbl_804A6320[3].y = 13.497676f;
    lbl_804A6320[3].z = -171.60257f;
    lbl_804A6320[4].x = 154.217f;
    lbl_804A6320[4].y = 43.076584f;
    lbl_804A6320[4].z = 249.26381f;
    lbl_804A6320[5].x = 138.27095f;
    lbl_804A6320[5].y = 49.073643f;
    lbl_804A6320[5].z = 296.52286f;
    lbl_804A6320[6].x = -14.0f;
    lbl_804A6320[6].y = 15.982549f;
    lbl_804A6320[6].z = 340.99985f;
    lbl_804A6320[7].x = 250.86551f;
    lbl_804A6320[7].y = 9.0349f;
    lbl_804A6320[7].z = 50.499687f;
    lbl_804A6320[8].x = -75.75381f;
    lbl_804A6320[8].y = 13.497676f;
    lbl_804A6320[8].z = -171.60257f;
    lbl_804A6320[9].x = 154.217f;
    lbl_804A6320[9].y = 43.076584f;
    lbl_804A6320[9].z = 249.26381f;
}
