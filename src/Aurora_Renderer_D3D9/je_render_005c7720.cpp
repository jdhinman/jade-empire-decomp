// Function: je_render_005c7720
// Address:  0x005c7720 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:33.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7720
/*
 * Notes:
 * Quat::GetRotationAxis (0x005c7720, 157 bytes) extracts the unit rotation axis Vector3 from a (w, x, y, z) quaternion, returning the default X-axis (1, 0, 0) when the rotation angle is near zero.
 * 
 * Parameters & Key Fields:
 * - this (Quat*): Quaternion stored in (w, x, y, z) order at offsets +0x00, +0x04, +0x08, +0x0c.
 * - Hidden return pointer ([esp+0x10]): Output Vector3 returned by value (eax = pOut, ret 4).
 * 
 * Algorithm & Side Effects:
 * 1. Computes the vector-part length fLen = sqrt(x*x + y*y + z*z) using x87 fsqrt.
 * 2. Computes the full rotation angle fAngle = 2.0f * atan2(fLen, w) via fpatan and fadd st(0), st.
 * 3. Computes fAbsAngle = (fAngle < 0.0f) ? -fAngle : fAngle and compares against a small double epsilon (0x00709508).
 * 4. If below epsilon, stores (1.0f, 0.0f, 0.0f) into the return Vector3 and returns.
 * 5. Otherwise computes fInvSin = 1.0 / sin(fAngle * 0.5) via fmul/fsin/fdivr and scales (x, y, z) by fInvSin into the return Vector3.
 * 
 * Compiler & Codegen Notes:
 * - Reserves 0xc stack bytes (spilling y into [esp+0x4]) and uses x87 intrinsic fsqrt, fpatan, and fsin with zero external function calls.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x, y, z;
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Quat {
    float w, x, y, z;

    float GetAngle() const {
        return (float)(atan2(sqrt(x * x + y * y + z * z), w) * 2.0);
    }

    Vec3 GetRotationAxis() const;
};

Vec3 Quat::GetRotationAxis() const {
    Vec3 vAxis(x, y, z);
    float fAngle = GetAngle();
    float fAbsAngle = (fAngle < 0.0f) ? -fAngle : fAngle;

    if (fAbsAngle < 1e-6) {
        return Vec3(1.0f, 0.0f, 0.0f);
    }

    float fInvSin = (float)(1.0 / sin(fAngle * 0.5));
    return Vec3(vAxis.x * fInvSin, vAxis.y * fInvSin, vAxis.z * fInvSin);
}
