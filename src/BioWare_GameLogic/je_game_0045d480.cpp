// Function: je_game_0045d480
// Address:  0x0045d480 (448 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:59:09.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045d480
/*
 * Notes:
 * Turns a heading towards a target heading in the horizontal plane by at most fMaxAngleDeg degrees. If the absolute signed angle between the two headings is within the limit, the target heading is returned unchanged and is not normalised. Otherwise the sign of the 2D cross product (from.x * to.y - from.y * to.x) picks the turn direction, the start heading is rotated about the global up axis by the limit converted to radians, and the result is normalised. The rotation is the expanded form of the quaternion sandwich product, with an early return of the input when w is 1 or -1 (no rotation). The z component only changes if the up axis is not exactly vertical. Raising the limit passed by the caller makes the turn faster. Class, function and member names here are descriptive guesses.
 */

#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion(Vector3 vAxis, float fRadians);
};

__forceinline Vector3 RotateVector(const Quaternion& q, const Vector3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float yx = q.y * q.x;
    float zx = q.z * q.x;
    float wx = q.w * q.x;
    float zy = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;
    return Vector3(2.0f * ((yx - wz) * v.y + (wy + zx) * v.z - (yy + zz) * v.x) + v.x,
        2.0f * ((zy - wx) * v.z - (zz + xx) * v.y + (wz + yx) * v.x) + v.y,
        2.0f * ((zy + wx) * v.y - (yy + xx) * v.z + (zx - wy) * v.x) + v.z);
}

extern Vector3 g_vUpAxis;
extern float __stdcall ComputeSignedAngleDeg2D(const Vector3& vFrom, const Vector3& vTo);

class CSteeringMath {
public:
    Vector3 RotateHeadingToward2D(const Vector3& vFrom, const Vector3& vTo, float fMaxAngleDeg);
};

Vector3 CSteeringMath::RotateHeadingToward2D(const Vector3& vFrom, const Vector3& vTo, float fMaxAngleDeg) {
    Vector3 vResult(0.0f, 0.0f, 0.0f);
    float fAngle = (float)fabs(ComputeSignedAngleDeg2D(vFrom, vTo));
    if (fAngle <= fMaxAngleDeg) {
        vResult = vTo;
    } else {
        if (vTo.y * vFrom.x - vFrom.y * vTo.x < 0.0f) {
            fMaxAngleDeg = -fMaxAngleDeg;
        }
        vResult = RotateVector(Quaternion(g_vUpAxis, fMaxAngleDeg * 0.017453292f), vFrom);
        vResult.Normalize();
    }
    return vResult;
}
