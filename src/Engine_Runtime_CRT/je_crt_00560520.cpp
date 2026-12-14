// Function: je_crt_00560520
// Address:  0x00560520 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:29.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560520
/*
 * Notes:
 * Subsystem & Role:
 * UI scroll forwarding helper CPanelScrollProxy::ForwardScrollDown in the UI menu subsystem. Follows the two-level pointer chain from this->m_pContainer (+0x8C) to m_pScrollTarget (+0x1A8) and, if non-null, tail-calls ScrollDown (0x005523D0) with the incoming scroll delta.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelScrollProxy* with CPanelContainer* m_pContainer at +0x8C.
 * - CPanelContainer::m_pScrollTarget (+0x1A8): CUIScrollTarget* nullable scroll receiver.
 * - nDelta ([esp+0x04]): int scroll argument forwarded without modification via sibling tail call.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pContainer (+0x8C) into EAX and m_pScrollTarget (+0x1A8) into ECX.
 * 2. Tests ECX for NULL; if non-null, jumps directly to CUIScrollTarget::ScrollDown; otherwise returns cleanly via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 applies sibling tail-call optimization (jmp 0x005523D0) across matching __thiscall signatures, matching all 6 instructions with zero stack delta.
 */

class CUIScrollTarget {
public:
    void ScrollDown(int nDelta);
};

struct CPanelContainer {
    unsigned char m_pad00[0x1a8];
    CUIScrollTarget* m_pScrollTarget;
};

class CPanelScrollProxy {
public:
    unsigned char m_pad00[0x8c];
    CPanelContainer* m_pContainer;

    void ForwardScrollDown(int nDelta);
};

void CPanelScrollProxy::ForwardScrollDown(int nDelta) {
    CUIScrollTarget* pTarget = m_pContainer->m_pScrollTarget;
    if (pTarget != 0) {
        pTarget->ScrollDown(nDelta);
    }
}
