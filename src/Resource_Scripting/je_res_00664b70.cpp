// Function: je_res_00664b70
// Address:  0x00664b70 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:32:34.460Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664b70
/*
 * Notes:
 * CExcelWorkbookReader::ParseWorkbook (VA 0x00664b70, 393 bytes, Resource_Scripting.cpp) parses a Microsoft Excel BIFF7/BIFF8 `.xls` workbook stream used by BioWare's data-table/resource tooling, locating the 16-byte BOF (`0x0809`) header and pumping all subsequent BIFF records through the reader state machine.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): `CExcelWorkbookReader` (`m_stream` at +0x08, `m_nParseFlags` at +0x234, `m_nBiffVersion` at +0x238, `m_pTargetSheetNames` at +0x23C, `m_nNumTargetSheets` at +0x240, `m_nCurrentSheetIndex` at +0x248, `m_szSheetName` at +0x24C, `m_bSheetMatched` at +0x26C, `m_bInWorksheet` at +0x270, `m_nRecordLength` at +0x274, `m_recordBuf` at +0x278, `m_nMatchedRowCount` at +0x4980).
 * - `pFile` (stack +0x04, EBX): Underlying stream/file handle.
 * - `szSheetName` (stack +0x08): Target sheet name copied into `m_szSheetName`.
 * - `nParseFlags` (stack +0x0C): Parsing configuration flags stored into `m_nParseFlags`.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `szSheetName` into `m_szSheetName`, stores `nParseFlags`, resets `m_nCurrentSheetIndex = 0`, and checks whether `GetTargetSheet(0)` is null or matches `m_szSheetName` case-insensitively (`_stricmp`, 0x6b56cc). Resets `m_nMatchedRowCount = 0` when matched.
 * 2. Loops reading 4-byte headers (`Read(pBuf, 2, 2, pFile)`, 0x665340) until BIFF BOF record type `0x0809` with length `16` is found.
 * 3. Reads the 4-byte BOF prefix; if `nSubType > 5`, reads 8 additional bytes and sets `m_nBiffVersion = 8`, else sets `m_nBiffVersion = 7`. Consumes the remaining BOF payload and checks `IsEOF` (0x664f60).
 * 4. Loops `while (ReadNextRecord(pFile, &nRecordType, &nRecordLen))` (0x663510) dispatching each record to `ProcessRecord` (0x664840), finishing with synthetic BIFF EOF record `ProcessRecord(0x0A, 0)`.
 * 
 * Modding & Codegen Notes:
 * Inlining `GetTargetSheet(0)` causes MSVC 7.1 to jump-thread `m_nNumTargetSheets <= 0` directly into the shared `mov eax, 1` block before `_stricmp`, and dead stack parameter slots `[esp+0x18]`/`[esp+0x1c]` are reused for `nRecordLen` and `nRecordType`.
 */

#include "je_common.h"
#include <string.h>

class CExcelStream {
public:
    int Read(void* pBuffer, int nSize, int nCount, void* pFile);
    int IsEOF(void* pFile);
};

class CExcelWorkbookReader {
public:
    unsigned char m_pad00[0x08];
    CExcelStream m_stream;
    unsigned char m_pad0C[0x228];
    int m_nParseFlags;
    int m_nBiffVersion;
    char** m_pTargetSheetNames;
    int m_nNumTargetSheets;
    unsigned char m_pad244[0x04];
    int m_nCurrentSheetIndex;
    char m_szSheetName[0x20];
    int m_bSheetMatched;
    int m_bInWorksheet;
    int m_nRecordLength;
    unsigned char m_recordBuf[0x4708];
    int m_nMatchedRowCount;

    const char* GetTargetSheet(int nIdx) {
        if (nIdx < m_nNumTargetSheets) {
            return m_pTargetSheetNames[nIdx];
        }
        return 0;
    }

    int ReadNextRecord(void* pFile, int* pRecordType, int* pRecordLen);
    void ProcessRecord(int nRecordType, int nRecordLen);

    void ParseWorkbook(void* pFile, const char* szSheetName, int nParseFlags);
};

void CExcelWorkbookReader::ParseWorkbook(void* pFile, const char* szSheetName, int nParseFlags) {
    strcpy(m_szSheetName, szSheetName);
    m_nParseFlags = nParseFlags;
    m_nCurrentSheetIndex = 0;

    const char* pTarget = GetTargetSheet(0);
    m_bSheetMatched = (pTarget == 0) ? 1 : (_stricmp(pTarget, m_szSheetName) == 0);

    if (m_bSheetMatched) {
        m_nMatchedRowCount = 0;
    }
    m_bInWorksheet = 0;

    CExcelStream* pStream = &m_stream;
    unsigned char* pBuf = m_recordBuf;
    do {
        if (pStream->Read(pBuf, 2, 2, pFile) != 4) {
            return;
        }
        m_nBiffVersion = (pBuf[1] << 8) | pBuf[0];
        m_nRecordLength = (pBuf[3] << 8) | pBuf[2];
    } while (m_nBiffVersion != 0x809 || m_nRecordLength != 16);

    int nRead = pStream->Read(pBuf, 2, 2, pFile);
    if (nRead != 4) {
        return;
    }
    int nSubType = (pBuf[3] << 8) | pBuf[2];
    if (nSubType > 5) {
        int nExtra = pStream->Read(pBuf, 8, 1, pFile);
        if (nExtra != 8) {
            return;
        }
        m_nBiffVersion = 8;
        nRead = 12;
    } else {
        m_nBiffVersion = 7;
    }

    int nRemain = m_nRecordLength - nRead;
    if (pStream->Read(pBuf, nRemain, 1, pFile) != nRemain) {
        return;
    }
    if (m_stream.IsEOF(pFile)) {
        return;
    }

    int nRecordLen;
    int nRecordType;
    while (ReadNextRecord(pFile, &nRecordType, &nRecordLen)) {
        ProcessRecord(nRecordType, nRecordLen);
    }
    ProcessRecord(0x0A, 0);
}
