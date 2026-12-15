// Function: je_res_00658200
// Address:  0x00658200 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:51:34.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658200
/*
 * Notes:
 * Subsystem & Role:
 * Dual-mode string entry accessor (`CResourceStringTable::GetEntryString`, `__thiscall`, 55 bytes) in `Resource_Scripting.cpp`. Populates an output `CExoStringRecord` (`pOutString`) from either a flat array of raw C-string pointers or a packed array of 12-byte `CExoStringRecord` objects depending on the table's storage mode flag.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX`): pointer to `CResourceStringTable` with key fields:
 *   - `+0x20`: `CExoStringRecord* m_pStringRecords` (array of 12-byte string records used when `m_bUseRawPointers == 0`).
 *   - `+0x2C`: `int32_t m_bUseRawPointers` (mode selector; non-zero selects raw pointer array at `+0x34`).
 *   - `+0x34`: `const char** m_ppRawStrings` (array of 4-byte C-string pointers used when `m_bUseRawPointers != 0`).
 * - `nIndex` (`[esp+0x4]`): zero-based table row index (unchecked; callers must ensure bounds).
 * - `pOutString` (`[esp+0x8]`): destination `CExoStringRecord*` passed as `this` (`ECX`) to the assignment helper.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `m_bUseRawPointers != 0`.
 * 2. If non-zero, loads `m_ppRawStrings[nIndex]` (4-byte stride) and invokes `pOutString->AssignFromCString(...)` (`0x6537b0`).
 * 3. Otherwise, computes `&m_pStringRecords[nIndex]` (12-byte stride via `lea eax, [eax+eax*2]; lea edx, [ecx+eax*4]`) and invokes `pOutString->AssignFromRecord(...)` (`0x653700`).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy` with zero callee-saved registers and no local stack frame, duplicating `ret 0x8` at the end of both `if`/`else` arms to avoid an extra unconditional jump.
 */

#include "je_common.h"

class CExoStringRecord {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    void AssignFromCString(const char* sSource);
    void AssignFromRecord(const CExoStringRecord* pSource);
};

class CResourceStringTable {
public:
    unsigned char m_pad00[0x20];
    CExoStringRecord* m_pStringRecords;
    unsigned char m_pad24[0x08];
    int32_t m_bUseRawPointers;
    int32_t m_nReserved30;
    const char** m_ppRawStrings;

    void GetEntryString(int32_t nIndex, CExoStringRecord* pOutString);
};

void CResourceStringTable::GetEntryString(int32_t nIndex, CExoStringRecord* pOutString) {
    if (m_bUseRawPointers != 0) {
        pOutString->AssignFromCString(m_ppRawStrings[nIndex]);
    } else {
        pOutString->AssignFromRecord(&m_pStringRecords[nIndex]);
    }
}
