// Function: je_game_0046f5b0
// Address:  0x0046f5b0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:30:40.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f5b0
/*
 * Notes:
 * CTargetTracker::UpdateTrackedLeader (0x0046f5b0, 146 bytes) updates or clears a tracked party-leader object ID depending on the tracker's mode (1 = synchronize tracked leader, 2 = conditionally clear owner if it matches the active party leader).
 * 
 * Parameters & Key Fields:
 * - this (CTargetTracker*): Tracker instance with:
 *   - m_oidOwner (+0x00, unsigned long): Owner object ID cleared to g_oidUnassigned (0x0075b394) in mode 2 when matching the current leader.
 *   - m_oidTracked (+0x18, unsigned long): Cached party-leader object ID updated in mode 1.
 *   - m_nTrackMode (+0x1c, int): Tracking behavior selector (1 or 2).
 * - bClearOwner (int): Non-zero flag enabling the mode 2 owner-clear check.
 * - g_pAppManager (0x0076c924): Provides m_pServerExoApp (+0xa0) -> GetModule() (0x00424700).
 * - CNWSModule::m_PartyLeader (+0x58c): Embedded 6-byte struct holding m_oidLeader (+0x58c) and m_wActiveFlag (+0x590); returns m_oidLeader when m_wActiveFlag == 1, otherwise g_oidInvalid (0x006e832c).
 * 
 * Algorithm & Side Effects:
 * 1. Switches on m_nTrackMode:
 *    - Case 1: Queries the active module's party leader; if m_oidTracked differs, updates m_oidTracked to the current leader ID.
 *    - Case 2: If bClearOwner != 0 and m_oidOwner equals the current party leader ID, resets m_oidOwner to g_oidUnassigned.
 * 
 * Compiler & Codegen Notes:
 * - Lowers the 2-case switch to sub eax, 1; je case1; sub eax, 1; jne exit.
 * - Inlining GetLeaderId() once in case 2 advances eax by +0x58c, whereas invoking it twice in case 1 keeps eax on CNWSModule* and indexes +0x590/+0x58c directly.
 */

#include "je_common.h"

extern unsigned long g_oidInvalid;
extern unsigned long g_oidUnassigned;

struct CPartyLeaderInfo {
    unsigned long m_oidLeader;
    short m_wActiveFlag;

    unsigned long GetLeaderId() {
        unsigned long oid = g_oidInvalid;
        if (m_wActiveFlag == 1) {
            oid = m_oidLeader;
        }
        return oid;
    }
};

struct CNWSModule {
    unsigned char m_pad00[0x58C];
    CPartyLeaderInfo m_PartyLeader;
};

class CServerExoApp {
public:
    CNWSModule* GetModule();
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CTargetTracker {
public:
    unsigned long m_oidOwner;
    unsigned char m_pad04[0x14];
    unsigned long m_oidTracked;
    int m_nTrackMode;

    void UpdateTrackedLeader(int bClearOwner);
};

void CTargetTracker::UpdateTrackedLeader(int bClearOwner) {
    switch (m_nTrackMode) {
    case 1: {
        CNWSModule* pMod = g_pAppManager->GetServerExoApp()->GetModule();
        if (m_oidTracked != pMod->m_PartyLeader.GetLeaderId()) {
            m_oidTracked = pMod->m_PartyLeader.GetLeaderId();
        }
        break;
    }
    case 2:
        if (bClearOwner != 0) {
            CNWSModule* pMod = g_pAppManager->GetServerExoApp()->GetModule();
            if (m_oidOwner == pMod->m_PartyLeader.GetLeaderId()) {
                m_oidOwner = g_oidUnassigned;
            }
        }
        break;
    }
}
