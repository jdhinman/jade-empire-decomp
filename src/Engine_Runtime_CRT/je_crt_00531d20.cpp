// Function: je_crt_00531d20
// Address:  0x00531d20 (585 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:12:27.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531d20
/*
 * Notes:
 * CGuiJournalPanel::~CGuiJournalPanel (VA 0x00531d20, Engine_Runtime_CRT.cpp) tears down a large GUI menu panel derived from CGuiPanelBase (0xd4 bytes) containing 27 CGuiLabel controls (0x1f0 bytes each), one CGuiListBox (0x54c bytes at +0x1434), an active 0x24-byte entry object at +0x3a74, and a 10-element array of 0x24-byte entry objects at +0x3a98.
 * 
 * Destructor body: restores the panel vtable, obtains the GUI manager from the global application instance via GetGuiManager() (+0xb4), retrieves the overlay controller at +0x6c, and invokes virtual slot +0x68 (vtable index 26) with argument 1 to re-enable overlay visibility before destroying child widgets.
 * 
 * Member unwinding: destroys the 10-element entry array at +0x3a98 via __ehvec_dtor, followed by the standalone entry at +0x3a74, the upper block of 17 CGuiLabel members (+0x3880 down to +0x1980), the CGuiListBox at +0x1434, the lower block of 10 CGuiLabel members (+0x1244 down to +0x00d4), and finally the CGuiPanelBase subobject under SEH states 0x1e down to -1.
 * 
 * Modding relevance: confirms the exact memory layout of this 0x3c00-byte GUI panel class and shows that closing the panel unconditionally calls overlay->SetVisible(1), which HUD mods hooking menu transitions should account for.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiOverlay6C {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual void SetVisible(int32_t bVisible); // +0x68
};

class CGuiManager {
public:
    uint8_t m_pad00[0x6c];
    CGuiOverlay6C* m_pOverlay6C;
};

class CGameApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CGameApp* g_pGameApp;

class CGuiLabel {
public:
    uint8_t m_data[0x1f0];
    ~CGuiLabel();
};

class CGuiListBox {
public:
    uint8_t m_data[0x54c];
    ~CGuiListBox();
};

class CSlotEntry {
public:
    uint8_t m_data[0x24];
    ~CSlotEntry();
};

class CGuiPanelBase {
public:
    uint8_t m_baseData[0xd0];
    virtual ~CGuiPanelBase();
};

class CGuiJournalPanel : public CGuiPanelBase {
public:
    CGuiLabel m_lbl00;          // 0x00d4
    CGuiLabel m_lbl01;          // 0x02c4
    CGuiLabel m_lbl02;          // 0x04b4
    CGuiLabel m_lbl03;          // 0x06a4
    CGuiLabel m_lbl04;          // 0x0894
    CGuiLabel m_lbl05;          // 0x0a84
    CGuiLabel m_lbl06;          // 0x0c74
    CGuiLabel m_lbl07;          // 0x0e64
    CGuiLabel m_lbl08;          // 0x1054
    CGuiLabel m_lbl09;          // 0x1244
    CGuiListBox m_lstEntries;   // 0x1434
    CGuiLabel m_lbl10;          // 0x1980
    CGuiLabel m_lbl11;          // 0x1b70
    CGuiLabel m_lbl12;          // 0x1d60
    CGuiLabel m_lbl13;          // 0x1f50
    CGuiLabel m_lbl14;          // 0x2140
    CGuiLabel m_lbl15;          // 0x2330
    CGuiLabel m_lbl16;          // 0x2520
    CGuiLabel m_lbl17;          // 0x2710
    CGuiLabel m_lbl18;          // 0x2900
    CGuiLabel m_lbl19;          // 0x2af0
    CGuiLabel m_lbl20;          // 0x2ce0
    CGuiLabel m_lbl21;          // 0x2ed0
    CGuiLabel m_lbl22;          // 0x30c0
    CGuiLabel m_lbl23;          // 0x32b0
    CGuiLabel m_lbl24;          // 0x34a0
    CGuiLabel m_lbl25;          // 0x3690
    CGuiLabel m_lbl26;          // 0x3880
    int32_t m_nPad3A70;         // 0x3a70
    CSlotEntry m_activeEntry;   // 0x3a74
    CSlotEntry m_entries[10];   // 0x3a98

    virtual ~CGuiJournalPanel();
};

CGuiJournalPanel::~CGuiJournalPanel() {
    g_pGameApp->GetGuiManager()->m_pOverlay6C->SetVisible(1);
}
