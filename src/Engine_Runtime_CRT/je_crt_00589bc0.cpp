// Function: je_crt_00589bc0
// Address:  0x00589bc0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:27.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589bc0
/*
 * Notes:
 * Subsystem & Role:
 * UI screen derived constructor CUIScreenDerived::CUIScreenDerived. Forwards its single owner/parent pointer parameter to the base CUIScreenBase constructor (0x00532A50), installs the derived vtable pointer (0x007010B8) at offset +0x00, and returns this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIScreenDerived* instance being constructed.
 * - pOwner ([esp+0x04]): void* parent/owner pointer forwarded to CUIScreenBase::CUIScreenBase(void*).
 * - +0x00: vtable pointer set to CUIScreenDerived::vftable (0x007010B8).
 * 
 * Algorithm & Side Effects:
 * 1. Loads pOwner from [esp+0x04], saves this in ESI, and calls CUIScreenBase::CUIScreenBase(pOwner).
 * 2. Writes the derived vtable address to [esi], restores ESI, and returns this in EAX (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 single-argument derived constructor pattern cleanly with zero stack delta.
 */

class CUIScreenBase {
public:
    CUIScreenBase(void* pOwner);
    virtual ~CUIScreenBase();
};

class CUIScreenDerived : public CUIScreenBase {
public:
    CUIScreenDerived(void* pOwner);
    virtual ~CUIScreenDerived();
};

CUIScreenDerived::CUIScreenDerived(void* pOwner) : CUIScreenBase(pOwner) {
}
