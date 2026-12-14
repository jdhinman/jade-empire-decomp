// Function: je_render_00629310
// Address:  0x00629310 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:43:35.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629310
/*
 * Notes:
 * Subsystem & Role:
 * `__stdcall` entry-point wrapper in Aurora_Renderer_D3D9.cpp (part of the D3D9/D3DX shader or resource processing layer). Instantiates a transient 24-byte stack-allocated processor object, zero-initializes its flags field at offset `+0x14`, and delegates all three parameters to its `__thiscall` worker method.
 * 
 * Parameters & Layout:
 * - `pSource` (`[esp+0x4]` on entry, `void*`): Source buffer or handle forwarded to the processor.
 * - `nOptions` (`[esp+0x8]` on entry, `unsigned int`): Processing flags/options forwarded to the processor.
 * - `ppOutput` (`[esp+0xc]` on entry, `void**`): Output pointer parameter forwarded to the processor.
 * - Local `CShaderProcessor` (`0x18` bytes on stack):
 *   - Offsets `+0x00..+0x13`: Uninitialized scratch state populated internally by `Process`.
 *   - Offset `+0x14` (`int m_nFlags`): Zero-initialized to `0` prior to invoking `Process`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 24 bytes (`sub esp, 0x18`) on the stack for the local `CShaderProcessor`.
 * 2. Loads the three `__stdcall` arguments and pushes them right-to-left for `CShaderProcessor::Process`.
 * 3. Computes `this` (`lea ecx, [esp+0xc]`), writes `0` to `processor.m_nFlags` (`[esp+0x20]` after the 3 pushes), and calls `CShaderProcessor::Process`.
 * 4. Cleans up the 24-byte local frame (`add esp, 0x18`), returns the result in `eax`, and pops the 12-byte `__stdcall` argument block (`ret 0xc`).
 * 
 * Edge Cases & Codegen Details:
 * - MSVC 7.1 (/O2) schedules the zero-initialization of `m_nFlags` after the argument pushes and `lea ecx`, matching the exact instruction order and 0-byte stack delta.
 */

struct CShaderProcessor {
    int m_nState0;
    int m_nState1;
    int m_nState2;
    int m_nState3;
    int m_nState4;
    int m_nFlags;

    CShaderProcessor() : m_nFlags(0) {}
    int Process(void* pSource, unsigned int nOptions, void** ppOutput);
};

int __stdcall ProcessShaderResource(void* pSource, unsigned int nOptions, void** ppOutput) {
    CShaderProcessor processor;
    return processor.Process(pSource, nOptions, ppOutput);
}
