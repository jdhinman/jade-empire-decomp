// Function: je_render_0059a2d0
// Address:  0x0059a2d0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:52:59.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a2d0
/*
 * Notes:
 * BioWare Aurora Engine `CExoArrayList<int>::Allocate(int nNewCapacity)` member function in `Aurora_Renderer_D3D9.cpp` (116 bytes, `__thiscall`, `this` layout: `int* m_pData` at `+0x00`, `int m_nCount` at `+0x04`, `int m_nCapacity` at `+0x08`). Reallocates the backing integer buffer to hold `nNewCapacity` elements (`nNewCapacity * 4` bytes via `operator new[]` at `0x006b27aa`). Before replacing `m_pData`, computes `nCopyCount = min(nNewCapacity, m_nCount)` so shrinking never overruns the new buffer, while intentionally leaving `m_nCount` untouched.
 * 
 * Edge cases & invariants: if `nNewCapacity == 0`, resets both `m_nCapacity` and `m_pData` to 0 and frees the old buffer if non-null. If allocation fails (`operator new[]` returns `NULL`), restores `m_pData = pOldData` and returns early without freeing the existing data or altering `m_nCapacity`. Otherwise copies `nCopyCount` elements in a simple indexed loop (reloading `m_pData` each iteration due to pointer aliasing) and releases `pOldData` via `operator delete[]` (`0x006b2306`). Called by `CExoArrayList<int>::Add` (`0x005ab1e0`) and multiple renderer array helpers (`0x0059ad80`, `0x0059b930`, `0x0059bc20`, `0x0059bd40`).
 */

extern void* __cdecl AllocArray(unsigned int nBytes);
extern void __cdecl FreeArray(void* pMem);

struct CExoArrayListInt {
    int* m_pData;
    int m_nCount;
    int m_nCapacity;
    void Allocate(int nNewCapacity);
};

void CExoArrayListInt::Allocate(int nNewCapacity)
{
    int* pOldData = m_pData;
    int nCount = (nNewCapacity < m_nCount) ? nNewCapacity : m_nCount;
    if (nNewCapacity != 0) {
        m_pData = (int*)AllocArray(nNewCapacity * sizeof(int));
        if (m_pData) {
            m_nCapacity = nNewCapacity;
        } else {
            m_pData = pOldData;
            return;
        }
    } else {
        m_nCapacity = 0;
        m_pData = 0;
    }
    for (int i = 0; i < nCount; i++) {
        m_pData[i] = pOldData[i];
    }
    if (pOldData) {
        FreeArray(pOldData);
    }
}
