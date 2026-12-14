// Function: je_crt_00560500
// Address:  0x00560500 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:28.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560500
/*
 * Notes:
 * Subsystem & Role:
 * UI scroll forwarding helper CPanelScrollProxy::ForwardScrollUp in the UI menu subsystem. Follows the two-level pointer chain from this->m_pContainer (+0x8C) to m_pScrollTarget (+0x1A8) and, if non-null, tail-calls ScrollUp (0x005523C0) with the incoming scroll delta.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelScrollProxy* with CPanelContainer* m_pContainer at +0x8C.
 * - CPanelContainer::m_pScrollTarget (+0x1A8): CUIScrollTarget* nullable scroll receiver.
 * - nDelta ([esp+0x04]): int scroll argument forwarded without modification via sibling tail call.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pContainer (+0x8C) into EAX and m_pScrollTarget (+0x1A8) into ECX.
 * 2. Tests ECX for NULL; if non-null, jumps directly to CUIScrollTarget::ScrollUp (sibling call optimization); otherwise returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 applies sibling tail-call optimization (jmp 0x005523C0) when forwarding the identical __thiscall stack signature, matching all 6 instructions identically.
 */

class CUIScrollTarget {
public:
    void ScrollUp(int nDelta);
};

struct CPanelContainer {
    unsigned char m_pad00[0x1a8];
    CUIScrollTarget* m_pScrollTarget;
};

class CPanelScrollProxy {
public:
    unsigned char m_pad00[0x8c];
    CPanelContainer* m_pContainer;

    void ForwardScrollUp(int nDelta);
};

void CPanelScrollProxy::ForwardScrollUp(int nDelta) {
    CUIScrollTarget* pTarget = m_pContainer->m_pScrollTarget;
    if (pTarget != 0) {
        pTarget->ScrollUp(nDelta);
    }
}
