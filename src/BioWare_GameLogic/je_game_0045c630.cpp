// Function: je_game_0045c630
// Address:  0x0045c630 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:38.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c630
/*
 * Notes:
 * Role & Subsystem:
 * `CNWSObjectProxy::QueryHostStateValue` (VA 0x0045c630, 37 bytes) in `BioWare_GameLogic.cpp`. Null-safe two-hop virtual query on a BioWare game object/proxy: fetches an intermediate entity state interface from the attached host (`m_pHost` at `+0x90`, vtable slot 10 `+0x28`), then delegates via virtual tail-call to `QueryStateValue()` (vtable slot 89 `+0x164`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWSObjectProxy*`): Owning game object/proxy.
 * - `this + 0x90` (`m_pHost`, `CGameEntityHost*`): Nullable pointer to the host interface.
 * - `CGameEntityHost` vtable slot 10 (`+0x28`, `GetEntityState()`): Returns `CGameEntityState*` (or `NULL`).
 * - `CGameEntityState` vtable slot 89 (`+0x164`, `QueryStateValue()`): Returns a 32-bit state/flag integer in `eax`.
 * - Returns (`eax`, `int32_t`): Result of `pState->QueryStateValue()`, or `0` if either `m_pHost` or `pState` is null.
 * 
 * Algorithm & Side Effects:
 * - Tests `m_pHost == NULL`; if null, returns `0`.
 * - Invokes `m_pHost->GetEntityState()` (`call [eax+0x28]`) and tests the returned `pState` for null; if null, returns `0`.
 * - Otherwise tail-calls `pState->QueryStateValue()` via `jmp DWORD PTR [edx+0x164]` with `ecx = pState`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - Writing sequential early-return guards (`if (!m_pHost) return 0; ... if (!pState) return 0; return pState->QueryStateValue();`) causes MSVC 7.1 to emit the shared `xor eax, eax; ret` block inline before the `jne` branch to the virtual tail-call, matching all 12 instructions identically.
 */

#include "je_common.h"

class CGameEntityState {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88();
    virtual int32_t QueryStateValue(); // +0x164 (slot 89)
};

class CGameEntityHost {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CGameEntityState* GetEntityState(); // +0x28 (slot 10)
};

class CNWSObjectProxy {
public:
    uint8_t m_pad00[0x90];
    CGameEntityHost* m_pHost;

    int32_t QueryHostStateValue();
};

int32_t CNWSObjectProxy::QueryHostStateValue() {
    if (!m_pHost) {
        return 0;
    }
    CGameEntityState* pState = m_pHost->GetEntityState();
    if (!pState) {
        return 0;
    }
    return pState->QueryStateValue();
}
