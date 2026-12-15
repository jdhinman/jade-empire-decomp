// Function: je_render_005c6870
// Address:  0x005c6870 (1500 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:45:03.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c6870
/*
 * Notes:
 * Solves a general m-by-n linear system A*x = b using full-pivoting Gaussian elimination and back-substitution, returning both a particular solution and a basis for the nullspace of A (Aurora_Renderer_D3D9.cpp, called from 0x005C6E50 and 0x00620DF0).
 * 
 * Parameters (__cdecl):
 * - pbHasSolution (bool*): set to true if the system is consistent (all residual entries of b are 0.0f after elimination/back-substitution), false otherwise.
 * - pSolution (float*): output array of length nCols receiving the un-permuted particular solution vector.
 * - pNullSpace (CFloatPtrArray*): dynamic pointer array (m_pData +0x00, m_nCount +0x04, m_nCapacity +0x08) receiving newly allocated float[nCols] basis vectors for the nullspace.
 * - pMatrixA (const float*): row-major nRows x nCols coefficient matrix.
 * - pVectorB (const float*): right-hand-side vector of length nRows.
 * - nRows, nCols (int): matrix dimensions (returns early if nCols <= 0 or nRows < 0).
 * 
 * Algorithm & Edge Cases:
 * Allocates a contiguous workspace holding a scratch vector (max(nRows, nCols) floats), working copies of A and b, plus an integer column-permutation array. Runs full-pivoting elimination across (nRowStep, nColStep) using three internal helpers: SwapRows (0x005C30B0), SwapColumns (0x005C3140), and EliminatePivotColumn (0x005C3470). Identifies free variables from right to left (col >= nRows or zero diagonal), seeding unit basis vectors in a local CFloatPtrArray, then performs back-substitution simultaneously on b and all nullspace basis vectors. Checks residual consistency, un-permutes outputs via pColPerm, and frees pColPerm, pBuffer, and the temporary nullspace basis vectors (note: the original game leaks the temporary pTempSol buffer).
 * 
 * Compiler Notes:
 * Defining SwapRows, SwapColumns, EliminatePivotColumn as static __declspec(noinline) and CFloatPtrArray::Reserve (0x005C40E0) in the same TU enables MSVC 7.1 (/O2) to synthesize all three custom register ABIs and prove &localNullSpace does not escape (enregistering m_nCount in ESI across the entire second half), while separate nRowStep/nColStep loop variables prevent premature nStep*(nCols+1) factoring in the auto-unrolled 4x pivot search.
 */

#include <math.h>
#include <string.h>

class CFloatPtrArray {
public:
    float** m_pData;
    int m_nCount;
    int m_nCapacity;

    CFloatPtrArray()
    {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
    }
    ~CFloatPtrArray()
    {
        if (m_pData)
        {
            delete[] m_pData;
        }
    }

    __declspec(noinline) void Reserve(int nNewCapacity)
    {
        int nCopy = m_nCount;
        float** pOld = m_pData;
        if (nNewCapacity < nCopy) nCopy = nNewCapacity;
        if (nNewCapacity != 0)
        {
            m_pData = new float*[nNewCapacity];
            if (!m_pData) { m_pData = pOld; return; }
            m_nCapacity = nNewCapacity;
        }
        else
        {
            m_nCapacity = 0;
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; ++i) m_pData[i] = pOld[i];
        if (pOld) delete[] pOld;
    }

    void Add(float* pItem)
    {
        if (m_nCount == m_nCapacity)
        {
            Reserve(m_nCapacity ? (m_nCapacity * 2) : 8);
        }
        m_pData[m_nCount++] = pItem;
    }
};

static __declspec(noinline) void SwapRows(
    int nRow1,
    int nRow2,
    float* pMatrix,
    float* pRhs,
    int nCols,
    float* pScratch)
{
    int nBytes = nCols * sizeof(float);
    memcpy(pScratch, pMatrix + nRow1 * nCols, nBytes);
    memcpy(pMatrix + nRow1 * nCols, pMatrix + nRow2 * nCols, nBytes);
    memcpy(pMatrix + nRow2 * nCols, pScratch, nBytes);
    float fTmp = pRhs[nRow1];
    pRhs[nRow1] = pRhs[nRow2];
    pRhs[nRow2] = fTmp;
}

static __declspec(noinline) void SwapColumns(
    int nCol1,
    int nCol2,
    int* pColPerm,
    float* pMatrix,
    int nRows,
    int nCols,
    float* pScratch)
{
    for (int r = 0; r < nRows; ++r)
    {
        pScratch[r] = pMatrix[r * nCols + nCol2];
    }
    for (int r = 0; r < nRows; ++r)
    {
        pMatrix[r * nCols + nCol2] = pMatrix[r * nCols + nCol1];
    }
    for (int r = 0; r < nRows; ++r)
    {
        pMatrix[r * nCols + nCol1] = pScratch[r];
    }
    int nTmp = pColPerm[nCol1];
    pColPerm[nCol1] = pColPerm[nCol2];
    pColPerm[nCol2] = nTmp;
}

