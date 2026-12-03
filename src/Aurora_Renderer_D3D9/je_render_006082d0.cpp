// Function: je_render_006082d0
// Address:  0x006082d0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:58:13.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006082d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp (VA 0x006082d0, 129 bytes): C++ destructor (`__thiscall`, `this` in ECX) for a derived Aurora D3D9 renderer object inheriting from a 0x4C-byte base class (`RenderBase`, destroyed via `je_render_005a2660`) and owning a dynamic array member (`RenderArray`) at offset 0x7C (`m_pData` at +0x7C, `m_nCount` at +0x80) plus an active/initialized boolean flag at offset 0x4C. Under MSVC .NET 2003 (cl.exe 13.10.3077) with `/EHsc`, the destructor installs a standard x86 SEH frame (`fs:0x0`) tracking two unwind states: state 1 during the body (both base and `m_array` live), state 0 while destroying `m_array` (inlined `~RenderArray()` freeing `m_pData` via `je_crt_006b2306`), and state -1 when calling `~RenderBase()`. When `m_bActive` (+0x4C) is non-zero, it clears the flag and, if `m_array.m_nCount` (+0x80) is non-zero, invokes an inlined `Reset()` helper on `&m_array` (causing VC7.1 to allocate `edi` for `this + 0x7C`, call `je_render_005b7680(0)`, and zero `[edi+4]`).
 */

#include "je_common.h"

extern void __cdecl je_free(void* ptr);

struct RenderBase {
    uint8_t pad00[0x4C];
    ~RenderBase();
};

struct RenderArray {
    void* m_pData;
    uint32_t m_nCount;

    void ClearItems(int32_t count);

    void Reset() {
        ClearItems(0);
        m_nCount = 0;
    }

    ~RenderArray() {
        if (m_pData != 0) {
            je_free(m_pData);
        }
    }
};

struct sub_006082d0 : RenderBase {
    uint8_t m_bActive;
    uint8_t pad4D[0x2F];
    RenderArray m_array;

    ~sub_006082d0();
};

sub_006082d0::~sub_006082d0() {
    if (m_bActive != 0) {
        m_bActive = 0;
        if (m_array.m_nCount != 0) {
            m_array.Reset();
        }
    }
}
