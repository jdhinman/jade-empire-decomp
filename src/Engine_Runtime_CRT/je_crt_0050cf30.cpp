// Function: je_crt_0050cf30
// Address:  0x0050cf30 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:56:16.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cf30
/*
 * Notes:
 * Role & Subsystem:
 * CExoStatTable::GetEntry75() (Engine_Runtime_CRT.cpp, VA 0x0050cf30, 56 bytes) performs a bounds-checked lookup of fixed element index 75 (0x4b) in an Aurora engine dynamic array/table, asserting via CExoDebug when the container holds 75 or fewer elements.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CExoStatTable*`): Container/array instance.
 *   - `+0x04` (`m_nNumEntries`): Signed 32-bit count of active entries.
 *   - `+0x0c` (`m_pEntries`): Pointer to contiguous `uint32_t` element buffer (`&m_pEntries[75]` is `+0x12c`).
 * - `g_pExoBase` (global pointer at `0x0076c588`): Core Aurora engine base singleton.
 *   - `+0x08` (`m_pDebug`): Pointer to `CExoDebug`, whose `Assert(int32_t nLine, const char* szFile, const char* szMessage)` lives at `0x006531f0`.
 * 
 * Algorithm & Edge Cases:
 * Compares `m_nNumEntries` against `75` (`0x4b`). If `m_nNumEntries <= 75`, triggers `g_pExoBase->m_pDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`0x72b`). In both paths, loads and returns `m_pEntries[75]` (`*(m_pEntries + 0x12c)`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` duplicates the two-instruction return epilogue (`mov reg, [esi+0xc]; mov eax, [reg+0x12c]; pop esi; ret`) across both sides of the `jg` branch, allocating `ecx` on the post-assert fallthrough and `edx` on the fast path.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoStatTable {
public:
    unsigned char m_pad00[0x4];
    int32_t m_nNumEntries;
    unsigned char m_pad08[0x4];
    uint32_t* m_pEntries;

    uint32_t GetEntry75();
};

uint32_t CExoStatTable::GetEntry75() {
    if (m_nNumEntries <= 75) {
        g_pExoBase->m_pDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pEntries[75];
}
