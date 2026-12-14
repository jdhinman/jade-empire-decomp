// Function: je_crt_0065e610
// Address:  0x0065e610 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:57.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e610
/*
 * Notes:
 * CExoResourceLoader::ResetState clears five consecutive 32-bit state fields on the object and returns 1 (success).
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora Exo utility / loader subsystem (__thiscall, takes no explicit arguments, returns int 1).
 * 
 * Key Struct Layout & Offsets:
 * - Five contiguous 32-bit fields at +0x28, +0x2C, +0x30, +0x34, and +0x38 (m_nStateA through m_nStateE), all zeroed in ascending offset order.
 * 
 * Algorithm & Side Effects:
 * - Zeroes eax via xor eax, eax and writes 0 to offsets +0x28..+0x38 sequentially, then loads 1 into eax and returns.
 * - No heap allocations, external calls, or side effects outside the five cleared fields.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), five sequential zero assignments to contiguous 32-bit member fields reuse a single xor eax, eax register rather than emitting rep stosd (below the memset threshold) and conclude with mov eax, 1; ret, matching all 8 instructions identically.
 */

class CExoResourceLoader {
public:
    unsigned char m_pad00[0x28];
    int m_nStateA;
    int m_nStateB;
    int m_nStateC;
    int m_nStateD;
    int m_nStateE;

    int ResetState();
};

int CExoResourceLoader::ResetState()
{
    m_nStateA = 0;
    m_nStateB = 0;
    m_nStateC = 0;
    m_nStateD = 0;
    m_nStateE = 0;
    return 1;
}
