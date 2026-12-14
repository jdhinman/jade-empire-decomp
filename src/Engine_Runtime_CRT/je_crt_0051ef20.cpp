// Function: je_crt_0051ef20
// Address:  0x0051ef20 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:18:51.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ef20
/*
 * Notes:
 * Virtual-dispatch forwarding wrapper CExoStateHandler::DispatchStateBlocks(void* pContext, CExoObjectState* pState) in Engine_Runtime_CRT.cpp at VA 0x0051EF20 (39 bytes).
 * 
 * Role & Subsystem:
 * Unpacks three embedded sub-structure addresses from a composite state object (CExoObjectState) and forwards them alongside a context argument to virtual method slot 28 (vtable offset +0x70) on the current polymorphic handler instance.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): pointer to a polymorphic CExoStateHandler whose vtable pointer is at [ecx+0x00] and whose target virtual method ApplyStateBlocks resides at vtable offset +0x70 (index 28).
 * - `pContext` ([esp+0x4] on entry): opaque context parameter forwarded as the first argument to ApplyStateBlocks.
 * - `pState` ([esp+0x8] on entry): pointer to a CExoObjectState record containing three sub-blocks:
 *   - `+0x100` (m_nPrimaryBlock): passed as the third argument.
 *   - `+0x1C4` (m_nSecondaryBlock): passed as the fourth argument.
 *   - `+0x28C` (m_nTertiaryBlock): passed as the second argument.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pState` into EAX and the object's vtable pointer `[ecx]` into EDX, preserving ESI.
 * 2. Computes `&pState->m_nSecondaryBlock` (`lea esi, [eax+0x1C4]`) and pushes it, then `&pState->m_nPrimaryBlock` (`lea esi, [eax+0x100]`) and pushes it, then adds `0x28C` in-place to EAX (`add eax, 0x28C`) and pushes `&pState->m_nTertiaryBlock`.
 * 3. Reloads `pContext` from `[esp+0x14]` (original `[esp+0x4]` shifted by saved ESI + 3 pushed pointers) and pushes it as the first stack argument.
 * 4. Dispatches `call DWORD PTR [edx+0x70]` with `this` still in ECX, restores ESI, and returns via `ret 0x8`.
 * 
 * Edge Cases & Codegen Notes:
 * - Assumes `pState` is non-null; no null check is performed before computing member offsets.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), reusing ESI for the first two `lea` address computations and mutating EAX in place for the final `+0x28C` offset.
 */

#include "je_common.h"

struct CExoObjectState {
    unsigned char m_pad000[0x100];
    uint32_t m_nPrimaryBlock;
    unsigned char m_pad104[0xC0];
    uint32_t m_nSecondaryBlock;
    unsigned char m_pad1C8[0xC4];
    uint32_t m_nTertiaryBlock;
};

class CExoStateHandler {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void ApplyStateBlocks(void* pContext, uint32_t* pTertiary, uint32_t* pPrimary, uint32_t* pSecondary);

    void DispatchStateBlocks(void* pContext, CExoObjectState* pState);
};

void CExoStateHandler::DispatchStateBlocks(void* pContext, CExoObjectState* pState) {
    ApplyStateBlocks(pContext, &pState->m_nTertiaryBlock, &pState->m_nPrimaryBlock, &pState->m_nSecondaryBlock);
}
