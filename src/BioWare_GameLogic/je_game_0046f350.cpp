// Function: je_game_0046f350
// Address:  0x0046f350 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:32.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f350
/*
 * Notes:
 * Role & Subsystem: Event state setter and notifier on a BioWare Aurora gameplay action/event node (modeled as CActionEventNode::TriggerTypeTwoEvent in BioWare_GameLogic.cpp) that records an event value, tags the event type as 2, and notifies the attached target object.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument nValue at [esp+0x4]; callee cleans 4 bytes via ret 0x4).
 * - +0x00 (4 B): m_nEventValue (uint32_t).
 * - +0x04 (2 B): m_nEventType (uint16_t) — set to 2.
 * - +0x28 (4 B): m_pTarget (CEffectTarget*) — receiver of the notification call.
 * - Callee: CEffectTarget::NotifyStateChange(int, int, int) at 0x004c2720 (__thiscall, 3 args: 0, 1, 0).
 * 
 * Algorithm & Side Effects:
 * 1. Stores nValue into m_nEventValue (+0x00) and sets m_nEventType (+0x04) to 2.
 * 2. Loads m_pTarget from +0x28 into ECX and invokes NotifyStateChange(0, 1, 0) at 0x004c2720.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Assumes m_pTarget (+0x28) is non-null.
 * - MSVC 7.1 (/O2) interleaves the right-to-left argument pushes (0, 1, 0) with the field stores and ECX reload, requiring zero local stack frame and zero callee-saved registers.
 */

#include "je_common.h"

class CEffectTarget {
public:
    void NotifyStateChange(int nArg0, int nArg1, int nArg2);
};

class CActionEventNode {
public:
    uint32_t m_nEventValue;
    uint16_t m_nEventType;
    unsigned char m_pad06[0x22];
    CEffectTarget* m_pTarget;

    void TriggerTypeTwoEvent(uint32_t nValue);
};

void CActionEventNode::TriggerTypeTwoEvent(uint32_t nValue) {
    m_nEventValue = nValue;
    m_nEventType = 2;
    m_pTarget->NotifyStateChange(0, 1, 0);
}
