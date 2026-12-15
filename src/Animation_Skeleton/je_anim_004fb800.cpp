// Function: je_anim_004fb800
// Address:  0x004fb800 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:45:49.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb800
/*
 * Notes:
 * CTrigger::OnEnterAreaTransition (340 B, __thiscall, 0 stack args) handles player entry into an area-transition trigger in the Jade Empire Warriors/Aurora engine, activating base trigger logic and opening the area-transition prompt panel (GUI ID 0x42).
 * 
 * Key structs & offsets:
 * - CTrigger (ECX): +0x1c CTriggerStaticResObj* m_pStaticResObj (+0xe0 CExoLocString m_sAreaTransitionText); +0x194 int m_bPlayerInside.
 * - g_pExoBase (+0x08 CExoDebug*): assertion logger invoked by inline GetAreaTransitionText() at ctrigger.h:340 when m_pStaticResObj is null.
 * - g_pClientExoApp: +0xa0 CWorldState* (+0x1ec uint32_t m_nActiveOverlayCount), +0xb4 CGuiManager*.
 * - CExoString: 12 bytes (m_sString, m_nBufferLength, m_nMemoryPool) with non-trivial dtor.
 * 
 * Behavior: Sets m_bPlayerInside = 1 and calls OnEnterBase(). If GetAreaTransitionText()->GetString(0) != "" and m_nActiveOverlayCount <= 0 (unsigned jbe), checks GetPanel(0x42) == NULL; if absent, calls LoadPanel(0x42, 0), SetTransitionText(GetAreaTransitionText()), and ShowPanelById(0x42).
 * 
 * Codegen: MSVC 7.1 emits SEH with a 0x10-byte local frame (12-byte CExoString temp + 4-byte dtor flag). Inline GetWorldState(), GetGuiManager(), and ShowPanelById() match the exact scratch-register phase and esi reuse.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nMemoryPool;

    ~CExoString();
    int operator!=(const char* sOther) const;
};

class CExoLocString {
public:
    unsigned char m_pad00[0x10];

    CExoString GetString(int nGender) const;
};

class CExoDebug {
public:
    void LogAssert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CAreaTransitionPanel {
public:
    void SetTransitionText(CExoLocString* pText);
};

class CGuiManager {
public:
    CAreaTransitionPanel* GetPanel(int nPanelId);
    void LoadPanel(int nPanelId, int nParam);
    void ShowPanel(CAreaTransitionPanel* pPanel);
    void ShowPanelById(int nPanelId) {
        ShowPanel(GetPanel(nPanelId));
    }
};

class CWorldState {
public:
    unsigned char m_pad00[0x1ec];
    uint32_t m_nActiveOverlayCount;
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CWorldState* m_pWorldState;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CWorldState* GetWorldState() { return m_pWorldState; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CClientExoApp* g_pClientExoApp;

class CTriggerStaticResObj {
public:
    unsigned char m_pad00[0xe0];
    CExoLocString m_sAreaTransitionText;
};

class CTrigger {
public:
    unsigned char m_pad00[0x1c];
    CTriggerStaticResObj* m_pStaticResObj;
    unsigned char m_pad20[0x174];
    int m_bPlayerInside;

    void OnEnterBase();
    CExoLocString* GetAreaTransitionText() {
        if (m_pStaticResObj == 0) {
            g_pExoBase->m_pDebug->LogAssert(
                340,
                "c:\\backup\\bioware\\jadepc\\warriors\\ctrigger.h",
                "CTrigger::GetAreaTransitionText() Static CResObj");
        }
        return &m_pStaticResObj->m_sAreaTransitionText;
    }

    void OnEnterAreaTransition();
};

void CTrigger::OnEnterAreaTransition() {
    m_bPlayerInside = 1;
    OnEnterBase();
    if (GetAreaTransitionText()->GetString(0) != "" &&
        g_pClientExoApp->GetWorldState()->m_nActiveOverlayCount <= 0) {
        if (g_pClientExoApp->GetGuiManager()->GetPanel(0x42) == 0) {
            g_pClientExoApp->GetGuiManager()->LoadPanel(0x42, 0);
            g_pClientExoApp->GetGuiManager()->GetPanel(0x42)->SetTransitionText(GetAreaTransitionText());
            g_pClientExoApp->GetGuiManager()->ShowPanelById(0x42);
        }
    }
}
