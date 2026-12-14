// Function: je_game_00469360
// Address:  0x00469360 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:48.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00469360
/*
 * Notes:
 * CEntryLookup::HasEntry tests whether a given integer key exists in the lookup table by delegating to CEntryLookup::FindEntry and converting the returned pointer into a normalized boolean integer (1 if found, 0 if null). The method uses the __thiscall convention with this passed in ecx and a single 32-bit stack parameter nKey cleaned via ret 0x4.
 * 
 * It forwards nKey directly to FindEntry(nKey) on the same this pointer, then normalizes the non-zero/zero pointer result in eax to 1 or 0 without branching. There are no struct field accesses or side effects beyond those performed by FindEntry.
 * 
 * Under MSVC 7.1 /O2, the expression FindEntry(nKey) != 0 compiles directly to the branchless three-instruction idiom neg eax; sbb eax, eax; neg eax followed by ret 0x4, matching all 7 instructions of the original 19-byte function.
 */

class CEntryLookup {
public:
    void* FindEntry(int nKey);
    int HasEntry(int nKey);
};

int CEntryLookup::HasEntry(int nKey) {
    return FindEntry(nKey) != 0;
}
