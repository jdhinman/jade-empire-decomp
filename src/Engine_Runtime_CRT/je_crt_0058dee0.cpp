// Function: je_crt_0058dee0
// Address:  0x0058dee0 (510 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:53:57.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058dee0
/*
 * Notes:
 * GUI store item activation handler `GuiStorePanel::OnItemActivated(void* pSender, void* pEvent)` (510 B).
 * 
 * Event filtering & fast path:
 * - Ignores events unless `pEvent` equals `(void*)1` or `&g_confirmEventToken`.
 * - If `m_bConfirmRequired` (+0x16e5) is 0, calls `ExecuteAction(0)` immediately and returns.
 * 
 * Item status check & confirmation modal:
 * - Indexes `m_aItems` (+0x898, `CExoArrayList<StoreItem*>`) at `m_nSelectedIndex` (+0x2484) with bounds-checked `__forceinline StoreItem*& operator[]` asserting `../commoninclude\exobase.h` line 0x72b, and queries `g_pClientApp->GetGameWorld()->CheckItemStatus(item->m_resRef)` (+0x2f8).
 * - If `nStatus` is neither 0 nor 1, falls back to `ExecuteAction(0)` (tail-merged with the early return).
 * - When `nStatus` is 0 or 1: fetches format string StrRef `0x1df9` and item name StrRef (`+0x2f4`) from `g_pClientApp->GetTlkTable()->GetString(..., 1, 0)`, formats `sMessage` via `__cdecl ExoString::Format`, opens modal dialog 7 via `m_pParent->GetGuiSystem()->OpenModalDialog(7, 0)`, retrieves `pDialog = pGui->GetModalDialog(7)`, sets its message by value, and registers `OnConfirmDialogCallback` on `pDialog->m_callbackList` (+0x2c4) for events 5 and 0x29.
 * 
 * Codegen: reference-returning `operator[]`, inline `GetGameWorld()`/`GetTlkTable()`, and local `GuiSystem* pGui` reproduce all 141 instructions and EH states 0..2 exactly.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString();
    ExoString(const ExoString& other);
    ~ExoString();

    void __cdecl Format(const char* szFmt, ...);
    const char* CStr() const;
};

struct DebugSystem {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct ExoBase {
    uint8_t m_pad00[0x08];
    DebugSystem* m_pDebug;
};

struct StoreItem {
    uint8_t m_pad000[0x2f4];
    uint32_t m_nNameStrRef;
    uint8_t m_resRef[16];
};

struct StoreItemArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    StoreItem** m_pElements;

    StoreItem*& operator[](int32_t nIndex);
};

extern ExoBase* g_pExoBase;

__forceinline StoreItem*& StoreItemArray::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}

struct TlkTable {
    ExoString GetString(uint32_t nStrRef, int bGender, int bFlag);
};

struct GameWorld {
    uint16_t CheckItemStatus(void* pResRef);
};

struct ClientApp {
    uint8_t m_pad00[0xa0];
    GameWorld* m_pGameWorld;
    uint8_t m_padA4[0x18];
    TlkTable* m_pTlkTable;

    GameWorld* GetGameWorld() { return m_pGameWorld; }
    TlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern ClientApp* g_pClientApp;

typedef void (*GuiDialogCallbackFn)(void*, void*);
extern void OnConfirmDialogCallback(void*, void*);

struct GuiCallbackList {
    void Register(int nEventId, void* pTarget, GuiDialogCallbackFn pfnCallback);
};

struct GuiMessageBox {
    uint8_t m_pad000[0x2c4];
    GuiCallbackList m_callbackList;

    void SetMessage(ExoString sMessage);
};

struct GuiSystem {
    void OpenModalDialog(int nDialogId, int bFlag);
    GuiMessageBox* GetModalDialog(int nDialogId);
};

struct GuiParent {
    virtual GuiSystem* GetGuiSystem();
};

extern uint8_t g_confirmEventToken;

struct GuiStorePanel {
    uint8_t m_pad0000[0x28];
    GuiParent* m_pParent;
    uint8_t m_pad002c[0x898 - 0x2c];
    StoreItemArray m_aItems;
    uint8_t m_pad08a4[0x16e5 - 0x8a4];
    uint8_t m_bConfirmRequired;
    uint8_t m_pad16e6[0x2484 - 0x16e6];
    int32_t m_nSelectedIndex;

    void ExecuteAction(int bFlag);
    void OnItemActivated(void* pSender, void* pEvent);
};

void GuiStorePanel::OnItemActivated(void* pSender, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != &g_confirmEventToken) {
        return;
    }

    if (!m_bConfirmRequired) {
        ExecuteAction(0);
        return;
    }

    uint32_t nStatus = g_pClientApp->GetGameWorld()->CheckItemStatus(m_aItems[m_nSelectedIndex]->m_resRef);
    if (nStatus == 1 || nStatus == 0) {
        ExoString sFmt = g_pClientApp->GetTlkTable()->GetString(0x1df9, 1, 0);
        ExoString sItemName = g_pClientApp->GetTlkTable()->GetString(m_aItems[m_nSelectedIndex]->m_nNameStrRef, 1, 0);
        ExoString sMessage;
        sMessage.Format(sFmt.CStr(), sItemName.CStr());

        m_pParent->GetGuiSystem()->OpenModalDialog(7, 0);
        GuiSystem* pGui = m_pParent->GetGuiSystem();
        GuiMessageBox* pDialog = pGui->GetModalDialog(7);
        pDialog->SetMessage(sMessage);
        pDialog->m_callbackList.Register(5, this, OnConfirmDialogCallback);
        pDialog->m_callbackList.Register(0x29, this, OnConfirmDialogCallback);
    } else {
        ExecuteAction(0);
    }
}
