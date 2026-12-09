// Function: je_res_00664840
// Address:  0x00664840 (805 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:48:54.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664840
/*
 * Notes:
 * CExcelReader::ProcessRecord (0x00664840, 805 bytes, .\CExcelReader.cpp) dispatches parsed BIFF8 Excel workbook and worksheet records for the BioWare Aurora resource/table loader.
 * 
 * Parameters and key CExcelReader fields:
 * - `int nRecordType`, `int nRecordSize`: 16-bit BIFF record opcode and payload length in `m_aBuffer` (+0x278).
 * - `m_aSheetNames` (+0x23C): dynamic `char*` pointer array (`m_pElement` +0x23C, `m_nNum` +0x240, `m_nAllocatedSize` +0x244).
 * - `m_nCurrentSheet` (+0x248), `m_szTargetSheet` (+0x24C), `m_bReadingTargetSheet` (+0x26C), `m_bInWorksheet` (+0x270).
 * - `m_nSSTSize` (+0x4958), `m_pSSTData` (+0x495C): concatenated Shared String Table buffer.
 * - `m_nRow` (+0x4974), `m_nLastRecordType` (+0x497C), `m_nSheetRowCount` (+0x4980), `m_nCol` (+0x4988), `m_cellBuffer` (+0x4990).
 * 
 * Algorithm and side effects:
 * 1. If `nRecordType != 0x3C` (CONTINUE) and `m_nLastRecordType == 0xFC` (SST), flushes the accumulated SST via `ProcessSST()`.
 * 2. Switches on `nRecordType`:
 *    - `0x000A` (EOF): if inside a worksheet, completes the target sheet via `CheckSheetComplete(1)`/`FinishSheet()`, resets row/col/cell buffer, increments `m_nCurrentSheet`, refreshes `m_bReadingTargetSheet`, resets `m_nSheetRowCount` if matched, clears `m_bInWorksheet`, and skips worksheet dispatch.
 *    - `0x003C` (CONTINUE): if continuing an SST (`0xFC`), allocates a grown buffer, copies old SST + `m_aBuffer`, frees old buffer, and updates size/pointer.
 *    - `0x0085` (BOUNDSHEET): decodes sheet name from `&m_aBuffer[6]`, copies it into a newly allocated buffer (asserting at line 0x12F of `.\CExcelReader.cpp` on OOM), appends it to `m_aSheetNames`, updates `m_bReadingTargetSheet`, and resets cell state if not matching.
 *    - `0x00FC` (SST): clears prior SST, allocates `nRecordSize` bytes, and copies `m_aBuffer`.
 *    - `0x0809` (BOF): sets `m_bInWorksheet = 1` if big-endian/little-endian substream word `((m_aBuffer[3] << 8) | m_aBuffer[2]) == 0x10`, and skips worksheet dispatch.
 * 3. Updates `m_nLastRecordType` unless `0x3C`, and forwards non-skipped records to `HandleWorksheetRecord` while reading the target sheet.
 * 
 * Compiler details: Splitting sheet lookup into an inlined `GetCurrentSheetName()` checking `m_nCurrentSheet < 0 || m_aSheetNames.m_nNum <= m_nCurrentSheet` and returning `0` reproduces MSVC 7.1's `cmp [ebp+0x240], eax; jle` and `jne _stricmp; mov eax, edi; jmp` layout at both callsites.
 */

#include "je_common.h"
#include <string.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern "C" int __cdecl _stricmp(const char* a, const char* b);

class CStringPtrArray {
public:
    char** m_pElement;
    int m_nNum;
    int m_nAllocatedSize;

    void SetSize(int nNewSize);

    __forceinline void Add(char* pStr) {
        if (m_nNum == m_nAllocatedSize) {
            SetSize(m_nAllocatedSize ? m_nAllocatedSize * 2 : 8);
        }
        m_pElement[m_nNum] = pStr;
        m_nNum++;
    }
};

class CExcelCellBuffer {
public:
    void Clear();
};

