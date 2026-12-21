// Function: je_render_0040ee10
// Address:  0x0040ee10 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:12:18.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040ee10
/*
 * Notes:
 * Behavioral notes: this is a 39-byte __thiscall method of a renderer-side object (TU Aurora_Renderer_D3D9.cpp). It performs a virtual call through the object's own vtable at byte offset 0x94 (slot 37). If that call returns zero, the method immediately returns that zero value (EAX is returned as-is, so no extra xor is emitted). Otherwise it invokes a __thiscall method on an embedded subobject located at this+0x198, forwarding the single stack argument and returning its result. The 0x198 offset is covered by a byte padding array after the vptr, preserving the ABI layout. Plain virtual declarations reproduce the indirect call [eax+0x94]; the one-argument thiscall call on the subobject reproduces the push/lea/call sequence and the ret 0x4 epilogue. No global state is touched; the method is a thin conditional dispatcher.
 */

#include "je_common.h"

class CInner {
public:
    int Process(int value);
};

class COwner {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual int GetState();

    char m_pad04[0x194];
    CInner m_inner;

    int Apply(int value);
};

int COwner::Apply(int value)
{
    if (this->GetState() == 0)
        return 0;
    return this->m_inner.Process(value);
}
