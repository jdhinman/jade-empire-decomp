// Function: je_game_0045c580
// Address:  0x0045c580 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:38.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c580
/*
 * Notes:
 * BioWare Aurora Engine gameplay component helper (BioWare_GameLogic.cpp, VA 0x0045c580, 37 bytes): `int CGameComponent::QueryEntityCombatFlag()`, a `__thiscall` delegating accessor that safely forwards a virtual query through an optional holder object to its owned entity.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGameComponent`.
 * - `CEntityHolder* m_pHolder` (`this+0x90`): nullable pointer to an intermediate holder interface exposing `virtual CGameEntity* GetEntity()` at vtable offset `+0x28` (slot 10).
 * - `CGameEntity`: target entity interface exposing `virtual int GetCombatFlag()` at vtable offset `+0x158` (slot 86).
 * 
 * Algorithm & Side Effects:
 * - Checks if `m_pHolder` is non-null; if so, invokes `m_pHolder->GetEntity()` via vtable slot `+0x28`.
 * - If the returned `CGameEntity*` pointer is non-null, delegates to `pEntity->GetCombatFlag()` via vtable slot `+0x158` and returns its result.
 * - If either `m_pHolder` or the retrieved `CGameEntity*` is null, returns `0` cleanly without dereferencing null pointers.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Tests `m_pHolder` directly in memory (`cmp DWORD PTR [ecx+0x90], 0; je`), reloads `ecx` from `[ecx+0x90]`, and performs the indirect `call DWORD PTR [eax+0x28]`.
 * - On non-null `eax`, MSVC applies sibling tail-call optimization: loads the entity vtable into `edx`, moves `eax` into `ecx` as the new `this`, and jumps directly to `DWORD PTR [edx+0x158]` with zero stack frame overhead.
 */

class CGameEntity {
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
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual void VFunc60() {}
    virtual void VFunc64() {}
    virtual void VFunc68() {}
    virtual void VFunc6C() {}
    virtual void VFunc70() {}
    virtual void VFunc74() {}
    virtual void VFunc78() {}
    virtual void VFunc7C() {}
    virtual void VFunc80() {}
    virtual void VFunc84() {}
    virtual void VFunc88() {}
    virtual void VFunc8C() {}
    virtual void VFunc90() {}
    virtual void VFunc94() {}
    virtual void VFunc98() {}
    virtual void VFunc9C() {}
    virtual void VFuncA0() {}
    virtual void VFuncA4() {}
    virtual void VFuncA8() {}
    virtual void VFuncAC() {}
    virtual void VFuncB0() {}
    virtual void VFuncB4() {}
    virtual void VFuncB8() {}
    virtual void VFuncBC() {}
    virtual void VFuncC0() {}
    virtual void VFuncC4() {}
    virtual void VFuncC8() {}
    virtual void VFuncCC() {}
    virtual void VFuncD0() {}
    virtual void VFuncD4() {}
    virtual void VFuncD8() {}
    virtual void VFuncDC() {}
    virtual void VFuncE0() {}
    virtual void VFuncE4() {}
    virtual void VFuncE8() {}
    virtual void VFuncEC() {}
    virtual void VFuncF0() {}
    virtual void VFuncF4() {}
    virtual void VFuncF8() {}
    virtual void VFuncFC() {}
    virtual void VFunc100() {}
    virtual void VFunc104() {}
    virtual void VFunc108() {}
    virtual void VFunc10C() {}
    virtual void VFunc110() {}
    virtual void VFunc114() {}
    virtual void VFunc118() {}
    virtual void VFunc11C() {}
    virtual void VFunc120() {}
    virtual void VFunc124() {}
    virtual void VFunc128() {}
    virtual void VFunc12C() {}
    virtual void VFunc130() {}
    virtual void VFunc134() {}
    virtual void VFunc138() {}
    virtual void VFunc13C() {}
    virtual void VFunc140() {}
    virtual void VFunc144() {}
    virtual void VFunc148() {}
    virtual void VFunc14C() {}
    virtual void VFunc150() {}
    virtual void VFunc154() {}
    virtual int GetCombatFlag() = 0; // +0x158
};

class CEntityHolder {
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
    virtual CGameEntity* GetEntity() = 0; // +0x28
};

class CGameComponent {
public:
    unsigned char m_pad00[0x90];
    CEntityHolder* m_pHolder;

    int QueryEntityCombatFlag();
};

int CGameComponent::QueryEntityCombatFlag() {
    if (m_pHolder == 0) {
        return 0;
    }
    CGameEntity* pEntity = m_pHolder->GetEntity();
    if (pEntity == 0) {
        return 0;
    }
    return pEntity->GetCombatFlag();
}
