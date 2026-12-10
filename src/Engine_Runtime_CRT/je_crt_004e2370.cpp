// Function: je_crt_004e2370
// Address:  0x004e2370 (376 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:51:19.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2370
/*
 * Notes:
 * CItemStackInventory::AddItemCount adds a stackable item quantity to an entity's item-stack inventory array (CExoArrayList<SItemEntry> at offset +0x04, with 8-byte SItemEntry elements containing m_nItemId at +0x00, m_nFlags at +0x02, m_nCount at +0x03, and m_nReserved at +0x04) and optionally records the acquisition on the owning player object.
 * 
 * Parameters: unsigned int nItemId (16-bit item template ID passed in a 32-bit slot), unsigned char nCount (quantity to add), and int bSilent (when zero, notifies the player's recent-items list).
 * 
 * Algorithm: searches m_aItems[0 .. m_aItems.m_nCount - 1] via bounds-checked CExoArrayList::operator[] (exobase.h:1835 assertion). If an entry with matching m_nItemId is found, it saturates m_nCount at 255 whenever m_nCount > 255 - nCount; otherwise it reads the current count into nCur and writes nCur + nCount back into m_aItems[i].m_nCount. If no existing stack matches, it constructs a local SItemEntry with m_nCount = nCount, m_nFlags = 0, m_nReserved = -1, m_nItemId = (unsigned short)nItemId, calls entry.Initialize(), and appends it via AppendEntry(&entry). Finally, if bSilent == 0, m_pOwner (+0x00) is non-null, and m_pOwner->AsPlayer() (vtable +0x28) returns a player object, it adds nItemId to pPlayer->m_aRecentItems (+0x11F0). Under MSVC 7.1 /O2, reading m_aItems[i].m_nCount into local nCur before the second bounds-checked operator[] shrink-wraps push ebx into the non-overflow branch and matches all 116 instructions with zero stack delta.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SItemEntry {
    unsigned short m_nItemId;
    unsigned char m_nFlags;
    unsigned char m_nCount;
    int m_nReserved;

    void Initialize();
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CRecentItemList {
public:
    void AddItem(unsigned int* pItemId);
};

class CPlayerObject {
public:
    int m_nPad0[1148];
    CRecentItemList m_aRecentItems;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24();
    virtual CPlayerObject* AsPlayer();
};

class CItemStackInventory {
public:
    CGameObject* m_pOwner;
    CExoArrayList<SItemEntry> m_aItems;

    void AppendEntry(SItemEntry* pEntry);
    void AddItemCount(unsigned int nItemId, unsigned char nCount, int bSilent);
};

void CItemStackInventory::AddItemCount(unsigned int nItemId, unsigned char nCount, int bSilent) {
    for (int i = 0; i < m_aItems.m_nCount; ++i) {
        if (m_aItems[i].m_nItemId == (unsigned short)nItemId) {
            if (m_aItems[i].m_nCount > 255 - nCount) {
                m_aItems[i].m_nCount = 255;
            } else {
                unsigned char nCur = m_aItems[i].m_nCount;
                m_aItems[i].m_nCount = nCur + nCount;
            }
            goto notify;
        }
    }
    {
        SItemEntry entry;
        entry.m_nCount = nCount;
        entry.m_nFlags = 0;
        entry.m_nReserved = -1;
        entry.m_nItemId = (unsigned short)nItemId;
        entry.Initialize();
        AppendEntry(&entry);
    }
notify:
    if (bSilent == 0 && m_pOwner != 0 && m_pOwner->AsPlayer() != 0) {
        CPlayerObject* pPlayer = m_pOwner->AsPlayer();
        unsigned int nNotifyId = nItemId;
        pPlayer->m_aRecentItems.AddItem(&nNotifyId);
    }
}
