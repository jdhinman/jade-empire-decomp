// Function: je_render_0062f5f0
// Address:  0x0062f5f0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:17.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f5f0
/*
 * Notes:
 * Upper-bound-checked element getter for a dynamic pointer array (CExoArrayList-style container) in the Direct3D 9 renderer.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 rendering subsystem (Aurora_Renderer_D3D9.cpp). Called by rendering and resource lookup paths (0x005b18e0, 0x005fa4b0, 0x005fc440) to fetch a pointer entry by index while guarding against indices at or beyond the active count.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX and a signed 32-bit index nIndex at [esp+0x4], returning void* in EAX with callee cleanup (ret 0x4). The container stores its heap buffer pointer m_ppElements at offset 0x00 and active element count m_nNumElements (int32_t) at offset 0x04.
 * 
 * Algorithm and edge cases: Compares nIndex < m_nNumElements using a signed comparison. When true, dereferences m_ppElements[nIndex] and returns the stored pointer; otherwise returns nullptr (0). Note that negative indices are not checked and would index before m_ppElements if passed.
 * 
 * Compiler codegen: Writing the positive guard (if (nIndex < m_nNumElements) return m_ppElements[nIndex]; return 0;) makes MSVC 7.1 /O2 emit cmp eax,[ecx+4]; jge over the indexed load into the out-of-line xor eax,eax; ret 4 epilogue (8 instructions, 22 bytes).
 */

class CAuroraPointerArray {
public:
    void** m_ppElements;
    int32_t m_nNumElements;

    void* GetAt(int32_t nIndex);
};

void* CAuroraPointerArray::GetAt(int32_t nIndex) {
    if (nIndex < m_nNumElements) {
        return m_ppElements[nIndex];
    }
    return 0;
}
