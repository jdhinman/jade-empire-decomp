// Function: je_crt_0058f7e0
// Address:  0x0058f7e0 (2040 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:13:46.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058f7e0
/*
 * Notes:
 * Populates and positions all waypoint and plot-creature map marker controls on the area/world map UI panel (`CGuiWorldMapPanel::SetupMapMarkers(CExoString sAreaName)`).
 * 
 * Parameters and key offsets:
 * - `this` (`CGuiWorldMapPanel*`): `m_aAreas` (`CAuroraArray<CMapAreaInfo*>`) at `+0x898`, `m_aMarkers` (`CAuroraArray<CGuiControl>`, element size `0x1f0`) at `+0x8a4`, `m_nIconStyle` at `+0x1acc`, `m_rDefaultMarker` (`SGuiRect`) at `+0x1ad0`, `m_bFlipMapX` at `+0x247c`, `m_nSelectedArea` at `+0x24a4`, and `m_nWaypointMarkerCount` at `+0x24b8`.
 * - `sAreaName` (`CExoString`, passed by value, 12 bytes): area name looked up via `g_pApp->GetModule()->FindAreaByName(&sAreaName)`.
 * 
 * Algorithm and side effects:
 * 1. Scans all objects of type 11 (waypoints) in `nAreaId` and records indices of those whose `AsWaypoint()` has both `m_bHasMapNote` (`+0x54`) and `m_bMapNoteEnabled` (`+0x58`) set into `aWaypoints`.
 * 2. Scans all objects of type 2 (creatures) in `nAreaId` and records indices of creatures with `m_bHasPlotMarker` (`+0x4d8`), `IsVisibleOnMap()` (vtable `+0x94`), and neither status effect 9 nor status effect 8 into `aPlotCreatures`.
 * 3. Copies `m_bFlipMapX` from `m_aAreas[m_nSelectedArea]` (`+0x30c`), saves `m_nWaypointMarkerCount`, and resizes `m_aMarkers` to `aWaypoints.m_nNum + aPlotCreatures.m_nNum`.
 * 4. Initializes each waypoint marker (with `ui_mp_reg` fallback when `GetMapIconResRef()` is empty) and each plot-creature marker (with `ui_mp_plot`), projecting world `(m_fPosX, m_fPosY)` via `WorldToMapRect`, calling `SetRect`, `SetTexture`, and `AddChildControl`.
 * 5. Clears bit `0x2` from `m_nFlags` (`+0x38`) on every marker control.
 * 
 * Compiler and codegen notes:
 * - Compiled with MSVC 7.1 `/O2 /G7 /GS /EHsc` (`sub esp, 0x70`, 3 EH unwind states for `sAreaName`, `aWaypoints`, `aPlotCreatures`, and `/GS` cookie triggered by `CResRef::m_szResRef[16]`).
 * - Same-TU definitions of `CAuroraArray::Allocate` and `CAuroraArray<int>::Add` allow intra-TU escape analysis to keep `aPlotCreatures.m_nNum` in `ebx` across `Assert` calls, while inline `CGuiControl::SetObjectIndex`/`ClearFlag` and a function-scoped `SGuiRect rPos` reproduce exact `/G7` scheduling across all 599 instructions.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef() {}
    CResRef(const char* szName);
    unsigned char GetLength() const;
    CResRef operator=(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_aPadLead;
    int m_aPadAfterVtbl;
    CExoDebug* m_pExoDebug;
    CExoDebug* GetExoDebug() { return m_pExoDebug; }
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

template <typename T>
class CAuroraArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    CAuroraArray() : m_nNum(0), m_nAllocated(0), m_pElements(0) {}
    ~CAuroraArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        if (nSize <= 0) {
            g_pExoBase->GetExoDebug()->Assert(0x742, "../commoninclude\\exobase.h", 0);
        }
        T* pOld = m_pElements;
        m_nAllocated = nSize;
        m_pElements = new T[nSize];
        if (!m_pElements) {
            g_pExoBase->GetExoDebug()->Assert(0x747, "../commoninclude\\exobase.h", 0);
        }
        int nCopy = m_nAllocated < m_nNum ? m_nAllocated : m_nNum;
        for (int i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }
    void SetSize(int nSize);
    void Add(const T& elem);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetExoDebug()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

template <>
__declspec(noinline) void CAuroraArray<int>::Add(const int& elem) {
    if (m_nNum > m_nAllocated) {
        g_pExoBase->GetExoDebug()->Assert(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nAllocated) {
        int nNew = m_nAllocated ? (m_nAllocated * 2) : 16;
        Allocate(nNew);
    }
    m_pElements[m_nNum] = elem;
    m_nNum++;
}

template <>
__forceinline void CAuroraArray<unsigned long>::Add(const unsigned long& elem) {
    if (m_nNum > m_nAllocated) {
        g_pExoBase->GetExoDebug()->Assert(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nAllocated) {
        int nNew = m_nAllocated ? (m_nAllocated * 2) : 16;
        Allocate(nNew);
    }
    m_pElements[m_nNum] = elem;
    m_nNum++;
}

class CGuiImage {
public:
    int m_aImageData[16];
    void SetTexture(const CResRef& rTex, int bFlag);
};

class CGuiControl {
public:
    virtual void Destruct();
    virtual void SetRect(const SGuiRect& rRect);
    virtual void ControlSlot2();
    virtual void ControlSlot3();
    virtual void ControlSlot4();
    virtual void ControlSlot5();
    virtual void ControlSlot6();
    virtual void ControlSlot7();
    virtual void ControlSlot8();
    virtual void ControlSlot9();
    virtual void ControlSlot10();
    virtual void ControlSlot11();
    virtual void ControlSlot12();
    virtual void ControlSlot13();
    virtual void ControlSlot14();
    virtual void ControlSlot15();
    virtual void ControlSlot16();
    virtual void ControlSlot17();
    virtual void ControlSlot18();
    virtual void ControlSlot19();
    virtual void ControlSlot20();
    virtual void ControlSlot21();
    virtual void ControlSlot22();
    virtual void ControlSlot23();
    virtual void ControlSlot24();
    virtual void ControlSlot25();
    virtual void ControlSlot26();
    virtual void InitFromTemplate(const SGuiRect& rRect, int* pStyle);

    int m_aPadAfterVtbl[13];
    unsigned long m_nFlags;
    int m_aPadAfterFlags[4];
    unsigned long m_nObjectIndex;
    void SetObjectIndex(unsigned long n) { m_nObjectIndex = n; }
    void ClearFlag(unsigned long f) { m_nFlags &= ~f; }
    int m_aPadBeforeImage[40];
    CGuiImage m_image;
    int m_aPadAfterImage[48];
};

class CMapAreaInfo {
public:
    int m_aPadLead[195];
    int m_bFlipMapX;
};

class CWaypoint {
public:
    int m_aPadLead[21];
    int m_bHasMapNote;
    int m_bMapNoteEnabled;
    int m_aPadBeforePos[2];
    float m_fPosX;
    float m_fPosY;

    CResRef GetMapIconResRef();
};

class CCreature {
public:
    int m_aPadLead[17];
    float m_fPosX;
    float m_fPosY;
    int m_aPadBeforePlot[291];
    int m_bHasPlotMarker;

    int HasStatusEffect(int nEffect);
};

class CGameObject {
public:
    virtual void Destruct();
    virtual void ObjectSlot1();
    virtual void ObjectSlot2();
    virtual void ObjectSlot3();
    virtual void ObjectSlot4();
    virtual void ObjectSlot5();
    virtual CCreature* AsCreature();
    virtual void ObjectSlot7();
    virtual void ObjectSlot8();
    virtual void ObjectSlot9();
    virtual void ObjectSlot10();
    virtual void ObjectSlot11();
    virtual CWaypoint* AsWaypoint();
    virtual void ObjectSlot13();
    virtual void ObjectSlot14();
    virtual void ObjectSlot15();
    virtual void ObjectSlot16();
    virtual void ObjectSlot17();
    virtual void ObjectSlot18();
    virtual void ObjectSlot19();
    virtual void ObjectSlot20();
    virtual void ObjectSlot21();
    virtual void ObjectSlot22();
    virtual void ObjectSlot23();
    virtual void ObjectSlot24();
    virtual void ObjectSlot25();
    virtual void ObjectSlot26();
    virtual void ObjectSlot27();
    virtual void ObjectSlot28();
    virtual void ObjectSlot29();
    virtual void ObjectSlot30();
    virtual void ObjectSlot31();
    virtual void ObjectSlot32();
    virtual void ObjectSlot33();
    virtual void ObjectSlot34();
    virtual void ObjectSlot35();
    virtual void ObjectSlot36();
    virtual int IsVisibleOnMap();
};

class CModule {
public:
    unsigned long FindAreaByName(CExoString* pAreaName);
    unsigned long GetObjectCountByType(unsigned long nAreaId, int nType, int bFlag);
    CGameObject* GetObjectByTypeAndIndex(unsigned long nAreaId, int nType, unsigned long nIndex, int bFlag);
};

class CAppBase {
public:
    int m_aPadLead[40];
    CModule* m_pModule;
    CModule* GetModule() { return m_pModule; }
};

extern CAppBase* g_pApp;

class CGuiWorldMapPanel {
public:
    int m_aPadLead[550];
    CAuroraArray<CMapAreaInfo*> m_aAreas;
    CAuroraArray<CGuiControl> m_aMarkers;
    int m_aPadBeforeStyle[1159];
    int m_nIconStyle;
    SGuiRect m_rDefaultMarker;
    int m_aPadBeforeFlip[615];
    int m_bFlipMapX;
    int m_aPadBeforeSelected[9];
    int m_nSelectedArea;
    int m_aPadBeforeWpCount[4];
    unsigned long m_nWaypointMarkerCount;

    SGuiRect WorldToMapRect(const SGuiRect& rWorld);
    void AddChildControl(CGuiControl* pChild);
    void SetupMapMarkers(CExoString sAreaName);
};

void CGuiWorldMapPanel::SetupMapMarkers(CExoString sAreaName) {
    SGuiRect rPos;
    CAuroraArray<int> aWaypoints;
    unsigned long nAreaId = g_pApp->GetModule()->FindAreaByName(&sAreaName);
    unsigned long nWaypointCount = g_pApp->GetModule()->GetObjectCountByType(nAreaId, 11, 1);
    for (unsigned long i = 0; i < nWaypointCount; i++) {
        CGameObject* pObj = g_pApp->GetModule()->GetObjectByTypeAndIndex(nAreaId, 11, i, 1);
        if (pObj->AsWaypoint() && pObj->AsWaypoint()->m_bHasMapNote && pObj->AsWaypoint()->m_bMapNoteEnabled) {
            aWaypoints.Add(i);
        }
    }

    CAuroraArray<unsigned long> aPlotCreatures;
    unsigned long nCreatureCount = g_pApp->GetModule()->GetObjectCountByType(nAreaId, 2, 1);
    for (unsigned long i = 0; i < nCreatureCount; i++) {
        CGameObject* pObj = g_pApp->GetModule()->GetObjectByTypeAndIndex(nAreaId, 2, i, 1);
        if (pObj->AsCreature() && pObj->AsCreature()->m_bHasPlotMarker && pObj->IsVisibleOnMap()) {
            CCreature* pCreature = pObj->AsCreature();
            if (!pCreature->HasStatusEffect(9) && !pCreature->HasStatusEffect(8)) {
                aPlotCreatures.Add(i);
            }
        }
    }

    m_bFlipMapX = m_aAreas[m_nSelectedArea]->m_bFlipMapX;
    int nCount = aWaypoints.m_nNum + aPlotCreatures.m_nNum;
    m_nWaypointMarkerCount = aWaypoints.m_nNum;
    m_aMarkers.SetSize(nCount);

    for (unsigned long i = 0; i < (unsigned long)aWaypoints.m_nNum; i++) {
        CGameObject* pObj = g_pApp->GetModule()->GetObjectByTypeAndIndex(nAreaId, 11, aWaypoints[i], 1);
        if (pObj->AsWaypoint()->m_bMapNoteEnabled) {
            m_aMarkers[i].InitFromTemplate(m_rDefaultMarker, &m_nIconStyle);
            m_aMarkers[i].SetObjectIndex(aWaypoints[i]);
            rPos = m_rDefaultMarker;
            CWaypoint* pWp = pObj->AsWaypoint();
            rPos.m_nX = (int)pWp->m_fPosX;
            rPos.m_nY = (int)pObj->AsWaypoint()->m_fPosY;
            rPos = WorldToMapRect(rPos);
            m_aMarkers[i].SetRect(rPos);
            CResRef rIcon = pObj->AsWaypoint()->GetMapIconResRef();
            if (rIcon.GetLength() <= 0) {
                rIcon = "ui_mp_reg";
            }
            CGuiImage* pImg = &m_aMarkers[i].m_image;
            pImg->SetTexture(rIcon, 0);
            AddChildControl(&m_aMarkers[i]);
        }
    }

    for (unsigned long i = 0; i < (unsigned long)aPlotCreatures.m_nNum; i++) {
        CGameObject* pObj = g_pApp->GetModule()->GetObjectByTypeAndIndex(nAreaId, 2, aPlotCreatures[i], 1);
        int nMarkerIdx = aWaypoints.m_nNum + i;
        m_aMarkers[nMarkerIdx].InitFromTemplate(m_rDefaultMarker, &m_nIconStyle);
        m_aMarkers[nMarkerIdx].SetObjectIndex(aPlotCreatures[i]);
        rPos = m_rDefaultMarker;
        rPos.m_nX = (int)pObj->AsCreature()->m_fPosX;
        rPos.m_nY = (int)pObj->AsCreature()->m_fPosY;
        rPos = WorldToMapRect(rPos);
        m_aMarkers[nMarkerIdx].SetRect(rPos);
        CResRef rIcon("ui_mp_plot");
        CGuiImage* pImg = &m_aMarkers[nMarkerIdx].m_image;
        pImg->SetTexture(rIcon, 0);
        AddChildControl(&m_aMarkers[nMarkerIdx]);
    }

    unsigned long nMarkerCount = m_aMarkers.m_nNum;
    for (unsigned long i = 0; i < nMarkerCount; i++) {
        m_aMarkers[i].ClearFlag(2);
    }
}
