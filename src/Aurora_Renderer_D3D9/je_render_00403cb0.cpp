// Function: je_render_00403cb0
// Address:  0x00403cb0 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:04:31.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403cb0
/*
 * Notes:
 * CRenderBatchArray::Allocate (VA 0x00403cb0, 202 B, Aurora_Renderer_D3D9.cpp) reallocates a dynamically sized array of 196-byte (`0xc4`) `CRenderBatchEntry` objects with non-trivial constructors (`0x4030f0`) and destructors (`0x403270`).
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`), `nCount` (`[esp+4]`, callee cleans 4 bytes via `ret 0x4`).
 * - `this+0x00`: `CRenderBatchEntry* m_pEntries` (vector-allocated array preceded by a 4-byte element-count cookie).
 * - `this+0x04`: `int m_nCount` (stored element count, updated only when allocation succeeds).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = 0` (`xor ebp, ebp`). If `nCount <= 0`, returns `0` immediately.
 * 2. If `m_pEntries != 0`, destroys existing elements via `__ehvec_dtor` (`0x6b2816`) and frees the cookie-prefixed buffer via `operator delete[]` (`0x6b2306`).
 * 3. Computes `nCount * 0xc4 + 4` (`((nCount * 3) << 4 + nCount) * 4 + 4`), allocates via `operator new[]` (`0x6b27aa`), and constructs elements under an SEH frame (`fs:[0]`) via `__ehvec_ctor` (`0x6b2876`).
 * 4. Assigns `m_pEntries` unconditionally (`mov [ebx], edi`); if non-null, stores `m_nCount = nCount` and returns `1`, otherwise returns `0`.
 * 
 * Codegen:
 * Assigning `m_pEntries = new CRenderBatchEntry[nCount]` unconditionally before checking `if (m_pEntries != 0)` makes MSVC 7.1 zero `edi` before the null branch (`xor edi, edi; cmp eax, edi; mov [esp+0x18], edi`), matching all 69 instructions identically.
 */

class CRenderBatchEntry {
public:
    CRenderBatchEntry();
    ~CRenderBatchEntry();
    unsigned char m_aData[0xc4];
};

class CRenderBatchArray {
public:
    CRenderBatchEntry* m_pEntries;
    int m_nCount;

    int Allocate(int nCount);
};

int CRenderBatchArray::Allocate(int nCount) {
    int nResult = 0;
    if (nCount > 0) {
        if (m_pEntries != 0) {
            delete[] m_pEntries;
        }
        m_pEntries = new CRenderBatchEntry[nCount];
        if (m_pEntries != 0) {
            m_nCount = nCount;
            nResult = 1;
        }
    }
    return nResult;
}
