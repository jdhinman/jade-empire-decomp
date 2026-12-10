// Function: je_render_0055a130
// Address:  0x0055a130 (855 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:07:11.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a130
/*
 * Notes:
 * CPanelLoadingScreen::GetLoadingHintStrRef selects the next TalkTable string reference (StrRef) to display on a loading screen from the area-specific, chapter-based general, technical, or one-shot override hint sources.
 * 
 * Parameters & Key Offsets:
 * - `this` (CPanelLoadingScreen*): `m_nAreaHintIndex` at +0x10B8, `CExoString m_sAreaTag` at +0x10BC.
 * - `bForceTechHint` (int): when non-zero, forces selection from `hintstech.2da` instead of area/general/override hints.
 * - Reads `g_pAppManager->m_pClientExoApp` (+0xA0: `m_nGeneralHintIndex` +0x140, `m_nOverrideHintStrRef` +0x144, `m_nChapter` +0x1A0) and `g_pAppManager->m_pUserProfile` (+0xB8: `m_nTechHintIndex` +0x21C).
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots `m_nGeneralHintIndex` (default 0) and `m_nOverrideHintStrRef` (default -1) if `m_pClientExoApp` is non-null.
 * 2. Allocates and loads three 0x84-byte `C2DA` tables (`"hintsarea"`, `"hintsgeneral"`, `"hintstech"` via implicit `CResRef` construction). Returns 0 on allocation or load failure (deleting all three on load failure).
 * 3. If `nOverrideStrRef == -1 && !bForceTechHint`: clamps `m_nChapter` to >= 1; looks up `(m_sAreaTag, m_nAreaHintIndex)` in `hintsarea.2da`. On hit, increments `m_nAreaHintIndex` and persists the previous index via `SetAreaHintIndex`; on miss, reads `(nGeneralHintIndex, nChapter - 1)` from `hintsgeneral.2da` (wrapping to row 0 and setting index 1 on miss) and writes the updated index back to `m_pClientExoApp`.
 * 4. Else if `bForceTechHint`: computes `m_nTechHintIndex % pHintsTech->GetNumRows()`, reads col 0, increments `m_nTechHintIndex`, and calls `SaveProfile()`.
 * 5. Otherwise returns `nOverrideStrRef` and resets `m_nOverrideHintStrRef = -1`.
 * 6. Unloads and deletes all three `C2DA` instances before returning the selected StrRef.
 * 
 * Codegen: MSVC 7.1 `/O2 /EHsc` with 3 EH states for the `new C2DA(...)` allocations and in-place implicit `CResRef` construction on the argument stack (`sub esp, 0x20`).
 */

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;
};

class CResRef {
public:
    int m_nData[4];
    CResRef(const char* szName);
};

class C2DATableBase {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual int GetNumRows();
};

class C2DA {
public:
    int m_nPad04[6];
    C2DATableBase m_table;
    int m_nPad20[25];

    C2DA(CResRef resRef, int bLoaded);
    virtual ~C2DA();

    int Load2DArray();
    void Unload2DArray();
    int GetINTEntry(int nRow, int nCol, int* pValue);
    int GetINTEntry(const CExoString& sRow, int nCol, int* pValue);
};

class CUserProfile {
public:
    int m_nPad0[135];
    int m_nTechHintIndex;

    void SaveProfile();
};

class CClientExoApp {
public:
    int m_nPad0[80];
    int m_nGeneralHintIndex;
    int m_nOverrideHintStrRef;
    int m_nPad1[22];
    int m_nChapter;

    void SetAreaHintIndex(CExoString* pAreaTag, int nIndex);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
    int m_nPad1[5];
    CUserProfile* m_pUserProfile;
};

extern CAppManager* g_pAppManager;

class CPanelLoadingScreen {
public:
    int m_nPad0[1070];
    int m_nAreaHintIndex;
    CExoString m_sAreaTag;

    int GetLoadingHintStrRef(int bForceTechHint);
};

int CPanelLoadingScreen::GetLoadingHintStrRef(int bForceTechHint) {
    int nStrRef = 0;
    int nResult = 0;
    int nGeneralHintIndex = 0;
    int nOverrideStrRef = -1;

    CClientExoApp* pClientApp = g_pAppManager->m_pClientExoApp;
    if (pClientApp != 0) {
        nGeneralHintIndex = pClientApp->m_nGeneralHintIndex;
        nOverrideStrRef = pClientApp->m_nOverrideHintStrRef;
    }

    C2DA* pHintsArea = new C2DA("hintsarea", 0);
    C2DA* pHintsGeneral = new C2DA("hintsgeneral", 0);
    C2DA* pHintsTech = new C2DA("hintstech", 0);

    if (pHintsArea == 0 || pHintsGeneral == 0 || pHintsTech == 0) {
        return 0;
    }

    if (!pHintsArea->Load2DArray() || !pHintsGeneral->Load2DArray() || !pHintsTech->Load2DArray()) {
        delete pHintsArea;
        delete pHintsGeneral;
        delete pHintsTech;
        return 0;
    }

    if (nOverrideStrRef == -1 && bForceTechHint == 0) {
        int nChapter = g_pAppManager->m_pClientExoApp->m_nChapter;
        if (nChapter < 1) {
            nChapter = 1;
        }
        if (pHintsArea->GetINTEntry(m_sAreaTag, m_nAreaHintIndex, &nStrRef) == 0) {
            if (pHintsGeneral->GetINTEntry(nGeneralHintIndex, nChapter - 1, &nStrRef) != 0) {
                nGeneralHintIndex++;
            } else {
                pHintsGeneral->GetINTEntry(0, nChapter - 1, &nStrRef);
                nGeneralHintIndex = 1;
            }
            if (g_pAppManager->m_pClientExoApp != 0) {
                g_pAppManager->m_pClientExoApp->m_nGeneralHintIndex = nGeneralHintIndex;
            }
        } else {
            g_pAppManager->m_pClientExoApp->SetAreaHintIndex(&m_sAreaTag, m_nAreaHintIndex++);
        }
        nResult = nStrRef;
    } else if (bForceTechHint != 0) {
        int nTechIndex = g_pAppManager->m_pUserProfile->m_nTechHintIndex;
        nTechIndex %= pHintsTech->m_table.GetNumRows();
        if (pHintsTech->GetINTEntry(nTechIndex, 0, &nStrRef) != 0) {
            nResult = nStrRef;
        }
        g_pAppManager->m_pUserProfile->m_nTechHintIndex = nTechIndex + 1;
        g_pAppManager->m_pUserProfile->SaveProfile();
    } else {
        nResult = nOverrideStrRef;
        g_pAppManager->m_pClientExoApp->m_nOverrideHintStrRef = -1;
    }

    pHintsArea->Unload2DArray();
    delete pHintsArea;
    pHintsGeneral->Unload2DArray();
    delete pHintsGeneral;
    pHintsTech->Unload2DArray();
    delete pHintsTech;
    return nResult;
}
