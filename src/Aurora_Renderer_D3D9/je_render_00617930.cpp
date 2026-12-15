// Function: je_render_00617930
// Address:  0x00617930 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:38:42.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617930
/*
 * Notes:
 * AurSetLightParameters (0x00617930, 75 bytes, Aurora_Renderer_D3D9.cpp) is a leaf setter in the Aurora D3D9 renderer subsystem that populates a render light/node descriptor with a 3D vector and two scalar/flag parameter pairs. It is called from animation/scene update code (caller at 0x004fe7f0).
 * 
 * Parameters and ABI:
 * - __cdecl free function (plain ret, caller cleans 24 bytes of arguments).
 * - pLight ([esp+0x4]): pointer to the target CAuroraRenderLight structure (must be non-null; no null check is performed).
 * - pDirection ([esp+0x8]): pointer to a const Vector3 (three 32-bit floats) to copy into the descriptor.
 * - fIntensity ([esp+0xc]): 32-bit float scalar written to offset 0xb8.
 * - bCastShadow ([esp+0x10]): 8-bit boolean/flag written to offset 0xbc.
 * - fAttenuation ([esp+0x14]): 32-bit float scalar written to offset 0xc0.
 * - bEnabled ([esp+0x18]): 8-bit boolean/flag written to offset 0xc4.
 * 
 * Struct layout and offsets:
 * - +0xac..+0xb7 (Vector3 m_vDirection): x at +0xac, y at +0xb0, z at +0xb4.
 * - +0xb8 (float m_fIntensity), +0xbc (uint8_t m_bCastShadow, 3 bytes alignment padding).
 * - +0xc0 (float m_fAttenuation), +0xc4 (uint8_t m_bEnabled, 3 bytes alignment padding).
 * 
 * Compiler codegen notes:
 * - Assigning m_vDirection.x, .y, and .z individually (rather than aggregate struct assignment *dst = *src) allows MSVC 7.1 (/O2) to emit direct 32-bit integer register moves to [eax+0xac/0xb0/0xb4] without computing an intermediate lea ecx, [eax+0xac] or saving esi.
 * - All register traffic stays in eax/ecx/edx with zero stack frame and zero callee-saved spills, interleaving the trailing loads and stores across edx and cl.
 */

#include "je_common.h"

struct CAuroraRenderLight {
    unsigned char m_pad00[0xac];
    Vector3 m_vDirection;
    float m_fIntensity;
    unsigned char m_bCastShadow;
    unsigned char m_padBD[3];
    float m_fAttenuation;
    unsigned char m_bEnabled;
    unsigned char m_padC5[3];
};

void AurSetLightParameters(
    CAuroraRenderLight* pLight,
    const Vector3* pDirection,
    float fIntensity,
    unsigned char bCastShadow,
    float fAttenuation,
    unsigned char bEnabled)
{
    pLight->m_vDirection.x = pDirection->x;
    pLight->m_vDirection.y = pDirection->y;
    pLight->m_vDirection.z = pDirection->z;
    pLight->m_fIntensity = fIntensity;
    pLight->m_bCastShadow = bCastShadow;
    pLight->m_fAttenuation = fAttenuation;
    pLight->m_bEnabled = bEnabled;
}
