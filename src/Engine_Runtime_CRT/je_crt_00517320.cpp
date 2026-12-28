// Function: je_crt_00517320
// Address:  0x00517320 (1636 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T20:30:05.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517320
/*
 * Notes:
 * CGuiMiniMap::PopulateMapPins rebuilds the pins of the area map. It clears the old pins, then adds one pin per waypoint (object type 0xb) in the named area, using the waypoint's map note as the label and its own icon, or ui_mp_reg when it has none. The number of waypoint pins is stored at +0xac4. It then adds one pin per creature (object type 2) with the ui_mp_plot icon. Creature pins start visible and are hidden unless the creature has a quest icon, is plot-active, and is in neither state 8 nor state 9. Pin positions are stored as fractions of the scaled map width and height, relative to the map origin. Finally every pin is added as a child control and the bounds are updated. Each pin control is 0x1f0 bytes, and its SMapPinData is heap-allocated here. Class, field and accessor names are inferred.
 */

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
extern unsigned int g_idInvalid;

class CResRef {
public:
    char m_szName[16];

    CResRef();
    CResRef(const char* pName);
    unsigned char IsValid() const;
    CResRef operator=(const char* pName);
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

class CLocString {
public:
    CExoString m_sText; // +0x00
    int m_nStrRef;      // +0x0c
    int m_nField10;     // +0x10

    CLocString() : m_nStrRef(-1), m_nField10(1) {}
    ~CLocString() {}

    CLocString& operator=(const CLocString& other) {
        m_nStrRef = other.m_nStrRef;
        m_sText = other.m_sText;
        m_nField10 = other.m_nField10;
        return *this;
    }
};

struct SMapPinData {
    float m_fX;           // +0x00
    float m_fY;           // +0x04
    CLocString m_sName;   // +0x08
    unsigned int m_idObj; // +0x1c

    SMapPinData() : m_idObj(g_idInvalid) {
        m_fX = 0.0f;
        m_fY = 0.0f;
    }
};

class CWaypoint {
public:
    int m_nPad00[2];
    unsigned int m_idSelf; // +0x08
    int m_nPad0c[22];
    float m_fPosX;         // +0x64
    float m_fPosY;         // +0x68

    CLocString GetMapNote();
    CResRef GetMapIcon();
};

class CCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual const CLocString& GetDisplayName(); // +0x48
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual int IsPlotActive(); // +0x94

    int m_nPad04;
    unsigned int m_idSelf;  // +0x08
    int m_nPad0c[14];
    float m_fPosX;          // +0x44
    float m_fPosY;          // +0x48
    int m_nPad4c[291];
    int m_bHasQuestIcon;    // +0x4d8

    int HasState(int nState);
    int HasQuestIcon() const { return m_bHasQuestIcon; }
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CCreature* AsCreature(); // +0x18
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual CWaypoint* AsWaypoint(); // +0x30
};

class CArea;

class CDataManager {
public:
    CArea* GetAreaByName(const CExoString& sAreaName);
    unsigned int GetAreaObjectCount(CArea* pArea, int nType, int bArg3);
    CGameObject* GetAreaObject(CArea* pArea, int nType, unsigned int nIndex, int bArg4);
};

class CAppManager {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager; // +0xa0

    CDataManager* GetDataManager() { return m_pDataManager; }
};

extern CAppManager* g_pAppManager;

class CGuiIconWidget {
public:
    void SetTexture(CResRef* pRes, int nArg2);
};

class CGuiPinControl {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void InitPosition(int* pAnchorY, int* pAnchorX); // +0x6c

    int m_nPad04[13];
    unsigned int m_nFlags;     // +0x38
    int m_nPad3c[4];
    SMapPinData* m_pUserData;  // +0x4c
    int m_nPad50[40];
    CGuiIconWidget m_Icon;     // +0xf0
    int m_nPadF4[63];          // total 0x1f0 bytes

    void SetUserData(SMapPinData* pData) { m_pUserData = pData; }
    void SetVisible(int bVis) { if (bVis) m_nFlags |= 2; else m_nFlags &= ~2; }
};

class CPinControlList {
public:
    int m_nCount;              // +0x00
    int m_nAlloc;              // +0x04
    CGuiPinControl* m_pData;   // +0x08

    int GetCount() const { return m_nCount; }
    void Allocate(int nSize);

    void GrowOne() {
        if (m_nCount > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x798, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc > 0 ? m_nAlloc * 2 : 16);
        }
        m_nCount++;
    }

    CGuiPinControl& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct SGuiRect {
    int left, top, right, bottom;
};

