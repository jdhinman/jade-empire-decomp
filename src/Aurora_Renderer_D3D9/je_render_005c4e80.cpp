// Function: je_render_005c4e80
// Address:  0x005c4e80 (678 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:22:35.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4e80
/*
 * Notes:
 * ComputeLocalEulerRotation constructs a combined orientation quaternion from local yaw, pitch, and roll angles (specified in degrees) applied about the orthonormal basis axes of an input base orientation quaternion.
 * 
 * Signature & Parameters (__cdecl, hidden sret):
 * - Return value (GameQuat via hidden sret pointer at [esp+0x54]): resulting rotation quaternion (layout float w, x, y, z at offsets +0x00, +0x04, +0x08, +0x0C).
 * - qBase (GameQuat passed by value at [esp+0x58..0x64]): reference orientation quaternion supplying the local coordinate frame.
 * - fYawDeg (float at [esp+0x68]): yaw angle in degrees applied around qBase's local Y axis.
 * - fPitchDeg (float at [esp+0x6c]): pitch angle in degrees applied around qBase's local X axis.
 * - fRollDeg (float at [esp+0x70]): roll angle in degrees applied around qBase's negated local Z axis (-GetAxisZ).
 * 
 * Algorithm & Edge Cases:
 * 1. Extracts the three orthonormal basis vectors from qBase using standard unit-quaternion-to-rotation-matrix column formulas: vNegZ = -qBase.GetAxisZ(), vAxisX = qBase.GetAxisX(), and vAxisY = qBase.GetAxisY(). Common products (x*x, y*y, z*z, x*y, x*z, y*z, w*x, w*y, w*z) are CSE-shared across the three basis vectors.
 * 2. Converts each degree angle to radians using kDegToRad = pi / 180.0f (0x3c8efa35 = 0.01745329238f) and builds three axis-angle quaternions via GameQuat::GameQuat(GameVec3 vAxis, float fRadians).
 * 3. Composes the rotations in intrinsic order: (GameQuat(vAxisY, fYaw) * GameQuat(vAxisX, fPitch)) * GameQuat(vNegZ, fRoll).
 * 4. Pure branchless computation (0 branches); caller is expected to pass a normalized qBase quaternion.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x50-byte stack frame with esi saved.
 * - Evaluating the chained product in a single return expression with member __forceinline GameQuat::operator*(const GameQuat&) causes MSVC to evaluate the right-hand pitch quaternion first (saved in esi), then the yaw quaternion (in eax), reuse qBase's argument slots for the intermediate product, and evaluate the final quaternion constructor arguments right-to-left (z, y, x, w) directly into the hidden sret buffer across all 210 instructions (678 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3 operator-() const {
        return GameVec3(-x, -y, -z);
    }
};

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {}
    GameQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    GameQuat(GameVec3 vAxis, float fRadians);

    GameVec3 GetAxisX() const {
        return GameVec3(
            1.0f - (y * y + z * z) * 2.0f,
            (x * y + w * z) * 2.0f,
            (x * z - w * y) * 2.0f
        );
    }

    GameVec3 GetAxisY() const {
        return GameVec3(
            (x * y - w * z) * 2.0f,
            1.0f - (x * x + z * z) * 2.0f,
            (y * z + w * x) * 2.0f
        );
    }

    GameVec3 GetAxisZ() const {
        return GameVec3(
            (x * z + w * y) * 2.0f,
            (y * z - w * x) * 2.0f,
            1.0f - (x * x + y * y) * 2.0f
        );
    }

    __forceinline GameQuat operator*(const GameQuat& b) const {
        return GameQuat(
            w * b.w - x * b.x - y * b.y - z * b.z,
            x * b.w + w * b.x + y * b.z - z * b.y,
            w * b.y - x * b.z + y * b.w + z * b.x,
            w * b.z + x * b.y - y * b.x + z * b.w
        );
    }
};

static const float kDegToRad = 0.01745329238f;

GameQuat __cdecl ComputeLocalEulerRotation(GameQuat qBase, float fYawDeg, float fPitchDeg, float fRollDeg) {
    GameVec3 vNegZ = -qBase.GetAxisZ();
    GameVec3 vAxisX = qBase.GetAxisX();
    GameVec3 vAxisY = qBase.GetAxisY();

    return (GameQuat(vAxisY, fYawDeg * kDegToRad) * GameQuat(vAxisX, fPitchDeg * kDegToRad)) * GameQuat(vNegZ, fRollDeg * kDegToRad);
}
