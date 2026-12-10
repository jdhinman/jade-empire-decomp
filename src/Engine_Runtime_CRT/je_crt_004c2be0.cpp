// Function: je_crt_004c2be0
// Address:  0x004c2be0 (764 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:11:22.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c2be0
/*
 * Notes:
 * CCreature::AddInventoryItem (0x004c2be0, 764 bytes) adds one or more instances of a 2DA-defined item to a creature's inventory, handling both player-controlled characters (with quest-item routing, sound playback, and UI acquisition notifications) and NPC fallback inventories.
 * 
 * Parameters and key structures:
 * - this (ECX): CCreature with virtual GetPlayerController (vtable +0x28) and GetNpcInventory (vtable +0x78).
 * - nItemId (stack +0x4): row index into 2DA table 0xc (accessed via g_p2daManager at 0x76c928 -> m_pTableList).
 * - nCount (stack +0x8): number of item instances to construct and append.
 * - bSilent (stack +0xc): when zero, plays acquisition audio and displays a HUD item-acquired notice.
 * - CPlayerController: holds CQuestInventory at +0x998 and CExoArrayList<CInventoryItem*> m_aInventory at +0xa10 (with bounds/capacity asserts at exobase.h lines 0x72b / 0x77c).
 * - CExoDialogString (20 bytes): { CExoString m_sText (+0x00), int32_t m_nStrRef (+0x0c, default -1), int32_t m_nFlag (+0x10, default 1) }.
 * 
 * Algorithm and side effects:
 * 1. If GetPlayerController() is null, delegates directly to GetNpcInventory()->AddItem(nItemId, nCount, 0) and returns.
 * 2. Reads the item resource ID from 2DA table 0xc column 2, then allocates nCount CInventoryItem objects (0x5c bytes each, SEH-guarded new). If IsQuestItem() returns 1, routes the item to m_QuestInv.AddQuestItem and breaks; otherwise appends to m_aInventory (growing from 0 to 16 or doubling via Allocate).
 * 3. If !bSilent, plays sound 0xa32f on channel 3 via CSoundLookupProxy, fetches localized name StrRef from 2DA table 0xc column 6 (defaulting to 0 if missing), and calls g_pGameApp->GetModule()->ShowItemAcquiredNotice(CExoDialogString(), sItemName, CResRef()).
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7) with a 0x5c-byte frame and 9 SEH states. Representing CResRef as uint32_t[4] avoids a /GS cookie, pairing a 12-byte CExoString and 16-byte CExoStringWithTag reproduces size-descending stack packing (esp+0x18 / esp+0x24), and inline C2daTable::GetIntValue + CGameApp::GetModule match all 208/208 instructions.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* szText);
};

struct CResRef {
    uint32_t m_resRef[4];
    CResRef();
};

struct CExoDialogString {
    CExoString m_sText; // +0x00
    int32_t m_nStrRef;  // +0x0c
    int32_t m_nFlag;    // +0x10

    CExoDialogString() : m_nStrRef(-1), m_nFlag(1) {}
    CExoDialogString(const CExoDialogString& other) {
        m_nStrRef = other.m_nStrRef;
        m_sText = other.m_sText;
        m_nFlag = other.m_nFlag;
    }
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    void Allocate(int32_t nNewSize);

    void Add(T elem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? (m_nAllocated * 2) : 0x10);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

struct C2daTable {
    int32_t GetIntEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
    int32_t GetIntValue(int32_t nRow, int32_t nCol) {
        int32_t nVal;
        return GetIntEntry(nRow, nCol, &nVal) ? nVal : 0;
    }
};

struct C2daTableList {
    uint32_t m_nHeader;    // +0x00
    int32_t m_nCount;      // +0x04
    int32_t m_nAllocated;  // +0x08
    C2daTable** m_pTables; // +0x0c

    C2daTable* GetTable(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pTables[nIndex];
    }
};

struct C2daManager {
    C2daTableList* m_pTableList; // +0x00
};

extern C2daManager* g_p2daManager;

struct CModuleManager {
    void ShowItemAcquiredNotice(const CExoDialogString& sPrefix, CExoDialogString sItemName, const CResRef& iconRef);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModule; // +0xa0

    CModuleManager* GetModule() { return m_pModule; }
};

extern CGameApp* g_pGameApp;

class CInventoryItem {
public:
    unsigned char m_data[0x5c];

    CInventoryItem(int32_t nItemResId);
    int32_t IsQuestItem();
};

struct CQuestInventory {
    void AddQuestItem(CInventoryItem* pItem);
};

struct CPlayerController {
    unsigned char m_pad00[0x998];
    CQuestInventory m_QuestInv;                  // +0x998 (1 byte)
    unsigned char m_pad999[0x77];
    CExoArrayList<CInventoryItem*> m_aInventory; // +0xa10

    CQuestInventory* GetQuestInv() { return &m_QuestInv; }
    CExoArrayList<CInventoryItem*>* GetInventory() { return &m_aInventory; }
};

struct CNpcInventory {
    void AddItem(int32_t nItemId, int32_t nCount, int32_t nFlag);
};

class CCreature;

class CSoundLookupProxy {
public:
    virtual ~CSoundLookupProxy() {}
    void PlayCreatureSound(CCreature* pCreature, int32_t nChannel, int32_t nSoundId);
};

class CCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CPlayerController* GetPlayerController(); // +0x28 (10)
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29();
    virtual CNpcInventory* GetNpcInventory(); // +0x78 (30)

    void AddInventoryItem(int32_t nItemId, int32_t nCount, int32_t bSilent);
};

struct CExoStringWithTag {
    CExoString m_sText;
    int32_t m_nExtra;
};

void CCreature::AddInventoryItem(int32_t nItemId, int32_t nCount, int32_t bSilent) {
    if (GetPlayerController()) {
        CExoArrayList<CInventoryItem*>* pInventory = GetPlayerController()->GetInventory();
        CExoString sUnused1;
        CExoStringWithTag sUnused2;

        int32_t nItemResId;
        g_p2daManager->m_pTableList->GetTable(0xc)->GetIntEntry(nItemId, 2, &nItemResId);

        for (int32_t i = 0; i < nCount; i++) {
            CInventoryItem* pItem = new CInventoryItem(nItemResId);
            if (pItem->IsQuestItem() == 1) {
                GetPlayerController()->GetQuestInv()->AddQuestItem(pItem);
                break;
            }
            pInventory->Add(pItem);
        }

        if (!bSilent) {
            CSoundLookupProxy().PlayCreatureSound(this, 3, 0xa32f);
            CExoDialogString sItemName;
            sItemName.m_nStrRef = g_p2daManager->m_pTableList->GetTable(0xc)->GetIntValue(nItemId, 6);
            sItemName.m_sText = "";
            g_pGameApp->GetModule()->ShowItemAcquiredNotice(CExoDialogString(), sItemName, CResRef());
        }
    } else {
        GetNpcInventory()->AddItem(nItemId, nCount, 0);
    }
}
