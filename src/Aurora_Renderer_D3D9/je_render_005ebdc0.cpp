// Function: je_render_005ebdc0
// Address:  0x005ebdc0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:36.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebdc0
/*
 * Notes:
 * CRenderEntryArray::SortEntries is a __thiscall sorting helper (BioWare Aurora D3D9 renderer subsystem, VA 0x005ebdc0, 24 bytes) that sorts an internal array of 4-byte pointers/handles in place using the CRT qsort routine (0x006b3af0) with a fixed comparator callback (0x005e6be0).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CRenderEntryArray (or CExoArrayList-like wrapper):
 *   - +0x04: m_pElements (base pointer to array of 4-byte element pointers).
 *   - +0x08: m_nCount (number of elements in the array).
 * - No stack arguments; void return.
 * 
 * Algorithm & Side Effects:
 * Loads m_nCount from [this + 0x08] into EAX and m_pElements from [this + 0x04] into ECX, then invokes CRT `qsort(m_pElements, m_nCount, 4, CompareRenderEntries)` (0x006b3af0) with comparator address 0x005e6be0. Mutates the element array in place into comparator-defined order; if m_nCount <= 1, qsort returns immediately without swapping.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, the compiler preloads both member fields into EAX and ECX before pushing the four __cdecl arguments right-to-left (`push comparator; push 4; push eax; push ecx; call qsort; add esp, 10h; ret`), matching all 9 instructions / 24 bytes with zero stack frame overhead.
 */

extern "C" void qsort(void* base, unsigned int num, unsigned int width, int (__cdecl *compare)(const void*, const void*));
extern int __cdecl CompareRenderEntries(const void* a, const void* b);

class CRenderEntryArray {
public:
    int m_nReserved;
    void** m_pElements;
    unsigned int m_nCount;

    void SortEntries();
};

void CRenderEntryArray::SortEntries() {
    qsort(m_pElements, m_nCount, sizeof(void*), CompareRenderEntries);
}