class CExcelReader {
public:
    unsigned char m_pad0000[0x23C];
    CStringPtrArray m_aSheetNames;      // +0x23C (pElement +0x23C, num +0x240, alloc +0x244)
    int m_nCurrentSheet;                // +0x248
    char m_szTargetSheet[0x20];         // +0x24C
    int m_bReadingTargetSheet;          // +0x26C
    int m_bInWorksheet;                 // +0x270
    unsigned char m_pad0274[0x04];
    unsigned char m_aBuffer[0x46E0];    // +0x278 (0x27a=[2], 0x27b=[3], 0x27e=[6])
    int m_nSSTSize;                     // +0x4958
    unsigned char* m_pSSTData;          // +0x495C
    unsigned char m_pad4960[0x14];
    int m_nRow;                         // +0x4974
    unsigned char m_pad4978[0x04];
    int m_nLastRecordType;              // +0x497C
    int m_nSheetRowCount;               // +0x4980
    unsigned char m_pad4984[0x04];
    int m_nCol;                         // +0x4988
    unsigned char m_pad498C[0x04];
    CExcelCellBuffer m_cellBuffer;      // +0x4990

    void ClearSST();
    void FinishSheet();
    int CheckSheetComplete(int bFlag);
    void ProcessSST();
    const char* ReadBiffString(unsigned char* pData);
    void HandleWorksheetRecord(int nRecordType, int nRecordSize);

    __forceinline const char* GetCurrentSheetName() {
        if (m_nCurrentSheet < 0 || m_aSheetNames.m_nNum <= m_nCurrentSheet) {
            return 0;
        }
        return m_aSheetNames.m_pElement[m_nCurrentSheet];
    }

    __forceinline int IsTargetSheet() {
        const char* pName = GetCurrentSheetName();
        if (pName == 0) {
            return 1;
        }
        return (_stricmp(pName, m_szTargetSheet) == 0);
    }

    void ProcessRecord(int nRecordType, int nRecordSize);
};

void CExcelReader::ProcessRecord(int nRecordType, int nRecordSize) {
    if (nRecordType != 0x3C && m_nLastRecordType == 0xFC) {
        ProcessSST();
    }

    int bSkipDispatch = 0;

    switch (nRecordType) {
        case 0x000A:
            if (m_bInWorksheet) {
                if (m_bReadingTargetSheet) {
                    if (CheckSheetComplete(1)) {
                        FinishSheet();
                    }
                }
                if (m_bInWorksheet) {
                    m_nRow = 0;
                    m_nCol = 0;
                    m_cellBuffer.Clear();
                    m_nCurrentSheet++;
                    m_bReadingTargetSheet = IsTargetSheet();
                    if (m_bReadingTargetSheet) {
                        m_nSheetRowCount = 0;
                    }
                    m_bInWorksheet = 0;
                }
            }
            bSkipDispatch = 1;
            break;

        case 0x003C:
            if (m_nLastRecordType == 0xFC) {
                unsigned char* pNew = new unsigned char[m_nSSTSize + nRecordSize];
                if (pNew != 0) {
                    memcpy(pNew, m_pSSTData, m_nSSTSize);
                    memcpy(pNew + m_nSSTSize, m_aBuffer, nRecordSize);
                    delete[] m_pSSTData;
                    m_nSSTSize += nRecordSize;
                    m_pSSTData = pNew;
                }
            }
            break;

        case 0x0085: {
            const char* pName = ReadBiffString(&m_aBuffer[6]);
            int nLen = (int)strlen(pName) + 1;
            char* pCopy = new char[nLen];
            if (pCopy == 0) {
                g_pExoBase->m_pDebug->Assert(0x12f, ".\\CExcelReader.cpp", 0);
            }
            memcpy(pCopy, pName, nLen);
            m_aSheetNames.Add(pCopy);
            m_bReadingTargetSheet = IsTargetSheet();
            if (!m_bReadingTargetSheet) {
                m_nRow = 0;
                m_nCol = 0;
                m_cellBuffer.Clear();
            }
            break;
        }

        case 0x00FC:
            ClearSST();
            m_nSSTSize = nRecordSize;
            m_pSSTData = new unsigned char[nRecordSize];
            if (m_pSSTData != 0) {
                memcpy(m_pSSTData, m_aBuffer, m_nSSTSize);
            }
            break;

        case 0x0809:
            if ((((unsigned int)m_aBuffer[3] << 8) | m_aBuffer[2]) == 0x10) {
                m_bInWorksheet = 1;
            }
            bSkipDispatch = 1;
            break;
    }

    if (nRecordType != 0x3C) {
        m_nLastRecordType = nRecordType;
    }

    if (!bSkipDispatch && m_bReadingTargetSheet) {
        HandleWorksheetRecord(nRecordType, nRecordSize);
    }
}
