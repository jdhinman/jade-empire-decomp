// Function: je_crt_0055c010
// Address:  0x0055c010 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:44.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c010
/*
 * Notes:
 * Subsystem & Role:
 * UI panel forwarding constructor CPanelModalDialog::CPanelModalDialog. Forwards both constructor arguments (owner pointer and panel ID) directly to the base CUIPanelBase constructor (0x0051C500) and returns this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelModalDialog* object being constructed.
 * - pOwner ([esp+0x04]): void* parent panel/manager pointer.
 * - nPanelId ([esp+0x08]): int panel identifier.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and pushes nPanelId and pOwner onto the stack for CUIPanelBase::CUIPanelBase.
 * 2. Restores ESI, returns this in EAX, and cleans 8 bytes via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 11 instructions of the MSVC 7.1 /O2 two-argument forwarding constructor cleanly with zero stack delta.
 */

class CUIPanelBase {
public:
    CUIPanelBase(void* pOwner, int nPanelId);
};

class CPanelModalDialog : public CUIPanelBase {
public:
    CPanelModalDialog(void* pOwner, int nPanelId);
};

CPanelModalDialog::CPanelModalDialog(void* pOwner, int nPanelId)
    : CUIPanelBase(pOwner, nPanelId) {
}
