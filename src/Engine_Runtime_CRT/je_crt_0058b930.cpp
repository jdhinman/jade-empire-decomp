// Function: je_crt_0058b930
// Address:  0x0058b930 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:30.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b930
/*
 * Notes:
 * Subsystem & Role:
 * Container lookup predicate CUILayoutMap::HasEntry. Delegates a two-key lookup to FindEntry (0x0058B630) and returns 1 if the returned index is not -1 (0xFFFFFFFF), or 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUILayoutMap* instance preserved into FindEntry.
 * - nKey ([esp+0x04]), nSubKey ([esp+0x08]): int lookup keys forwarded to FindEntry.
 * 
 * Algorithm & Side Effects:
 * 1. Forwards (nKey, nSubKey) to FindEntry on this.
 * 2. Compares the result in EAX against -1 and returns 0/1 via xor ecx, ecx; setne cl; mov eax, ecx (ret 0x8).
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 two-argument __thiscall predicate cleanly.
 */

class CUILayoutMap {
public:
    int FindEntry(int nKey, int nSubKey);
    int HasEntry(int nKey, int nSubKey);
};

int CUILayoutMap::HasEntry(int nKey, int nSubKey) {
    return FindEntry(nKey, nSubKey) != -1;
}
