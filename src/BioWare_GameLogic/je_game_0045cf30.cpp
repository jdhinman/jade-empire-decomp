// Function: je_game_0045cf30
// Address:  0x0045cf30 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:29.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045cf30
/*
 * Notes:
 * Purpose: Performs a single semi-implicit (symplectic) Euler integration step for 3D linear motion in Jade Empire's game/physics logic: velOut = velIn + accel * dt, followed by pos += velOut * dt. Struct layout & parameters: Each vector argument points to a 12-byte 3-float vector (x at +0x0, y at +0x4, z at +0x8). On entry (after sub esp, 0x18), the 6 stack arguments are accel ([esp+0x1c]), velIn ([esp+0x20]), pos ([esp+0x24]), velOut ([esp+0x28]), an unused 4-byte argument ([esp+0x2c], likely from a shared integrator/virtual interface such as damping or mass), and scalar timestep dt ([esp+0x30]). ABI & codegen rationale: Uses __thiscall (ret 0x18 callee cleanup; ecx/this is unused and immediately reused as a scratch pointer for the 12-byte copy). The 0x18-byte local stack frame holds two 12-byte Vec3 temporaries ([esp+0x00..0x08] for operator+ and [esp+0x0c..0x14] for operator*). Defining Vec3::operator* and operator+ with unnamed constructor returns (return Vec3(...)) triggers MSVC .NET 2003 URVO (whereas returning a named local disables RVO and emits 18 extra copy/spill instructions), keeping x*dt and y*dt live in x87 st(1)/st(0) and spilling only z*dt to [esp+0x14]. Value-returned operator+ produces the 3-DWORD integer copy into *velOut, while in-place operator+= emits direct fstp stores to pos->x/y/z. Edge cases & modding: Aliasing velOut == velIn or velOut == accel is safe because the velocity sum is materialized in a temporary before writing *velOut; pos is updated using the post-step velocity *velOut rather than *velIn, preserving symplectic stability and meaning any mod hooking velocity clamping must intervene between the two statements or adjust accel/dt.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
};

class CPhysicsIntegrator {
public:
    void sub_0045cf30(const Vec3* accel, const Vec3* velIn, Vec3* pos, Vec3* velOut, float unused, float dt);
};

void CPhysicsIntegrator::sub_0045cf30(const Vec3* accel, const Vec3* velIn, Vec3* pos, Vec3* velOut, float unused, float dt) {
    *velOut = *velIn + (*accel * dt);
    *pos += (*velOut * dt);
}
