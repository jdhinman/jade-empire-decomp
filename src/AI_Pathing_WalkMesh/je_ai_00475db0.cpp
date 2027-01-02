// Function: je_ai_00475db0
// Address:  0x00475db0 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:50:27.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475db0
/*
 * Notes:
 * Sets up a hex grid used for path finding. Thiscall, six stack arguments (ret 0x18), returns 1 on success and 0 on failure. Column or row counts of zero or less fail at once. It allocates one byte per cell and a visited bit array rounded up to 32-bit words, clears the bits, and stores the world size, the hex radius, half of the radius, half of the row step (radius times 1.7320508) and the origin. Cells are copied column by column from the cost map at index column times rows plus row; values below 0xfc are raised by one and higher values are kept. If the cell allocation returns null the size fields are cleared and an assert at line 0xe2 is raised with a message naming CGrid. The bit array allocation is not checked for null. Field and argument names are guesses from use. Compiler quirk: storing the cell in both arms of the clamp test is merged into one store but changes when the cell pointer is loaded.
 */

#include "je_common.h"

extern "C" void* memset(void* pDst, int nVal, unsigned int nSize);

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGrid {
public:
    float m_fWorldHeight;
    float m_fWorldWidth;
    int32_t m_nCols;
    int32_t m_nRows;
    int32_t m_nCellCount;
    uint8_t* m_pCells;
    uint32_t* m_pVisitedBits;
    float m_fHexRadius;
    float m_fHalfRadius;
    float m_fHalfRowStep;
    float m_fOriginX;
    float m_fOriginY;

    int32_t Initialize(int32_t nCols, int32_t nRows, float fHexRadius, float fOriginX, float fOriginY, const uint8_t* pCostMap);
};

int32_t CGrid::Initialize(int32_t nCols, int32_t nRows, float fHexRadius, float fOriginX, float fOriginY, const uint8_t* pCostMap) {
    if (nCols <= 0 || nRows <= 0) {
        return 0;
    }
    int32_t bResult;
    m_nCellCount = nCols * nRows;
    m_pCells = new uint8_t[m_nCellCount];
    if (m_pCells != 0) {
        m_nCols = nCols;
        m_nRows = nRows;
        m_pVisitedBits = new uint32_t[(m_nCellCount + 31) >> 5];
        memset(m_pVisitedBits, 0, ((m_nCellCount + 31) >> 5) * 4);
        float fRowStep = (float)(fHexRadius * 1.7320508f);
        m_fWorldHeight = ((float)m_nRows + 0.5f) * fRowStep;
        float fCols = (float)m_nCols;
        m_fWorldWidth = fCols * 1.5f + 0.5f;
        m_fWorldWidth *= fHexRadius;
        m_fHexRadius = fHexRadius;
        m_fHalfRowStep = fRowStep * 0.5f;
        m_fHalfRadius = fHexRadius * 0.5f;
        m_fOriginX = fOriginX;
        m_fOriginY = fOriginY;
        for (int32_t c = 0; c < m_nCols; ++c) {
            for (int32_t r = 0; r < m_nRows; ++r) {
                int32_t nIdx = c * m_nRows + r;
                uint8_t nVal = pCostMap[nIdx];
                if (nVal < 0xFC) {
                    m_pCells[nIdx] = nVal + 1;
                } else {
                    m_pCells[nIdx] = nVal;
                }
            }
        }
        bResult = 1;
    } else {
        m_nCols = 0;
        m_nRows = 0;
        m_pVisitedBits = 0;
        m_fWorldHeight = 0.0f;
        m_fWorldWidth = 0.0f;
        m_nCellCount = 0;
        m_fHexRadius = 0.0f;
        m_fHalfRadius = 0.0f;
        m_fHalfRowStep = 0.0f;
        bResult = 0;
        g_pExoBase->m_pDebug->Assert(0xE2, ".\\pathfind.cpp", "CGrid::CGrid():  Could not allocate memory for cell list.");
    }
    return bResult;
}
