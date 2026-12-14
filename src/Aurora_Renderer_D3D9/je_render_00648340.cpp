// Function: je_render_00648340
// Address:  0x00648340 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:06:31.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648340
/*
 * Notes:
 * CHolder::Free releases the single pointer stored at offset 0. A null pointer is left alone. A non-null pointer is passed to the global scalar operator delete, which pops its argument with pop ecx. No destructor runs before the free, so the memory is a raw allocation or the destructor already ran. The member is not cleared after the free, so a second Free on the same object will delete the same address again. Callers that keep the object must set the pointer to null themselves if they want Free to become a no-op. The test is a plain null check, not a flag test.
 */

void __cdecl operator delete(void* p);

struct CHolder {
    void* m_pData;
    void Free();
};

void CHolder::Free()
{
    if (m_pData != 0)
        operator delete(m_pData);
}
