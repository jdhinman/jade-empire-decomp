// Function: je_crt_00439030
// Address:  0x00439030 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:54:36.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439030
/*
 * Notes:
 * CExoEntryArrayList::AddFields (0x00439030, Engine_Runtime_CRT.cpp) is a 65-byte __thiscall convenience wrapper on a CExoArrayList of 24-byte entries (`SExoArrayEntry24`) that constructs an entry on the stack from six 32-bit arguments and forwards it by const reference to `AppendEntry` (0x00438490).
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CExoEntryArrayList` (passed unmodified to `AppendEntry`).
 * - Accepts six 32-bit stack arguments (`f0`..`f5`, 24 bytes total at `[esp+0x1c]`..`[esp+0x30]` after `sub esp, 0x18`), cleaned by the callee via `ret 0x18`.
 * - Local `SExoArrayEntry24` occupies 24 bytes (`0x18`) at `[esp+0x00]`..`[esp+0x14]`.
 * 
 * Algorithm & Side Effects:
 * - Initializes the stack-allocated `SExoArrayEntry24` with the six field values in constructor order.
 * - Passes `&entry` to `CExoEntryArrayList::AppendEntry(const SExoArrayEntry24&)` (0x00438490), which grows the backing array if needed (exobase.h:1916) and appends the new entry.
 * 
 * Codegen Notes:
 * - MSVC 7.1 `/O2` interleaves the six `eax`/`edx` stack loads and stores into the 24-byte local frame, schedules the final store (`mov DWORD PTR [esp+0x18], edx`) after `lea eax, [esp]; push eax`, and cleans up with `add esp, 0x18; ret 0x18` (`stack_delta == 0`).
 */

#include "je_common.h"

struct SExoArrayEntry24 {
    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
    uint32_t m_nField3;
    uint32_t m_nField4;
    uint32_t m_nField5;

    SExoArrayEntry24(uint32_t f0, uint32_t f1, uint32_t f2,
                     uint32_t f3, uint32_t f4, uint32_t f5)
        : m_nField0(f0), m_nField1(f1), m_nField2(f2),
          m_nField3(f3), m_nField4(f4), m_nField5(f5)
    {
    }
};

class CExoEntryArrayList {
public:
    void AppendEntry(const SExoArrayEntry24& rEntry);
    void AddFields(uint32_t f0, uint32_t f1, uint32_t f2,
                   uint32_t f3, uint32_t f4, uint32_t f5);
};

void CExoEntryArrayList::AddFields(uint32_t f0, uint32_t f1, uint32_t f2,
                                   uint32_t f3, uint32_t f4, uint32_t f5)
{
    SExoArrayEntry24 entry(f0, f1, f2, f3, f4, f5);
    AppendEntry(entry);
}
