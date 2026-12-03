// Function: je_render_005af260
// Address:  0x005af260 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:25.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af260
/*
 * Notes:
 * Purpose: Member function of the D3D9 Aurora renderer (Aurora_Renderer_D3D9.cpp) that gathers render entries from the renderer's scene root at this+0x6c via the __cdecl helper je_render_005aee30 into a stack-allocated CExoArrayList<RenderEntry*>, iterates through every collected entry, validates/casts the entry's owner node using the type/flag bitmask 0x21, and for each entry with a non-null render target at entry+0x70 invokes its __thiscall method je_render_005f4910 passing the address of the mesh payload field at *(owner+0xf4)+0x60 before freeing the temporary list buffer (via je_crt_006b2306) and returning 1.
 * 
 * Struct offsets: AuroraRendererD3D9+0x6c holds the scene/hierarchy root pointer passed to je_render_005aee30. CExoArrayList<T> is a 12-byte container: +0x00 element pointer, +0x04 signed element count (num), +0x08 capacity (array_size). RenderEntry holds AuroraNode* m_owner at +0x04 and RenderTarget* m_target at +0x70. AuroraNode holds a byte flags/type bitfield at +0x00 (bits 0x01 and 0x20 checked together as 0x21) and MeshPayload* m_payload at +0xf4; the passed argument points to offset +0x60 inside MeshPayload.
 * 
 * ABI & codegen rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope with /G7 Pentium 4 tuning). Defining sub_005af260 as a non-static member function produces the __thiscall convention (this in ECX, plain ret). The local CExoArrayList destructor triggers standard /EHsc fs:0x0 SEH frame setup and unwinding; initializing num, array_size, then element matches the exact +0xc/+0x10/+0x8 store order. The ternary ((owner->m_flags & 0x21) == 0x21) ? owner : 0 lowers cleanly to the branchless and/sub/neg/sbb/not/and sequence, and /G7 emits add esi, 0x1 and add ecx, 0x60. Because &entries escapes to je_render_005aee30, entries.element and entries.num are reloaded from stack memory each iteration.
 * 
 * Edge cases & modding caveats: Empty lists (num <= 0) and entries with m_target == NULL are safely skipped, and a NULL list buffer skips the CRT delete call in the destructor. However, if a mod creates a RenderEntry whose m_target (+0x70) is non-null while its m_owner (+0x04) lacks the 0x21 flag bits, meshNode becomes NULL and reading m_payload at +0xf4 will crash with a null-pointer dereference; both bits 0x01 and 0x20 and a valid +0xf4 pointer are invariants whenever +0x70 is populated.
 */

#include "je_common.h"

struct MeshPayload {
    uint8_t pad0[0x60];
    uint32_t m_data;
};

struct AuroraNode {
    uint8_t m_flags;
    uint8_t pad1[0xf3];
    MeshPayload* m_payload;
};

struct RenderTarget {
    void ApplyPayload(void* payload);
};

struct RenderEntry {
    uint8_t pad0[0x4];
    AuroraNode* m_owner;
    uint8_t pad1[0x68];
    RenderTarget* m_target;
};

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }
};

void CollectRenderEntries(void* root, CExoArrayList<RenderEntry*>* outList);

struct AuroraRendererD3D9 {
    uint8_t pad0[0x6c];
    void* m_sceneRoot;

    int32_t sub_005af260();
};

int32_t AuroraRendererD3D9::sub_005af260() {
    CExoArrayList<RenderEntry*> entries;
    CollectRenderEntries(m_sceneRoot, &entries);

    for (int32_t i = 0; i < entries.num; ++i) {
        RenderEntry* entry = entries.element[i];
        AuroraNode* owner = entry->m_owner;
        AuroraNode* meshNode = ((owner->m_flags & 0x21) == 0x21) ? owner : 0;
        RenderTarget* target = entry->m_target;
        if (target != 0) {
            target->ApplyPayload(&meshNode->m_payload->m_data);
        }
    }
    return 1;
}
