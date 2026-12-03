// Function: je_crt_0057b330
// Address:  0x0057b330 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:55:01.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b330
/*
 * Notes:
 * ### Overview
 * `sub_0057b330` (`CDialogOwner::ShowDialog`) opens confirmation/message dialog panel `7` if it is not already visible, formats a localized TLK string (`0x75F3`, decimal `30195`) with an integer value read from the active game object, displays it in panel `7`, and sets the global dialog state to `4`.
 * 
 * ### Execution Flow
 * 1. Queries `m_p28->GetPanelMgr()->GetPanel(7)` (`sub_0055d9f0`); returns immediately if panel `7` is already open.
 * 2. Opens panel `7` (`sub_005653b0(7, 0)`).
 * 3. Reads `nVal = g_pApp->m_pA0->GetCurrentObj()->m_n83C` (`sub_00424700`).
 * 4. Fetches TLK string `0x75F3` (`sub_0065b310(0x75f3, 1, 0)`) from `g_pApp->m_pBC` and formats it into `sFormatted` using `__cdecl` `sub_00653fc0(&sFormatted, sTemplate.CStr(), nVal)`.
 * 5. Sets panel `7` mode to `1` (`sub_00533c00`), sets its message text (`sub_00533ba0`, passing a copy of `sFormatted` by value), sets `g_nDialogState = 4`, and destroys both string locals.
 * 
 * ### Modding Notes
 * - TLK StrRef `30195` (`0x75F3`) must contain a valid integer format specifier (e.g. `%d`) matching `nVal`; editing that TLK entry in `dialog.tlk` directly customizes this popup's message.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    CString0C(const CString0C& rhs);
    ~CString0C();
    const char* CStr() const;
};

extern "C" void FormatString(CString0C* pOut, const char* sFmt, int32_t nVal);

struct CCurrentObj {
    uint8_t m_pad00[0x83c];
    int32_t m_n83C;
};

struct CSubA0 {
    CCurrentObj* GetCurrentObj();
};

struct CTlkTable {
    CString0C GetTlkString(int32_t nStrRef, int32_t nArg2, int32_t nArg3);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CSubA0* m_pA0;
    uint8_t m_padA4[0x18];
    CTlkTable* m_pBC;
};

extern CAppManager* g_pApp;
extern int32_t g_nDialogState;

struct CPanel7 {
    void SetMode(int32_t nMode);
    void SetText(CString0C sText);
};

struct CPanelManager {
    CPanel7* GetPanel(int32_t nId);
    void OpenPanel(int32_t nId, int32_t nFlag);
};

class CPanelHost {
public:
    virtual CPanelManager* GetPanelMgr();
};

class CDialogOwner {
public:
    uint8_t m_pad00[0x28];
    CPanelHost* m_p28;

    void ShowDialog();
};

void CDialogOwner::ShowDialog() {
    CPanelManager* pMgr = m_p28->GetPanelMgr();
    if (pMgr->GetPanel(7)) {
        return;
    }
    m_p28->GetPanelMgr()->OpenPanel(7, 0);
    CString0C sFormatted;
    int32_t nVal = g_pApp->m_pA0->GetCurrentObj()->m_n83C;
    CTlkTable* pTlk = g_pApp->m_pBC;
    CString0C sTemplate = pTlk->GetTlkString(0x75f3, 1, 0);
    FormatString(&sFormatted, sTemplate.CStr(), nVal);
    CPanelManager* pMgr2 = m_p28->GetPanelMgr();
    CPanel7* pPanel = pMgr2->GetPanel(7);
    pPanel->SetMode(1);
    pPanel->SetText(sFormatted);
    g_nDialogState = 4;
}
