// Function: je_game_00412380
// Address:  0x00412380 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:13:13.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412380
/*
 * Notes:
 * CQuaternion::GetZAxis extracts the rotated local Z-axis (the third column of the equivalent 3x3 rotation matrix, i.e. the image of (0, 0, 1)) from a BioWare Aurora/Odyssey quaternion in BioWare_GameLogic.cpp. It is called across both gameplay and rendering subsystems to obtain an entity or camera orientation axis from its quaternion state.
 * 
 * Calling convention and layout: __thiscall member function taking `this` in ECX (const CQuaternion* with scalar-first layout: float w at +0x00, x at +0x04, y at +0x08, z at +0x0C). Because Vector3 (12 bytes: float x, y, z at +0x00, +0x04, +0x08) exceeds 8 bytes, MSVC passes a hidden destination pointer at [esp+0x4], populates it in place, returns that pointer in EAX, and cleans the stack with `ret 0x4`.
 * 
 * Algorithm and invariants: Computes Vector3(2*(w*y + z*x), 2*(z*y - w*x), 1.0f - 2*(x*x + y*y)). The method is pure/const with no side effects beyond writing the 12-byte return buffer. Callers are expected to supply a unit-length quaternion; non-unit quaternions scale the resulting axis by |q|^2 without internal normalization.
 * 
 * Codegen details: Under MSVC 7.1 /O2, the inlined Vector3 constructor evaluates its arguments right-to-left (z, then y, then x), keeping all three results live on the x87 FPU stack without local stack spills. Each multiplication by 2.0f is lowered to `fadd st(0), st`, `1.0f - ...` uses `fsubr` against a 1.0f float constant, and the final three `fstp` instructions store x, y, z directly into [eax], [eax+4], and [eax+8].
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3(float vx, float vy, float vz)
        : x(vx), y(vy), z(vz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    Vector3 GetZAxis() const;
};

Vector3 CQuaternion::GetZAxis() const {
    return Vector3(
        2.0f * (w * y + z * x),
        2.0f * (z * y - w * x),
        1.0f - 2.0f * (x * x + y * y)
    );
}
