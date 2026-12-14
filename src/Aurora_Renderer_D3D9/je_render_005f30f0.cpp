// Function: je_render_005f30f0
// Address:  0x005f30f0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:40:50.660Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f30f0
/*
 * Notes:
 * CAuroraRenderNodeBounds::CAuroraRenderNodeBounds (54 bytes, __thiscall, 0 stack parameters, returns `this` in EAX, local stack frame 0xC) is the default constructor for a 24-byte (0x18) spatial bounds/vertex record in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CAuroraRenderNodeBounds*`, preserved and returned in EAX per C++ constructor ABI.
 * - `+0x00 .. +0x0B` (`m_vOrigin`): `CVector3` member with a user-defined default constructor zero-initializing `(x, y, z)`.
 * - `+0x0C .. +0x17` (`m_fExtentX`, `m_fExtentY`, `m_fExtentZ`): three consecutive 32-bit `float` fields zero-initialized in the constructor body.
 * 
 * Algorithm and side effects:
 * 1. Implicitly invokes `CVector3::CVector3()` on `m_vOrigin`, zeroing `[this+0x00 .. +0x08]`.
 * 2. In the constructor body, constructs a temporary `CVector3(0.0f, 0.0f, 0.0f)` on the 12-byte stack frame (`[esp+0x4 .. +0xC]`) and assigns it to `m_vOrigin`.
 * 3. Zero-initializes `m_fExtentX`, `m_fExtentY`, and `m_fExtentZ` at `[this+0x0C .. +0x14]`.
 * 
 * Edge cases and codegen notes:
 * - No external calls, branches, or heap allocations; assumes `this` is non-null.
 * - Under MSVC 7.1 `/O2`, the redundant assignment `m_vOrigin = CVector3(0.0f, 0.0f, 0.0f)` after `m_vOrigin`'s default constructor is not dead-store eliminated: the compiler allocates a 12-byte stack temporary (`sub esp, 0xC`), emits the first zero-init via ECX, re-stores zero to `m_vOrigin` via `edx = eax` and `esi = ecx`, writes the dead temporary slots `[esp+0x4 .. +0xC]`, and finally zeroes `[eax+0xC .. +0x14]`.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CAuroraRenderNodeBounds {
public:
    CVector3 m_vOrigin;
    float m_fExtentX;
    float m_fExtentY;
    float m_fExtentZ;

    CAuroraRenderNodeBounds();
};

CAuroraRenderNodeBounds::CAuroraRenderNodeBounds() {
    m_vOrigin = CVector3(0.0f, 0.0f, 0.0f);
    m_fExtentX = 0.0f;
    m_fExtentY = 0.0f;
    m_fExtentZ = 0.0f;
}
