// Function: je_res_00664d00
// Address:  0x00664d00 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:30:29.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664d00
/*
 * Notes:
 * Subsystem: Resource & Scripting / OLE2 Compound Document Excel Workbook Loader (Resource_Scripting.cpp).
 * Role: CExcelDocumentLoader::LoadWorkbook(void* pArg1, void* pArg2) iterates over all stream entries in an opened OLE2 compound storage archive, locates the "Workbook" BIFF8 stream, and dispatches it to the workbook parser.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CExcelDocumentLoader*.
 * - +0x04: int m_bIsOpen (guard flag; returns immediately if 0).
 * - +0x08: COleStorageArchive m_storage (embedded OLE2 archive reader exposing NextEntry, OpenEntry, and CloseEntry).
 * - COleStreamEntry: offset +0x04 stores the null-terminated stream name string m_szName.
 * - pArg1, pArg2: user/callback parameters forwarded to ParseWorkbookStream().
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_bIsOpen == 0.
 * 2. Fetches the first stream entry via m_storage.NextEntry() and loops while non-NULL.
 * 3. Calls m_storage.OpenEntry(pEntry); if the return code is non-negative (>= 0) and strcmp(pEntry->m_szName, "Workbook") == 0, invokes this->ParseWorkbookStream(pEntry, pArg1, pArg2).
 * 4. Always calls m_storage.CloseEntry(pEntry) before advancing via m_storage.NextEntry().
 * 
 * Edge Cases & Modding Notes:
 * - Matches strictly against the case-sensitive BIFF8 stream name "Workbook" (Excel 97-2003); older BIFF5 "Book" streams are ignored.
 * - Continues scanning remaining entries even after parsing a "Workbook" stream, closing every enumerated entry cleanly.
 * - Compiler codegen: MSVC 7.1 spills this into the push ecx slot, holds &m_storage in EBP and pEntry in EBX, and expands strcmp(pEntry->m_szName, "Workbook") inline as a 9-byte repz cmpsb.
 */

#include <string.h>

struct COleStreamEntry {
    int m_nHeader;
    char m_szName[32];
};

class COleStorageArchive {
public:
    COleStreamEntry* NextEntry();
    int OpenEntry(COleStreamEntry* pEntry);
    void CloseEntry(COleStreamEntry* pEntry);
};

class CExcelDocumentLoader {
public:
    int m_nState;
    int m_bIsOpen;
    COleStorageArchive m_storage;

    void ParseWorkbookStream(COleStreamEntry* pEntry, void* pArg1, void* pArg2);
    void LoadWorkbook(void* pArg1, void* pArg2);
};

void CExcelDocumentLoader::LoadWorkbook(void* pArg1, void* pArg2) {
    if (m_bIsOpen == 0) {
        return;
    }

    COleStreamEntry* pEntry = m_storage.NextEntry();
    while (pEntry != 0) {
        if (m_storage.OpenEntry(pEntry) >= 0) {
            if (strcmp(pEntry->m_szName, "Workbook") == 0) {
                ParseWorkbookStream(pEntry, pArg1, pArg2);
            }
        }
        m_storage.CloseEntry(pEntry);
        pEntry = m_storage.NextEntry();
    }
}
