// Function: je_res_00657860
// Address:  0x00657860 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:39:46.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657860
/*
 * Notes:
 * Role & Subsystem:
 * Unique-insertion helper method (`CScriptResourceManager::AddUniqueEntry`) in `Resource_Scripting.cpp` that inserts a 12-byte `CScriptResourceEntry` into the embedded `CExoArrayList`-style dynamic array at `this + 0x64` only when an equal entry is not already present.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 4 bytes via `ret 0x4`): pointer to `CScriptResourceManager`.
 * - `entry` (`[esp+0xC]` after saving `esi`/`edi`, `const CScriptResourceEntry&`): reference to a 12-byte resource entry record (`0xC` bytes per element, verified by the `add ebx, 0xc` stride in `Contains`).
 * - `this + 0x64`: `m_aEntries` (`CScriptResourceArray` / `CExoArrayList<CScriptResourceEntry>`), with `m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, and `m_pElements` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * Computes the address of `m_aEntries` (`this + 0x64`) and calls `Contains(entry)` (`0x00656BA0`), which linearly scans `m_pElements[0..m_nNum-1]` comparing each 12-byte element via `operator==` (`0x00653860`) and returns the match count. If `Contains` returns `0`, invokes `Add(entry)` (`0x00478F30`, from `exobase.h`) to append the entry (growing the backing buffer if needed). If the entry already exists, returns immediately without modifying the array.
 * 
 * Edge Cases & Invariants:
 * Preserves set uniqueness in `m_aEntries` under `CScriptResourceEntry::operator==`. Safe on an empty array (`m_nNum <= 0`), in which case `Contains` immediately returns `0` and `Add` performs the initial allocation and insertion.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `entry` is cached in `EDI` and `&this->m_aEntries` (`lea esi, [ecx+0x64]`) is cached in `ESI` across the two `__thiscall` calls. The conditional branch (`test eax, eax; jne epilogue`) skips the second `push edi; mov ecx, esi; call` and shares the `pop edi; pop esi; ret 0x4` epilogue with zero stack frame overhead.
 */

#include "je_common.h"

struct CScriptResourceEntry {
    uint32_t m_nId;
    uint32_t m_nType;
    uint32_t m_nFlags;
};

class CScriptResourceArray {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    CScriptResourceEntry* m_pElements;

    int32_t Contains(const CScriptResourceEntry& entry);
    void Add(const CScriptResourceEntry& entry);
};

class CScriptResourceManager {
public:
    unsigned char m_aHeader[0x64];
    CScriptResourceArray m_aEntries;

    void AddUniqueEntry(const CScriptResourceEntry& entry);
};

void CScriptResourceManager::AddUniqueEntry(const CScriptResourceEntry& entry) {
    if (!m_aEntries.Contains(entry)) {
        m_aEntries.Add(entry);
    }
}
