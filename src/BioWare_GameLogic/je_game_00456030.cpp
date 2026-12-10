// Function: je_game_00456030
// Address:  0x00456030 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:41:14.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00456030
/*
 * Notes:
 * CFactionManager::LoadFactionsFromGff (0x00456030, 298 bytes, BioWare_GameLogic.cpp) resets the faction manager's reputation matrix and faction list, re-initializes default factions, and loads saved faction-to-faction reputation overrides from a GFF resource.
 * 
 * Parameters & Key Offsets:
 * - this (CFactionManager*, ecx -> edi, spilled at [esp+0x18]): faction manager instance.
 *   - +0x0004 m_pRepMatrix (void*): heap-allocated reputation table freed via CRT free (0x006B2306).
 *   - +0x0008 m_aFactions (CFactionList): linked list whose head node pointer at +0x00 is drained via RemoveHead (0x00654CB0) and freed.
 * - pGff (CResGFF*, [esp+0x28] -> esi): open GFF resource containing the saved faction reputation table.
 * 
 * Algorithm & Side Effects:
 * 1. Frees m_pRepMatrix, drains and frees every node in m_aFactions while m_aFactions.m_pHead != 0, and calls InitDefaultFactions (0x00455DD0).
 * 2. Default-initializes CResStruct sRoot (-1), CResStruct sEntry (-1), and CResList sList (-1, -1), then queries pGff->GetTopLevelStruct(&sRoot) (0x00651120) and pGff->GetList(&sList, &sRoot, "FactionList") (0x006518B0).
 * 3. Iterates i = 0 .. GetListCount(&sList) - 1 (0x00651030): calls GetListElement(&sEntry, &sList, i) (0x00651090), breaking on failure; reads DWORD fields "FactionPC" and "FactionPCA" (0x00651B70, default 0) and BYTE field "FactionRep" (0x006519E0, default 0) into a shared bSuccess flag, then applies SetFactionReputation(nPC, nPCA, nRep) (0x00455F90).
 * 
 * Codegen Details:
 * - Declaring bSuccess outside the loop assigns it stack slot [esp+0x18] (next to sRoot/sEntry/sList) and allows the loop-local uint8_t nRep temporary to reuse the dead pGff argument slot at [esp+0x30].
 * - MSVC 7.1 shrink-wraps ebx and ebp around the loop body when GetListCount > 0.
 */

typedef signed int int32_t;
typedef unsigned char uint8_t;

extern "C" void free(void* pBlock);

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId0;
    int32_t m_nId1;
    CResList() : m_nId0(-1), m_nId1(-1) {}
};

class CResGFF {
public:
    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pStruct, CResList* pList, int32_t nIndex);
    int32_t ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int32_t* pSuccess, int32_t nDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szLabel, int32_t* pSuccess, uint8_t nDefault);
};

class CFactionList {
public:
    void* m_pHead;

    void* RemoveHead();
};

class CFactionManager {
public:
    unsigned char m_pad00[0x04];
    void* m_pRepMatrix;
    CFactionList m_aFactions;

    void InitDefaultFactions();
    void SetFactionReputation(int32_t nFactionA, int32_t nFactionB, uint8_t nRep);
    void LoadFactionsFromGff(CResGFF* pGff);
};

void CFactionManager::LoadFactionsFromGff(CResGFF* pGff) {
    free(m_pRepMatrix);

    while (m_aFactions.m_pHead != 0) {
        free(m_aFactions.RemoveHead());
    }

    InitDefaultFactions();

    CResStruct sRoot;
    CResStruct sEntry;
    CResList sList;
    int32_t bSuccess;
    if (pGff->GetTopLevelStruct(&sRoot)) {
        if (pGff->GetList(&sList, &sRoot, "FactionList")) {
            int32_t nCount = pGff->GetListCount(&sList);
            for (int32_t i = 0; i < nCount; i++) {
                if (!pGff->GetListElement(&sEntry, &sList, i)) {
                    break;
                }
                int32_t nPC = pGff->ReadFieldDWORD(&sEntry, "FactionPC", &bSuccess, 0);
                int32_t nPCA = pGff->ReadFieldDWORD(&sEntry, "FactionPCA", &bSuccess, 0);
                uint8_t nRep = pGff->ReadFieldBYTE(&sEntry, "FactionRep", &bSuccess, 0);
                SetFactionReputation(nPC, nPCA, nRep);
            }
        }
    }
}
