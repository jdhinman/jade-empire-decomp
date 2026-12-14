// Function: je_render_0063e4d0
// Address:  0x0063e4d0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:56:06.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e4d0
/*
 * Notes:
 * Computes the D3D9 vertex-shader constant register offset for a hardware-skinned bone matrix (`GetBoneConstantRegisterOffset`, `__cdecl` taking one `int` argument). Called by D3D9 mesh/skinning submission routines (`0x005FA4B0`, `0x0062CB90`, `0x0062E120`) to map a bone palette index into its 4x3 matrix register slot (3 `float4` vertex-shader constants per bone).
 * 
 * Parameters and globals:
 * - `int nBoneIndex` (`[esp+0x4]`): zero-based bone palette index.
 * - `g_bExtendedSkinningPalette` (`0x0075F421`, `bool`): selects between the standard 17-bone shader palette (`false`, e.g., VS 1.1 constant budget) and the extended 48-bone shader palette (`true`, VS 2.0+ constant budget).
 * 
 * Algorithm and edge cases:
 * 1. Evaluates the maximum palette size (`48` when `g_bExtendedSkinningPalette` is true, `17` when false) and subtracts `1` to get `nMaxIndex` (`47` or `16`).
 * 2. Clamps `nBoneIndex` to `[0, nMaxIndex]` (`< 0` becomes `0`; `> nMaxIndex` becomes `nMaxIndex`).
 * 3. Returns `nBoneIndex * 3`, corresponding to the 3 constant registers occupied by each 4x3 skinning transform matrix.
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) if-converts `if (g_bExtendedSkinningPalette) return 48; return 17;` into branchless `neg al; sbb eax, eax; and eax, 0x1F; add eax, 0x11` after constant folding, preserving `lea ecx, [eax-1]` rather than folding `0x11 - 1` into `0x10`.
 * - The multiplication by 3 (`lea eax, [eax+eax*2]`) is tail-duplicated into both the `< 0` branch and the fallthrough path.
 */

#include "je_common.h"

extern bool g_bExtendedSkinningPalette;

static inline int GetMaxSkinningBones() {
    if (g_bExtendedSkinningPalette) {
        return 48;
    }
    return 17;
}

int GetBoneConstantRegisterOffset(int nBoneIndex) {
    int nMaxIndex = GetMaxSkinningBones() - 1;
    if (nBoneIndex < 0) {
        nBoneIndex = 0;
    } else if (nBoneIndex > nMaxIndex) {
        nBoneIndex = nMaxIndex;
    }
    return nBoneIndex * 3;
}
