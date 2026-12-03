// Function: je_render_00617870
// Address:  0x00617870 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:08.302Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617870
/*
 * Notes:
 * Purpose: Destructor for a Direct3D 9 renderer subclass in Aurora_Renderer_D3D9.cpp derived from a polymorphic base class whose destructor is je_render_005ac640. Calling convention and ABI: standard MSVC __thiscall with `this` in ECX and zero stack parameters (plain `ret`). Struct layout and offsets: `0x00..0x6B` (108 bytes) holds the polymorphic base subobject (`vftable` at `0x00` plus `0x68` bytes of base state); `0x6C`, `0x78`, `0x84`, `0x90`, and `0xC8` each hold a 12-byte CExoArrayList-style dynamic array header (`void* m_pData`, `uint32_t m_nCount`, `uint32_t m_nCapacity`), separated by `0x2C` bytes of trivial POD fields at `0x9C..0xC7`. Codegen and SEH rationale: Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`), the destructor installs an `fs:[0]` EH frame, saves `this` to `[esp+0x04]` for unwind funclets, resets `[esi]` to the derived vftable, and inlines all five member destructors in reverse declaration order (`0xC8 -> 0x90 -> 0x84 -> 0x78 -> 0x6C`). Because `je_crt_006b2306` (CRT free/delete helper) is declared as a standard C++ `__cdecl` function without `throw()`, MSVC emits the exact monotonic EH state writes (`DWORD` `4`, optimized `BYTE` stores `3`, `2`, `1`, `0`, and `DWORD` `-1`) interleaved between each `test eax, eax` and `je` guard before calling `je_render_005ac640`. Edge cases: Every buffer pointer is null-checked prior to deallocation, so empty or uninitialized arrays are safely skipped. Modders hooking or extending this class must preserve these five buffer offsets and allocate any replacement buffers from the same CRT heap expected by `je_crt_006b2306`.
 */

#include "je_common.h"

void __cdecl je_crt_006b2306(void* ptr);

struct D3D9ArrayBuffer {
    void* m_pData;
    uint32_t m_nCount;
    uint32_t m_nCapacity;

    ~D3D9ArrayBuffer() {
        if (m_pData != 0) {
            je_crt_006b2306(m_pData);
        }
    }
};

class RenderBase {
public:
    virtual void Destroy();
    ~RenderBase();

    uint8_t m_BaseData[0x68];
};

class sub_00617870 : public RenderBase {
public:
    virtual void Destroy();
    ~sub_00617870();

    D3D9ArrayBuffer m_Buf6C;
    D3D9ArrayBuffer m_Buf78;
    D3D9ArrayBuffer m_Buf84;
    D3D9ArrayBuffer m_Buf90;
    uint8_t m_Pad9C[0x2C];
    D3D9ArrayBuffer m_BufC8;
};

sub_00617870::~sub_00617870() {
}
