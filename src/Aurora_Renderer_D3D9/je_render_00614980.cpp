// Function: je_render_00614980
// Address:  0x00614980 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:22.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614980
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl sphere-vs-plane-list culling/visibility helper (VA 0x00614980, 89 bytes). Purpose: iterates over an array of 16-byte plane structs and calls je_render_005c04f0(&sphere->m_vCenter, r, &planes->m_pData[i]), returning 1 immediately if any signed distance test is strictly greater than 0.0f, or 0 otherwise. Struct offsets: arg0 (BoundingSphere*, cached in ebp from [esp+0x14]) has float m_fRadius at +0x08 and Vector3 m_vCenter at +0x2c; arg1 (PlaneList*, cached in edi from [esp+0x18]) has Plane* m_pData (16-byte stride 0x10) at +0x00 and signed int32_t m_nCount at +0x04. ABI and codegen rationale: __cdecl cleans 3 stack args via add esp, 0xc; returning int32_t rather than bool emits xor eax, eax and mov eax, 0x1; declaring a loop-local float r = sphere->m_fRadius with C++ linkage on je_render_005c04f0 reproduces the dead-slot spill mov DWORD PTR [esp+0x1c], eax and exact register assignment; > 0.0f compiles to fcomp 0.0f, fnstsw ax, test ah, 0x41, je. Edge cases: when planes->m_nCount <= 0 (signed jle), the loop is skipped and 0 is returned without dereferencing arg0 or m_pData; NaN or <= 0.0f outcomes continue iterating; non-null sphere, planes, and m_pData (when count > 0) are assumed.
 */

#include "je_common.h"

struct Plane {
    float a, b, c, d;
};

struct PlaneList {
    Plane* m_pData;
    int32_t m_nCount;
};

struct BoundingSphere {
    uint32_t m_u00;
    uint32_t m_u04;
    float m_fRadius;
    uint32_t m_u0C[8];
    Vector3 m_vCenter;
};

float __cdecl je_render_005c04f0(const Vector3* center, float radius, const Plane* plane);

int32_t __cdecl sub_00614980(BoundingSphere* sphere, PlaneList* planes) {
    for (int32_t i = 0; i < planes->m_nCount; ++i) {
        float r = sphere->m_fRadius;
        if (je_render_005c04f0(&sphere->m_vCenter, r, &planes->m_pData[i]) > 0.0f) {
            return 1;
        }
    }
    return 0;
}
