// Function: je_render_005dd6c0
// Address:  0x005dd6c0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:08.263Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd6c0
/*
 * Notes:
 * Purpose: Constructor sub_005dd6c0 in Aurora_Renderer_D3D9.cpp (invoked by je_render_005dd770) constructs a 0x78-byte polymorphic D3D9 renderer resource wrapper from a single parameter (resource name/descriptor pointer). After installing its derived vftable at +0x00, it default-constructs an embedded 0x60-byte resource subobject at +0x04 (je_render_005f40d0), checks its internal pointer at +0x40 and frees it via __cdecl je_render_005d50d0 if non-null, calls the subobject reset helper (je_render_005f4190), loads the resource with three zeroed flag arguments via je_res_005f50b0(name, 0, 0, 0), and sets five handle/index fields to -1.
 * 
 * Struct Layout: +0x00 (4 B) Base/Derived vftable pointer; +0x04..+0x63 (0x60 B) embedded SubObj resource holder, with heap data pointer at +0x40 (offset +0x3c inside SubObj); +0x64, +0x68, +0x6c, +0x70, +0x74 (5 x 4 B) int32_t sentinel handles initialized to -1 (0xffffffff) in store order +0x74, +0x70, +0x6c, +0x64, +0x68.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) as a __thiscall constructor (this in ecx, 1 stack argument cleaned via ret 0x4, returns this in eax). Because Base has an inline trivial constructor and an out-of-line virtual destructor, MSVC dead-store-eliminates the base vftable write, spills this to [esp+0x8] for unwind funclets, sets SEH state 0 before writing the derived vftable and constructing SubObj, and transitions SEH state to 1 (mov byte ptr [esp+0x14], 1) once SubObj is constructed so both SubObj::~SubObj and Base::~Base unwind if any subsequent call throws.
 * 
 * Edge Cases: When [esi+0x40] is null after SubObj construction, the free call (je_render_005d50d0) is bypassed via the je branch. All five trailing slots use -1 as an unassigned sentinel; mods hooking je_render_005dd770 or subclassing this renderer object must preserve the 0x78-byte size, vftable at +0x00, and SubObj layout at +0x04.
 */

#include "je_common.h"

void __cdecl FreeMem(void* ptr);

struct Base {
    Base() {}
    virtual ~Base();
};

struct SubObj {
    uint8_t m_pad0[0x3c];
    void* m_pData;
    uint8_t m_pad1[0x20];

    SubObj();
    ~SubObj();
    void Reset();
    void Load(const char* name, int a, int b, int c);
};

struct sub_005dd6c0 : public Base {
    SubObj m_sub;
    int32_t m_field64;
    int32_t m_field68;
    int32_t m_field6c;
    int32_t m_field70;
    int32_t m_field74;

    sub_005dd6c0(const char* name);
    virtual ~sub_005dd6c0();
};

sub_005dd6c0::sub_005dd6c0(const char* name) {
    if (m_sub.m_pData != 0) {
        FreeMem(m_sub.m_pData);
    }
    m_sub.Reset();
    m_sub.Load(name, 0, 0, 0);
    m_field74 = -1;
    m_field70 = -1;
    m_field6c = -1;
    m_field64 = -1;
    m_field68 = -1;
}
