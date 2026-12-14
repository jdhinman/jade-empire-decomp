// Function: je_crt_004051e0
// Address:  0x004051e0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:35:11.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004051e0
/*
 * Notes:
 * Role & Subsystem:
 * CRecordLookupTable::GetRecordFieldValue (0x004051e0, 54 bytes) looks up a record in a contiguous table of 0x50-byte (80-byte) entries using a two-key lookup helper (0x00405020) and returns the 32-bit field at offset +0x24 of the matched record, falling back to record 0's +0x24 field when the lookup fails or returns an out-of-range index. Called by gameplay logic at 0x004b7820 and 0x004bc7f0.
 * 
 * Parameters & Struct Layout:
 * - this (CRecordLookupTable*, ECX):
 *   - +0x00: CTableRecord* m_pRecords — pointer to array of 80-byte (`sizeof(CTableRecord) == 0x50`) table entries.
 *   - +0x04: int m_nRecordCount — signed number of records in m_pRecords.
 * - CTableRecord (size 0x50):
 *   - +0x24: int m_nFieldValue — 32-bit field returned by this accessor.
 * - nPrimaryKey (int, [esp+0x4]) & nSecondaryKey (int, [esp+0x8]): two lookup keys forwarded to `FindRecordIndex(nPrimaryKey, nSecondaryKey)` at 0x00405020.
 * - Return value (int in EAX): `m_pRecords[nIndex].m_nFieldValue` if `0 <= nIndex < m_nRecordCount`, otherwise `m_pRecords[0].m_nFieldValue`.
 * 
 * Algorithm & Edge Cases:
 * 1. Calls `nIndex = FindRecordIndex(nPrimaryKey, nSecondaryKey)` (0x00405020).
 * 2. Validates `nIndex >= 0 && nIndex < m_nRecordCount` using signed comparisons (`test eax, eax; jl` and `cmp eax, [esi+4]; jge`).
 * 3. If valid, scales `nIndex` by 80 (`lea edx, [eax+eax*4]; shl edx, 4`) and returns `[m_pRecords + nIndex*0x50 + 0x24]`.
 * 4. Otherwise returns the default entry value at `[m_pRecords + 0x24]` (assumes record 0 exists as a default sentinel).
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) preserves `this` in ESI across the 0x00405020 call, decomposes the 0x50-byte struct stride into `*5` (`lea edx, [eax+eax*4]`) followed by `<<4` (`shl edx, 0x4`), and emits separate inline `pop esi; ret 0x8` epilogues for the in-bounds and fallback paths.
 */

#include "je_common.h"

struct CTableRecord {
    unsigned char m_pad00[0x24];
    int m_nFieldValue;
    unsigned char m_pad28[0x28];
};

class CRecordLookupTable {
public:
    CTableRecord* m_pRecords;
    int m_nRecordCount;

    int FindRecordIndex(int nPrimaryKey, int nSecondaryKey);
    int GetRecordFieldValue(int nPrimaryKey, int nSecondaryKey);
};

int CRecordLookupTable::GetRecordFieldValue(int nPrimaryKey, int nSecondaryKey) {
    int nIndex = FindRecordIndex(nPrimaryKey, nSecondaryKey);
    if (nIndex >= 0 && nIndex < m_nRecordCount) {
        return m_pRecords[nIndex].m_nFieldValue;
    }
    return m_pRecords[0].m_nFieldValue;
}
