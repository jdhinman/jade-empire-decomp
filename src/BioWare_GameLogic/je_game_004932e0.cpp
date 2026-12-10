// Function: je_game_004932e0
// Address:  0x004932e0 (379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:11:45.379Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004932e0
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetCreatureTargetable implements a NWScript command that toggles combat state flag 0x37 on a creature and updates matching entries in the client target tracker array. Parameters: implicit this pointer in ecx (CVirtualMachineCmds*), int nCommandId, and int nNumParams. It pops an object ID via StackPopObject and an integer flag bTargetable via StackPopInteger, returning -100 on stack error. Resolving CCreatureObject* via GetCreatureById(CObjectId(nObjectId)), if non-null it calls SetCombatStateFlag(0x37, bTargetable ? 0 : 1, -1, 0x40000000). It then checks whether nObjectId equals the active player creature's m_nObjectId (+0x8): if so, it scans the first 15 32-byte STargetSlotEntry records of m_pTargetTracker->m_pEntries (+0xac -> +0x10); otherwise it scans the 40 entries starting at offset 0x1e0 (entry 15). For every slot whose m_nObjectId (+0x0) matches nObjectId, it sets both m_bSelectable (+0x18) and m_bHighlighted (+0x1c) to 1 when enabling or 0 when disabling. Returns 0 on completion.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CCreatureObject {
    unsigned int m_pad00[2];
    unsigned int m_nObjectId;

    void SetCombatStateFlag(int nFlagId, int bDisable, int nDuration, unsigned int nFlags);
};

struct STargetSlotEntry {
    unsigned int m_nObjectId;
    unsigned int m_pad04[5];
    int m_bSelectable;
    int m_bHighlighted;
};

struct CClientTargetTracker {
    unsigned int m_pad00[4];
    STargetSlotEntry* m_pEntries;
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
    int StackPopObject(unsigned int* pOutObjId);
};

struct CServerExoApp {
    CCreatureObject* GetCreatureById(const CObjectId& cObjectId);
    CCreatureObject* GetPlayerCreature();
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
    unsigned int m_padA4[2];
    CClientTargetTracker* m_pTargetTracker;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetCreatureTargetable(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetCreatureTargetable(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nObjectId;
    int bTargetable;
    if (!pVM->StackPopObject(&nObjectId) || !pVM->StackPopInteger(&bTargetable)) {
        return -100;
    }
    CCreatureObject* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureById(CObjectId(nObjectId));
    if (pCreature != 0) {
        if (bTargetable != 0) {
            pCreature->SetCombatStateFlag(0x37, 0, -1, 0x40000000);
            STargetSlotEntry* pSlots;
            int nCount;
            if (nObjectId == g_pAppManager->m_pServerExoApp->GetPlayerCreature()->m_nObjectId) {
                pSlots = g_pAppManager->m_pTargetTracker->m_pEntries;
                nCount = 15;
            } else {
                pSlots = g_pAppManager->m_pTargetTracker->m_pEntries + 15;
                nCount = 40;
            }
            for (int i = 0; i < nCount; ++i) {
                if (pSlots[i].m_nObjectId == nObjectId) {
                    pSlots[i].m_bSelectable = 1;
                    pSlots[i].m_bHighlighted = 1;
                }
            }
        } else {
            pCreature->SetCombatStateFlag(0x37, 1, -1, 0x40000000);
            STargetSlotEntry* pSlots;
            int nCount;
            if (nObjectId == g_pAppManager->m_pServerExoApp->GetPlayerCreature()->m_nObjectId) {
                pSlots = g_pAppManager->m_pTargetTracker->m_pEntries;
                nCount = 15;
            } else {
                pSlots = g_pAppManager->m_pTargetTracker->m_pEntries + 15;
                nCount = 40;
            }
            for (int i = 0; i < nCount; ++i) {
                if (pSlots[i].m_nObjectId == nObjectId) {
                    pSlots[i].m_bSelectable = 0;
                    pSlots[i].m_bHighlighted = 0;
                }
            }
        }
    }
    return 0;
}
