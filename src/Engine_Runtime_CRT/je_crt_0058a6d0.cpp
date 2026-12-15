// Function: je_crt_0058a6d0
// Address:  0x0058a6d0 (558 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:38:11.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a6d0
/*
 * Notes:
 * Populates a GUI combat style list panel (`CGuiStyleListPanel::PopulateStyles`, `__thiscall` with 0 stack args, 558 bytes) from the current player character's learned styles. Queries `g_pGameApp->m_pRules->GetPlayer()` (offset +0xa0) and returns early if NULL; otherwise calls `ClearList()`, reads the player's `CExoArrayList<CStyleEntry*>` at `+0x464`, and fetches 2DA table 0x2b via `g_p2DAHolder->m_pManager->GetTable(0x2b)`. For each entry with a valid non-negative style ID (bit 31 clear) and `m_nHiddenFlag <= 0` (+0x8c), looks up the 0xbc-byte `CStyleDef` in `g_pGameApp->m_pRulesData->m_pStyleTable->m_aStyleDefs` (+0xac -> +0x0c -> +0x4c) and checks column 2 of 2DA 0x2b at `pDef->m_nTableRow` (+0x74). For each visible style, allocates a 0x210-byte `CStyleListItem`, sets `m_nStyleId` (+0x18), resolves the localized name from `CTlkManager::GetString(m_nNameStrRef, 1, 0)` (+0xbc) into `m_sName` (+0x00), copies `m_sDescription` (+0x0c) and `m_nStyleCategory` (+0x1c), and appends the pointer to `m_aItems` (+0x1a58) before calling `FinalizeList()`. Codegen note: scoping the address-taken `pItemToAdd` in an inner block after `new CStyleListItem()` lets MSVC 7.1 merge its slot with the EH `new` temporary at `ebp-0x20` (`sub esp, 0x20`), while `GetTableRow()` and `GetTlk()` match the exact scratch-register phase.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringLength;

    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

class C2DATable {
public:
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
};

class C2DAManager {
public:
    C2DATable* GetTable(int32_t nTableId);
};

class C2DAManagerHolder {
public:
    C2DAManager* m_pManager;
};

class CStyleEntry {
public:
    uint32_t m_nStyleId;      // 0x00
    uint8_t m_pad04;
    uint8_t m_nStyleCategory; // 0x05
    uint8_t m_pad06[0x72];
    int32_t m_nNameStrRef;    // 0x78
    uint32_t m_pad7C;
    CExoString m_sDescription;// 0x80
    int32_t m_nHiddenFlag;    // 0x8c

    uint32_t HasValidId() const { return (~(m_nStyleId >> 31)) & 1; }
};

extern CErrorSystem* g_pErrorSystem;

class CExoArrayListStyle {
public:
    int32_t num;
    int32_t array_size;
    CStyleEntry** element;

    CStyleEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= num) {
            g_pErrorSystem->m_pLogger->Log(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return element[nIndex];
    }
    CStyleEntry** GetPtr(int32_t nIndex);
};

class CStyleDef {
public:
    uint8_t m_pad00[0x74];
    int32_t m_nTableRow;      // 0x74
    uint8_t m_pad78[0x44];    // total 0xbc (47 * 4)

    int32_t GetTableRow() const { return m_nTableRow; }
};

class CStyleDefArray {
public:
    CStyleDef* m_pDefs;       // 0x00
    uint32_t m_nCount;        // 0x04

    CStyleDef* GetDef(uint32_t nIdx) {
        if (nIdx >= m_nCount) {
            return 0;
        }
        return &m_pDefs[nIdx];
    }
};

class CStyleTable {
public:
    uint8_t m_pad00[0x4c];
    CStyleDefArray m_aStyleDefs; // 0x4c
};

class CRulesDataHolder {
public:
    uint8_t m_pad00[0x0c];
    CStyleTable* m_pStyleTable;
};

class CTlkManager {
public:
    CExoString GetString(int32_t nStrRef, int32_t bFlag1, int32_t bFlag2);
};

class CPlayerObj {
public:
    uint8_t m_pad00[0x464];
    CExoArrayListStyle m_aStyles; // 0x464
};

class CRulesManager {
public:
    CPlayerObj* GetPlayer();
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRulesManager* m_pRules;         // 0xa0
    uint8_t m_padA4[0x08];
    CRulesDataHolder* m_pRulesData;  // 0xac
    uint8_t m_padB0[0x0c];
    CTlkManager* m_pTlk;             // 0xbc

    CRulesDataHolder* GetRulesData() { return m_pRulesData; }
    CTlkManager* GetTlk() { return m_pTlk; }
};

extern CGameApp* g_pGameApp;
extern C2DAManagerHolder* g_p2DAHolder;

class CStyleListItem {
public:
    CExoString m_sName;          // 0x00..0x0b
    CExoString m_sDescription;   // 0x0c..0x17
    uint32_t m_nStyleId;         // 0x18
    uint32_t m_nStyleCategory;   // 0x1c
    uint8_t m_pad20[0x1f0];      // total 0x210

    CStyleListItem();
};

class CItemPointerList {
public:
    void AddRef(CStyleListItem* const& rpItem);
    void Add(CStyleListItem* pItem) { AddRef(pItem); }
};

class CGuiStyleListPanel {
public:
    uint8_t m_pad000[0x1a58];
    CItemPointerList m_aItems;    // 0x1a58

    void ClearList();
    void FinalizeList();
    void PopulateStyles();
};

void CGuiStyleListPanel::PopulateStyles() {
    CPlayerObj* pPlayer = g_pGameApp->m_pRules->GetPlayer();
    if (pPlayer == 0) {
        return;
    }

    ClearList();

    int32_t nCount = pPlayer->m_aStyles.num;
    CExoArrayListStyle& rStyles = pPlayer->m_aStyles;
    C2DATable* pTable = g_p2DAHolder->m_pManager->GetTable(0x2b);

    for (int32_t i = 0; i < nCount; ++i) {
        if (rStyles[i]->HasValidId()) {
            if (rStyles[i]->m_nHiddenFlag <= 0) {
                uint32_t nStyleId = rStyles[i]->m_nStyleId;
                CStyleDef* pDef = g_pGameApp->GetRulesData()->m_pStyleTable->m_aStyleDefs.GetDef(nStyleId);
                if (pDef != 0) {
                    int32_t nFlag;
                    if (pTable->GetINTEntry(pDef->GetTableRow(), 2, &nFlag) && nFlag != 0) {
                        CStyleListItem* pItem = new CStyleListItem();
                        {
                            CStyleListItem* pItemToAdd = pItem;
                            pItem->m_nStyleId = nStyleId;
                            CStyleEntry* pEntry = *rStyles.GetPtr(i);
                            pItem->m_sName = g_pGameApp->GetTlk()->GetString(pEntry->m_nNameStrRef, 1, 0);
                            pItem->m_sDescription = pEntry->m_sDescription;
                            pItem->m_nStyleCategory = pEntry->m_nStyleCategory;
                            m_aItems.AddRef(pItemToAdd);
                        }
                    }
                }
            }
        }
    }

    FinalizeList();
}
