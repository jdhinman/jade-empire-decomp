// Function: je_render_005dc580
// Address:  0x005dc580 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:19.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc580
/*
 * Notes:
 * Purpose: Virtual destructor for a Direct3D 9 renderer resource object in Aurora_Renderer_D3D9.cpp (VA 0x005dc580, 147 bytes). It detaches the embedded resource from global active-binding state, frees an optional heap allocation, cleans up and destroys the embedded resource member, and restores the base class vtable.
 * 
 * Struct layout and offsets:
 * - +0x00 (4 bytes): Polymorphic vtable pointer inherited from the base class (set to derived vftable on entry and reset to base vftable on exit via the inlined empty virtual base destructor).
 * - +0x04 (0x3C bytes): Embedded resource subobject (ResourceMember) cleaned up via je_render_005f4190 (__thiscall) inside the destructor body and destroyed via je_res_005f4ec0 (__thiscall) during automatic member teardown.
 * - +0x40 (4 bytes): Owned heap pointer (m_pData); if non-null, released via cdecl helper je_render_005d50d0.
 * 
 * ABI, SEH, and codegen rationale: Uses MSVC .NET 2003 __thiscall (this in ECX, 0 stack args) with /EHsc. Because both the base class (virtual ~ResourceBase) and m_member (~ResourceMember) require EH unwind states, the destructor initializes the SEH state to 1 on entry, saves this at [esp+0x8] for unwind funclets, transitions the state to 0 (mov BYTE PTR [esp+0x14], 0) immediately before invoking m_member's destructor, and inlines the empty base destructor as a single vtable store without needing a -1 state write.
 * 
 * Edge cases and modding notes: If the embedded member address (this+0x4) matches the currently bound global resource pointer, je_render_005dbbd0 is called with the companion global handle and both globals are cleared to 0 to prevent dangling renderer state. Mods hooking resource destruction should ensure custom buffers stored at +0x40 are allocated with the allocator paired to je_render_005d50d0 (or cleared to null before destruction).
 */

#include "je_common.h"

struct ResourceMember {
    uint32_t m_data[15];
    ~ResourceMember();
    void Cleanup();
};

extern ResourceMember* g_activeResource;
extern void* g_activeHandle;

void ReleaseActiveResource(void* handle);
void FreeResourceData(void* data);

struct ResourceBase {
    virtual ~ResourceBase() {}
};

struct sub_005dc580 : public ResourceBase {
    ResourceMember m_member;
    void* m_pData;

    virtual ~sub_005dc580();
};

sub_005dc580::~sub_005dc580() {
    if (g_activeResource == &m_member) {
        ReleaseActiveResource(g_activeHandle);
        g_activeResource = 0;
        g_activeHandle = 0;
    }
    if (m_pData != 0) {
        FreeResourceData(m_pData);
    }
    m_member.Cleanup();
}
