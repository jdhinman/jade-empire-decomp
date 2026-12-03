// Function: je_render_005ac810
// Address:  0x005ac810 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:15.092Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac810
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp virtual destructor sub_005ac810::~sub_005ac810 (VA 0x005AC810, 146 bytes, __thiscall with this in ECX and 0 stack args, called by scalar/vector deleting destructors at 0x005B2570 and 0x005B29D0). Purpose: tears down a derived D3D9 renderer object inheriting from a 0x70-byte polymorphic base class (base destructor at 0x005AC640). Struct layout: offset +0x00 holds the vtable pointer (reset to the derived class vtable on entry), +0x04..+0x6F belongs to RenderBase, +0x70 holds SharedResource* m_pResource (whose intrusive 32-bit reference count resides at SharedResource+0x5C and non-virtual destructor at 0x005F4EC0), +0x74 is a 32-bit member field, and +0x78 holds void* m_pBuffer (released via __cdecl helper 0x00599690). ABI & codegen rationale: under /EHsc, MSVC emits a standard fs:0 SEH unwind frame (push -1, handler, fs:0, save this at [esp+4], state=0 before body, state=-1 before base dtor) so that if the destructor body throws, RenderBase::~RenderBase() still runs. Decrementing m_pResource->m_nRefCount via add [eax+0x5c], -1 forces a reload of [esi+0x70] into edi before comparing [edi+0x5c] against 0 and issuing a non-virtual delete (null check, direct destructor call 0x005F4EC0, CRT operator delete 0x006B2306). Edge cases: both m_pResource (+0x70) and m_pBuffer (+0x78) are null-checked before release; m_pBuffer is explicitly zeroed after freeing while m_pResource is only deleted when its refcount reaches exactly 0, and the global live-instance counter is unconditionally decremented via sub ds:<addr>, 1.
 */

#include "je_common.h"

struct SharedResource {
    uint8_t m_pad00[0x5c];
    int32_t m_nRefCount;
    ~SharedResource();
};

struct RenderBase {
    uint8_t m_pad04[0x6c];
    virtual ~RenderBase();
};

extern int32_t g_nInstanceCount;
extern void FreeRenderData(void *pData);

struct sub_005ac810 : public RenderBase {
    SharedResource *m_pResource;
    uint32_t m_nField74;
    void *m_pBuffer;

    virtual ~sub_005ac810();
};

sub_005ac810::~sub_005ac810() {
    if (m_pResource != 0) {
        m_pResource->m_nRefCount--;
        if (m_pResource->m_nRefCount == 0) {
            delete m_pResource;
        }
    }
    g_nInstanceCount--;
    if (m_pBuffer != 0) {
        FreeRenderData(m_pBuffer);
        m_pBuffer = 0;
    }
}
