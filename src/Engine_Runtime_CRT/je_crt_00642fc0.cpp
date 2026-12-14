// Function: je_crt_00642fc0
// Address:  0x00642fc0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:17.833Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642fc0
/*
 * Notes:
 * BioWare Aurora Engine resource policy selector `CResourceTypePolicy::GetPriorityByte(unsigned short nResType)` (21 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Selects one of two byte-sized configuration/priority values (`+0x01` or `+0x02`) depending on whether an Aurora resource type ID (`nResType`, 16-bit unsigned) falls below or at/above threshold `0x3000`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CResourceTypePolicy*` instance.
 *   - `+0x01`: `unsigned char m_nLowRangeByte` — returned when `nResType < 0x3000`.
 *   - `+0x02`: `unsigned char m_nHighRangeByte` — returned when `nResType >= 0x3000`.
 * - `nResType` (`[esp+0x4]`): 16-bit unsigned resource type code.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `WORD PTR [esp+0x4]` against `0x3000` using an unsigned comparison (`jae`).
 * 2. Returns `m_nLowRangeByte` in `al` if `< 0x3000`, else returns `m_nHighRangeByte` in `al`, cleaning 4 bytes of stack (`ret 0x4`). Pure read-only accessor.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits `cmp WORD PTR [esp+4], 0x3000; jae` directly on the 16-bit stack slot with two inline `mov al, [ecx+imm8]; ret 4` returns (6/6 instructions exact).
 */

class CResourceTypePolicy
{
public:
    unsigned char m_nFlags;
    unsigned char m_nLowRangeByte;
    unsigned char m_nHighRangeByte;
    unsigned char GetPriorityByte(unsigned short nResType);
};
unsigned char CResourceTypePolicy::GetPriorityByte(unsigned short nResType)
{
    if (nResType < 0x3000)
    {
        return m_nLowRangeByte;
    }
    return m_nHighRangeByte;
}
