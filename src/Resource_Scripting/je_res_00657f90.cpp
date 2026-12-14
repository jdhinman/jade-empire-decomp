// Function: je_res_00657f90
// Address:  0x00657f90 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:56:57.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657f90
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine 2DA table lookup method C2DA::GetColumnIndex (Resource_Scripting.cpp). Resolves a case-insensitive column label string to its zero-based column index in a loaded 2-Dimensional Array (2DA) table, with a single-entry MRU cache for repeated lookups of the same column name.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): C2DA* table instance with:
 *   - +0x2C: int m_nNumColumns (total column count).
 *   - +0x3C: CExoString* m_pColumnLabels (array of 12-byte CExoString column headers for standard text-loaded 2DAs).
 *   - +0x48: int m_bFastLookup (non-zero when binary/fast string table pointers are populated).
 *   - +0x50: const char** m_ppColumnNames (array of raw C-string column header pointers used in fast lookup mode).
 *   - +0x64: CExoString m_sLastColumnName (cached most recently queried column name).
 *   - +0x7C: int m_nLastColumnIndex (cached result index, or -1 if not found).
 * - sColumnName ([esp+0x08]): const CExoString& column label to find.
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_sLastColumnName.CStr() against sColumnName.CStr() using _stricmp; on a cache hit, immediately returns m_nLastColumnIndex.
 * 2. Otherwise linearly scans 0..m_nNumColumns-1: in fast-lookup mode compares m_ppColumnNames[i] via _stricmp; in standard mode calls m_pColumnLabels[i].CompareNoCase(sColumnName) with 12-byte element stride.
 * 3. If the loop exhausts m_nNumColumns without a match, sets nIndex = -1 (or esi, 0xffffffff).
 * 4. Updates the cache (m_sLastColumnName = sColumnName; m_nLastColumnIndex = nIndex) and returns nIndex.
 * 
 * Compiler Codegen Notes:
 * Declaring int nIndex = 0 at function entry gives the exact MSVC 7.1 callee-saved register assignment (EDI = this, ESI = nIndex, EBP = &sColumnName, EBX = 12-byte stride offset) under /G7 tuning.
 */

extern "C" int __cdecl _stricmp(const char* szA, const char* szB);

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nPadding;

    const char* CStr() const;
    int CompareNoCase(const CExoString& sOther) const;
    CExoString& operator=(const CExoString& sOther);
};

class C2DA {
public:
    unsigned char m_pad00[0x2c];
    int m_nNumColumns;
    unsigned char m_pad30[0xc];
    CExoString* m_pColumnLabels;
    unsigned char m_pad40[0x8];
    int m_bFastLookup;
    unsigned char m_pad4c[0x4];
    const char** m_ppColumnNames;
    unsigned char m_pad54[0x10];
    CExoString m_sLastColumnName;
    unsigned char m_pad70[0xc];
    int m_nLastColumnIndex;

    int GetColumnIndex(const CExoString& sColumnName);
};

int C2DA::GetColumnIndex(const CExoString& sColumnName) {
    int nIndex = 0;
    if (_stricmp(m_sLastColumnName.CStr(), sColumnName.CStr()) == 0) {
        return m_nLastColumnIndex;
    }

    if (m_bFastLookup) {
        for (nIndex = 0; nIndex < m_nNumColumns; nIndex++) {
            if (_stricmp(m_ppColumnNames[nIndex], sColumnName.CStr()) == 0) {
                break;
            }
        }
    } else {
        for (nIndex = 0; nIndex < m_nNumColumns; nIndex++) {
            if (m_pColumnLabels[nIndex].CompareNoCase(sColumnName)) {
                break;
            }
        }
    }

    if (nIndex >= m_nNumColumns) {
        nIndex = -1;
    }

    m_sLastColumnName = sColumnName;
    m_nLastColumnIndex = nIndex;
    return nIndex;
}
