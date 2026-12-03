// Function: je_render_0061aee0
// Address:  0x0061aee0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:03.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061aee0
/*
 * Notes:
 * Purpose: Allocates two pixel/sample backing buffers on a D3D9 renderer surface/image helper object (Aurora_Renderer_D3D9.cpp) sized from dimensions queried via its attached sub-object. Struct layout & offsets: +0x00 vftable (slot 6 at +0x18 is a virtual cleanup/reset routine), +0x04 SubObj* m_pSub (vtable slots 26/27/28 at +0x68/+0x6c/+0x70 returning int width, height, and bytes-per-pixel), +0x0c int m_field0c (flag/resource guard), +0x38 void* m_pBuf1 (1 byte/pixel buffer), +0x3c void* m_pBuf2 (bpp bytes/pixel buffer). ABI & codegen rationale: Non-static __thiscall method (this in ECX, 0 stack args) preserves ECX in ESI, schedules virtual calls into EBX/EBP/EDI, emits imul eax,ebx (h*w) and imul edi,ebp; imul edi,ebx (bpp*h*w), and coalesces stack cleanup (add esp, 8) for both __cdecl operator new[] (je_crt_006b27aa) calls. Edge cases: No null check on m_pSub or returned buffers, and no integer overflow guard on h*w or bpp*h*w; if m_field0c != 0, v18() runs prior to overwriting +0x38 and +0x3c.
 */

#include "je_common.h"

struct SubObj {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual int GetWidth();
    virtual int GetHeight();
    virtual int GetBytesPerPixel();
};

class RenderObj {
public:
    SubObj* m_pSub;
    int m_field08;
    int m_field0c;
    int m_pad[10];
    void* m_pBuf1;
    void* m_pBuf2;

    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();

    void sub_0061aee0();
};

void RenderObj::sub_0061aee0() {
    int w = m_pSub->GetWidth();
    int h = m_pSub->GetHeight();
    int bpp = m_pSub->GetBytesPerPixel();
    if (m_field0c != 0) {
        v18();
    }
    m_pBuf1 = new uint8_t[h * w];
    m_pBuf2 = new uint8_t[bpp * h * w];
}
