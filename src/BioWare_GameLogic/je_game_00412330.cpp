// Function: je_game_00412330
// Address:  0x00412330 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:13:11.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412330
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraQuaternion::GetYAxis is a 3D math helper in BioWare_GameLogic.cpp (invoked by multiple gameplay and rendering orientation routines) that extracts the rotated local Y basis vector (second column of the 3x3 rotation matrix) from a unit quaternion stored in (w, x, y, z) component order.
 * 
 * Parameters & Layout:
 * - this (ECX): const CAuroraQuaternion* (__thiscall, callee-cleaned 4 bytes for the hidden return-value pointer).
 *   - +0x00: float w (scalar part)
 *   - +0x04: float x
 *   - +0x08: float y
 *   - +0x0C: float z
 * - Hidden sret pointer ([esp+0x4], returned in EAX): CAuroraVector3* receiving { x, y, z } at offsets +0x00, +0x04, +0x08.
 * 
 * Algorithm & Side Effects:
 * Computes the image of (0, 1, 0) under the quaternion rotation:
 * - out.x = 2.0f * (x * y - w * z)
 * - out.y = 1.0f - 2.0f * (x * x + z * z)
 * - out.z = 2.0f * (y * z + x * w)
 * No member state is modified; assumes the quaternion is normalized.
 * 
 * Compiler Codegen Notes:
 * Returning CAuroraVector3(fx, fy, fz) by value causes MSVC 7.1 (/O2) to evaluate the three constructor arguments right-to-left (z, then y, then x) onto the x87 FPU stack, optimize every 2.0f * expr into fadd st(0), st, compute x*x + z*z via duplicated FPU stack slots followed by fsubr 1.0f, and then pop the three results in order directly into [eax], [eax+0x4], and [eax+0x8] via fstp.
 */

#include "je_common.h"

struct CAuroraVector3 {
    float x, y, z;
    CAuroraVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CAuroraQuaternion {
public:
    float w, x, y, z;

    CAuroraVector3 GetYAxis() const;
};

CAuroraVector3 CAuroraQuaternion::GetYAxis() const {
    return CAuroraVector3(
        2.0f * (x * y - w * z),
        1.0f - 2.0f * (x * x + z * z),
        2.0f * (y * z + x * w));
}
