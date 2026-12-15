// Function: je_render_005ebf80
// Address:  0x005ebf80 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:55.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebf80
/*
 * Notes:
 * CAurRenderList::SortEntries() (Aurora_Renderer_D3D9.cpp, __thiscall, 24 bytes) sorts the render list's contiguous array of 4-byte entry pointers in place using the C runtime `qsort` function with comparator `CompareRenderEntries` (0x005e6c30).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CAurRenderList*`, passed in `ecx`):
 *   - `+0x04`: `void** m_pElements` (base pointer of the pointer array).
 *   - `+0x08`: `size_t m_nCount` (number of elements in the array).
 * - Callees: CRT `qsort` (`0x006b3af0`, `__cdecl`) and comparator `CompareRenderEntries` (`0x005e6c30`, `int __cdecl (const void*, const void*)`).
 * 
 * Algorithm & Side Effects:
 * Delegates directly to `qsort(m_pElements, m_nCount, 4, CompareRenderEntries)`, reordering the pointer array in place. Safe when `m_nCount <= 1` (handled internally by CRT `qsort`).
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the compiler emits no stack frame: it loads `m_nCount` into `eax` and `m_pElements` into `ecx`, pushes the comparator address, element size `4`, `eax`, and `ecx`, calls `qsort`, cleans up 16 bytes (`add esp, 0x10`), and returns.
 */

#include <stddef.h>

extern "C" {
    void qsort(void* base, size_t num, size_t width, int (__cdecl *compare)(const void*, const void*));
}

int __cdecl CompareRenderEntries(const void* pA, const void* pB);

class CAurRenderList {
public:
    unsigned int m_nPad00;
    void** m_pElements;
    size_t m_nCount;

    void SortEntries();
};

void CAurRenderList::SortEntries() {
    qsort(m_pElements, m_nCount, sizeof(void*), CompareRenderEntries);
}
