// Function: je_res_006634f0
// Address:  0x006634f0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:08:44.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006634f0
/*
 * Notes:
 * CResManCache::GetLastValidIndex returns m_nEntryCount - 1 clamped to a minimum of 0, preventing a negative index when the container is empty.
 * 
 * Subsystem & Parameters:
 * - Part of the resource manager / cache subsystem (__thiscall, takes no explicit arguments, returns int).
 * 
 * Key Struct Layout & Offsets:
 * - +0x4974: m_nEntryCount (signed 32-bit int count).
 * 
 * Algorithm & Side Effects:
 * - Computes nIndex = m_nEntryCount - 1 and returns 0 if nIndex < 0, otherwise nIndex.
 * - Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), returning (nIndex < 0) ? 0 : nIndex compiles to a branchless sign-mask idiom: sub eax, 1; mov ecx, 0; sets cl; sub ecx, 1; and eax, ecx; ret (using mov ecx, 0 instead of xor ecx, ecx to preserve SF from sub eax, 1), matching all 7 instructions identically.
 */

class CResManCache {
public:
    unsigned char m_pad00[0x4974];
    int m_nEntryCount;

    int GetLastValidIndex();
};

int CResManCache::GetLastValidIndex()
{
    int nIndex = m_nEntryCount - 1;
    return (nIndex < 0) ? 0 : nIndex;
}
