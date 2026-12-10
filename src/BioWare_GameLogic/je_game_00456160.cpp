// Function: je_game_00456160
// Address:  0x00456160 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:58:10.680Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00456160
/*
 * Notes:
 * Subsystem & Role:
 * `CFactionManager::SaveFactions` (0x00456160, 244 bytes) is a `__thiscall` serialization method in `BioWare_GameLogic.cpp` (called from 0x00426640). It writes the faction reputation entries stored in the manager's `CExoLinkedList` into a BioWare GFF (`CResGFF`) file under the `"FactionList"` list field, omitting zero-valued fields for compact serialization.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `ESI`): `CFactionManager*`:
 *   - `+0x08` (`m_lstFactions`): Embedded `CExoLinkedList` (`+0x00` `m_pHead`, `+0x04` `m_pTail`, `+0x08` `m_nCount`) of `SFactionEntry*` records.
 * - `pGFF` (`CResGFF*`, `[esp+0x20]` -> `EDI`, `ret 0x4`): Target GFF writer object.
 * - `SFactionEntry`: `+0x00` `m_nFactionPC` (`int32_t`), `+0x04` `m_nFactionPCA` (`int32_t`), `+0x08` `m_nFactionRep` (`uint8_t`).
 * - `CExoLinkedListNode`: `+0x00` `m_pPrev`, `+0x04` `m_pNext`, `+0x08` `m_pObject`.
 * - Local GFF handles (`sub esp, 0x14`): `CResStruct cEntryStruct` (4B, `-0x14`), `CResStruct cTopStruct` (4B, `-0x10`), `CExoLinkedListNode* pPos` (4B, `-0x0c`), `CResList cFactionList` (8B, `-0x08`).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs `cTopStruct`, `cEntryStruct`, and `cFactionList` (initializing all four sentinel dwords to `0xffffffff`).
 * 2. Calls `pGFF->GetTopLevelStruct(&cTopStruct)` (`0x00651120`) and `pGFF->AddList(&cFactionList, &cTopStruct, "FactionList")` (`0x006523f0`); returns early if either fails.
 * 3. Fetches `pEntry = m_lstFactions.GetHead()` and `pPos = m_lstFactions.GetHeadPos()`, then iterates while `pEntry != 0`:
 *    - Appends a new struct with ID `0` via `pGFF->AddStructToList(&cEntryStruct, &cFactionList, 0)` (`0x00651140`), breaking on failure.
 *    - Conditionally writes `"FactionPC"` and `"FactionPCA"` via `WriteFieldINT` (`0x00652600`) when non-zero, and `"FactionRep"` via `WriteFieldBYTE` (`0x00652510`) when non-zero.
 *    - Advances via `m_lstFactions.GetNext(pPos)` (`0x00654bc0`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Empty faction lists skip the loop cleanly; zero-valued entry fields are intentionally omitted from the GFF struct.
 * - Under MSVC 7.1 `/O2`, caching `uint8_t nRep = pEntry->m_nFactionRep;` causes the compiler to reuse the dead `pGFF` stack argument slot (`[esp+0x24]`) as a byte spill before pushing `nRep` to `WriteFieldBYTE`.
 */

struct CResStruct {
    uint32_t m_nStructIndex;
    CResStruct() : m_nStructIndex(0xffffffff) {}
};

struct CResList {
    uint32_t m_nField0;
    uint32_t m_nField4;
    CResList() : m_nField0(0xffffffff), m_nField4(0xffffffff) {}
};

struct SFactionEntry {
    int32_t m_nFactionPC;
    int32_t m_nFactionPCA;
    uint8_t m_nFactionRep;
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    SFactionEntry*      m_pObject;
};

class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t            m_nCount;

    SFactionEntry* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pObject;
    }

    CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }

    SFactionEntry* GetNext(CExoLinkedListNode*& pPos);
};

class CResGFF {
public:
    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t AddList(CResList* pList, CResStruct* pParentStruct, const char* szLabel);
    int32_t AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructId);
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szLabel);
    int32_t WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, const char* szLabel);
};

class CFactionManager {
public:
    uint8_t        m_pad00[0x8];
    CExoLinkedList m_lstFactions;

    void SaveFactions(CResGFF* pGFF);
};

void CFactionManager::SaveFactions(CResGFF* pGFF) {
    CResStruct cTopStruct;
    CResStruct cEntryStruct;
    CResList cFactionList;

    if (!pGFF->GetTopLevelStruct(&cTopStruct)) {
        return;
    }

    if (!pGFF->AddList(&cFactionList, &cTopStruct, "FactionList")) {
        return;
    }

    SFactionEntry* pEntry = m_lstFactions.GetHead();
    CExoLinkedListNode* pPos = m_lstFactions.GetHeadPos();
    while (pEntry != 0) {
        if (!pGFF->AddStructToList(&cEntryStruct, &cFactionList, 0)) {
            break;
        }

        if (pEntry->m_nFactionPC != 0) {
            pGFF->WriteFieldINT(&cEntryStruct, pEntry->m_nFactionPC, "FactionPC");
        }

        if (pEntry->m_nFactionPCA != 0) {
            pGFF->WriteFieldINT(&cEntryStruct, pEntry->m_nFactionPCA, "FactionPCA");
        }

        uint8_t nRep = pEntry->m_nFactionRep;
        if (nRep != 0) {
            pGFF->WriteFieldBYTE(&cEntryStruct, nRep, "FactionRep");
        }

        pEntry = m_lstFactions.GetNext(pPos);
    }
}
