// Function: je_res_00658d60
// Address:  0x00658d60 (1052 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:08:23.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658d60
/*
 * Notes:
 * C2DA::CopyFromSource (.\exo2da.cpp, Resource_Scripting subsystem) copies a 2D array table from an abstract I2DASource into C2DA's single contiguous backing buffer.
 * 
 * Signature & Struct Layout:
 * - __thiscall void C2DA::CopyFromSource(I2DASource *source)
 * - Key C2DA offsets: +0x2C m_nNumRows (int32_t), +0x30 m_nNumCols (int32_t), +0x48 m_bRowLabelsLoaded (int32_t), +0x4C m_bColLabelsLoaded (int32_t), +0x50 m_pRowLabels (char**), +0x54 m_pColLabels (char**), +0x58 m_pCellOffsets (uint16_t*), +0x5C m_pCellData (char*), +0x60 m_pBuffer (char*).
 * - I2DASource vtable: +0x04 GetColCount, +0x08 GetRowCount, +0x0C GetCellString, +0x10 GetColLabel, +0x14 GetRowLabel.
 * 
 * Algorithm & Side Effects:
 * 1. Calls Reset() to release any previously loaded 2DA buffer and queries row/column counts.
 * 2. Uses a single stack-allocated CExoStringFull (protected by an SEH unwind handler) across three sizing passes to sum headerStrBytes (row + column labels including NUL terminators) and cellStrBytes (all cell strings including NUL terminators).
 * 3. Allocates one contiguous char[] buffer of size (numRows + numCols) * sizeof(char*) + numRows * numCols * sizeof(uint16_t) + headerStrBytes + cellStrBytes. On allocation failure, logs an assertion at .\exo2da.cpp:273 ("Could not copy 2DA") and returns early.
 * 4. Partitions m_pBuffer sequentially into m_pRowLabels, m_pColLabels, headerStrBuf, m_pCellOffsets, and m_pCellData, marking m_bRowLabelsLoaded = m_bColLabelsLoaded = 1 and storing m_nNumRows/m_nNumCols.
 * 5. Copies all row labels, column labels, and cell strings with inline memcpy + NUL termination, recording 16-bit byte offsets into m_pCellOffsets[row * numCols + col].
 * 
 * Edge Cases & Codegen Notes:
 * - Cell string offsets are stored as uint16_t, capping total packed cell string data at 65,535 bytes; mismatch checks assert at lines 320 and 340 if copied byte totals diverge from pass-1 totals (e.g., on uint16_t overflow).
 * - Caching the allocated buffer in a local char *pBuf and loading g_pExoBase->m_pLogger into a local CAssertLogger *pLog reproduces MSVC 7.1's exact zero-register coloring (edx), Loop 6 scheduling, and assertion tail-merging.
 */

#include "je_common.h"
#include <string.h>

struct CAssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct CExoBase {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    CAssertLogger *m_pLogger;
};

extern CExoBase *g_pExoBase;

class CExoStringFull {
public:
    CExoStringFull();
    ~CExoStringFull();
    int32_t GetLength() const;
    const char *CStr() const;
private:
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
};

struct I2DASource {
    virtual ~I2DASource();
    virtual int32_t GetColCount();
    virtual int32_t GetRowCount();
    virtual void GetCellString(int32_t row, int32_t col, CExoStringFull *outStr);
    virtual void GetColLabel(int32_t col, CExoStringFull *outStr);
    virtual void GetRowLabel(int32_t row, CExoStringFull *outStr);
};

class C2DA {
public:
    uint8_t m_pad00[0x2c];
    int32_t m_nNumRows;
    int32_t m_nNumCols;
    uint8_t m_pad34[0x14];
    int32_t m_bRowLabelsLoaded;
    int32_t m_bColLabelsLoaded;
    char **m_pRowLabels;
    char **m_pColLabels;
    uint16_t *m_pCellOffsets;
    char *m_pCellData;
    char *m_pBuffer;

    void Reset();
    void CopyFromSource(I2DASource *source);
};

void C2DA::CopyFromSource(I2DASource *source) {
    Reset();
    int32_t numRows = source->GetRowCount();
    int32_t numCols = source->GetColCount();

    CExoStringFull tempStr;
    int32_t headerStrBytes = 0;
    int32_t cellStrBytes = 0;
    int32_t row;
    int32_t col;
    int32_t len;

    for (row = 0; row < numRows; ++row) {
        source->GetRowLabel(row, &tempStr);
        headerStrBytes += tempStr.GetLength() + 1;
    }
    for (col = 0; col < numCols; ++col) {
        source->GetColLabel(col, &tempStr);
        headerStrBytes += tempStr.GetLength() + 1;
    }
    for (row = 0; row < numRows; ++row) {
        for (col = 0; col < numCols; ++col) {
            source->GetCellString(row, col, &tempStr);
            cellStrBytes += tempStr.GetLength() + 1;
        }
    }

    int32_t totalBytes = numRows * sizeof(char*) + numCols * sizeof(char*) + numRows * numCols * sizeof(uint16_t) + cellStrBytes + headerStrBytes;
    char *pBuf = new char[totalBytes];
    m_pBuffer = pBuf;
    if (!pBuf) {
        CAssertLogger *pLog = g_pExoBase->m_pLogger;
        pLog->Report(0x111, ".\\exo2da.cpp", "Could not copy 2DA");
        return;
    }

    m_pRowLabels = (char**)pBuf;
    m_pColLabels = m_pRowLabels + numRows;
    m_bRowLabelsLoaded = 1;
    m_bColLabelsLoaded = 1;
    char *headerStrBuf = (char*)(m_pColLabels + numCols);
    m_pCellOffsets = (uint16_t*)(headerStrBuf + headerStrBytes);
    m_nNumRows = numRows;
    m_nNumCols = numCols;
    m_pCellData = (char*)(m_pCellOffsets + numRows * numCols);

    int32_t headerOffset = 0;
    for (row = 0; row < numRows; ++row) {
        source->GetRowLabel(row, &tempStr);
        len = tempStr.GetLength();
        memcpy(headerStrBuf + headerOffset, tempStr.CStr(), len);
        headerStrBuf[headerOffset + len] = '\0';
        m_pRowLabels[row] = headerStrBuf + headerOffset;
        headerOffset += len + 1;
    }
    for (col = 0; col < numCols; ++col) {
        source->GetColLabel(col, &tempStr);
        len = tempStr.GetLength();
        memcpy(headerStrBuf + headerOffset, tempStr.CStr(), len);
        headerStrBuf[headerOffset + len] = '\0';
        m_pColLabels[col] = headerStrBuf + headerOffset;
        headerOffset += len + 1;
    }
    if (headerOffset != headerStrBytes) {
        CAssertLogger *pLog = g_pExoBase->m_pLogger;
        pLog->Report(0x140, ".\\exo2da.cpp", 0);
    }

    uint16_t cellOffset = 0;
    for (row = 0; row < numRows; ++row) {
        for (col = 0; col < numCols; ++col) {
            source->GetCellString(row, col, &tempStr);
            len = tempStr.GetLength();
            memcpy(m_pCellData + cellOffset, tempStr.CStr(), len);
            m_pCellData[cellOffset + len] = '\0';
            m_pCellOffsets[row * numCols + col] = cellOffset;
            cellOffset += (uint16_t)(len + 1);
        }
    }
    if (cellOffset != cellStrBytes) {
        CAssertLogger *pLog = g_pExoBase->m_pLogger;
        pLog->Report(0x154, ".\\exo2da.cpp", 0);
    }
}
