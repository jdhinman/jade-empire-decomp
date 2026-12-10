// Function: je_crt_0058c4e0
// Address:  0x0058c4e0 (374 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:47:56.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c4e0
/*
 * Notes:
 * CGuiAreaMapPanel::FocusOnMapPin resolves a map pin entry (waypoint or area-transition trigger) in the currently selected area and focuses the active area map view onto its world position.
 * 
 * Parameters: int nIndex (zero-based index into m_aPins at offset +0x8A4).
 * 
 * Algorithm: validates 0 <= nIndex < m_aPins.m_nCount, returning 1 on out-of-range indices. It looks up the selected area's CResRef at m_aAreas[m_nSelectedArea]->m_nAreaResRef (m_aAreas CExoArrayList at +0x898 with exobase.h:1835 bounds check, m_nSelectedArea at +0x2484, ResRef at +0x2F8) and fetches CArea* via g_pAppManager->GetClientExoApp()->GetAreaByResRef(...). It retrieves the pin's tag string szTag from m_aPins.GetAt(nIndex)->m_szTag (+0x4C) and zero-initializes a local CVector3 vPos. If nIndex >= m_nTriggerCutoff (+0x24B8), it searches for a waypoint (type 2) via FindObjectInArea(pArea, 2, szTag, 1), casts via AsWaypoint() (vtable +0x18), checks IsMapNoteEnabled() (vtable +0x94), and copies pWp->m_vPosition (+0x44); otherwise it searches for a trigger (type 11), casts via AsTrigger() (vtable +0x30), verifies m_bEnabled (+0x58), and copies pTrig->m_vCenter (+0x64), returning 1 if any check fails. Finally, it fetches the active area view via GetActiveAreaView(), returning 0 if null, or returns FocusOnPosition(&vPos) != 0. Under MSVC 7.1 /O2, using inline CAppManager::GetClientExoApp() and caching szTag into a local snaps all 123 instructions with zero stack delta.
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

struct CVector3 {
    float x;
    float y;
    float z;
};

struct SAreaEntry {
    int m_nPad0[190];
    int m_nAreaResRef;
};

struct SMapPin {
    int m_nPad0[19];
    const char* m_szTag;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CMapPinArray {
public:
    int m_nCount;
    int m_nAlloc;
    SMapPin* m_pElements;

    SMapPin* GetAt(int nIndex);
};

class CWaypoint {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90();
    virtual int IsMapNoteEnabled();

    int m_nPad4[16];
    CVector3 m_vPosition;
};

class CTrigger {
public:
    int m_nPad0[22];
    int m_bEnabled;
    int m_nPad5C[2];
    CVector3 m_vCenter;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual CWaypoint* AsWaypoint();
    virtual void V1C(); virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual CTrigger* AsTrigger();
};

class CArea;

class CActiveAreaView {
public:
    int FocusOnPosition(CVector3* pPos);
};

class CClientExoApp {
public:
    CActiveAreaView* GetActiveAreaView();
    CArea* GetAreaByResRef(int* pResRef);
    CGameObject* FindObjectInArea(CArea* pArea, int nObjType, const char* szTag, int bFlag);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CGuiAreaMapPanel {
public:
    int m_nPad0[550];
    CExoArrayList<SAreaEntry*> m_aAreas;
    CMapPinArray m_aPins;
    int m_nPad8B0[1781];
    int m_nSelectedArea;
    int m_nPad2488[12];
    int m_nTriggerCutoff;

    int FocusOnMapPin(int nIndex);
};

int CGuiAreaMapPanel::FocusOnMapPin(int nIndex) {
    if (nIndex < 0 || nIndex >= m_aPins.m_nCount) {
        return 1;
    }
    CArea* pArea = g_pAppManager->GetClientExoApp()->GetAreaByResRef(&m_aAreas[m_nSelectedArea]->m_nAreaResRef);
    const char* szTag = m_aPins.GetAt(nIndex)->m_szTag;
    CVector3 vPos;
    vPos.x = 0.0f; vPos.y = 0.0f; vPos.z = 0.0f;
    if (nIndex >= m_nTriggerCutoff) {
        CGameObject* pObj = g_pAppManager->GetClientExoApp()->FindObjectInArea(pArea, 2, szTag, 1);
        if (pObj == 0) {
            return 1;
        }
        CWaypoint* pWp = pObj->AsWaypoint();
        if (pWp == 0 || pWp->IsMapNoteEnabled() == 0) {
            return 1;
        }
        vPos = pWp->m_vPosition;
    } else {
        CGameObject* pObj = g_pAppManager->GetClientExoApp()->FindObjectInArea(pArea, 11, szTag, 1);
        if (pObj == 0) {
            return 1;
        }
        CTrigger* pTrig = pObj->AsTrigger();
        if (pTrig == 0 || pTrig->m_bEnabled == 0) {
            return 1;
        }
        vPos = pTrig->m_vCenter;
    }
    CActiveAreaView* pView = g_pAppManager->GetClientExoApp()->GetActiveAreaView();
    if (pView == 0) {
        return 0;
    }
    return pView->FocusOnPosition(&vPos) != 0;
}
