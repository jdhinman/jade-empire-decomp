// Function: je_render_0060c6c0
// Address:  0x0060c6c0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:34.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c6c0
/*
 * Notes:
 * Purpose: Teardown/deletion dispatcher in Aurora_Renderer_D3D9.cpp (sub_0060c6c0) used to destroy a D3D9 renderer resource or its derived wrapper. Struct layout & offsets: The parameter p points to Base2, which has a byte bitfield m_flags at offset +0x15. When (m_flags & 0x2) is non-zero, p is a secondary base subobject at +0x4 inside a derived class whose primary base VBase places a 4-byte vtable pointer at p - 4 ([esi - 4]); VBase vtable slot 0 returns a bool selecting between DerivedA (~DerivedA at je_render_0060bc20) and DerivedB (~DerivedB at je_render_0060bab0). When bit 0x2 is clear, p is deleted directly as Base2 (~Base2 at je_render_0060b8e0), followed in all paths by CRT operator delete (je_crt_006b2306). ABI & codegen rationale: __cdecl with 1 pointer argument ([esp+0x8] after push esi). Because p is dereferenced at [esi+0x15] before branching, MSVC .NET 2003 eliminates the null check on `delete p` in the false branch, whereas `delete static_cast<DerivedA*>(p)` and `delete static_cast<DerivedB*>(p)` retain `test esi, esi; je` after the -4 adjustment (`add esi, 0xfffffffc`). Edge cases: Callers must pass a non-null p because [p+0x15] is read unconditionally; when flag 0x2 is set, p must reside at offset +4 immediately after the VBase vptr.
 */

#include "je_common.h"

struct VBase {
    virtual bool IsTypeA();
};

struct Base2 {
    uint8_t pad[0x15];
    uint8_t m_flags;
    ~Base2();
};

struct DerivedA : public VBase, public Base2 {
    ~DerivedA();
};

struct DerivedB : public VBase, public Base2 {
    ~DerivedB();
};

void __cdecl sub_0060c6c0(Base2* p) {
    if (p->m_flags & 2) {
        VBase* vb = reinterpret_cast<VBase*>(reinterpret_cast<char*>(p) - 4);
        if (vb->IsTypeA()) {
            delete static_cast<DerivedA*>(p);
        } else {
            delete static_cast<DerivedB*>(p);
        }
    } else {
        delete p;
    }
}
