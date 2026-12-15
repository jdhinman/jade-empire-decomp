// Function: je_crt_0058cfb0
// Address:  0x0058cfb0 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:01:00.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058cfb0
/*
 * Notes:
 * Event handler CGuiWorldMapPanel::OnTravelConfirmed(uint32_t nControlId, uint32_t nEventId) that initiates world-map travel to the selected destination.
 * 
 * Signature: __thiscall void CGuiWorldMapPanel::OnTravelConfirmed(uint32_t, uint32_t) (ret 0x8; both callback arguments are unused).
 * 
 * Key Offsets & Globals:
 * - CGuiWorldMapPanel: m_pGuiManager at +0x28, checked location array m_aLocations at +0x898 (m_nCount at +0x898, m_pElements at +0x8a0), m_nSelectedIndex at +0x2484.
 * - CMapLocationEntry: destination tag CExoString m_sAreaTag at +0x2f8.
 * - g_pClientApp (0x0076c924): CVirtualMachine* m_pVirtualMachine at +0x9c, CPlayerManager* m_pPlayerManager at +0xa0.
 * - g_pExoBase (0x0076c588): CExoDebug* m_pDebug at +0x8.
 * 
 * Algorithm & Side Effects:
 * 1. Caches pVM = g_pClientApp->m_pVirtualMachine and constructs three local CExoString objects (default-initialized, "start", and "j96_map_travel"; SEH states 0..2).
 * 2. Indexes m_aLocations[m_nSelectedIndex] with an inlined bounds check asserting at "../commoninclude\exobase.h" line 1835 (0x72b) via 0x006531f0 if out of range.
 * 3. Passes pLocation->m_sAreaTag by value (copy-constructed via 0x00653540) to g_pClientApp->SetTravelDestination (0x00408f90).
 * 4. Closes GUI panels 0x2c and 0x7 via m_pGuiManager->GetPanel(id)->Close() (vtable[0] + 0x005613a0).
 * 5. Fetches the player object ID (+0x8 from 0x004246d0) and runs "j96_map_travel" on the player via pVM->RunScript (0x00697840), then destroys the three local strings in reverse order.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj();
    CExoStringObj(const char* szText);
    CExoStringObj(const CExoStringObj& other);
    ~CExoStringObj();
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CMapLocationEntry {
    unsigned char m_pad00[0x2f8];
    CExoStringObj m_sAreaTag;
};

template <class T>
class CCheckedArrayList {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiPanelBase {
public:
    void Close();
};

class CGuiManager {
public:
    virtual CGuiPanelBase* GetPanel(int32_t nPanelId) = 0;
};

struct CGameObject {
    unsigned char m_pad00[0x8];
    uint32_t m_idSelf;
};

class CPlayerManager {
public:
    CGameObject* GetPlayerObject();
};

class CVirtualMachine {
public:
    void RunScript(CExoStringObj* pScriptName, uint32_t nObjectId, int32_t bValid);
};

class CClientApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CPlayerManager* m_pPlayerManager;

    void SetTravelDestination(CExoStringObj sAreaTag);
};

extern CClientApp* g_pClientApp;

class CGuiWorldMapPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2C[0x86c];
    CCheckedArrayList<CMapLocationEntry*> m_aLocations;
    unsigned char m_pad8A4[0x1be0];
    int32_t m_nSelectedIndex;

    void OnTravelConfirmed(uint32_t nControlId, uint32_t nEventId);
};

void CGuiWorldMapPanel::OnTravelConfirmed(uint32_t nControlId, uint32_t nEventId) {
    CVirtualMachine* pVM = g_pClientApp->m_pVirtualMachine;
    CExoStringObj sUnused;
    CExoStringObj sStart("start");
    CExoStringObj sScript("j96_map_travel");

    g_pClientApp->SetTravelDestination(m_aLocations[m_nSelectedIndex]->m_sAreaTag);

    m_pGuiManager->GetPanel(0x2c)->Close();
    m_pGuiManager->GetPanel(0x7)->Close();

    uint32_t nPlayerId = g_pClientApp->m_pPlayerManager->GetPlayerObject()->m_idSelf;
    pVM->RunScript(&sScript, nPlayerId, 1);
}
