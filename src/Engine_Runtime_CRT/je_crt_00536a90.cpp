// Function: je_crt_00536a90
// Address:  0x00536a90 (666 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:05:34.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536a90
/*
 * Notes:
 * Subsystem & Role:
 * `CPanelAmulet2::PopulateGemList` (`.\cpanelamulet2.cpp`, `Engine_Runtime_CRT.cpp`) populates the Jade Empire amulet configuration UI gem list box by combining currently equipped amulet gems with unequipped inventory gems, recycling previously displayed list items into a global pool.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CPanelAmulet2*`): amulet panel owning `m_cGemListBox` (`CGUIGemListBox`) at `+0xd4` (whose `m_nItemCount` sits at `+0x4f0`, i.e., `this+0x5c4`) and `m_pAmulet` (`CAmulet*`) at `+0x323c`.
 * - `CAmulet`: stores equipped gem pointers `m_apEquippedGems[]` starting at `+0x1c` and exposes `GetMaxGemSlots()`.
 * - `CPlayerObject`: retrieved via `g_pAppManager->m_pGameWorld->GetPlayer()` (`[g_pAppManager]+0xa0`); holds `m_aInventoryGems` (`CExoArrayList<CAmuletGem*>`) at `+0xa10`.
 * - `CAmuletListItem`: stores integer `m_nSortOrder` at `+0x4c`.
 * - `g_aPooledGemItems` (`CExoArrayList<CAmuletListItem*>`): global free-list at `0x76cbdc` storing retired list items.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local `CExoArrayList<CAmuletListItem*> aItems` protected by SEH.
 * 2. Iterates `i = 0 .. m_pAmulet->GetMaxGemSlots() - 1`; for each non-null `m_pAmulet->m_apEquippedGems[i]`, calls `CreateGemListItem(pGem, 1)`, assigns `m_nSortOrder = i + 1`, and appends to `aItems`.
 * 3. Iterates `j = pPlayer->m_aInventoryGems.GetNum() - 1` down to `0`; bounds-checks via `operator[]` (`exobase.h:0x72b`), asserts non-null (`cpanelamulet2.cpp:0x3d4`), calls `CreateGemListItem(pGem, 0)`, assigns `m_nSortOrder = -j`, and appends to `aItems`.
 * 4. Iterates `k = 0 .. m_cGemListBox.m_nItemCount - 1` and moves each existing `m_cGemListBox.GetItem(k)` into `g_aPooledGemItems`.
 * 5. Calls `m_cGemListBox.SetItems(&aItems, 0, 0, 1, 1)` and destroys `aItems` (`delete[] m_pElements`).
 * 
 * Codegen Notes:
 * Inline `CExoArrayList::GetNum()` in Loop 2's initializer makes MSVC 7.1 emit `mov eax,[ebp+0xa10]; lea edi,[eax-1]; test edi,edi; jl` (matching the exact 2-byte `mov edi,edi` loop alignment padding before Loop 3), and `-j` is strength-reduced to `ebx = -edi; ebx++`.
 */

// CPanelAmulet2::PopulateGemList - BioWare Aurora Engine Amulet Gem List Population

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    int GetNum() const { return m_nNum; }

    void Allocate(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(T t) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->GetAssertHandler()->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 0x10);
        }
        m_pElements[m_nNum++] = t;
    }
};

struct CAmuletGem;

struct CAmuletListItem {
    unsigned char m_nPad00[0x4c];
    int m_nSortOrder; // +0x4c
};

class CPlayerObject {
public:
    unsigned char m_nPad00[0xa10];
    CExoArrayList<CAmuletGem*> m_aInventoryGems; // +0xa10
};

class CGameWorld {
public:
    CPlayerObject* GetPlayer();
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CGameWorld* m_pGameWorld; // +0xa0
};

extern CAppManager* g_pAppManager;

class CAmulet {
public:
    unsigned char m_nPad00[0x1c];
    CAmuletGem* m_apEquippedGems[16]; // +0x1c

    int GetMaxGemSlots();
};

class CGUIGemListBox {
public:
    unsigned char m_nPad00[0x4f0];
    int m_nItemCount; // +0x4f0 (panel +0x5c4)

    CAmuletListItem* GetItem(int nIndex);
    void SetItems(CExoArrayList<CAmuletListItem*>* pItems, int nArg2, int nArg3, int bArg4, int bArg5);
};

extern CExoArrayList<CAmuletListItem*> g_aPooledGemItems;

class CPanelAmulet2 {
public:
    unsigned char m_nPad00[0xd4];
    CGUIGemListBox m_cGemListBox; // +0xd4
    unsigned char m_nPad5c8[0x2c74];
    CAmulet* m_pAmulet; // +0x323c

    CAmuletListItem* CreateGemListItem(CAmuletGem* pGem, int bEquipped);
    void PopulateGemList();
};

void CPanelAmulet2::PopulateGemList() {
    CExoArrayList<CAmuletListItem*> aItems;
    CPlayerObject* pPlayer = g_pAppManager->m_pGameWorld->GetPlayer();
    int nMaxSlots = m_pAmulet->GetMaxGemSlots();
    for (int i = 0; i < nMaxSlots; i++) {
        CAmuletGem* pGem = m_pAmulet->m_apEquippedGems[i];
        if (pGem) {
            CAmuletListItem* pItem = CreateGemListItem(pGem, 1);
            pItem->m_nSortOrder = i + 1;
            aItems.Add(pItem);
        }
    }
    for (int j = pPlayer->m_aInventoryGems.GetNum() - 1; j >= 0; j--) {
        CAmuletGem* pGem = pPlayer->m_aInventoryGems[j];
        if (!pGem) {
            g_pExoBase->GetAssertHandler()->Assert(0x3d4, ".\\cpanelamulet2.cpp", 0);
        }
        CAmuletListItem* pItem = CreateGemListItem(pGem, 0);
        pItem->m_nSortOrder = -j;
        aItems.Add(pItem);
    }
    for (int k = 0; k < m_cGemListBox.m_nItemCount; k++) {
        CAmuletListItem* pOldItem = m_cGemListBox.GetItem(k);
        g_aPooledGemItems.Add(pOldItem);
    }
    m_cGemListBox.SetItems(&aItems, 0, 0, 1, 1);
}
