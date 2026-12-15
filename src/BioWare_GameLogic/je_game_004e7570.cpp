// Function: je_game_004e7570
// Address:  0x004e7570 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:50:49.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7570
/*
 * Notes:
 * CJECreature::CanAffordStyleCost (BioWare_GameLogic.cpp, VA 0x004e7570) validates whether a creature has sufficient Chi, Focus, and Health to activate a combat style and optionally triggers audio/visual and tutorial failure feedback.
 * 
 * Parameters & Key Offsets:
 * - this (CJECreature*): m_idObject (CObjectHandle) at +0x8; virtual IsPlayerControlled() at vtable +0x28; status bitfield checked via HasStatusFlag(nFlag) at +0x678.
 * - nStyleId (int): combat style identifier passed to GetStyleResourceCost(nStyleId, nResourceType, &state.m_nCostType).
 * - bShowFeedback (int): non-zero emits feedback when resources are insufficient.
 * 
 * Algorithm & Side Effects:
 * - Immediately returns 0 if HasStatusFlag(0x31) is set (style usage blocked).
 * - Sequentially checks Chi (resource 1, bypassed if HasStatusFlag(0x48) is active), Focus (resource 2), and Health (resource 0), recording the first deficient resource type in state.m_nMissingResource (default 4).
 * - If bShowFeedback is non-zero and bCanAfford is 0, passes m_idObject by value (invoking its self-check copy constructor) to TriggerStyleCostFeedback, then for player-controlled creatures constructs a temporary CTutorialMessage to display StrRef 0x1bb42 (Chi, type 14) or 0x126a6 (Focus, type 15) with SEH states 1 and 0.
 * - Grouping m_nCostType and m_nMissingResource in a local struct keeps m_nMissingResource on the stack at [esp+0x14], freeing ebp for bCanAfford.
 */

#include "je_common.h"

struct CObjectHandle {
    unsigned int m_nId;

    CObjectHandle() : m_nId(0) {}
    CObjectHandle(const CObjectHandle& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CJECreature;

class CTutorialMessage {
public:
    virtual ~CTutorialMessage() {}
    void Display(CJECreature* pCreature, int nType, int nStrRef);
};

extern void TriggerStyleCostFeedback(int nCostType, CObjectHandle idObject, int nCategory, int nParam4, int nParam5, int nParam6, int nParam7);

class CJECreature {
public:
    unsigned char m_pad04[0x4];
    CObjectHandle m_idObject;

    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual int IsPlayerControlled() = 0;

    int HasStatusFlag(int nFlag);
    int GetStyleResourceCost(int nStyleId, int nResourceType, int* pOutCostType);
    int GetCurrentResource(int nResourceType);

    int CanAffordStyleCost(int nStyleId, int bShowFeedback);
};

struct SStyleCostState {
    int m_nCostType;
    int m_nMissingResource;
};

int CJECreature::CanAffordStyleCost(int nStyleId, int bShowFeedback) {
    int bCanAfford = 1;
    if (HasStatusFlag(0x31)) {
        return 0;
    }

    SStyleCostState state;
    state.m_nCostType = 0;
    state.m_nMissingResource = 4;

    int nCost = GetStyleResourceCost(nStyleId, 1, &state.m_nCostType);
    if (GetCurrentResource(1) < nCost && !HasStatusFlag(0x48)) {
        bCanAfford = 0;
        state.m_nMissingResource = 1;
    } else {
        nCost = GetStyleResourceCost(nStyleId, 2, &state.m_nCostType);
        if (GetCurrentResource(2) < nCost) {
            bCanAfford = 0;
            state.m_nMissingResource = 2;
        } else {
            nCost = GetStyleResourceCost(nStyleId, 0, &state.m_nCostType);
            if (GetCurrentResource(0) < nCost) {
                bCanAfford = 0;
                state.m_nMissingResource = 0;
            }
        }
    }

    if (bShowFeedback && !bCanAfford) {
        TriggerStyleCostFeedback(state.m_nCostType, m_idObject, 3, -1, 1, 0, 1);
        if (IsPlayerControlled()) {
            switch (state.m_nMissingResource) {
            case 2:
                CTutorialMessage().Display(this, 15, 0x126a6);
                break;
            case 1:
                CTutorialMessage().Display(this, 14, 0x1bb42);
                break;
            }
        }
    }

    return bCanAfford;
}
