// Function: je_crt_004e53a0
// Address:  0x004e53a0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:45:12.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e53a0
/*
 * Notes:
 * Subsystem & Role:
 * `CJournalRecordList::CopyRecordAt` is a `__thiscall` bounds-checked container accessor in `Engine_Runtime_CRT.cpp` that validates an index and output pointer, fetches the indexed record via `GetRecordAt`, copies it into the caller-supplied record object, and returns a boolean success status (`1` or `0`).
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CJournalRecordList`, storing the signed 32-bit element count `m_nCount` at offset `+0x00`.
 * - `nIndex` (`[esp+0x4]`): signed 32-bit zero-based element index.
 * - `pOutRecord` (`[esp+0x8]`): destination `CJournalRecord*` to receive the copied entry.
 * 
 * Algorithm & Side Effects:
 * The method first checks `nIndex < 0`, returning `0` immediately without saving callee-saved registers. It then checks `!pOutRecord` and `nIndex >= m_nCount`, returning `0` on failure. When valid, it calls `this->GetRecordAt(nIndex)`, passes the returned record pointer to `pOutRecord->CopyFrom(...)`, and returns `1`. Only `*pOutRecord` is modified.
 * 
 * Edge Cases & Codegen:
 * Invalid indices (`nIndex < 0` or `nIndex >= m_nCount`) and null `pOutRecord` pointers safely return `0` without calling `GetRecordAt` or `CopyFrom`. Under MSVC 7.1 `/O2`, splitting `if (nIndex < 0) return 0;` prior to checking `pOutRecord` reproduces the shrink-wrapped early return before `push esi`, while the null-pointer and upper-bound checks share the `xor eax, eax; pop esi; ret 8` failure epilogue.
 */

#include "je_common.h"

class CJournalRecord {
public:
    void CopyFrom(const CJournalRecord* pSource);
};

class CJournalRecordList {
public:
    int32_t m_nCount;

    CJournalRecord* GetRecordAt(int32_t nIndex);
    int32_t CopyRecordAt(int32_t nIndex, CJournalRecord* pOutRecord);
};

int32_t CJournalRecordList::CopyRecordAt(int32_t nIndex, CJournalRecord* pOutRecord) {
    if (nIndex < 0) {
        return 0;
    }
    if (!pOutRecord) {
        return 0;
    }
    if (nIndex >= m_nCount) {
        return 0;
    }
    pOutRecord->CopyFrom(GetRecordAt(nIndex));
    return 1;
}
