// Function: je_crt_0045bf50
// Address:  0x0045bf50 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:00:14.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf50
/*
 * Notes:
 * CNullTransformSource::GetOriginOffset (0x0045bf50, 17 B) is a default/stub virtual or member accessor that returns a zero-initialized 3D Vector3 (0.0f, 0.0f, 0.0f) by value via hidden sret pointer.
 * 
 * Parameters & Calling Convention:
 * - this (ecx): CNullTransformSource instance (unused; ecx is immediately cleared via xor ecx, ecx to supply the zero constant).
 * - Hidden sret pointer ([esp+0x04]): caller-allocated 12-byte Vector3 output buffer; returned in eax with callee stack cleanup (ret 0x4).
 * 
 * Behavior & Invariants:
 * 1. Writes 0x00000000 (IEEE-754 +0.0f) to x (+0x00), y (+0x04), and z (+0x08) of the returned Vector3.
 * 2. Returns the sret pointer in eax per MSVC x86 UDT return-value ABI.
 * 3. No side effects on this or global state; safe to call on default/unattached transform providers.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 optimizes storing three 0.0f float literals into integer xor ecx,ecx followed by three 32-bit stores, avoiding x87 FPU instructions entirely.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CNullTransformSource {
    Vector3 GetOriginOffset();
};

Vector3 CNullTransformSource::GetOriginOffset() {
    return Vector3(0.0f, 0.0f, 0.0f);
}
