// Function: je_crt_00644690
// Address:  0x00644690 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:28.833Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00644690
/*
 * Notes:
 * Subsystem & Role:
 * Renderer node derived constructor CRenderNodeDerived::CRenderNodeDerived. Delegates initialization to the base CRenderNodeBase constructor (0x00626650) with the provided context argument, installs the derived vtable (0x0073BE7C) at offset +0x00, and returns this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CRenderNodeDerived* instance being constructed.
 * - pContext ([esp+0x04]): void* initialization parameter forwarded to CRenderNodeBase::CRenderNodeBase(void*).
 * - +0x00: vtable pointer set to CRenderNodeDerived::vftable (0x0073BE7C).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches pContext, preserves this in ESI, and invokes CRenderNodeBase::CRenderNodeBase(pContext).
 * 2. Overwrites [esi] with the derived vtable, restores ESI, and returns this in EAX (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 single-argument derived constructor pattern cleanly with zero stack delta.
 */

class CRenderNodeBase {
public:
    CRenderNodeBase(void* pContext);
    virtual ~CRenderNodeBase();
};

class CRenderNodeDerived : public CRenderNodeBase {
public:
    CRenderNodeDerived(void* pContext);
    virtual ~CRenderNodeDerived();
};

CRenderNodeDerived::CRenderNodeDerived(void* pContext) : CRenderNodeBase(pContext) {
}
