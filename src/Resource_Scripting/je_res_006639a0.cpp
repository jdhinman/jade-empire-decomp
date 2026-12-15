// Function: je_res_006639a0
// Address:  0x006639a0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:02:09.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006639a0
/*
 * Notes:
 * Retrieves a string entry by zero-based index from the primary scripting string table (`CScriptCompiler::GetTableEntryString`), converting to a one-based internal table slot and assigning either the matched entry or an empty string into the caller-provided `CExoString` output buffer.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CScriptCompiler` (or scripting resource table manager).
 *   - `+0x4970` (`m_pStringTables`): pointer to `CStringTable` (first element of table array), containing `const char** m_ppStrings` at `+0x00` and `int m_nCount` at `+0x04`.
 *   - `+0x4974` (`m_nStringTableCount`): count of loaded string tables; must be `> 0` before dereferencing `m_pStringTables`.
 * - `nIndex` (`[esp+0x4]`): zero-based requested entry index (shifted by `+1` to skip slot 0).
 * - `pOutString` (`[esp+0x8]`): output `CExoString` pointer receiving the copied string via `CExoString::operator=(const char*)`.
 * 
 * Algorithm & Edge Cases:
 * - Computes `nSlot = nIndex + 1`.
 * - Validates `m_nStringTableCount > 0`, `nSlot >= 1` (preventing negative indices and slot 0), and `nSlot < m_pStringTables->m_nCount`.
 * - Loads `pText = m_pStringTables->m_ppStrings[nSlot]`; if non-null, assigns `*pOutString = pText` and returns immediately.
 * - On any out-of-bounds index, empty table list, or null slot pointer, assigns the empty string literal `""` to `*pOutString`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` computes `add eax, 1` upfront before the four short-circuit guards, reuses `ecx` for `m_pStringTables` then `m_ppStrings`, and emits separate `call CExoString::operator=; ret 0x8` sequences for the hit and fallback paths rather than merging the call.
 */

#include "je_common.h"

class CExoStringEx {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringEx& operator=(const char* sText);
};

struct CStringTable {
    const char** m_ppStrings;
    int m_nCount;
};

class CScriptCompiler {
public:
    unsigned char m_pad00[0x4970];
    CStringTable* m_pStringTables; // +0x4970
    int m_nStringTableCount;       // +0x4974

    void GetTableEntryString(int nIndex, CExoStringEx* pOutString);
};

void CScriptCompiler::GetTableEntryString(int nIndex, CExoStringEx* pOutString) {
    int nSlot = nIndex + 1;
    if (m_nStringTableCount > 0 && nSlot >= 1 && nSlot < m_pStringTables->m_nCount) {
        const char* pText = m_pStringTables->m_ppStrings[nSlot];
        if (pText != 0) {
            *pOutString = pText;
            return;
        }
    }
    *pOutString = "";
}
