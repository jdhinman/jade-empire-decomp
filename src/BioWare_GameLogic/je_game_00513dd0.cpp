// Function: je_game_00513dd0
// Address:  0x00513dd0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:12.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513dd0
/*
 * Notes:
 * Subsystem & Role:
 * Observable game node resetter CGameNode::ClearStateAndNotify in BioWare_GameLogic.cpp. Resets m_nState at offset +0x14 to 0 and, if an observer is attached at offset +0x28, tail-calls virtual OnNodeStateCleared(this) at vtable offset +0x20 (slot 8).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameNode* with int m_nState at +0x14 and CNodeObserver* m_pObserver at +0x28.
 * - nUnused ([esp+0x04]): unused 4-byte parameter slot reused to pass this to the observer.
 * - CNodeObserver vtable +0x20 (slot 8): virtual void OnNodeStateCleared(CGameNode*).
 * 
 * Algorithm & Side Effects:
 * 1. Zeroes m_nState (+0x14) and checks m_pObserver (+0x28).
 * 2. If non-null, writes this into [esp+0x04] and tail-jumps to vtable slot 8; otherwise returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 sibling virtual tail-call pattern identically.
 */

class CGameNode;

class CNodeObserver {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void OnNodeStateCleared(CGameNode* pNode);
};

class CGameNode {
public:
    unsigned char m_pad00[0x14];
    int m_nState;
    unsigned char m_pad18[0x10];
    CNodeObserver* m_pObserver;

    void ClearStateAndNotify(int nUnused);
};

void CGameNode::ClearStateAndNotify(int nUnused) {
    m_nState = 0;
    if (m_pObserver != 0) {
        m_pObserver->OnNodeStateCleared(this);
    }
}
