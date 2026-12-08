// Function: je_game_00412970
// Address:  0x00412970 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:26:57.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412970
/*
 * Notes:
 * Purpose: rotate a Vector3-like point or direction around the world Z axis by an angle expressed in degrees, then normalize the result. Inputs: out receives the resulting float XYZ vector, src points to the original float XYZ vector, angleDegrees is the rotation angle in degrees. Outputs: out->x/out->y contain the rotated and normalized XY components, out->z contains normalized source Z after scaling; out is returned. Invariants: the source vector is read before output is written, the temporary preserves Z while X/Y are rotated, and Normalize scales the entire vector to unit length, or replaces it with (1,0,0) when its length is below the callee threshold. Rotation uses sin/cos of angleDegrees * 0.01745329f; angles are not pre-reduced. Calling convention: __stdcall with three stack arguments, callee cleans 12 bytes, output pointer returned in EAX; no globals are used. Engine role: this is a small math helper for producing normalized transformed direction vectors, matching original MSVC .NET 2003 code generation exactly.
 */

#include <math.h>

struct Vec3 {
    float x;
    float y;
    float z;

    void Normalize();
};

Vec3* __stdcall RotateZ(Vec3* out, Vec3* src, float angleDegrees)
{
    float radians = angleDegrees * 0.01745329f;
    float cosAngle = cosf(radians);
    float sinAngle = sinf(radians);
    Vec3 tmp;

    tmp.x = cosAngle * src->x - sinAngle * src->y;
    tmp.y = sinAngle * src->x;
    tmp.y += cosAngle * src->y;
    tmp.z = src->z;
    tmp.Normalize();
    *out = tmp;
    return out;
}
