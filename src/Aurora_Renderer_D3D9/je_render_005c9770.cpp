// Function: je_render_005c9770
// Address:  0x005c9770 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:51:43.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9770
/*
 * Notes:
 * SetSceneLightParameters (VA 0x005c9770, 76 bytes, Aurora_Renderer_D3D9.cpp) initializes or snaps a pair of global 3D vector lighting/color states and a pair of global scalar float parameters in the Aurora D3D9 renderer.
 * 
 * Parameters (__cdecl, plain ret):
 * - pDirection (stack +0x4): pointer to a const Vector3 (three 32-bit floats at +0x00, +0x04, +0x08) specifying the scene light vector or RGB color.
 * - fIntensity (stack +0x8): 32-bit IEEE float scalar parameter (e.g., intensity, fog/fade parameter, or blend weight) written to both current and previous/target global slots.
 * 
 * Global State Modified:
 * - 0x0075EC34..0x0075EC3C (g_vLightDirectionCurrent): receives a 12-byte copy of *pDirection (initialized to 1.0f, 1.0f, 1.0f in the binary).
 * - 0x0075EC40..0x0075EC48 (g_vLightDirectionPrevious): receives an identical 12-byte copy of *pDirection (also initialized to 1.0f, 1.0f, 1.0f), snapping any interpolation/transition state.
 * - 0x0076F874 (g_fLightIntensityCurrent): receives fIntensity.
 * - 0x0076F878 (g_fLightIntensityPrevious): receives fIntensity.
 * 
 * Edge Cases & Invariants:
 * No null check is performed on pDirection; callers must supply a valid Vector3 pointer. Both current and previous slots are overwritten atomically in sequence without branching or FPU exceptions.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Oy) copies both Vector3 structures and both scalar floats purely through integer GPRs (EAX/ECX/EDX) without touching the x87 FPU stack. Critically, declaring the second parameter and its destination globals as float (rather than uint32_t) causes MSVC to emit the exact mov ecx, eax copy at L14 followed by mov ds:<addr>, eax and mov DWORD PTR ds:<addr>, ecx, matching all 19 instructions with zero stack delta.
 */

#include "je_common.h"

extern Vector3 g_vLightDirectionCurrent;
extern Vector3 g_vLightDirectionPrevious;
extern float g_fLightIntensityCurrent;
extern float g_fLightIntensityPrevious;

void SetSceneLightParameters(const Vector3* pDirection, float fIntensity) {
    g_vLightDirectionCurrent = *pDirection;
    g_vLightDirectionPrevious = *pDirection;
    g_fLightIntensityCurrent = fIntensity;
    g_fLightIntensityPrevious = fIntensity;
}
