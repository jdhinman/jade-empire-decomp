// Function: je_game_00687da0
// Address:  0x00687da0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:13:31.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687da0
/*
 * Notes:
 * BioWare Aurora Engine gameplay effect override (BioWare_GameLogic.cpp, VA 0x00687da0, 38 bytes): `bool CGameEffectTrigger::ApplyEffect(void* pContext)`, a `__thiscall` derived method that delegates to its base implementation and notifies a target interface via vtable slot `+0x44` whenever the base call succeeds.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGameEffectTrigger`.
 * - `CEffectTarget* m_pTarget` (`this+0xe0`): pointer to target interface exposing `virtual void OnEffectApplied()` at vtable offset `+0x44` (slot 17).
 * - `void* pContext` (`[esp+0x04]`): opaque effect context pointer forwarded to `CGameEffectBase::ApplyEffect` (VA 0x00686840).
 * 
 * Algorithm & Side Effects:
 * - Calls `CGameEffectBase::ApplyEffect(pContext)` and captures the 1-byte boolean result.
 * - If the base call returned `true` (non-zero `al`), loads `m_pTarget` from `[this+0xe0]` and invokes vtable slot `+0x44` (`OnEffectApplied()`).
 * - Returns the original boolean result from the base call in `al`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Loads `pContext` into `eax` before saving `ebx` and `esi`, pushes `eax`, moves `ecx` to `esi`, and calls `CGameEffectBase::ApplyEffect`.
 * - Saves the boolean return in `bl`, branches on `test bl, bl; je`, performs the virtual call through `[esi+0xe0]`, then restores `esi`, copies `bl` back into `al`, pops `ebx`, and cleans the 4-byte stack argument (`ret 0x4`).
 */

class CEffectTarget {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void OnEffectApplied() = 0; // +0x44
};

class CGameEffectBase {
public:
    bool ApplyEffect(void* pContext);
};

class CGameEffectTrigger : public CGameEffectBase {
public:
    unsigned char m_pad00[0xe0];
    CEffectTarget* m_pTarget;

    bool ApplyEffect(void* pContext);
};

bool CGameEffectTrigger::ApplyEffect(void* pContext) {
    bool bApplied = CGameEffectBase::ApplyEffect(pContext);
    if (bApplied) {
        m_pTarget->OnEffectApplied();
    }
    return bApplied;
}
