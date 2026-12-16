// Function: je_render_005c3010
// Address:  0x005c3010 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:21.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3010
/*
 * Notes:
 * Subsystem & Role: Aurora Math / Quaternion Construction (`Quaternion::Quaternion(Vector, float)`, VA 0x005c3010, 148 bytes). Axis-angle constructor for BioWare's 16-byte unit quaternion (`{w, x, y, z}`), widely called by camera, animation, and gameplay subsystems (`0x00415bf0`, `0x0041a9c0`, `0x00421ad0`, `0x00452a30`, `0x0045c720`, `0x0045d480`). Builds `q = (cos(a/2), normalize(axis) * sin(a/2))`.
 * 
 * ABI & Register Mapping: `__thiscall` (`this` = `Quaternion*` in `ecx`, preserved in `edx` and returned in `eax` as required by C++ constructor ABI; 16 bytes of stack arguments: 12-byte `Vector vAxis` by value at `[esp+0x10..0x18]` plus `float fAngle` at `[esp+0x1c]`; callee-cleaned `ret 0x10`; 0xc-byte local stack frame for the `VectorNormalize` return temporary; x87 FPU arithmetic).
 * 
 * Struct Layouts & Callees: `Vector` is 12 bytes (`+0x00 float x`, `+0x04 float y`, `+0x08 float z`); `Quaternion` is 16 bytes (`+0x00 float w`, `+0x04 float x`, `+0x08 float y`, `+0x0c float z`). Calls same-TU `__cdecl` `VectorNormalize` (`0x005c0b50`) taking sret output buffer and `&vAxis` (`add esp, 0x8`).
 * 
 * Behavior & Edge Cases: Fast-paths `fAngle == 0.0f` via `fucompp; fnstsw ax; test ah, 0x44; jp` to store identity `(w=1.0f, x=0.0f, y=0.0f, z=0.0f)` directly using `xor eax, eax` without normalizing the axis (so a zero axis with zero angle safely yields identity). For non-zero angles (or NaN, which falls through parity), normalizes `vAxis`, halves `fAngle` (`* 0.5f`), evaluates `fcos` and `fsin` on the duplicated half-angle, scales `vAxis` in place via `operator*=`, and stores `w, x, y, z`.
 * 
 * MSVC .NET 2003 Codegen Rationale: Defining `__declspec(noinline) VectorNormalize` in the same TU reproduces MSVC 7.1's intra-TU register-preservation analysis keeping `this` alive in `edx` across the `__cdecl` call without spilling. Using in-place `vAxis *= (float)sin(fHalfAngle)` (instead of `operator*(float, const Vector&)`) is the exact idiom that makes `c2.dll` emit `fld st(1); fmul DWORD PTR [esp+0x14]` for `y` and materialize `vAxis.z` at `[esp+0x18]` before copying it into `[edx+0xc]` (`fstp [esp+0x18]; mov ecx, [esp+0x18]; mov [edx+0xc], ecx`), achieving a 100% 48/48 match.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vector& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
};

__declspec(noinline) Vector VectorNormalize(const Vector* pVec) {
    float fLen = (float)sqrt(pVec->x * pVec->x + pVec->y * pVec->y + pVec->z * pVec->z);
    if (fLen < 1e-6) {
        return Vector(1.0f, 0.0f, 0.0f);
    }
    float fInv = 1.0f / fLen;
    return Vector(pVec->x * fInv, pVec->y * fInv, pVec->z * fInv);
}

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion(Vector vAxis, float fAngle);
};

Quaternion::Quaternion(Vector vAxis, float fAngle) {
    if (fAngle == 0.0f) {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
        return;
    }

    vAxis = VectorNormalize(&vAxis);
    float fHalfAngle = fAngle * 0.5f;
    w = (float)cos(fHalfAngle);
    vAxis *= (float)sin(fHalfAngle);
    x = vAxis.x;
    y = vAxis.y;
    z = vAxis.z;
}