static __declspec(noinline) void EliminatePivotColumn(
    int nPivotRow,
    int nPivotCol,
    float* pMatrix,
    float* pRhs,
    int nRows,
    int nCols)
{
    float fPivot = pMatrix[nPivotRow * nCols + nPivotCol];
    if (nPivotRow + 1 >= nRows)
    {
        return;
    }
    float fInvPivot = 1.0f / fPivot;
    for (int r = nPivotRow + 1; r < nRows; ++r)
    {
        float fFactor = fInvPivot * pMatrix[r * nCols + nPivotCol];
        pMatrix[r * nCols + nPivotCol] = 0.0f;
        for (int c = nPivotCol + 1; c < nCols; ++c)
        {
            pMatrix[r * nCols + c] -= fFactor * pMatrix[nPivotRow * nCols + c];
        }
        pRhs[r] -= fFactor * pRhs[nPivotRow];
    }
}

void __cdecl SolveLinearSystem(
    bool* pbHasSolution,
    float* pSolution,
    CFloatPtrArray* pNullSpace,
    const float* pMatrixA,
    const float* pVectorB,
    int nRows,
    int nCols)
{
    if (nCols <= 0 || nRows < 0)
    {
        return;
    }

    int nMaxDim = (nRows > nCols) ? nRows : nCols;
    float* pBuffer = new float[(nCols + 1) * nRows + nMaxDim];
    int* pColPerm = new int[nCols];

    float* pWorkA = pBuffer + nMaxDim;
    float* pWorkB = pWorkA + nRows * nCols;

    memcpy(pWorkA, pMatrixA, nRows * nCols * sizeof(float));
    memcpy(pWorkB, pVectorB, nRows * sizeof(float));

    for (int i = 0; i < nCols; ++i)
    {
        pColPerm[i] = i;
    }

    int nRowStep = 0;
    int nColStep = 0;
    int nPivotRow = 0;
    int nPivotCol = 0;
    for (; nRowStep < nRows && nColStep < nCols; ++nRowStep, ++nColStep)
    {
        float fMaxVal = 0.0f;
        for (int r = nRowStep; r < nRows; ++r)
        {
            for (int c = nColStep; c < nCols; ++c)
            {
                if (fabs(pWorkA[r * nCols + c]) > fMaxVal)
                {
                    fMaxVal = (float)fabs(pWorkA[r * nCols + c]);
                    nPivotRow = r;
                    nPivotCol = c;
                }
            }
        }

        if (fMaxVal == 0.0f)
        {
            break;
        }

        SwapRows(nRowStep, nPivotRow, pWorkA, pWorkB, nCols, pBuffer);
        SwapColumns(nColStep, nPivotCol, pColPerm, pWorkA, nRows, nCols, pBuffer);
        EliminatePivotColumn(nRowStep, nColStep, pWorkA, pWorkB, nRows, nCols);
    }

    float* pTempSol = new float[nCols];
    memset(pTempSol, 0, nCols * sizeof(float));

    CFloatPtrArray localNullSpace;

    int col = nCols - 1;
    while (col >= nRows || (col >= 0 && pWorkA[col * nCols + col] == 0.0f))
    {
        float* pBasisVec = new float[nCols];
        memset(pBasisVec, 0, nCols * sizeof(float));
        pBasisVec[col] = 1.0f;
        localNullSpace.Add(pBasisVec);
        --col;
    }

    while (col >= 0)
    {
        float fDiag = pWorkA[col * nCols + col];
        for (int j = col + 1; j < nCols; ++j)
        {
            float fCoeff = pWorkA[col * nCols + j];
            pWorkB[col] -= fCoeff * pTempSol[j];
            for (int k = 0; k < localNullSpace.m_nCount; ++k)
            {
                float* pVec = localNullSpace.m_pData[k];
                pVec[col] -= fCoeff * pVec[j];
            }
        }
        float fInvDiag = 1.0f / fDiag;
        pTempSol[col] = fInvDiag * pWorkB[col];
        pWorkB[col] = 0.0f;
        for (int k = 0; k < localNullSpace.m_nCount; ++k)
        {
            float* pVec = localNullSpace.m_pData[k];
            pVec[col] *= fInvDiag;
        }
        --col;
    }

    *pbHasSolution = true;
    for (int r = 0; r < nRows; ++r)
    {
        if (pWorkB[r] != 0.0f)
        {
            *pbHasSolution = false;
            break;
        }
    }

    for (int k = 0; k < localNullSpace.m_nCount; ++k)
    {
        pNullSpace->Add(new float[nCols]);
    }

    for (int c = 0; c < nCols; ++c)
    {
        for (int j = 0; j < nCols; ++j)
        {
            if (pColPerm[j] == c)
            {
                pSolution[c] = pTempSol[j];
                for (int k = 0; k < localNullSpace.m_nCount; ++k)
                {
                    pNullSpace->m_pData[k][c] = localNullSpace.m_pData[k][j];
                }
                break;
            }
        }
    }

    delete[] pColPerm;
    delete[] pBuffer;
    for (int k = 0; k < localNullSpace.m_nCount; ++k)
    {
        delete[] localNullSpace.m_pData[k];
    }
}
