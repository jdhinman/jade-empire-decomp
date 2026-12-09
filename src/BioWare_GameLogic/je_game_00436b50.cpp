// Function: je_game_00436b50
// Address:  0x00436b50 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:17:21.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436b50
/*
 * Notes:
 * CCreatureStats::LoadRankStats populates a creature's eight rank-derived integer stat fields from 2DA table 0x60 in the BioWare Aurora rules subsystem. First, it checks whether the owning CCreature pointer at this+0x4 is non-null; if null, it returns immediately without touching any rules tables.
 * 
 * When an owning creature is attached, it retrieves the C2DAManager from g_pRules->m_p2DAManager (+0x0) and calls C2DAManager::Get2DA(0x60) to obtain the rank progression 2DA table. Next, it invokes the inlined CCreature::GetRank() accessor, which verifies that the creature's static CResObject pointer at CCreature+0x1c is non-null—reporting an assertion failure via g_pExoBase->m_pDebug->Assert at CCreature.h line 0x428 ("CCreature::GetRank() Static CResObject NULL") if missing—and reads the integer rank index from CResObject+0xfc.
 * 
 * Finally, it queries columns 1 through 8 of that rank row via eight consecutive C2DA::GetINTEntry(nRank, col, &field) calls, storing the results into the eight contiguous 32-bit integer fields at CCreatureStats+0x158 through +0x174. Under MSVC 7.1 (/O2), caching the C2DAManager* local pointer (or retrieving the 2DA via a thin inline accessor) resolves the exact coloring tie between edi (p2DA) and ebx (m_pCreature coalesced with nRank) across the eight calls while keeping esi as this.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nId);
};

struct CRules {
    C2DAManager* m_p2DAManager;
};

extern CRules* g_pRules;

struct CCreatureResObject {
    unsigned char m_pad00[0xfc];
    int m_nRank;
};

struct CCreature {
    unsigned char m_pad00[0x1c];
    CCreatureResObject* m_pResObject;

    int GetRank() {
        if (!m_pResObject) {
            g_pExoBase->m_pDebug->Assert(0x428, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetRank() Static CResObject NULL");
        }
        return m_pResObject->m_nRank;
    }
};

class CCreatureStats {
public:
    unsigned char m_pad00[0x4];
    CCreature* m_pCreature;
    unsigned char m_pad08[0x150];
    int m_nRankStat1;
    int m_nRankStat2;
    int m_nRankStat3;
    int m_nRankStat4;
    int m_nRankStat5;
    int m_nRankStat6;
    int m_nRankStat7;
    int m_nRankStat8;

    void LoadRankStats();
};

void CCreatureStats::LoadRankStats() {
    if (m_pCreature) {
        C2DAManager* pMgr = g_pRules->m_p2DAManager;
        C2DA* p2DA = pMgr->Get2DA(0x60);
        int nRank = m_pCreature->GetRank();
        p2DA->GetINTEntry(nRank, 1, &m_nRankStat1);
        p2DA->GetINTEntry(nRank, 2, &m_nRankStat2);
        p2DA->GetINTEntry(nRank, 3, &m_nRankStat3);
        p2DA->GetINTEntry(nRank, 4, &m_nRankStat4);
        p2DA->GetINTEntry(nRank, 5, &m_nRankStat5);
        p2DA->GetINTEntry(nRank, 6, &m_nRankStat6);
        p2DA->GetINTEntry(nRank, 7, &m_nRankStat7);
        p2DA->GetINTEntry(nRank, 8, &m_nRankStat8);
    }
}
