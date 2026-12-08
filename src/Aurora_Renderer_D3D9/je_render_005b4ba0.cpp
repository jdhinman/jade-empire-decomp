// Function: je_render_005b4ba0
// Address:  0x005b4ba0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:20:28.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4ba0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp tiny setter at VA 0x005b4ba0 (10 bytes, 2 instructions). Calling convention is __thiscall: the renderer object pointer arrives in ECX, there are no stack arguments and the epilogue is a plain ret. The body stores the constant 2 into a 16-bit field at this+0x12a (mov WORD PTR [ecx+0x12a],0x2) and returns void, so EAX is dead on exit. The field must be declared as unsigned short (uint16_t) at exact offset 0x12a behind 0x12a bytes of preceding object layout; a 32-bit field would emit a DWORD store and a byte field a BYTE store, both mismatching. Because there are no calls, no stack frame, no SEH and no live values across the store, MSVC 7.1 /O2 emits the single store plus ret with the this pointer still in ECX, with no prologue, no register moves and no cleanup. The neighboring accessor at this+0x12c (dword flag tested with &1) suggests this word is a mode/state selector field in the same renderer state block, written here to the fixed value 2 by a parameterless reset-style method. Edge cases: none, the method is unconditional and idempotent; calling it twice leaves the same WORD value 2 and has no other observable effect in this function.
 */

struct CRenderer {
    char m_pad0[0x12a];
    unsigned short m_mode;
    void SetMode();
};

void CRenderer::SetMode()
{
    m_mode = 2;
}
