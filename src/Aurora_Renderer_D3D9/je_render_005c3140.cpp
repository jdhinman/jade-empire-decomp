// Function: je_render_005c3140
// Address:  0x005c3140 (807 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:48.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3140
/*
 * Notes:
 * Subsystem & Purpose: SwapMatrixCols (VA 0x005c3140, 807 bytes, Aurora_Renderer_D3D9.cpp) is the companion internal static helper to SwapMatrixRows (0x005c30b0), called from the Aurora renderer matrix/eigenvalue decomposition and sorting routine (je_render_005c6870). It exchanges two columns (nColA and nColB) across all nRows of a row-major float matrix (pMatrix with stride nCols) using a caller-supplied temporary column buffer (pTempCol), and then swaps the corresponding integer column permutation entries in pColIndices.
 * Calling Convention & Register Mapping: Compiled as a TU-private static __declspec(noinline) function under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc), which automatically synthesizes a custom intra-TU register calling convention (plain ret, caller cleans 4 stack arguments; local_frame=0x24):
 * - ECX: float* pMatrix (row-major matrix base pointer, stride nCols * 4 bytes)
 * - EDI: int nColA (first column index to swap)
 * - EAX: int nCols (number of columns / row stride in floats)
 * - Stack [esp_0+0x04]: int nColB (second column index to swap)
 * - Stack [esp_0+0x08]: int* pColIndices (parallel column index/permutation table)
 * - Stack [esp_0+0x0c]: int nRows (number of matrix rows)
 * - Stack [esp_0+0x10]: float* pTempCol (caller-provided scratch buffer of at least nRows floats)
 * Algorithm & Side Effects:
 * 1. Copies column nColA into pTempCol[0..nRows-1].
 * 2. Copies column nColB into column nColA across rows 0..nRows-1.
 * 3. Copies pTempCol[0..nRows-1] into column nColB.
 * 4. Exchanges pColIndices[nColA] and pColIndices[nColB] via an integer temporary.
 * Edge Cases & Invariants: If nRows <= 0, all three loops skip cleanly and only pColIndices[nColA]/[nColB] are swapped; for nRows < 4, the 4x auto-unrolled main loops are bypassed directly into the scalar remainder loops. pTempCol must not alias column nColA or nColB.
 * MSVC .NET 2003 Codegen Rationale: Three plain un-unrolled for-loops inside static __declspec(noinline) SwapMatrixCols alongside a same-TU caller trigger MSVC 7.1 /O2 automatic 4x loop unrolling (emitting cmp ebx,4; add ebx,-4; shr ebx,2; inc ebx, 4 strength-reduced column pointers advanced by nCols*16, and scalar tail loops) plus automatic custom-register assignment (ECX/EDI/EAX). Ordering int nColA before int nCols in the parameter list gives nColA a lower symbol ID than nCols, matching the exact SIB base/index order lea ebp,[edi+eax*1] and lea esi,[edi+eax*1] for a 100% byte-exact match (255/255 insns).
 */

static __declspec(noinline) void SwapMatrixCols(
    int nColB,
    int* pColIndices,
    int nRows,
    float* pTempCol,
    float* pMatrix,
    int nColA,
    int nCols
) {
    int r;
    for (r = 0; r < nRows; r++) {
        pTempCol[r] = pMatrix[r * nCols + nColA];
    }
    for (r = 0; r < nRows; r++) {
        pMatrix[r * nCols + nColA] = pMatrix[r * nCols + nColB];
    }
    for (r = 0; r < nRows; r++) {
        pMatrix[r * nCols + nColB] = pTempCol[r];
    }
    int nTemp = pColIndices[nColA];
    pColIndices[nColA] = pColIndices[nColB];
    pColIndices[nColB] = nTemp;
}

void SortMatrixCols(int nColB, int* pColIndices, int nRows, float* pTempCol, float* pMatrix, int nColA, int nCols) {
    SwapMatrixCols(nColB, pColIndices, nRows, pTempCol, pMatrix, nColA, nCols);
}
