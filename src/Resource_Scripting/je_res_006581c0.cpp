// Function: je_res_006581c0
// Address:  0x006581c0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:51:08.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006581c0
/*
 * Notes:
 * C2DAValueTable::GetCellString (55 bytes, __thiscall, 2 stack parameters, ret 0x8) reads a string cell by index from a dual-representation 2DA / resource string table in the Aurora resource/scripting subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `C2DAValueTable*` containing:
 *   - `+0x24` (`m_pEntries`): `SExoStringEntry*` array of 12-byte (0x0C) string entry records used in unpacked mode.
 *   - `+0x2C` (`m_bUsePackedStrings`): `int32_t` mode flag selecting between packed C-string pointers (non-zero) and structured entries (zero).
 *   - `+0x38` (`m_ppPackedStrings`): `const char**` array of null-terminated C-string pointers used in packed mode.
 * - `nIndex` ([esp+0x4]): zero-based signed 32-bit cell index.
 * - `pOutString` ([esp+0x8]): destination `CExoStringValue*` object.
 * 
 * Algorithm and side effects:
 * 1. Tests `m_bUsePackedStrings != 0`.
 * 2. If non-zero, loads `m_ppPackedStrings[nIndex]` and calls `pOutString->AssignCString(...)`.
 * 3. Otherwise computes `&m_pEntries[nIndex]` (`m_pEntries + nIndex * 12`) and calls `pOutString->AssignEntry(...)`.
 * 
 * Edge cases and codegen notes:
 * - Performs no bounds checking or null-pointer guards on `pOutString` or backing arrays; callers validate cell indices beforehand.
 * - Under MSVC 7.1 `/O2`, both branches load `pOutString` into ECX directly from `[esp+0x8]` without callee-saved spills, compute the 12-byte stride with `lea eax, [eax+eax*2]; lea edx, [ecx+eax*4]`, and emit duplicated `ret 8` epilogues.
 */

#include "je_common.h"

struct SExoStringEntry {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
};

class CExoStringValue {
public:
    void AssignCString(const char* sText);
    void AssignEntry(const SExoStringEntry& rEntry);
};

class C2DAValueTable {
public:
    uint8_t m_pad00[0x24];
    SExoStringEntry* m_pEntries;
    uint8_t m_pad28[0x4];
    int32_t m_bUsePackedStrings;
    uint8_t m_pad30[0x8];
    const char** m_ppPackedStrings;

    void GetCellString(int32_t nIndex, CExoStringValue* pOutString);
};

void C2DAValueTable::GetCellString(int32_t nIndex, CExoStringValue* pOutString) {
    if (m_bUsePackedStrings) {
        pOutString->AssignCString(m_ppPackedStrings[nIndex]);
    } else {
        pOutString->AssignEntry(m_pEntries[nIndex]);
    }
}
