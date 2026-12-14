// Function: je_crt_0051b2b0
// Address:  0x0051b2b0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:10.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b2b0
/*
 * Notes:
 * Subsystem & Role:
 * UI widget list sort dispatcher CUIWidgetList::SortByOrder. Selects between two static comparison callbacks (0x0051B0C0 for non-zero / ascending and 0x0051B0D0 for zero / descending) and tail-calls SortWithComparator (0x0051B260).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIWidgetList* instance preserved across the tail jump.
 * - bAscending ([esp+0x04]): int flag selecting the comparator function pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Tests bAscending against 0, pre-writing CompareWidgetsAscending (0x0051B0C0) into [esp+0x04] and overwriting it with CompareWidgetsDescending (0x0051B0D0) if bAscending == 0.
 * 2. Tail-jumps directly to SortWithComparator (0x0051B260).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 compiles the ternary comparator argument into a branchless-style speculative store plus sibling tail jump, matching all 5 instructions cleanly.
 */

typedef int (__cdecl *CompareWidgetsFn)(const void* pA, const void* pB);
extern int __cdecl CompareWidgetsAscending(const void* pA, const void* pB);
extern int __cdecl CompareWidgetsDescending(const void* pA, const void* pB);

class CUIWidgetList {
public:
    void SortWithComparator(CompareWidgetsFn pfnCompare);
    void SortByOrder(int bAscending);
};

void CUIWidgetList::SortByOrder(int bAscending) {
    if (bAscending != 0) {
        SortWithComparator(CompareWidgetsAscending);
    } else {
        SortWithComparator(CompareWidgetsDescending);
    }
}