class CGuiMiniMap {
public:
    int m_nPad00;
    SGuiRect m_Rect;                // +0x04
    int m_nPad14[51];
    int m_nMapWidth;                // +0xe0
    int m_nMapHeight;               // +0xe4
    int m_nPadE8[491];
    int m_nPinAnchorX;              // +0x894
    int m_nPinAnchorY;              // +0x898
    int m_nPad89c[122];
    CPinControlList m_lstPinControls; // +0xa84
    int m_nPadA90[7];
    int m_nMapOriginX;              // +0xaac
    int m_nMapOriginY;              // +0xab0
    float m_fMapScale;              // +0xab4
    int m_nPadAb8[3];
    int m_nWaypointPinCount;        // +0xac4

    void ClearMapPins();
    void AddChildControl(CGuiPinControl* pCtrl);
    void UpdateBounds(SGuiRect rect, int nArg2);
    void PopulateMapPins(CExoString sAreaName);
};

void CGuiMiniMap::PopulateMapPins(CExoString sAreaName) {
    ClearMapPins();

    float fInvScale = 1.0f / m_fMapScale;
    float fWidth = (float)m_nMapWidth * fInvScale;
    float fHeight = (float)m_nMapHeight * fInvScale;

    CArea* pArea = g_pAppManager->GetDataManager()->GetAreaByName(sAreaName);
    unsigned int nCount = g_pAppManager->GetDataManager()->GetAreaObjectCount(pArea, 0xb, 1);
    unsigned int i;

    for (i = 0; i < nCount; ++i) {
        CWaypoint* pWp = g_pAppManager->GetDataManager()->GetAreaObject(pArea, 0xb, i, 1)->AsWaypoint();
        if (pWp) {
            SMapPinData* pPin = new SMapPinData();
            pPin->m_sName = pWp->GetMapNote();
            pPin->m_fX = (pWp->m_fPosX - (float)m_nMapOriginX) / fWidth;
            pPin->m_fY = ((pWp->m_fPosY - (float)m_nMapOriginY) + fHeight) / fHeight;
            pPin->m_idObj = pWp->m_idSelf;

            m_lstPinControls.GrowOne();
            int nIdx = m_lstPinControls.GetCount() - 1;
            m_lstPinControls[nIdx].InitPosition(&m_nPinAnchorY, &m_nPinAnchorX);
            m_lstPinControls[nIdx].SetUserData(pPin);
            m_lstPinControls[nIdx].SetVisible(1);

            CResRef resIcon = pWp->GetMapIcon();
            if (resIcon.IsValid() <= 0) {
                resIcon = "ui_mp_reg";
            }
            CGuiIconWidget* pIcon = &m_lstPinControls[nIdx].m_Icon;
            pIcon->SetTexture(&resIcon, 0);
        }
    }

    m_nWaypointPinCount = m_lstPinControls.GetCount();
    nCount = g_pAppManager->GetDataManager()->GetAreaObjectCount(pArea, 2, 1);

    for (i = 0; i < nCount; ++i) {
        CCreature* pCreature = g_pAppManager->GetDataManager()->GetAreaObject(pArea, 2, i, 1)->AsCreature();
        if (pCreature) {
            SMapPinData* pPin = new SMapPinData();
            pPin->m_sName = pCreature->GetDisplayName();
            pPin->m_fX = (pCreature->m_fPosX - (float)m_nMapOriginX) / fWidth;
            pPin->m_fY = ((pCreature->m_fPosY - (float)m_nMapOriginY) + fHeight) / fHeight;
            pPin->m_idObj = pCreature->m_idSelf;

            m_lstPinControls.GrowOne();
            int nIdx = m_lstPinControls.GetCount() - 1;
            m_lstPinControls[nIdx].InitPosition(&m_nPinAnchorY, &m_nPinAnchorX);
            m_lstPinControls[nIdx].SetUserData(pPin);
            m_lstPinControls[nIdx].SetVisible(1);

            if (!pCreature->HasQuestIcon() || !pCreature->IsPlotActive() || pCreature->HasState(9) || pCreature->HasState(8)) {
                m_lstPinControls[nIdx].SetVisible(0);
            }

            CResRef resPlot("ui_mp_plot");
            CGuiIconWidget* pIcon = &m_lstPinControls[nIdx].m_Icon;
            pIcon->SetTexture(&resPlot, 0);
        }
    }

    int nTotal = m_lstPinControls.m_nCount;
    for (int i = 0; i < nTotal; ++i) {
        AddChildControl(&m_lstPinControls[i]);
    }

    UpdateBounds(m_Rect, 0);
}
