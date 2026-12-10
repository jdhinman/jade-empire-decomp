// Function: je_crt_004ab540
// Address:  0x004ab540 (754 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:02:02.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ab540
/*
 * Notes:
 * Subsystem & Role:
 * CSelectObject::ActivateSelection handles first-time selection/highlight activation for an interactive world/UI object in Jade Empire. It guards against duplicate activation, optionally opens the contextual tooltip panel (panel ID 0x42), and triggers the dual UI selection audio cues ("ui_select_a" and "ui_select_ad").
 * 
 * Parameters & Key Offsets:
 * - this (CSelectObject*, ecx):
 *   - +0x3e4 (int m_nState3e4): set to 0x32 (50) upon activation.
 *   - +0x3e8 (int m_nSoundHandle2): active handle for the "ui_select_ad" sound (-1 when idle).
 *   - +0x3f8 (int m_nSoundHandle1): active handle for the "ui_select_a" sound (-1 when idle).
 *   - +0x4e8 (CExoLocString m_sTooltipText): localized label queried via GetString(0) and passed to panel 0x42.
 *   - +0x514 (unsigned char m_bActivated): activation guard flag; returns immediately if non-zero, set to 1 at the end.
 * - g_pGameEngine: m_pSubA0 at +0xa0 (m_nCount1ec at +0x1ec checked <= 0) and m_pPanelManager at +0xb4.
 * - CSoundParams (72 bytes): m_fParam08/0c (+0x08/+0x0c = 1.8f), m_pOwner (+0x18 = this), m_sName (CExoString at +0x20), m_resRef (CExoResRef at +0x30), m_nFlag40/44 (+0x40/+0x44 = 0x20).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if m_bActivated != 0.
 * 2. Checks if m_sTooltipText.GetString(0) is non-empty and g_pGameEngine->m_pSubA0->m_nCount1ec <= 0; if panel 0x42 is not open, creates it, populates its text with &m_sTooltipText, and shows it.
 * 3. Configures two 72-byte CSoundParams structs ("ui_select_a" and "ui_select_ad"), stops any existing sound handles via temporary CSoundHelper::StopSound(handle, g_hInvalidObject), starts both sounds via PlaySound, sets m_nState3e4 = 50, destroys both CSoundParams structs, and sets m_bActivated = 1.
 * 
 * Compiler Codegen Notes:
 * Named CExoResRef locals inside a scoped block before m_bActivated = 1 prevent MSVC 7.1 from merging the two 16-byte CExoResRef stack buffers, producing the exact 0xcc /GS frame and 7-state SEH table (0..6) matching all 171 instructions.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nHash;

    ~CExoString();
    int operator!=(const char* szOther) const;
};

struct CExoLocString {
    CExoString GetString(int nGender) const;
};

struct CExoResRef {
    char m_resRef[16];

    CExoResRef() {}
    CExoResRef(const char* szStr);
    CExoResRef operator=(const CExoResRef& rOther);
};

struct CObjectHandle {
    unsigned long m_nId;

    CObjectHandle(const CObjectHandle& r) {
        if (this != &r) {
            m_nId = r.m_nId;
        }
    }
};

extern CObjectHandle g_hInvalidObject;

struct CSoundParams {
    int m_nField00;                     // +0x00
    int m_nField04;                     // +0x04
    float m_fParam08;                   // +0x08
    float m_fParam0c;                   // +0x0c
    int m_nField10;                     // +0x10
    int m_nField14;                     // +0x14
    void* m_pOwner;                     // +0x18
    int m_nField1c;                     // +0x1c
    CExoString m_sName;                 // +0x20 (12 B: +0x20..+0x2b)
    int m_nField2c;                     // +0x2c
    CExoResRef m_resRef;                // +0x30 (16 B: +0x30..+0x3f)
    int m_nFlag40;                      // +0x40
    int m_nFlag44;                      // +0x44

    CSoundParams();
};

struct CSoundHelper {
    virtual ~CSoundHelper() {}
    void StopSound(int nHandle, CObjectHandle hObj);
    int PlaySound(CSoundParams* pParams);
};

struct CSubSystemA0 {
    unsigned char m_pad00[0x1ec];
    unsigned long m_nCount1ec;          // +0x1ec
};

struct CTooltipPanel {
    void SetText(const CExoLocString* pLocStr);
};

struct CPanelManager {
    CTooltipPanel* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int bFlag);
    void ShowPanel(CTooltipPanel* pPanel);
};

struct CGameEngine {
    unsigned char m_pad00[0xa0];
    CSubSystemA0* m_pSubA0;             // +0xa0
    unsigned char m_padA4[0x10];
    CPanelManager* m_pPanelManager;     // +0xb4
    CSubSystemA0* GetSubA0() { return m_pSubA0; }
    CPanelManager* GetPanelManager() { return m_pPanelManager; }
};

extern CGameEngine* g_pGameEngine;

struct CSelectObject {
    unsigned char m_pad00[0x3e4];
    int m_nState3e4;                    // +0x3e4
    int m_nSoundHandle2;                // +0x3e8
    unsigned char m_pad3ec[0x0c];
    int m_nSoundHandle1;                // +0x3f8
    unsigned char m_pad3fc[0xec];
    CExoLocString m_sTooltipText;       // +0x4e8
    unsigned char m_pad4e9[0x2b];
    unsigned char m_bActivated;         // +0x514

    void ActivateSelection();
};

void CSelectObject::ActivateSelection() {
    if (m_bActivated != 0) {
        return;
    }

    if (m_sTooltipText.GetString(0) != "" && g_pGameEngine->GetSubA0()->m_nCount1ec <= 0) {
        if (g_pGameEngine->m_pPanelManager->GetPanel(0x42) == 0) {
            CPanelManager* pCreateMgr = g_pGameEngine->GetPanelManager();
            pCreateMgr->CreatePanel(0x42, 0);
            g_pGameEngine->m_pPanelManager->GetPanel(0x42)->SetText(&m_sTooltipText);
            CPanelManager* pMgr = g_pGameEngine->m_pPanelManager;
            pMgr->ShowPanel(pMgr->GetPanel(0x42));
        }
    }

    {
        CSoundParams spec1;
        CExoResRef res1("ui_select_a");
        spec1.m_resRef = res1;
        spec1.m_fParam08 = 1.8f;
        spec1.m_fParam0c = 1.8f;
        spec1.m_pOwner = this;
        spec1.m_nFlag44 = 0x20;
        spec1.m_nFlag40 = 0x20;

        if (m_nSoundHandle1 != -1) {
            CSoundHelper().StopSound(m_nSoundHandle1, g_hInvalidObject);
            m_nSoundHandle1 = -1;
        }
        m_nSoundHandle1 = CSoundHelper().PlaySound(&spec1);

        CSoundParams spec2;
        CExoResRef res2("ui_select_ad");
        spec2.m_resRef = res2;
        spec2.m_fParam08 = 1.8f;
        spec2.m_fParam0c = 1.8f;
        spec2.m_pOwner = this;
        spec2.m_nFlag44 = 0x20;
        spec2.m_nFlag40 = 0x20;

        if (m_nSoundHandle2 != -1) {
            CSoundHelper().StopSound(m_nSoundHandle2, g_hInvalidObject);
            m_nSoundHandle2 = -1;
        }
        m_nSoundHandle2 = CSoundHelper().PlaySound(&spec2);

        m_nState3e4 = 0x32;
    }

    m_bActivated = 1;
}
