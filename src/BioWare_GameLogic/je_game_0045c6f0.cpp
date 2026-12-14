// Function: je_game_0045c6f0
// Address:  0x0045c6f0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:34:07.921Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c6f0
/*
 * Notes:
 * Role & Subsystem:
 * Action status query method (CCombatAction::GetActionStatus) in the BioWare Aurora game logic / combat subsystem (BioWare_GameLogic.cpp). Inspects the action's associated target pointer at offset +0x90 and queries its virtual active/readiness predicate to determine whether the action is in active state 3 or idle state 0.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CCombatAction instance.
 *   - Offset +0x90 (m_pTarget): Pointer to a polymorphic CCombatTarget object (may be NULL).
 * - CCombatTarget vtable slot 10 (offset +0x28): Virtual predicate IsTargetActive() returning a non-zero integer when the target is active/valid.
 * 
 * Algorithm & Side Effects:
 * Checks whether m_pTarget is non-null. If valid, invokes m_pTarget->IsTargetActive() through virtual slot +0x28. If the virtual predicate returns a non-zero value, returns status code 3 in EAX; otherwise (null target or inactive target), returns 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) emits cmp DWORD PTR [ecx+0x90],0 / je exit, reloads ECX from [ecx+0x90], fetches the vtable pointer into EAX, calls DWORD PTR [eax+0x28], tests EAX for zero, and returns 3 (mov eax,3 / ret) or falls into the shared xor eax,eax / ret epilogue without needing any callee-saved registers.
 */

class CCombatTarget {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual int IsTargetActive();
};

class CCombatAction {
public:
    unsigned char m_pad00[0x90];
    CCombatTarget* m_pTarget;

    int GetActionStatus();
};

int CCombatAction::GetActionStatus() {
    if (m_pTarget != 0 && m_pTarget->IsTargetActive() != 0) {
        return 3;
    }
    return 0;
}
