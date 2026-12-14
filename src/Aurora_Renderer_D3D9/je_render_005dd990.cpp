// Function: je_render_005dd990
// Address:  0x005dd990 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:44:07.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd990
/*
 * Notes:
 * Role & Subsystem:
 * Property-copy helper (`CopyRenderObjectWeight`) in `Aurora_Renderer_D3D9.cpp` that reads a scalar floating-point property from a source polymorphic render object via virtual getter (vtable offset `0x118`) and writes it to a destination render object via virtual setter (vtable offset `0x114`).
 * 
 * Parameters & Layout:
 * - `pSrc` (`[esp+0x4]`, `CAuroraRenderObject*`, `__cdecl`): source render object whose vtable pointer is dereferenced at `[pSrc]` to dispatch slot 70 (`+0x118`, `float GetRenderWeight()`).
 * - `pDst` (`[esp+0x8]`, `CAuroraRenderObject*`, `__cdecl`): destination render object whose vtable pointer is dereferenced at `[pDst]` to dispatch slot 69 (`+0x114`, `void SetRenderWeight(float)`).
 * - Return: `void` (caller cleans 8 bytes, plain `ret`).
 * 
 * Algorithm & Side Effects:
 * Loads `pSrc` into `ECX` and its vtable into `EAX`, preserves `pDst` in `ESI` and `pDst`'s vtable in `EDI`, and invokes `pSrc->GetRenderWeight()` (`call DWORD PTR [eax+0x118]`), which returns the `float` value on x87 `ST(0)`. Allocates 4 bytes on the stack (`push ecx`), moves `pDst` into `ECX`, pops `ST(0)` as a 32-bit `float` into `[esp]` (`fstp DWORD PTR [esp]`), and invokes `pDst->SetRenderWeight(float)` (`call DWORD PTR [edi+0x114]`). Side effects are entirely delegated to the destination object's virtual setter.
 * 
 * Edge Cases & Invariants:
 * Assumes both `pSrc` and `pDst` are valid non-null polymorphic `CAuroraRenderObject` instances implementing vtable slots 69 (`+0x114`) and 70 (`+0x118`). Passing `pSrc == pDst` is safe as long as the getter/setter pair is idempotent.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `pDst` and its vtable are hoisted into `ESI` and `EDI` before the first virtual call so they survive across `GetRenderWeight()`. MSVC passes the `ST(0)` float return value directly as the stack argument to `SetRenderWeight` using the standard `push ecx; mov ecx, esi; fstp DWORD PTR [esp]` sequence.
 */

#include "je_common.h"

class CAuroraRenderObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void SetRenderWeight(float fWeight) = 0; // +0x114 (slot 69)
    virtual float GetRenderWeight() = 0;             // +0x118 (slot 70)
};

void CopyRenderObjectWeight(CAuroraRenderObject* pSrc, CAuroraRenderObject* pDst) {
    pDst->SetRenderWeight(pSrc->GetRenderWeight());
}
