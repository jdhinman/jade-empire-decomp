// Function: je_res_00661ca0
// Address:  0x00661ca0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:05:25.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661ca0
/*
 * Notes:
 * Function Role & Subsystem:
 * CResArchiveFile::GetResourceSize looks up a 32-byte resource entry record inside an in-memory Aurora archive/key file buffer by resource ID (masking the low 14 bits) and returns the 32-bit size/value field at offset `+0x1C` of that entry.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 1 stack arg, `ret 0x4`): Pointer to the `CResArchiveFile` archive reader object.
 * - `nResId` (`[esp+0x4]`, `uint32_t`): Packed Aurora resource identifier; the low 14 bits (`nResId & 0x3FFF`) index into the archive's entry table.
 * - `m_pHeader` (`this + 0x30`, `CKeyFileHeader*`): Pointer to the loaded archive file header buffer; offset `+0x10` holds `m_nEntryTableOffset`, the byte offset from the header start to the resource entry array.
 * - `CKeyResourceEntry` (32 bytes = `0x20`): Each entry is 8 dwords; offset `+0x1C` holds `m_nResourceSize`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pHeader` (`[ecx+0x30]`).
 * 2. Computes the entry index `nResId & 0x3FFF`, multiplies by 32 (`shl esi, 5`), adds `m_pHeader->m_nEntryTableOffset` (`[eax+0x10]`), and adds the header base pointer `m_pHeader`.
 * 3. Copies the 32-byte `CKeyResourceEntry` by value onto a 32-byte local stack buffer (`sub esp, 0x20`, `rep movsd` with `ecx = 8`) via inline `GetEntry(nResId)`.
 * 4. Loads the final 32-bit field (`m_nResourceSize`, at `[esp+0x24]`, i.e., local offset `+0x1C`) into `eax` and returns.
 * 
 * Edge Cases & Invariants:
 * Assumes `m_pHeader` is non-null and that `(nResId & 0x3FFF)` is within bounds of the archive's entry table; performs no bounds or null-pointer validation.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0x4`, `local_frame=0x20`). Because `GetEntry(nResId)` returns the 32-byte `CKeyResourceEntry` struct by value, MSVC allocates a 32-byte stack temporary (`sub esp, 0x20`), copies all 8 dwords via `rep movsd` even though only the last dword is read, and schedules `mov eax, [ecx+0x30]` before `sub esp, 0x20` while computing the source pointer in `esi`.
 */

#include "je_common.h"

struct CKeyResourceEntry {
    uint32_t m_aFields[7];
    uint32_t m_nResourceSize;
};

struct CKeyFileHeader {
    unsigned char m_pad00[0x10];
    uint32_t m_nEntryTableOffset;
};

class CResArchiveFile {
public:
    unsigned char m_pad00[0x30];
    CKeyFileHeader* m_pHeader;

    CKeyResourceEntry GetEntry(uint32_t nResId) {
        return *reinterpret_cast<CKeyResourceEntry*>(
            reinterpret_cast<char*>(m_pHeader) + m_pHeader->m_nEntryTableOffset +
            (nResId & 0x3FFF) * sizeof(CKeyResourceEntry));
    }

    uint32_t GetResourceSize(uint32_t nResId);
};

uint32_t CResArchiveFile::GetResourceSize(uint32_t nResId) {
    return GetEntry(nResId).m_nResourceSize;
}
