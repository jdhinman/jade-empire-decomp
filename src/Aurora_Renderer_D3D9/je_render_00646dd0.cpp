// Function: je_render_00646dd0
// Address:  0x00646dd0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:04.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646dd0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall destructor (VA 0x00646DD0, 137 bytes, 45 instructions, 0 stack arguments) responsible for tearing down a D3D9 renderer object and its two embedded non-trivial sub-objects. Struct layout: offset +0x10 holds a COM IUnknown-derived D3D9 interface pointer whose Release() method (vtable slot +0x08, __stdcall) is called unconditionally; offset +0x1C holds a 32-bit state/pointer field reset to zero; offset +0x20 is a 12-byte container whose cleanup helper (je_crt_00642a00) is invoked explicitly during the destructor body and again as its member destructor; offset +0x2C is a 32-byte subsystem sub-object whose shutdown method (je_render_006466b0) runs immediately before clearing a global 32-bit renderer pointer (ds:<addr> = 0). Inside the +0x2C subsystem, MSVC's inlined destructor tears down members in reverse declaration order: a Dinkumware std::vector at +0x3C (+0x2C+0x10, with _Myfirst/+0x14, _Mylast/+0x18, _Myend/+0x1C freed via operator delete je_crt_006b450d if non-null and zeroed) followed by a 12-byte nested container at +0x30 (+0x2C+0x04, destroyed via je_crt_00643180). ABI/SEH rationale: under MSVC .NET 2003 /O2 /Ob2 /EHsc, having two non-trivial direct members sets up a standard fs:0x0 EH frame with `this` spilled to [esp+0x0C] and EH state initialized to 1 before Release(); because std::vector's deallocation (operator delete throw()) and both leaf container destructors are non-throwing, the compiler elides the EH state transitions 1->0 and 0->-1 after je_render_006466b0. Edge cases: [this+0x10] is not null-checked prior to calling Release(), so hooks or modders must ensure the COM pointer remains valid until destruction; the vector buffer at +0x40 is null-checked before deallocation and all three vector pointers are cleared unconditionally.
 */

#include "je_common.h"
#include <vector>

struct IComUnknown {
    virtual int32_t __stdcall QueryInterface(void *riid, void **ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
};

struct MemberA {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    void Clear() throw();
    ~MemberA() throw();
};

struct MemberBSub {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    ~MemberBSub() throw();
};

struct MemberB {
    uint32_t f0;
    MemberBSub sub;
    std::vector<uint32_t> vec;
    void Shutdown();
};

extern uint32_t g_pRendererGlobal;

struct sub_00646dd0 {
    uint32_t pad00[4];
    IComUnknown *m_pComObj;
    uint32_t pad14[2];
    uint32_t m_nField1C;
    MemberA m_memberA;
    MemberB m_memberB;
    ~sub_00646dd0();
};

sub_00646dd0::~sub_00646dd0() {
    m_pComObj->Release();
    m_nField1C = 0;
    m_memberA.Clear();
    m_memberB.Shutdown();
    g_pRendererGlobal = 0;
}
