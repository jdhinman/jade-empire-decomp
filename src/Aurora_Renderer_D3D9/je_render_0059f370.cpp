// Function: je_render_0059f370
// Address:  0x0059f370 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:15.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f370
/*
 * Notes:
 * Purpose: Lazily initializes or validates a sub-object pointer at this+0x70 on a D3D9 renderer object (Aurora_Renderer_D3D9.cpp) and copies a 12-byte Vector3 parameter into offset +0x30 of that sub-object. Struct offsets: Class has vtable at +0x00 (virtual slot 9 at vtable+0x24) and InnerState* m_pState at +0x70 (following 0x6C bytes after the vptr); InnerState has a Vector3 at +0x30. ABI and codegen rationale: Declared as a non-static member function for __thiscall (this in ECX, 3 stack args cleaned by ret 0xc). Slot 9 returns C++ bool so MSVC emits test al, al. Separating the if (m_pState == 0) { if (!vf9(a, b)) return; m_pState->vec = v; } and else { m_pState->vec = v; } blocks reproduces both Vector3 copy sequences (reloading [esi+0x70] after the virtual call in the true branch, reusing EAX in the false branch) with matching ECX/EDX register allocation and tail-duplicated pop esi / ret 0xc epilogues. Edge cases: If m_pState is NULL and vf9(a, b) returns false, the function returns early without writing to memory; if vf9 returns true, it is expected to have initialized this+0x70 to a valid InnerState instance.
 */

#include "je_common.h"

struct InnerState {
    uint8_t pad[0x30];
    Vector3 vec;
};

class Renderer {
public:
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual void vf7() {}
    virtual void vf8() {}
    virtual bool vf9(uint32_t a, uint32_t b) { return false; }

    uint8_t pad[0x6C];
    InnerState* m_pState;

    void sub_0059f370(uint32_t a, uint32_t b, const Vector3& v);
};

void Renderer::sub_0059f370(uint32_t a, uint32_t b, const Vector3& v) {
    if (m_pState == 0) {
        if (!vf9(a, b)) {
            return;
        }
        m_pState->vec = v;
    } else {
        m_pState->vec = v;
    }
}
