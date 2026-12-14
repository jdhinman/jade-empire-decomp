// Function: je_crt_0053c7b0
// Address:  0x0053c7b0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:05:21.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c7b0
/*
 * Notes:
 * CGuiPanelBuffer::ReleaseCachedBuffer (VA 0x0053c7b0, 30 bytes) is a zero-argument `__thiscall` cleanup helper in `Engine_Runtime_CRT.cpp` that frees the heap-allocated buffer pointer stored at offset +0x40D0 via global `operator delete` (0x006b2306) and resets the member pointer to NULL to prevent dangling references.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the GUI panel/screen instance. Offset +0x40D0 holds `void* m_pCachedBuffer` (a POD/scalar heap allocation freed without invoking a destructor).
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi`, loads `m_pCachedBuffer` from `[esi+0x40D0]` into `eax`, and pushes it to global `operator delete` (0x006b2306).
 * 2. Cleans the 4-byte `__cdecl` argument (`add esp, 4`).
 * 3. Writes `0` (NULL) back to `[esi+0x40D0]`, restores `esi`, and returns.
 * 
 * Edge Cases and Compiler Codegen:
 * Because C++ `operator delete(NULL)` is a safe no-op, no explicit null check precedes the call. Under MSVC 7.1 `/O2 /Oy`, it compiles to 9 compact instructions with no local stack frame.
 */

void __cdecl operator delete(void* pMem);

class CGuiPanelBuffer {
public:
    unsigned char m_pad00[0x40d0];
    void* m_pCachedBuffer; // +0x40d0

    void ReleaseCachedBuffer();
};

void CGuiPanelBuffer::ReleaseCachedBuffer() {
    operator delete(m_pCachedBuffer);
    m_pCachedBuffer = 0;
}
