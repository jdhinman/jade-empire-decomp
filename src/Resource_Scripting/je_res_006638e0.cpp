// Function: je_res_006638e0
// Address:  0x006638e0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:54:34.654Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006638e0
/*
 * Notes:
 * Subsystem & Role:
 * CScriptTableManager::GetFirstEntryMaxIndex() is a bounds-safe query accessor in Resource_Scripting.cpp. When the manager contains at least one entry, it returns the maximum valid zero-based value index of the first entry (m_nValueCount - 1), clamped at 0 if the count is non-positive; otherwise it returns 0.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, 32-bit signed int return in EAX, plain ret).
 * - CScriptTableManager layout:
 *   - +0x4970: CScriptEntry* m_pEntries (pointer to entry array/head; valid when m_nEntryCount > 0).
 *   - +0x4974: int m_nEntryCount (signed count of entries).
 * - CScriptEntry layout:
 *   - +0x04: int m_nValueCount.
 * 
 * Algorithm & Side Effects:
 * Initializes nResult = 0. If this->m_nEntryCount > 0, dereferences this->m_pEntries->m_nValueCount, subtracts 1, and clamps any negative result to 0 before returning. Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) hoists xor eax, eax ahead of the entry-count check (cmp [ecx+0x4974], eax; jle ret) because nResult is initialized to 0 before the branch, and lowers the ternary clamp (nIndex < 0) ? 0 : nIndex into a branchless sign-flag mask (sub eax, 1; mov ecx, 0; sets cl; sub ecx, 1; and eax, ecx).
 */

struct CScriptEntry {
    int m_nKey;
    int m_nValueCount;
};

class CScriptTableManager {
public:
    int GetFirstEntryMaxIndex();

    unsigned char m_pad00[0x4970];
    CScriptEntry* m_pEntries;
    int m_nEntryCount;
};

int CScriptTableManager::GetFirstEntryMaxIndex() {
    int nResult = 0;
    if (m_nEntryCount > 0) {
        int nIndex = m_pEntries->m_nValueCount - 1;
        nResult = (nIndex < 0) ? 0 : nIndex;
    }
    return nResult;
}
