// Function: je_render_0059f450
// Address:  0x0059f450 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:53.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f450
/*
 * Notes:
 * Purpose: AuroraRendererD3D9::sub_0059f450 lazily initializes or binds a renderer state/target sub-object and updates a 3-component vector field (e.g., color, position, or shader parameter) inside it. Struct Offsets: `this` (AuroraRendererD3D9) holds its vtable pointer at +0x00 and a pointer to the target sub-object (`TargetData* m_pTarget`) at +0x70 (after 0x6C bytes of fields following the vptr). Vtable slot 9 (offset +0x24) is a virtual initialization/lookup method taking two 32-bit arguments and returning `bool` (`al`). Inside `TargetData`, the 12-byte `Vector3` field resides at offset +0x24. ABI & Codegen Rationale: Uses `__thiscall` (`ecx` = `this`, 3 stack arguments totaling 12 bytes cleaned via `ret 0xc`: two 32-bit values at `[esp+0x8]`/`[esp+0xc]` and `const Vector3&` at `[esp+0x10]`). Writing `if (!m_pTarget) { if (!VFunc9(a, b)) return; m_pTarget->m_vec = v; return; } m_pTarget->m_vec = v;` causes MSVC .NET 2003 (`/O2 /Ob2`) to emit two separate inlined `Vector3` assignment sequences (`add eax, 0x24` followed by three 32-bit moves) with distinct register choices (`ecx`/`edx` vs `edx`/`ecx`) and duplicated `pop esi; ret 0xc` epilogues, matching the original binary byte-for-byte. Edge Cases: If `m_pTarget` is initially null and `VFunc9(a, b)` returns `false`, the function exits early without dereferencing `m_pTarget`; if `VFunc9(a, b)` returns `true`, it assumes `m_pTarget` was populated by the virtual call and reloads `[esi+0x70]` before writing `m_vec`.
 */

#include "je_common.h"

struct TargetData {
    uint8_t pad00[0x24];
    Vector3 m_vec;
};

class AuroraRendererD3D9 {
public:
    virtual void VFunc0() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual void VFunc7() {}
    virtual void VFunc8() {}
    virtual bool VFunc9(uint32_t a, uint32_t b) { return false; }

    uint8_t pad04[0x6C];
    TargetData* m_pTarget;

    void sub_0059f450(uint32_t a, uint32_t b, const Vector3& v);
};

void AuroraRendererD3D9::sub_0059f450(uint32_t a, uint32_t b, const Vector3& v) {
    if (!m_pTarget) {
        if (!VFunc9(a, b)) {
            return;
        }
        m_pTarget->m_vec = v;
        return;
    }
    m_pTarget->m_vec = v;
}
