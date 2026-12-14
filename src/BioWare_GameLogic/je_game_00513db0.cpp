// Function: je_game_00513db0
// Address:  0x00513db0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:11.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513db0
/*
 * Notes:
 * Subsystem & Role:
 * Observable game node setter CGameNode::SetStateAndNotify in BioWare_GameLogic.cpp. Updates m_nState at offset +0x14 and, if an observer is attached at offset +0x28, tail-calls virtual OnNodeStateChanged(this) at vtable offset +0x1C (slot 7).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameNode* with int m_nState at +0x14 and CNodeObserver* m_pObserver at +0x28.
 * - nState ([esp+0x04]): int new state value; stack slot is reused to pass this on tail-call notification.
 * - CNodeObserver vtable +0x1C (slot 7): virtual void OnNodeStateChanged(CGameNode*).
 * 
 * Algorithm & Side Effects:
 * 1. Stores nState into m_nState (+0x14).
 * 2. Loads m_pObserver (+0x28) into ECX; if non-null, writes this into [esp+0x04] and tail-jumps to vtable slot 7; otherwise returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 sibling virtual tail-call observer pattern cleanly.
 */

class CGameNode;

class CNodeObserver {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual void OnNodeStateChanged(CGameNode* pNode);
};

class CGameNode {
public:
    unsigned char m_pad00[0x14];
    int m_nState;
    unsigned char m_pad18[0x10];
    CNodeObserver* m_pObserver;

    void SetStateAndNotify(int nState);
};

void CGameNode::SetStateAndNotify(int nState) {
    m_nState = nState;
    if (m_pObserver != 0) {
        m_pObserver->OnNodeStateChanged(this);
    }
}
