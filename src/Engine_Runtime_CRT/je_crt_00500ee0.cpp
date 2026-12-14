// Function: je_crt_00500ee0
// Address:  0x00500ee0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:09:09.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500ee0
/*
 * Notes:
 * Role & Subsystem:
 * Target-deactivation lifecycle method (`CRuntimeSession::DeactivateTarget`) in `Engine_Runtime_CRT.cpp` that guards against a null bound target at `this + 0x90`, notifies the target via virtual slot 115 (`+0x1CC`), and tail-calls the session's finalization routine (`0x004FFC20`).
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to `CRuntimeSession`.
 * - `this + 0x90`: `m_pTarget` (`CRuntimeTarget*`) — polymorphic target object implementing virtual slot 115 (`+0x1CC`, `void OnDeactivate()`).
 * - Return (`EAX`, `int32_t`): `0` if `m_pTarget == NULL`, or the status/result code returned by `FinalizeDeactivation()` (`0x004FFC20`).
 * 
 * Algorithm & Side Effects:
 * Saves `this` in `ESI` and checks whether `m_pTarget` (`[esi + 0x90]`) is `NULL`. If null, returns `0` immediately with no side effects. Otherwise loads `m_pTarget` into `ECX`, dispatches its virtual `OnDeactivate()` method at `[vftable + 0x1CC]`, restores `this` into `ECX`, pops `ESI`, and tail-jumps to `CRuntimeSession::FinalizeDeactivation()` (`0x004FFC20`).
 * 
 * Edge Cases & Invariants:
 * Null-safe when `m_pTarget == NULL`. Assumes that if `m_pTarget` is non-null, its vtable is valid and `OnDeactivate()` does not destroy `this` before `FinalizeDeactivation()` executes.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), the null check `cmp DWORD PTR [esi+0x90], 0; jne` keeps the early-return epilogue (`xor eax, eax; pop esi; ret`) inline right after the branch, while the non-null path reloads `m_pTarget`, performs the indirect virtual call `call DWORD PTR [eax+0x1cc]`, and tail-call-optimizes `return FinalizeDeactivation()` into `mov ecx, esi; pop esi; jmp 0x4ffc20`.
 */

#include "je_common.h"

class CRuntimeTarget {
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void Slot103() = 0;
    virtual void Slot104() = 0;
    virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual void Slot107() = 0;
    virtual void Slot108() = 0;
    virtual void Slot109() = 0;
    virtual void Slot110() = 0;
    virtual void Slot111() = 0;
    virtual void Slot112() = 0;
    virtual void Slot113() = 0;
    virtual void Slot114() = 0;
    virtual void OnDeactivate() = 0; // +0x1CC (slot 115)
};

class CRuntimeSession {
public:
    unsigned char m_aHeader[0x90];
    CRuntimeTarget* m_pTarget;

    int32_t FinalizeDeactivation();
    int32_t DeactivateTarget();
};

int32_t CRuntimeSession::DeactivateTarget() {
    if (!m_pTarget) {
        return 0;
    }
    m_pTarget->OnDeactivate();
    return FinalizeDeactivation();
}
