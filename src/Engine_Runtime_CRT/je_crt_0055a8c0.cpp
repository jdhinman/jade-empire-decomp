// Function: je_crt_0055a8c0
// Address:  0x0055a8c0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:37.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055a8c0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method sub_0055a8c0 (161 bytes, 1 stack argument entryId, callee cleanup ret 0x4) on RenderController. Purpose: resolves a resource identifier from a table entry by ID and applies it to the controller's render owner while recording the active entry ID. Behavior & Struct Layout: invokes this->AcquireReader() (je_render_0055a000); if null, skips all work and returns immediately without modifying controller state (edge case: no-op when reader acquisition fails, and callee-saved ebx is shrink-wrapped inside the non-null branch). When non-null, constructs a 12-byte RAII ResourceName (je_crt_00653480, frame offset 0x00) guarded by a standard MSVC /EHsc SEH frame (local frame 0x1c bytes, EH state -1 -> 0 before the virtual call, 0 -> -1 before destructor je_render_005a1a50). Calls virtual slot +0xc on the reader's embedded interface at TableReader+0x1c with (entryId, 1, &name) to populate the resource name, constructs a 16-byte trivially-destructible ResourceRef (je_res_00656be0, frame offset 0x0c, using 32-bit word storage so /GS does not emit a stack cookie), and delegates through m_owner (RenderController+0x60) via inline RenderOwner::SetResource(ref) to subobject RenderOwner+0x58 (je_crt_00526b70(&ref, 0)). Finally stores entryId at RenderController+0x1098 and destroys the reader via delete reader (virtual scalar deleting destructor vtable[0](1), with the null check elided by /O2 inside the non-null guard).
 */

#include "je_common.h"

struct ResourceName {
    uint32_t m_data[3];
    ResourceName();
    ~ResourceName();
};

struct ResourceRef {
    uint32_t m_words[4];
    ResourceRef(const ResourceName &name);
};

struct TableReaderSub {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void ReadEntry(int32_t entryId, int32_t column, ResourceName *outName);
};

struct TableReader {
    virtual ~TableReader();
    uint8_t pad_04[0x18];
    TableReaderSub m_sub;
};

struct RenderTargetSub {
    void SetResource(const ResourceRef &ref, int32_t flags);
};

struct RenderOwner {
    uint8_t pad_00[0x58];
    RenderTargetSub m_sub;
    void SetResource(const ResourceRef &ref) {
        m_sub.SetResource(ref, 0);
    }
};

struct RenderController {
    uint8_t pad_00[0x60];
    RenderOwner *m_owner;
    uint8_t pad_64[0x1034];
    int32_t m_entryId;

    TableReader *AcquireReader();
    void sub_0055a8c0(int32_t entryId);
};

void RenderController::sub_0055a8c0(int32_t entryId) {
    TableReader *reader = AcquireReader();
    if (reader != 0) {
        ResourceName name;
        reader->m_sub.ReadEntry(entryId, 1, &name);
        ResourceRef ref(name);
        m_owner->SetResource(ref);
        m_entryId = entryId;
        delete reader;
    }
}
