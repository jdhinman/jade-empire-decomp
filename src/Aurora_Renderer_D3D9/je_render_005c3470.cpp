// Function: je_render_005c3470
// Address:  0x005c3470 (299 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:30:21.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3470
/*
 * Notes:
 * EliminateGaussianColumn (Aurora_Renderer_D3D9.cpp, VA 0x005c3470, 299 bytes, internal custom-register ABI, ret) performs one forward-elimination step of Gaussian elimination on a dense row-major single-precision linear system A*x = b (called from the linear solver at 0x005c6870 / call site 0x005c6ad3).
 * 
 * Parameters (Custom Same-TU Register ABI):
 * - pMatrix (ebx): float* pointing to row-major matrix A of size nRows x nCols.
 * - nCols (edi): Number of columns in A (row stride in floats).
 * - nPivotCol (ecx): Pivot column index.
 * - nPivotRow ([esp+0x1c]): Pivot row index.
 * - pRhs ([esp+0x20]): float* right-hand side vector b of length nRows.
 * - nRows ([esp+0x24]): Number of rows in A and b.
 * 
 * Algorithm & Side Effects:
 * 1. Computes nPivotRowOffset = nPivotRow * nCols and loads fPivot = pMatrix[nPivotRowOffset + nPivotCol] onto the x87 stack.
 * 2. If nPivotRow + 1 >= nRows, pops fPivot and returns immediately.
 * 3. Computes fInvPivot = 1.0f / fPivot once in the loop preheader via fdivr 1.0f.
 * 4. For each row i from nPivotRow + 1 to nRows - 1:
 *    - Computes fFactor = pMatrix[i * nCols + nPivotCol] / fPivot and zeroes out pMatrix[i * nCols + nPivotCol] = 0.0f.
 *    - Subtracts fFactor * pMatrix[nPivotRowOffset + j] from pMatrix[i * nCols + j] for all columns j from nPivotCol + 1 to nCols - 1.
 *    - Updates the right-hand side vector: pRhs[i] -= fFactor * pRhs[nPivotRow].
 * 
 * Compiler Codegen Notes:
 * Declaring EliminateGaussianColumn as static __declspec(noinline) with a same-TU caller causes MSVC 7.1 /O2 to auto-generate the exact custom register ABI (ebx=pMatrix, edi=nCols, ecx=nPivotCol, 3 stack args), auto-unroll the inner j loop 4x (with a remainder loop), hoist 1.0f/fPivot via LICM (fdivr 1.0f), and placing nPivotRow before nCols in the parameter list aligns SymCmp so imul emits mov edx,ebp; imul edx,edi (103/103 instructions, 0 diff lines).
 */

static __declspec(noinline) void EliminateGaussianColumn(
    float* pMatrix,
    int nPivotRow,
    int nPivotCol,
    int nCols,
    float* pRhs,
    int nRows)
{
    int nPivotRowOffset = nPivotRow * nCols;
    float fPivot = pMatrix[nPivotRowOffset + nPivotCol];

    for (int i = nPivotRow + 1; i < nRows; i++) {
        int nRowOffset = i * nCols;
        float fFactor = pMatrix[nRowOffset + nPivotCol] / fPivot;
        pMatrix[nRowOffset + nPivotCol] = 0.0f;

        for (int j = nPivotCol + 1; j < nCols; j++) {
            pMatrix[nRowOffset + j] -= fFactor * pMatrix[nPivotRowOffset + j];
        }

        pRhs[i] -= fFactor * pRhs[nPivotRow];
    }
}

void SolveGaussianSystem(float* pMatrix, float* pRhs, int nRows, int nCols) {
    for (int i = 0; i < nRows; i++) {
        EliminateGaussianColumn(pMatrix, i, i, nCols, pRhs, nRows);
    }
}
