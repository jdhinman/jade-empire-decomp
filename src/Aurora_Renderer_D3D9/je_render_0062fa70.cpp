// Function: je_render_0062fa70
// Address:  0x0062fa70 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:52.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa70
/*
 * Notes:
 * Function sub_0062fa70 (Aurora_Renderer_D3D9.cpp, 9 bytes) is a simple const __thiscall boolean bitfield accessor on the D3D9 renderer class. Struct layout: ECX holds the 'this' pointer to CAuroraRenderer, and offset +0x1e6 contains a packed byte whose bit 0 is a 1-bit bool bitfield (m_bFlag : 1). ABI and codegen rationale: Defining sub_0062fa70 as a non-static member function selects MSVC __thiscall (this in ECX, zero stack parameters, plain ret) without using the forbidden __thiscall keyword. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, returning a 1-bit bool bitfield at bit 0 emits 'mov al, BYTE PTR [ecx+0x1e6]' followed by 'and al, 0x1' and 'ret', with no stack frame, SEH record, or /GS security cookie. Edge cases: Bits 1..7 at +0x1e6 (likely adjacent packed renderer flags) are masked out by 'and al, 0x1', and 'this' is assumed non-null.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    uint8_t m_pad[0x1e6];
    bool m_bFlag : 1;

    bool sub_0062fa70() const;
};

bool CAuroraRenderer::sub_0062fa70() const {
    return m_bFlag;
}
