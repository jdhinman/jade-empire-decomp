// Function: je_anim_004a8fe0
// Address:  0x004a8fe0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:00:52.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8fe0
/*
 * Notes:
 * Subsystem & Role: CArtPlaceable::CanUse(int nEvent) (VA 0x004a8fe0, 35 bytes, Animation_Skeleton.cpp) queries whether an interactive art placeable object's embedded finite-state machine permits a transition for the requested use/action event index nEvent. Invoked by CNWVirtualMachineCommands::ExecuteCommandCheckActionAvailable (0x00483a70) during NWScript placeable-interaction checks.
 * 
 * Calling Convention & Registers: 32-bit x86 MSVC __thiscall (this = CArtPlaceable* passed in ECX; 1 stack argument int32_t nEvent at [esp+0x4], callee-cleaned via ret 0x4; returns int32_t boolean 0 or 1 in EAX). Uses zero callee-saved registers, zero local stack frame, and no /GS security cookie.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CArtPlaceable (this): +0x3cc CPlaceableFSM* m_pFSM (pointer to the placeable's static/instance FSM controller).
 * - CPlaceableFSM: +0xa0 CStateMachine m_stateMachine (embedded state machine subobject adjusted via add ecx, 0xa0).
 * - Callee: CStateMachine::ProcessEvent(int32_t nEvent) (0x00474950, __thiscall, ret 0x4), which checks 0 <= nEvent < m_nNumEvents, looks up m_pTransitionTable[m_nCurrentState * m_nNumEvents + nEvent], and returns the next state index or -1 (0xFFFFFFFF) if the event is disallowed.
 * 
 * Edge Cases & Invariants: Assumes m_pFSM (+0x3cc) is non-null whenever CanUse is called; modders creating custom interactive placeables must ensure CreateStaticFSM() has initialized +0x3cc before script queries. Returns 1 whenever ProcessEvent(nEvent) != -1 (note that ProcessEvent advances m_nCurrentState if valid, or returns -1 for out-of-range/disallowed events, yielding 0).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Writing the single direct return expression return m_pFSM->m_stateMachine.ProcessEvent(nEvent) != -1; (without caching m_pFSM into a local pointer) lets MSVC 7.1 evaluate the stack argument first (mov eax, [esp+0x4]) ahead of loading m_pFSM (mov ecx, [ecx+0x3cc]), interleave push eax with add ecx, 0xa0, and materialize the integer boolean via the exact branchless sequence xor ecx, ecx; cmp eax, 0xffffffff; setne cl; mov eax, ecx; ret 0x4 across all 10/10 instructions.
 */

#include "je_common.h"

class CStateMachine {
public:
    int32_t ProcessEvent(int32_t nEvent);
};

class CPlaceableFSM {
public:
    uint8_t m_pad00[0xa0];
    CStateMachine m_stateMachine;
};

class CArtPlaceable {
public:
    uint8_t m_pad000[0x3cc];
    CPlaceableFSM* m_pFSM;

    int32_t CanUse(int32_t nEvent);
};

int32_t CArtPlaceable::CanUse(int32_t nEvent) {
    return m_pFSM->m_stateMachine.ProcessEvent(nEvent) != -1;
}
