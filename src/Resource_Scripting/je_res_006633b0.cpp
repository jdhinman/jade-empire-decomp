// Function: je_res_006633b0
// Address:  0x006633b0 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:04:43.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006633b0
/*
 * Notes:
 * CExcelReader::Reset resets the internal state fields of BioWare's Excel BIFF spreadsheet reader and asserts that all four heap-allocated buffers/handles have already been freed before reuse or destruction.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CExcelReader`:
 *   - State fields zeroed: `m_bIsOpen` (`+0x4`), `m_nCurrentRow` (`+0x234`), `m_nCurrentCol` (`+0x238`), `m_nBufferSize` (`+0x248`), `m_nSheetOffset` (`+0x4958`), `m_nStringCount` (`+0x495c`), `m_nStringCapacity` (`+0x4960`), and `m_nRowOffset` (`+0x4980`).
 *   - Sentinel reset: `m_nActiveSheet` (`+0x497c`) set to `-1`.
 *   - Asserted-null pointers: `m_pFileHandle` (`+0x240`, line `0x3b`), `m_pRecordBuffer` (`+0x4974`, line `0x43`), `m_pStringTable` (`+0x4968`, line `0x48`), and `m_pCellCache` (`+0x4988`, line `0x4a`).
 * - Global `g_pExoBase` (`0x76c588`) provides `CExoDebug* m_pDebug` at `+0x8`.
 * 
 * Algorithm & Side Effects:
 * - Zeroes state counters in group order, sets `m_nActiveSheet = -1`, and invokes `g_pExoBase->m_pDebug->AssertFail(line, ".\\CExcelReader.cpp", 0)` if any of the four resource pointers is still non-null.
 * 
 * Compiler Codegen:
 * - Zero-frame function holding `0` in `edi` (`xor edi, edi`) for all zero stores, null comparisons, and null assertion message pushes (`48/48`).
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExcelReader {
public:
    void Reset();

    unsigned char m_pad0[0x4];
    int m_bIsOpen;
    unsigned char m_pad1[0x22c];
    int m_nCurrentRow;
    int m_nCurrentCol;
    unsigned char m_pad2[0x4];
    void* m_pFileHandle;
    unsigned char m_pad3[0x4];
    int m_nBufferSize;
    unsigned char m_pad4[0x470c];
    int m_nSheetOffset;
    int m_nStringCount;
    int m_nStringCapacity;
    unsigned char m_pad5[0x4];
    void* m_pStringTable;
    unsigned char m_pad6[0x8];
    void* m_pRecordBuffer;
    unsigned char m_pad7[0x4];
    int m_nActiveSheet;
    int m_nRowOffset;
    unsigned char m_pad8[0x4];
    void* m_pCellCache;
};

void CExcelReader::Reset() {
    m_bIsOpen = 0;
    m_nCurrentCol = 0;
    m_nBufferSize = 0;
    if (m_pFileHandle != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x3b, ".\\CExcelReader.cpp", 0);
    }
    m_nCurrentRow = 0;
    m_nActiveSheet = -1;
    if (m_pRecordBuffer != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x43, ".\\CExcelReader.cpp", 0);
    }
    m_nSheetOffset = 0;
    m_nStringCount = 0;
    m_nStringCapacity = 0;
    if (m_pStringTable != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x48, ".\\CExcelReader.cpp", 0);
    }
    if (m_pCellCache != 0) {
        g_pExoBase->m_pDebug->AssertFail(0x4a, ".\\CExcelReader.cpp", 0);
    }
    m_nRowOffset = 0;
}
