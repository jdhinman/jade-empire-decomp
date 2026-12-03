// Function: je_render_005d8390
// Address:  0x005d8390 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:27:18.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8390
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall binary search / insertion-index lookup method (VA 0x005D8390, 133 bytes, 2 stack args, ret 0x8) on a sorted array container with element pointer buffer at offset +0x08 (`void **m_pElements`) and signed 32-bit element count at offset +0x0C (`int32_t m_nCount`). Takes a search key (`const void *key` at `[esp+0x14]`) and an output boolean pointer (`bool *found` at `[esp+0x18]`). Performs a signed binary search over `[low, high] = [0, m_nCount - 1]` using midpoint `(low + high) >> 1` (`sar esi, 1`) and the __cdecl comparator `je_render_005d7fc0(key, elem)`. When `low < high` exits and `low == high`, it performs one final comparison at `m_pElements[low]`: returning `low + 1` if `cmp > 0`, setting `*found = true` and returning `low` if `cmp == 0`, or returning `low` unchanged if `cmp < 0` (the sorted insertion point). Edge cases: when `m_nCount <= 0`, `high < 0` skips both the loop and `low == high` check and returns `0` without modifying `*found`; callers are responsible for initializing `*found = false` before calling since the function only writes `1` on an exact match. Codegen rationale: declaring `low` before `high` fixes the `lea esi, [edi+ebx*1]` operand order, and evaluating `m_pElements[idx]` through inline `GetAt`/`Compare` helpers coalesces the base pointer and element load into `eax` so `key` allocates to `ecx` and `found` allocates to `edx` across both hit epilogues.
 */

#include "je_common.h"

extern int32_t je_render_005d7fc0(const void *key, const void *elem);

struct SortedPointerArray {
    uint32_t m_nField00;
    uint32_t m_nField04;
    void **m_pElements;
    int32_t m_nCount;

    inline void *GetAt(int32_t index) const { return m_pElements[index]; }
    inline int32_t Compare(const void *a, const void *b) const { return je_render_005d7fc0(a, b); }
    int32_t sub_005d8390(const void *key, bool *found);
};

int32_t SortedPointerArray::sub_005d8390(const void *key, bool *found) {
    int32_t low = 0;
    int32_t high = m_nCount - 1;
    while (low < high) {
        int32_t mid = (low + high) >> 1;
        int32_t cmp = Compare(key, GetAt(mid));
        if (cmp < 0) {
            high = mid - 1;
        } else if (cmp > 0) {
            low = mid + 1;
        } else {
            *found = true;
            return mid;
        }
    }
    if (low == high) {
        int32_t cmp = Compare(key, GetAt(low));
        if (cmp >= 0) {
            if (cmp > 0) {
                return low + 1;
            }
            *found = true;
        }
    }
    return low;
}
