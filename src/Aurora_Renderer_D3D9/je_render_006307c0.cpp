// Function: je_render_006307c0
// Address:  0x006307c0 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:18:40.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006307c0
/*
 * Notes:
 * Maps a particle emitter render-mode name string from model/MDL metadata into its numeric engine render-mode enumeration value.
 * 
 * Subsystem & Role:
 * Part of the Aurora particle/VFX emitter loader (`ParseParticleEmitterRenderMode`). Translates ASCII mode strings authored in particle emitter definitions into the integer enum consumed by the particle renderer.
 * 
 * Parameters & Return Values:
 * - `szRenderMode` (`const char*`): NUL-terminated render mode name string.
 * - Return value (`int`):
 *   - `0`: `"Normal"`
 *   - `1`: `"Billboard_to_Local_Z"`
 *   - `2`: `"Billboard_to_World_Z"`
 *   - `3`: `"Linked"`
 *   - `4`: `"Aligned_to_World_Z"`
 *   - `5`: `"Aligned_to_Particle_Dir"`
 *   - `6`: `"Motion_Blur"`
 *   - `7`: unrecognized / default fallback mode.
 * 
 * Algorithm & Side Effects:
 * Sequentially compares `szRenderMode` against the seven known string literals using case-sensitive `strcmp` (note `"Billboard_to_World_Z"` is tested before `"Billboard_to_Local_Z"`), returning the corresponding enum ID on the first match or `7` if none match. Pure read-only lookup with no side effects.
 * 
 * Edge Cases & Invariants:
 * - Assumes `szRenderMode` is a valid non-NULL C string; passing NULL would fault inside `repz cmpsb`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/Oi` expands every fixed-length `strcmp` against a string literal into inline `mov edi, imm32; mov esi, eax; mov ecx, len; xor edx, edx; repz cmpsb`, and optimizes the final `"Motion_Blur"` check into branchless `setne al; add eax, 6`.
 */

#include <string.h>

int ParseParticleEmitterRenderMode(const char* szRenderMode) {
    if (strcmp(szRenderMode, "Normal") == 0) {
        return 0;
    }
    if (strcmp(szRenderMode, "Billboard_to_World_Z") == 0) {
        return 2;
    }
    if (strcmp(szRenderMode, "Billboard_to_Local_Z") == 0) {
        return 1;
    }
    if (strcmp(szRenderMode, "Linked") == 0) {
        return 3;
    }
    if (strcmp(szRenderMode, "Aligned_to_World_Z") == 0) {
        return 4;
    }
    if (strcmp(szRenderMode, "Aligned_to_Particle_Dir") == 0) {
        return 5;
    }
    if (strcmp(szRenderMode, "Motion_Blur") == 0) {
        return 6;
    }
    return 7;
}
