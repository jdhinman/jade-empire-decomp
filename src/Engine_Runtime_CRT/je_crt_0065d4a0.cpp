// Function: je_crt_0065d4a0
// Address:  0x0065d4a0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:56:33.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065d4a0
/*
 * Notes:
 * Subsystem & Role:
 * `CExoResTypeTable::GetResTypeFromExtension` maps a resource file extension string to its 16-bit Aurora resource type ID (`RESTYPE`) in `Engine_Runtime_CRT.cpp` (called by `CExoResMan` at `0x655b70`). It performs a linear scan over the table's registered extension entries and returns the matching `unsigned short` resource type or the fallback sentinel entry.
 * 
 * Parameters & Key Offsets:
 * - `__thiscall` method taking `const CExoString& sExtension` (callee cleans 4 bytes via `ret 0x4`) and returning `unsigned short` in `ax`.
 * - `CExoResTypeTable` layout:
 *   - `+0x18`: `int m_nEntryCount` (number of registered resource extension entries)
 *   - `+0x1C`: `unsigned short* m_pResTypes` (array of 16-bit `RESTYPE` values; index `100` at byte offset `+0xC8` stores the invalid/default sentinel)
 *   - `+0x20`: `CResExtensionEntry* m_pExtensions` (array of 12-byte extension entries, stride `0xC`)
 * - Callee: `CResExtensionEntry::CompareNoCase(const CExoString&)` (`0x654780`).
 * 
 * Algorithm, Edge Cases & Codegen:
 * - Iterates `i` from `0` to `m_nEntryCount - 1`, calling `m_pExtensions[i].CompareNoCase(sExtension)` on each 12-byte entry.
 * - On the first non-zero match, immediately returns `m_pResTypes[i]`.
 * - If `m_nEntryCount <= 0` or no entry matches, returns the fallback sentinel `m_pResTypes[100]` (`WORD PTR [ecx+0xc8]`).
 * - MSVC 7.1 `/O2 /G7` maintains `i` in `edi` (`add edi, 1`), the `0xC`-byte offset in `ebx` (`add ebx, 0xc`), caches `sExtension` in `ebp` inside the loop guard, and emits separate return epilogues for the match and fallback paths.
 */

#include "je_common.h"

class CResExtensionEntry {
public:
    CExoString m_sExtension;
    int m_nReserved;

    int CompareNoCase(const CExoString& sOther);
};

class CExoResTypeTable {
public:
    unsigned char m_pad00[0x18];
    int m_nEntryCount;
    unsigned short* m_pResTypes;
    CResExtensionEntry* m_pExtensions;

    unsigned short GetResTypeFromExtension(const CExoString& sExtension);
};

unsigned short CExoResTypeTable::GetResTypeFromExtension(const CExoString& sExtension) {
    for (int i = 0; i < m_nEntryCount; i++) {
        if (m_pExtensions[i].CompareNoCase(sExtension)) {
            return m_pResTypes[i];
        }
    }
    return m_pResTypes[100];
}
