// Function: je_crt_00583c30
// Address:  0x00583c30 (962 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:21:34.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583c30
/*
 * Notes:
 * `CPanelMerchant::OnItemSelected(int nUnused, int nSelectedCount)` handles selection-change events on the merchant UI item list (`CGuiListBox m_lstItems` at `+0x1138`), refreshing the item description, computed price, available merchant stock, and quantity owned by the player.
 * 
 * Parameters & Key Offsets:
 * - `nSelectedCount`: if `<= 0`, returns immediately without updating panel widgets.
 * - `this+0x1138`: `CGuiListBox m_lstItems` (selected `CGuiListItem` stores template ID at `+0x4c`).
 * - `this+0x3bcc`, `+0x3dbc`, `+0x3fac`: `CGuiText` widgets for price (`m_txtPrice`), merchant stock (`m_txtStock`), and player-owned quantity (`m_txtOwned`).
 * - `this+0x3ff0`: optional `CMerchantInfo* m_pMerchant` (`+0x58`: `float m_fPriceMultiplier`).
 * - `this+0x3ff8` / `+0x3ffc`: `CStoreInventory*` for player and merchant inventories (each embeds `CStoreItemList` at `+0x04` holding 8-byte `CStoreItemEntry` records with `m_nItemId` at `+0x00` and `m_nStockCount` at `+0x03`).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up the selected item's template ID in `m_pStoreInv->FindItem(nItemId, &nStoreIdx)` and passes `GetEntry(nStoreIdx)->GetDescriptionStrRef()` to `UpdateItemDescription`.
 * 2. Retrieves the item's base price via `GetBasePrice(&nPrice)`; if `m_pMerchant` is non-null, multiplies `(float)nPrice` by `m_pMerchant->m_fPriceMultiplier` (truncating to `int`) and writes the formatted integer string to `m_txtPrice`.
 * 3. Inspects `m_nStockCount`: if `0xff` (infinite stock sentinel), encodes Unicode U+221E (`L"\u221e"`) to UTF-8 via `WideCharToMultiByte(CP_UTF8, ...)` into an 8-byte `/GS`-protected stack buffer and assigns it to `m_txtStock`; otherwise formats the finite stock byte via `GetEntryOutOfLine(nStoreIdx)`.
 * 4. Queries `m_pPlayerInv->FindItem(nBaseId, &nPlayerIdx)`. If found, displays the player store entry's stock count in `m_txtOwned`; otherwise copies the player's `CNWSPlayer::m_lstInventory` (`+0xa10` on `g_pAppManager->m_pDataManager->GetPlayerObject()`), counts entries matching `nItemId`, and displays the count.
 * 
 * Compiler & Codegen Details:
 * - Compiled under MSVC 7.1 `/O2 /EHsc /GS`. Defining `CPlayerInvList`'s copy constructor `__declspec(noinline)` in the same TU enables intra-TU escape analysis so `lstCopy.m_nCount` remains enregistered in `ebp` across `CExoDebug::Assert`, spilling `nOwned` into the dead `nSelectedCount` argument slot (`[esp+0x64]`). Returning `CPlayerInvSlot*&` from `CPlayerInvList::operator[]` reproduces the exact `eax/ecx/edx` scratch-register phase in the counting loop.
 */

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned int CodePage,
    unsigned long dwFlags,
    const wchar_t* lpWideCharStr,
    int cchWideChar,
    char* lpMultiByteStr,
    int cbMultiByte,
    const char* lpDefaultChar,
    int* lpUsedDefaultChar
);

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(int nVal);
    ~CExoString();
};

class CGuiText {
public:
    void SetText(const CExoString& sText);
};

class CGuiListItem {
public:
    int m_nPad00[19];
    int m_nItemTemplateId; // +0x4c
};

class CGuiListBox {
public:
    CGuiListItem* GetSelectedItem();
};

struct CStoreItemEntry {
    unsigned short m_nItemId;    // +0x00
    unsigned char m_nPad02;      // +0x02
    unsigned char m_nStockCount; // +0x03
    int m_nField04;              // +0x04

    int GetDescriptionStrRef();
    void GetBasePrice(int* pOutPrice);
};

class CStoreItemList {
public:
    int m_nCount;
    int m_nAlloc;
    CStoreItemEntry* m_pData;

    int GetCount() const { return m_nCount; }

    CStoreItemEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x731, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CStoreInventory {
public:
    int m_nField00;
    CStoreItemList m_lstItems;  // +0x04

    int FindItem(int nItemId, int* pOutIndex);
    CStoreItemEntry* GetEntryOutOfLine(int nIndex);

    CStoreItemEntry* GetEntry(int nIndex) {
        if (nIndex < m_lstItems.GetCount() && nIndex >= 0) {
            return &m_lstItems[nIndex];
        }
        return 0;
    }
};

class CMerchantInfo {
public:
    int m_nPad00[22];
    float m_fPriceMultiplier; // +0x58
};

struct CPlayerInvSlot {
    int m_nField00;
    int m_nItemTemplateId; // +0x04
};

class CPlayerInvList {
public:
    int m_nCount;             // +0x00
    int GetCount() const { return m_nCount; }
    int m_nAlloc;             // +0x04
    CPlayerInvSlot** m_pData; // +0x08

    __declspec(noinline) CPlayerInvList(const CPlayerInvList& other) {
        m_nCount = other.m_nCount;
        m_nAlloc = other.m_nAlloc;
        if (m_nAlloc > 0) {
            m_pData = new CPlayerInvSlot*[m_nAlloc];
            for (int i = 0; i < m_nCount; ++i) {
                m_pData[i] = other.m_pData[i];
            }
        } else {
            m_pData = 0;
        }
    }
    ~CPlayerInvList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    CPlayerInvSlot*& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIdx];
    }
};

class CNWSPlayer {
public:
    int m_nPad00[644];
    CPlayerInvList m_lstInventory; // +0xa10
};

class CDataManager {
public:
    CNWSPlayer* GetPlayerObject();
};

class CAppManager {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager; // +0xa0
};

extern CAppManager* g_pAppManager;

class CPanelMerchant {
public:
    int m_nPad00[1102];
    CGuiListBox m_lstItems;       // +0x1138
    int m_nPad113c[2724];
    CGuiText m_txtPrice;          // +0x3bcc
    int m_nPad3bd0[123];
    CGuiText m_txtStock;          // +0x3dbc
    int m_nPad3dc0[123];
    CGuiText m_txtOwned;          // +0x3fac
    int m_nPad3fb0[16];
    CMerchantInfo* m_pMerchant;   // +0x3ff0
    int m_nPad3ff4;
    CStoreInventory* m_pPlayerInv; // +0x3ff8
    CStoreInventory* m_pStoreInv;  // +0x3ffc

    void UpdateItemDescription(int nStrRef);
    void OnItemSelected(int nUnused, int nSelectedCount);
};

void CPanelMerchant::OnItemSelected(int nUnused, int nSelectedCount) {
    if (nSelectedCount <= 0) {
        return;
    }

    CExoString sUnused;
    int nItemId = m_lstItems.GetSelectedItem()->m_nItemTemplateId;
    int nStoreIdx = 0;
    m_pStoreInv->FindItem(nItemId, &nStoreIdx);

    UpdateItemDescription(m_pStoreInv->GetEntry(nStoreIdx)->GetDescriptionStrRef());

    int nPrice = 0;
    m_pStoreInv->GetEntry(nStoreIdx)->GetBasePrice(&nPrice);
    if (m_pMerchant) {
        float fMult = m_pMerchant->m_fPriceMultiplier;
        nPrice = (int)(fMult * (float)nPrice);
    }

    m_txtPrice.SetText(CExoString(nPrice));

    unsigned char nStock = m_pStoreInv->GetEntry(nStoreIdx)->m_nStockCount;
    if (nStock == 0xff) {
        char szUtf8[8];
        szUtf8[7] = 0;
        wchar_t wszInf[4];
        wszInf[0] = 0x221e;
        wszInf[3] = 0;
        wszInf[2] = 0;
        wszInf[1] = 0;
        int nBytes = WideCharToMultiByte(0xfde9, 0, wszInf, -1, szUtf8, 8, 0, 0);
        szUtf8[nBytes] = 0;
        CExoString sInf(szUtf8);
        m_txtStock.SetText(sInf);
    } else {
        m_txtStock.SetText(CExoString((int)m_pStoreInv->GetEntryOutOfLine(nStoreIdx)->m_nStockCount));
    }

    int nPlayerIdx = 0;
    int nBaseId = m_pStoreInv->GetEntry(nStoreIdx)->m_nItemId;
    if (m_pPlayerInv->FindItem(nBaseId, &nPlayerIdx)) {
        m_txtOwned.SetText(CExoString((int)m_pPlayerInv->GetEntryOutOfLine(nPlayerIdx)->m_nStockCount));
    } else {
        CPlayerInvList lstCopy(g_pAppManager->m_pDataManager->GetPlayerObject()->m_lstInventory);
        int nOwned = 0;
        for (int i = 0; i < lstCopy.GetCount(); ++i) {
            if (lstCopy[i]->m_nItemTemplateId == nItemId) {
                ++nOwned;
            }
        }
        CExoString sOwned(nOwned);
        m_txtOwned.SetText(sOwned);
    }
}
