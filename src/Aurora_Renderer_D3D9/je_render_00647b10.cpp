// Function: je_render_00647b10
// Address:  0x00647b10 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:32.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647b10
/*
 * Notes:
 * Bounds-checked accessor for a fixed-capacity table of up to 48 render element pointers in the Direct3D 9 renderer.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 rendering subsystem (Aurora_Renderer_D3D9.cpp). Invoked from multiple scene and material management routines (including 0x005d99c0, 0x005d9a60, 0x005d9af0, 0x005daa10, 0x005daaf0, and 0x005dadd0) to safely retrieve a pointer entry by signed index.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX and a signed 32-bit index nIndex at [esp+0x4], returning void* in EAX with callee cleanup (ret 0x4). The owning class stores an inline array of 48 32-bit pointers (m_apElements[48], offsets 0x00..0xbf) followed by the active element count m_nElementCount (int32_t) at offset 0xc0.
 * 
 * Algorithm and edge cases: Checks that nIndex >= 0 and nIndex < m_nElementCount. When in range, returns m_apElements[nIndex]; otherwise returns nullptr (0). Negative indices or indices at or above m_nElementCount cleanly return 0 without reading out of bounds.
 * 
 * Compiler codegen: Writing the positive guard (if (nIndex >= 0 && nIndex < m_nElementCount) return m_apElements[nIndex]; return 0;) causes MSVC 7.1 /O2 to emit the exact fallthrough layout (test eax,eax; jl; cmp eax,[ecx+0xc0]; jge; mov eax,[ecx+eax*4]; ret 4; xor eax,eax; ret 4) in 9 instructions (27 bytes).
 */

class CAuroraRenderElementTable {
public:
    void* m_apElements[48];
    int32_t m_nElementCount;

    void* GetElementAt(int32_t nIndex);
};

void* CAuroraRenderElementTable::GetElementAt(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_nElementCount) {
        return m_apElements[nIndex];
    }
    return 0;
}
