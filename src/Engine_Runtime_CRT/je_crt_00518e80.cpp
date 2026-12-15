// Function: je_crt_00518e80
// Address:  0x00518e80 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:04:24.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518e80
/*
 * Notes:
 * Constructor for a Jade Empire popup/overlay controller (`CGuiPopupOverlay::CGuiPopupOverlay(CPopupConfig* pConfig)`).
 * 
 * Class Hierarchy & Layout:
 * Inherits from `CGuiOverlayBase` (size `0x28`, vtable `0x6F62F0`), whose inlined constructor initializes `m_nFlags` (`+0x08`) to `0`, `m_nStateA` (`+0x10`) and `m_nStateB` (`+0x14`) to `-1`, default-constructs `m_sTitle` (`+0x18`, 12-byte `CExoString`), and stores `pConfig->m_nId` (`[pConfig+0x18]`) into `m_nId` (`+0x24`). The derived class installs vtable `0x6F6308` and adds `m_pTwoLabelPanel` (`+0x28`), `m_pOneLabelPanel` (`+0x2C`), and three list fields (`+0x30`, `+0x34`, `+0x38`).
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes the list fields (`+0x30..+0x38`) and both panel pointers (`+0x2C`, `+0x28`).
 * 2. Queries `pConfig->GetSecondaryText()` (`0x518970`, SEH state 1) and checks `GetLength() > 0` (`0x6540A0`).
 * 3. If non-empty, allocates a `CGuiOneLabelPanel` (`0x5EC` bytes, ctor `0x555A70`, `onelabel`/`Label1`, SEH state 2) in `m_pOneLabelPanel`; otherwise allocates a `CGuiTwoLabelPanel` (`0x4B8` bytes, ctor `0x56EB40`, `onelabel`/`Label1`/`Label2`, SEH state 3) in `m_pTwoLabelPanel`. Both receive `g_pAppManager->GetGuiManager()` (`[ds:0x76C924 + 0xB4]`).
 * 4. Registers the created panel via `pGui->AddPanel(pPanel, 0, 1)` (`0x51D6E0`, tail-merged by MSVC) and calls `ApplyConfig(pConfig)` (`0x518B20`), returning `this`.
 * 
 * Codegen Details:
 * Zeroing all five derived fields in the constructor body in `0x30/0x34/0x38/0x2C/0x28` order, accessing `m_pGuiManager` via an inline `GetGuiManager()` helper, and caching `CGuiManager* pGui` before `AddPanel` in each branch reproduces all 95 instructions including exact scratch-register coloring (`ecx`/`edx`).
 */

#include "je_common.h"

class CExoString12 {
public:
    char* m_sString;
    int m_nLength;
    int m_nBufferLength;

    CExoString12();
    ~CExoString12();
    int GetLength();
};

class CGuiManager;

class CGuiPanel {
public:
    unsigned char m_pad00[0x10];
};

class CGuiOneLabelPanel : public CGuiPanel {
public:
    CGuiOneLabelPanel(CGuiManager* pGuiManager);
    unsigned char m_pad10[0x5EC - 0x10];
};

class CGuiTwoLabelPanel : public CGuiPanel {
public:
    CGuiTwoLabelPanel(CGuiManager* pGuiManager);
    unsigned char m_pad10[0x4B8 - 0x10];
};

class CGuiManager {
public:
    void AddPanel(CGuiPanel* pPanel, int nParam1, int nParam2);
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

struct CPopupConfig {
    unsigned char m_pad00[0x18];
    int m_nId;

    CExoString12 GetSecondaryText();
};

class CGuiOverlayBase {
public:
    virtual ~CGuiOverlayBase();

    CGuiOverlayBase(int nId)
        : m_nFlags(0), m_nStateA(-1), m_nStateB(-1), m_nId(nId) {}

    int m_nReserved04;
    int m_nFlags;
    int m_nReserved0C;
    int m_nStateA;
    int m_nStateB;
    CExoString12 m_sTitle;
    int m_nId;
};

class CGuiPopupOverlay : public CGuiOverlayBase {
public:
    CGuiPopupOverlay(CPopupConfig* pConfig);
    virtual ~CGuiPopupOverlay();

    void ApplyConfig(CPopupConfig* pConfig);

    CGuiTwoLabelPanel* m_pTwoLabelPanel;
    CGuiOneLabelPanel* m_pOneLabelPanel;
    int m_nListCount;
    int m_nListAlloc;
    void* m_pListElements;
};

CGuiPopupOverlay::CGuiPopupOverlay(CPopupConfig* pConfig)
    : CGuiOverlayBase(pConfig->m_nId) {
    m_nListCount = 0;
    m_nListAlloc = 0;
    m_pListElements = 0;
    m_pOneLabelPanel = 0;
    m_pTwoLabelPanel = 0;
    if (pConfig->GetSecondaryText().GetLength() > 0) {
        m_pOneLabelPanel = new CGuiOneLabelPanel(g_pAppManager->GetGuiManager());
        CGuiManager* pGui = g_pAppManager->GetGuiManager();
        pGui->AddPanel(m_pOneLabelPanel, 0, 1);
    } else {
        m_pTwoLabelPanel = new CGuiTwoLabelPanel(g_pAppManager->GetGuiManager());
        CGuiManager* pGui = g_pAppManager->GetGuiManager();
        pGui->AddPanel(m_pTwoLabelPanel, 0, 1);
    }
    ApplyConfig(pConfig);
}
