// Function: je_game_00418620
// Address:  0x00418620 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:13:30.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418620
/*
 * Notes:
 * Role & Subsystem:
 * CQuaternion::GetAxisX() const (BioWare_GameLogic.cpp math utilities) extracts the transformed local X-axis basis vector from a unit quaternion orientation, equivalent to rotating (1, 0, 0) by the quaternion (q * i * q^-1) or taking the first column of the equivalent 3x3 rotation matrix. It is called by both gameplay orientation logic and rendering code to obtain a local basis vector without constructing a full rotation matrix.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, hidden CVector3 return-value buffer pointer at [ESP+0x04], callee cleans 4 bytes via ret 0x4 and returns the hidden pointer in EAX).
 * - CQuaternion (16 bytes, scalar-first layout): float w (+0x00), float x (+0x04), float y (+0x08), float z (+0x0C).
 * - CVector3 (12 bytes): float x (+0x00), float y (+0x04), float z (+0x08).
 * 
 * Algorithm, Invariants & Side Effects:
 * Pure const calculation with no side effects, global state writes, or exceptions:
 *   out.x = 1.0f - 2.0f * (y * y + z * z)
 *   out.y = 2.0f * (y * x + w * z)
 *   out.z = 2.0f * (x * z - y * w)
 * Assumes the input quaternion is normalized (w^2 + x^2 + y^2 + z^2 == 1); passing a non-unit quaternion produces an unnormalized axis without clamping or renormalization.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) inlines the 3-argument CVector3(fx, fy, fz) constructor and evaluates its arguments right-to-left (z, then y, then x), keeping all three results live on the x87 FPU stack. Multiplication by 2.0f is strength-reduced to fadd st(0), st. For y*y + z*z, both y and z remain cached on the FPU stack, requiring two fstp st(0) pops after storing out.x (computed with fsubr against 1.0f) before popping out.y and out.z into [eax+0x4] and [eax+0x8].
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CVector3 GetAxisX() const;
};

CVector3 CQuaternion::GetAxisX() const {
    return CVector3(
        1.0f - 2.0f * (y * y + z * z),
        2.0f * (y * x + w * z),
        2.0f * (x * z - y * w)
    );
}
