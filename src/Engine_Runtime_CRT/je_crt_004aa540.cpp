// Function: je_crt_004aa540
// Address:  0x004aa540 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:02:18.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004aa540
/*
 * Notes:
 * CCombatCreature::TriggerStateEvent (VA 0x004aa540, 57 bytes) dispatches a named finite-state-machine (FSM) transition event on a creature's combat/action state controller and reports whether a valid transition occurred.
 * 
 * Calling convention and layout: __thiscall with this in ECX and one 32-bit stack parameter szEventName (const char* at [esp+0x4], callee-cleaned via ret 0x4), returning an integer boolean (1 if a state transition succeeded, 0 otherwise). The creature stores its CCreatureStateController* pointer m_pStateController at offset +0x3cc, which embeds a CStateMachine member m_stateMachine inline at offset +0xa0.
 * 
 * Algorithm and side effects:
 * 1. Calls m_pStateController->m_stateMachine.FindEventIndex(szEventName) (VA 0x00474b00), which scans the FSM's 24-byte-stride event name table via strncmp(..., 0x18) and returns the matching event index or -1.
 * 2. Passes that index to m_pStateController->m_stateMachine.TriggerEvent(nEvent) (VA 0x00474950), which looks up m_pTransitionTable[m_nCurrentState * m_nNumEvents + nEvent], updates m_nCurrentState when valid, and returns the next state index or -1.
 * 3. Returns (nextState != -1) as 1 or 0 in EAX.
 * 
 * Edge cases and codegen: m_pStateController is dereferenced unconditionally without a null check; an unknown event name yields -1 from FindEventIndex, which TriggerEvent rejects with -1, causing TriggerStateEvent to return 0. Under MSVC 7.1 /O2, this is saved in ESI, [esi+0x3cc] is reloaded before each call with add ecx, 0xa0, and the != -1 comparison lowers to xor ecx, ecx; cmp eax, -1; setne cl; mov eax, ecx.
 */

class CStateMachine {
public:
    int FindEventIndex(const char* szEventName);
    int TriggerEvent(int nEventIndex);
};

class CCreatureStateController {
public:
    unsigned char m_pad00[0xa0];
    CStateMachine m_stateMachine;    // +0xa0
};

class CCombatCreature {
public:
    unsigned char m_pad000[0x3cc];
    CCreatureStateController* m_pStateController;  // +0x3cc

    int TriggerStateEvent(const char* szEventName);
};

int CCombatCreature::TriggerStateEvent(const char* szEventName) {
    int nEvent = m_pStateController->m_stateMachine.FindEventIndex(szEventName);
    return m_pStateController->m_stateMachine.TriggerEvent(nEvent) != -1;
}
