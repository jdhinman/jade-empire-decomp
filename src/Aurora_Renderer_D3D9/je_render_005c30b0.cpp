// Function: je_render_005c30b0
// Address:  0x005c30b0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:17:44.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c30b0
/*
 * Notes:
 * SwapMatrixRows (0x005c30b0, Aurora_Renderer_D3D9.cpp) is an internal static helper called from the renderer's matrix/eigenvalue sorting routine (`0x5c6870`) to swap two rows of a row-major `float` matrix along with their corresponding scalar entries in a parallel `float` array.
 * 
 * ABI & Parameters:
 * - Internal `static` function compiled under MSVC 7.1 `/O2` with automatic custom-register calling convention (`ret`, caller cleans 4 stack args):
 *   - `ECX`: `int nCols` (number of `float` elements per matrix row; byte stride `nCols * 4`).
 *   - `EAX`: `float* pValues` (parallel 1D scalar array indexed by row).
 *   - Stack `[esp+0x18]`: `int nRowB` (second row index).
 *   - Stack `[esp+0x1c]`: `int nRowA` (first row index).
 *   - Stack `[esp+0x20]`: `float* pMatrix` (row-major matrix base pointer).
 *   - Stack `[esp+0x24]`: `float* pTempRow` (caller-provided scratch buffer of at least `nCols * 4` bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nRowBytes = nCols * 4` and `pRowA = &pMatrix[nRowA * nCols]`, then copies `pRowA` into `pTempRow` via intrinsic `memcpy`.
 * 2. Computes `pRowB = &pMatrix[nRowB * nCols]`, copies `pRowB` into `pRowA`, and copies `pTempRow` into `pRowB`.
 * 3. Swaps `pValues[nRowA]` and `pValues[nRowB]` using a local `float fTemp` (`fld`/`fstp` for `fTemp`, 32-bit `mov` for the direct `pValues[nRowA] = pValues[nRowB]` transfer).
 * 
 * Compiler Notes:
 * Defining `SwapMatrixRows` as `static __declspec(noinline)` alongside a same-TU caller causes MSVC 7.1 `/O2 /Oi` to automatically assign `nCols` to `ECX` and `pValues` to `EAX`, emit inline `rep movsd`/`rep movsb` for all three `memcpy` calls, and reproduce all 53 instructions byte-for-byte.
 */

#include <string.h>

static __declspec(noinline) void SwapMatrixRows(
    int nRowB,
    int nRowA,
    float* pMatrix,
    float* pTempRow,
    int nCols,
    float* pValues
) {
    int nRowBytes = nCols * 4;
    float* pRowA = &pMatrix[nRowA * nCols];
    memcpy(pTempRow, pRowA, nRowBytes);
    float* pRowB = &pMatrix[nRowB * nCols];
    memcpy(pRowA, pRowB, nRowBytes);
    memcpy(pRowB, pTempRow, nRowBytes);
    float fTemp = pValues[nRowA];
    pValues[nRowA] = pValues[nRowB];
    pValues[nRowB] = fTemp;
}

void SortMatrixRows(int nRowB, int nRowA, float* pMatrix, float* pTempRow, int nCols, float* pValues) {
    SwapMatrixRows(nRowB, nRowA, pMatrix, pTempRow, nCols, pValues);
}
