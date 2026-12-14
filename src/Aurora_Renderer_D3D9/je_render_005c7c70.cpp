// Function: je_render_005c7c70
// Address:  0x005c7c70 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:44:07.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7c70
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer geometry topology utility (`CalcPrimitiveCount`). Converts a vertex or index count into the corresponding number of geometric primitives for the given primitive topology enum, used when submitting draw calls to Direct3D9.
 * 
 * Parameters & Key Values:
 * - `nPrimitiveType` (`[esp+0x4]`, `__cdecl`): topology selector `0..6`:
 *   - `0` (Point List): returns `nVertexCount`.
 *   - `1` (Line List): returns `nVertexCount / 2`.
 *   - `2` (Line Strip): returns `nVertexCount >= 2 ? nVertexCount - 1 : 0`.
 *   - `3` (Triangle List): returns `nVertexCount / 3`.
 *   - `4` (Triangle Strip) / `5` (Triangle Fan): returns `nVertexCount >= 3 ? nVertexCount - 2 : 0`.
 *   - `6` (Quad List): returns `nVertexCount / 4`.
 *   - Any other value (`> 6` unsigned): returns `0`.
 * - `nVertexCount` (`[esp+0x8]`): signed 32-bit vertex/index count.
 * 
 * Algorithm & Edge Cases:
 * - Dispatches through a 7-entry dense jump table (`cmp eax, 6; ja default; jmp [eax*4 + table]`).
 * - Guards strip/fan subtraction cases (`nVertexCount >= 3` and `nVertexCount >= 2`) so undersized vertex counts safely return `0` rather than negative counts.
 * 
 * Compiler Codegen Details:
 * - Signed division by 3 compiles to `imul` by magic constant `0x55555556` plus sign-bit adjustment (`shr eax, 31; add eax, edx`); signed division by 2 and 4 use `cdq; sub/and; sar`.
 * - Ordering the `switch` cases as `4/5, 3, 0, 1, 2, 6, default` reproduces the exact basic-block layout and jump table order.
 */

int CalcPrimitiveCount(int nPrimitiveType, int nVertexCount) {
    switch (nPrimitiveType) {
    case 4:
    case 5:
        if (nVertexCount >= 3) {
            return nVertexCount - 2;
        }
        return 0;
    case 3:
        return nVertexCount / 3;
    case 0:
        return nVertexCount;
    case 1:
        return nVertexCount / 2;
    case 2:
        if (nVertexCount >= 2) {
            return nVertexCount - 1;
        }
        return 0;
    case 6:
        return nVertexCount / 4;
    default:
        return 0;
    }
}
