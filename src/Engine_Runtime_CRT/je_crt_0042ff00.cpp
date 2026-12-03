// Function: je_crt_0042ff00
// Address:  0x0042ff00 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:39:58.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042ff00
/*
 * Notes:
 * Purpose: CTargetObject::sub_0042ff00 resolves a slot/index via je_render_005ab0d0, invokes virtual method 31 (vtable+0x7c) to obtain a 3D Vector3 result, and writes its x, y, and z components to caller-provided float* pointers (outX, outY, outZ). Struct offsets: this+0x00 holds the vtable pointer (slot 31 at [vtable+0x7c]); this+0x4c holds CHolderObject* m_pHolder, whose offset +0x48 holds CSubObject* m_pSubObject. ABI and codegen: __thiscall member function with 4 stack arguments (ret 0x10) and a 12-byte local Vector3 buffer (sub esp, 0xc). Because Vector3 exceeds 8 bytes, MSVC passes a hidden sret pointer (&pos) as the first stack argument to vtable+0x7c and assigns pos.x/y/z through x87 fld/fstp instructions, interleaving pop edi and pop esi with the final stores. Edge cases: when m_pHolder at [esi+0x4c] is null, ECX=0 is passed to je_render_005ab0d0 (assuming it tolerates a null this pointer); outX, outY, and outZ are dereferenced unconditionally.
 */

#include "je_common.h"

struct CSubObject {
    int GetSlot(int arg0);
};

struct CHolderObject {
    uint8_t pad00[0x48];
    CSubObject* m_pSubObject;
};

class CTargetObject {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual Vector3 GetPosition(int index);

    uint8_t pad04[0x48];
    CHolderObject* m_pHolder;

    void sub_0042ff00(int arg0, float* outX, float* outY, float* outZ);
};

void CTargetObject::sub_0042ff00(int arg0, float* outX, float* outY, float* outZ) {
    CSubObject* sub = m_pHolder ? m_pHolder->m_pSubObject : 0;
    Vector3 pos = GetPosition(sub->GetSlot(arg0));
    *outX = pos.x;
    *outY = pos.y;
    *outZ = pos.z;
}
