// Function: je_crt_005560e0
// Address:  0x005560e0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:52.005Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005560e0
/*
 * Notes:
 * BioWare Aurora Engine GUI screen callback `CGuiScreenPanel::OnActionTriggerSecondary(int nParam1, int nParam2)` (22 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Paired with `OnActionTriggerPrimary` (`0x00555DD0`), handles a two-parameter GUI event callback by looking up a fixed control ID (`0x1FC4B`) through the panel's control-lookup interface at `+0x28` (vtable slot 0) and invoking its activation method (`0x00560520`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGuiScreenPanel*` instance.
 *   - `+0x28`: `CGuiControlLookup* m_pControlLookup` — interface whose vtable slot 0 resolves control ID `0x1FC4B` to a `CGuiActionControl*`.
 * - `nParam1`, `nParam2`: Unused two-argument GUI callback parameters (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pControlLookup` from `[ecx+0x28]` and invokes vtable slot 0 with `0x1FC4B`.
 * 2. Moves the returned `CGuiActionControl*` into `ecx` and calls `ActivateControl()` (`0x00560520`).
 * 3. Cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a frameless 7-instruction chained virtual-to-direct call sequence.
 */

class CGuiActionControl { public: void ActivateControl(); };
class CGuiControlLookup { public: virtual CGuiActionControl* FindControlById(unsigned int nControlId); };
class CGuiScreenPanel
{
public:
    unsigned char m_pad00[0x28];
    CGuiControlLookup* m_pControlLookup;
    void OnActionTriggerSecondary(int nParam1, int nParam2);
};
void CGuiScreenPanel::OnActionTriggerSecondary(int nParam1, int nParam2)
{
    m_pControlLookup->FindControlById(0x1FC4B)->ActivateControl();
}
