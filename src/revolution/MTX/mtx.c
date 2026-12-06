#include <math.h>
#include <revolution/MTX.h>

void C_MTXLookAt(Mtx m, const Vec* camPos, const Vec* camUp,
                 const Vec* target) {
    Vec vLook;
    Vec vRight;
    Vec vUp;

    vLook.x = camPos->x - target->x;
    vLook.y = camPos->y - target->y;
    vLook.z = camPos->z - target->z;
    PSVECNormalize(&vLook, &vLook);
    PSVECCrossProduct(camUp, &vLook, &vRight);
    PSVECNormalize(&vRight, &vRight);
    PSVECCrossProduct(&vLook, &vRight, &vUp);

    m[0][0] = vRight.x;
    m[0][1] = vRight.y;
    m[0][2] = vRight.z;
    m[0][3] = -((camPos->z * vRight.z) +
                ((camPos->x * vRight.x) + (camPos->y * vRight.y)));

    m[1][0] = vUp.x;
    m[1][1] = vUp.y;
    m[1][2] = vUp.z;
    m[1][3] =
        -((camPos->z * vUp.z) + ((camPos->x * vUp.x) + (camPos->y * vUp.y)));

    m[2][0] = vLook.x;
    m[2][1] = vLook.y;
    m[2][2] = vLook.z;
    m[2][3] = -((camPos->z * vLook.z) +
                ((camPos->x * vLook.x) + (camPos->y * vLook.y)));
}

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS,
                       f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = (scaleS * (2.0f * n * tmp));
    m[0][1] = 0.0f;
    m[0][2] = (scaleS * (tmp * (r + l))) - transS;
    m[0][3] = 0.0f;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = (scaleT * (2.0f * n * tmp));
    m[1][2] = (scaleT * (tmp * (t + b))) - transT;
    m[1][3] = 0.0f;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT,
                           f32 transS, f32 transT) {
    f32 angle;
    f32 cot;

    angle = 0.5f * fovY;
    angle = (M_PI / 180.0f) * angle;
    cot = 1.0f / tanf(angle);

    m[0][0] = (scaleS * (cot / aspect));
    m[0][1] = 0.0f;
    m[0][2] = -transS;
    m[0][3] = 0.0f;

    m[1][0] = 0.0f;
    m[1][1] = (cot * scaleT);
    m[1][2] = -transT;
    m[1][3] = 0.0f;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT,
                     f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = (2.0f * tmp * scaleS);
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = (transS + (scaleS * (tmp * -(r + l))));

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = (2.0f * tmp * scaleT);
    m[1][2] = 0.0f;
    m[1][3] = (transT + (scaleT * (tmp * -(t + b))));

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 1.0f;
}

void PSMTXRotRad(Mtx m, char axis, f32 rad) {
    f32 sinA;
    f32 cosA;

    sinA = sin(rad);
    cosA = cos(rad);

    PSMTXRotTrig(m, sinA, cosA, axis);
}

void __PSMTXRotAxisRadInternal(Mtx m, const Vec* axis, f32 sinT, f32 cosT);

void PSMTXRotAxisRad(Mtx m, const Vec* axis, f32 rad) {
    f32 sinT;
    f32 cosT;

    sinT = sin(rad);
    cosT = cos(rad);

    __PSMTXRotAxisRadInternal(m, axis, sinT, cosT);
}

// TODO(fork): 60.00% m2c draft: body is m2c's, needs a rewrite in the file's own style
void PSMTXScale(f32 (*arg0)[4], f32 farg0, f32 farg1, f32 farg2) {
    arg0[0][0] = farg0;
    arg0[1][1] = farg1;
    arg0[2][2] = farg2;
    arg0[2][3] = 0.0f;
}

// TODO(fork): 82.69% m2c draft: body is m2c's, needs a rewrite in the file's own style
void PSMTXTrans(f32 (*arg0)[4], f32 farg0, f32 farg1, f32 farg2) {
    arg0[0][3] = farg0;
    arg0[1][3] = farg1;
    arg0[1][0] = 0.0f;
    arg0[1][1] = 1.0f;
    arg0[1][2] = 0.0f;
    arg0[2][2] = 1.0f;
    arg0[2][3] = farg2;
    arg0[0][0] = 1.0f;
}
