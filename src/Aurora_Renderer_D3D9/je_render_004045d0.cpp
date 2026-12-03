// Function: je_render_004045d0
// Address:  0x004045d0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:18.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004045d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall constructor (VA 0x004045D0, 132 bytes, ret 0x10) that constructs a D3D9 renderer resource handle object from a by-value 12-byte resource reference parameter (ref, destroyed by je_render_005a1a50) and a 32-bit resource type/tag (type). Struct layout: offset +0x00 holds the 32-bit m_type field, and offset +0x04 holds an embedded ResMember subobject default-constructed via je_crt_00653480 and populated via je_crt_00653700(&ref). ABI and SEH codegen notes: under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /EHsc), passing the 12-byte ResRefParam by value causes the callee to own its destruction, setting the SEH unwind state to 0 before constructing m_member at +0x04; because m_member also has a non-trivial destructor, the constructor spills this (esi) to [esp+0x0c] for the EH unwind funclet and advances the SEH state from 0 to 1 (byte store) once je_crt_00653480 completes. Assigning m_type = type inside the constructor body (rather than the member initializer list) ensures the store to [esi] happens after m_member default construction and right before je_crt_00653700. Finally, it invokes g_pResManager->Register(ref, type, 0, 1) (je_res_00657a00), resets SEH state to -1, destroys ref, restores fs:0, and returns this in eax. Edge cases: g_pResManager is dereferenced unconditionally without a null check, so the global resource manager must already be initialized; hooks must preserve callee cleanup (ret 0x10), destroy the 12-byte by-value parameter, and return this in eax.
 */

#include "je_common.h"

struct ResRefParam {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ~ResRefParam();
};

struct ResMember {
    uint32_t m_data;
    ResMember();
    ~ResMember();
    void Assign(const ResRefParam& ref);
};

struct ResManager {
    void Register(const ResRefParam& ref, uint32_t type, int flag0, int flag1);
};

extern ResManager* g_pResManager;

struct sub_004045d0 {
    uint32_t m_type;
    ResMember m_member;
    sub_004045d0(ResRefParam ref, uint32_t type);
};

sub_004045d0::sub_004045d0(ResRefParam ref, uint32_t type)
{
    m_type = type;
    m_member.Assign(ref);
    g_pResManager->Register(ref, type, 0, 1);
}
