// Function: je_render_005c13b0
// Address:  0x005c13b0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:40:04.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c13b0
/*
 * Notes:
 * ComputeQuaternionPitchDegrees computes the elevation (pitch) angle in degrees of a unit quaternion's rotated Y-axis vector. It accepts a const CQuaternion& (layout: float w, x, y, z at offsets +0x00..+0x0c) and returns a float in st(0).
 * 
 * The function maintains a function-local static CVector vAxis whose one-time zero-initialization is guarded by an MSVC thread-unsafe local static guard bitmask. On every call, it constructs a temporary CVector representing the quaternion-rotated +Y basis vector:
 * - x = 2 * (q.y * q.x - q.z * q.w)
 * - y = 1 - 2 * (q.z * q.z + q.x * q.x)
 * - z = 2 * (q.y * q.z + q.w * q.x)
 * and assigns that temporary into vAxis. It then computes atan2(vAxis.z, sqrt(vAxis.x * vAxis.x + vAxis.y * vAxis.y)) * 57.29578f (180 / pi), returning the resulting pitch angle in degrees. Because MSVC 7.1 with /Oi lowers sqrt and atan2 to inline x87 fsqrt and fpatan instructions and evaluates the sum right-to-left, writing vAxis.x * vAxis.x + vAxis.y * vAxis.y reproduces the exact fmul/faddp load ordering and global-address alias mapping with zero function calls.
 */

#include <math.h>

struct CVector {
    float x, y, z;

    CVector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }

    CVector(float fx, float fy, float fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};

struct CQuaternion {
    float w, x, y, z;
};

float ComputeQuaternionPitchDegrees(const CQuaternion& q) {
    static CVector vAxis;
    vAxis = CVector(
        (q.y * q.x - q.z * q.w) * 2.0f,
        1.0f - (q.z * q.z + q.x * q.x) * 2.0f,
        (q.y * q.z + q.w * q.x) * 2.0f
    );
    return (float)atan2(vAxis.z, sqrt(vAxis.x * vAxis.x + vAxis.y * vAxis.y)) * 57.29578f;
}
