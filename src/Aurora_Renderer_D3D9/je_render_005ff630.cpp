// Function: je_render_005ff630
// Address:  0x005ff630 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:04:51.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff630
/*
 * Notes:
 * CAurEffectController::SetEffectEnabled (Aurora_Renderer_D3D9.cpp) is a __thiscall renderer controller method that toggles a global render effect state and, when enabling, flushes render state beforehand and sets the controller's blend weight to 1.0f via virtual slot 9 (+0x24).
 * 
 * Struct layout and helpers (this in ECX):
 * - +0x00: vtable pointer — slot 9 (+0x24) is virtual void SetBlendWeight(float fWeight, int nMode).
 * - FlushRenderState(): zero-argument __cdecl helper (compiled down to a ret stub in release builds) called before enabling the global state.
 * - SetGlobalRenderState(int bEnable): single-argument __cdecl helper (caller cleans 4 bytes via add esp, 0x4) that applies the enable flag globally.
 * 
 * Parameters and behavior:
 * - Takes a single integer flag bEnable on the stack ([esp+0x4], callee-cleaned via ret 0x4).
 * - If bEnable != 0, calls FlushRenderState().
 * - Unconditionally calls SetGlobalRenderState(bEnable).
 * - If bEnable != 0, invokes this->SetBlendWeight(1.0f, 0) through the vtable.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Because FlushRenderState is a free __cdecl function rather than a member call, bEnable has higher live-range weight than this and is assigned to ESI while this is assigned to EDI.
 * - Encodes 1.0f directly as push 0x3f800000 and schedules test esi, esi ahead of push edi; mov edi, ecx.
 */

#include "je_common.h"

extern "C" void __cdecl FlushRenderState();
extern "C" void __cdecl SetGlobalRenderState(int bEnable);

class CAurEffectController {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetBlendWeight(float fWeight, int nMode);

    void SetEffectEnabled(int bEnable);
};

void CAurEffectController::SetEffectEnabled(int bEnable)
{
    if (bEnable) {
        FlushRenderState();
    }
    SetGlobalRenderState(bEnable);
    if (bEnable) {
        SetBlendWeight(1.0f, 0);
    }
}
