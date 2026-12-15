// Function: je_render_00594500
// Address:  0x00594500 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:15:30.661Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594500
/*
 * Notes:
 * Bounds-checked getter for a fixed 20-entry array of render slot pointers embedded at offset 0x2d4 of a renderer object.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Called by the UI subsystem (VA 0x005457d0) to query a slot pointer by signed index without risking out-of-bounds memory reads.
 * 
 * Parameters and struct layout: Standard __thiscall member function receiving implicit this in ECX and a signed 32-bit index nIndex at [esp+0x4], returning void* in EAX with callee cleanup (ret 0x4). Accesses the inline 20-element pointer array m_apRenderSlots[20] starting at offset 0x2d4 (spanning 0x2d4..0x323).
 * 
 * Algorithm and edge cases: Validates that 0 <= nIndex < 20 (0x14). When in range, returns m_apRenderSlots[nIndex]; for negative indices or indices >= 20, returns nullptr (0). Has no side effects and does not mutate object state.
 * 
 * Compiler codegen: Expressing the guard in positive form (if (nIndex >= 0 && nIndex < 20) return m_apRenderSlots[nIndex]; return 0;) causes MSVC 7.1 /O2 to emit the exact fallthrough block order (test eax,eax; jl; cmp eax,0x14; jge; mov eax,[ecx+eax*4+0x2d4]; ret 4; xor eax,eax; ret 4) in 9 instructions (28 bytes).
 */

class CAuroraRenderSlotBank {
public:
    unsigned char m_pad00[0x2d4];
    void* m_apRenderSlots[20];

    void* GetRenderSlot(int32_t nIndex);
};

void* CAuroraRenderSlotBank::GetRenderSlot(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < 20) {
        return m_apRenderSlots[nIndex];
    }
    return 0;
}
