// Function: je_crt_0058e0e0
// Address:  0x0058e0e0 (1523 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:59:38.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058e0e0
/*
 * Notes:
 * Subsystem & Role: CPanelWorldMap::SelectLocation expands or collapses a selected destination region on the Jade Empire world map UI panel, orchestrating preview art, title text, extent/alpha animations, controller focus navigation, and sub-location event handlers.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CPanelWorldMap*): m_TitleAnim (+0x31c), m_TitleText (+0x480), m_PreviewStartExtent (+0x6ac), m_PreviewAnim (+0x6fc), m_PreviewBorder (+0x798; rotation +0x7a0, visibility +0x7f0), m_aLocations (+0x898, CExoArrayList<CWorldMapLocation*>), m_aSubLocs (+0x8a4, CExoArrayList<CWorldMapSubControl>, stride 0x1f0), navigation controls m_ButtonA/B/C (+0xe98, +0x115c, +0x1420), m_DetailAnim (+0x1930), bitfield m_bHidden (+0x22c4 bit 1), m_nLocationState (+0x2480), m_pWorldMap2DA (+0x2494), m_bExpanded (+0x24a0), m_nSelectedLocation (+0x24a4), m_PreviewExpandedExtent (+0x24a8).
 * - bSelect (int): non-zero to expand the location view, zero to collapse back to map overview.
 * - bAnimate (int): selects 0.25f transition duration when non-zero, 0.0f for instant transitions.
 * - nLocationIndex (int): index into m_aLocations (validated against [0, m_nNum)).
 * 
 * Algorithm & Side Effects:
 * Copies the target location's CGUIExtent (+0x04) and sub-location count. When expanding, sets the preview fill texture (+0x2e4), applies 180-degree rotation if m_bFlipPreview (+0x30c) is set, shows the border, sets m_bHidden when the ResRef is invalid, sets title StrRef (+0x2f4), animates preview/title/detail panels, compares worldmapinfo.2da "Tag" against the current area tag (+0x20) to set m_nLocationState (1 if matching, 2 otherwise), refreshes if already selected, fades in unlocked (or all if progress <= 0.95f) sub-locations, configures m_ButtonA flags and cyclic navigation neighbors among m_ButtonA/B/C, and binds 5 event handlers per sub-location. When collapsing, clears m_bHidden and fades/shrinks all panels and sub-locations back to idle.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /G7) auto-inlines CExoArrayList::operator[] at the initial extent load and inside the 0x1f0-stride sub-location loops while calling it out-of-line elsewhere. Inline SetFill(const CResRef&) wrapper orders add eax, 0x2e4 before push 0, SetHidden(int) produces the neg/sbb/add bitfield write, and separate SetFlagGroupA/B inline bitfield setters preserve the two consecutive flag stores to m_ButtonA+0x38.
 */

// CPanelWorldMap::SelectLocation - BioWare Aurora Engine World Map Panel Selection & Animation

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& rOther);
    int CompareNoCase(const CExoString& rOther) const;
};

class CResRef {
public:
    char m_resRef[16];

    int IsValid() const;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGUIExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

extern CGUIExtent g_DefaultExtent;

class CGUIAnimator {
public:
    int m_nDummy;
    void AnimateExtent(const CGUIExtent* pStart, const CGUIExtent* pEnd,
                       float fDuration, float fDelay, int nFlags);
    void AnimateAlpha(float fStartAlpha, float fEndAlpha, float fSpeed,
                      float fDelay, float fHold, int nFlags);
};

class CGUIBorder {
public:
    unsigned char m_nPad00[0x08];
    float m_fRotation;              // +0x08 (at panel + 0x7a0)
    unsigned char m_nPad0c[0x4c];
    int m_bVisible;                 // +0x58 (at panel + 0x7f0)

    void SetFillTexture(const CResRef& refTexture, int nFlags);
    void SetFill(const CResRef& refTexture) { SetFillTexture(refTexture, 0); }
};

class CGUIText {
public:
    void SetStrRef(int nStrRef);
};

class CPanelWorldMap;
typedef void (CPanelWorldMap::*WorldMapCallback)();

class CGUIControlBase {
public:
    unsigned char m_nPad00[0x38];
    unsigned int m_bBit0 : 1;
    unsigned int m_bBit1 : 1;
    unsigned int m_bBit2 : 1;
    unsigned int m_bBit3 : 1;
    unsigned int m_bBit4 : 1;
    unsigned int m_bBit5 : 1;
    unsigned char m_nPad3c[0x18];
    CGUIAnimator m_Anim;            // +0x54 (at panel + 0xeec for m_ButtonA, sub + 0x54)
    unsigned char m_nPad58[0x26c];  // total 0x2c4

    void SetNavNeighbor(int nDir, CGUIControlBase* pTarget);
    void SetFlagGroupA() { m_bBit2 = 0; m_bBit4 = 1; m_bBit5 = 0; }
    void SetFlagGroupB() { m_bBit2 = 0; m_bBit3 = 1; }
    void AddEventHandler(int nEvent, CPanelWorldMap* pTarget, WorldMapCallback pfnCallback);
    CGUIAnimator* GetAnimator() { return &m_Anim; }
};

class CWorldMapSubControl {
public:
    unsigned char m_nPad00[0x54];
    CGUIAnimator m_Anim;            // +0x54
    unsigned char m_nPad58[0x198];  // total 0x1f0 bytes

    void AddEventHandler(int nEvent, CPanelWorldMap* pTarget, WorldMapCallback pfnCallback);
    CGUIAnimator* GetAnimator() { return &m_Anim; }
};

class CWorldMapLocation {
public:
    unsigned char m_nPad00[0x04];
    CGUIExtent m_Extent;            // +0x04..+0x13
    unsigned char m_nPad14[0x2b0];
    CGUIExtent m_CollapsedExtent;   // +0x2c4..+0x2d3
    unsigned char m_nPad2d4[0x10];
    CResRef m_refPreviewImage;      // +0x2e4..+0x2f3
    int m_nNameStrRef;              // +0x2f4
    unsigned char m_nPad2f8[0x14];
    int m_bFlipPreview;             // +0x30c
    float m_fProgress;              // +0x310

    int IsCompleted() const { return (m_fProgress > 0.95f) ? 1 : 0; }
};

class C2DA {
public:
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
};

class CGameArea {
public:
    unsigned char m_nPad00[0x20];
    CExoString m_sTag;
};

class CObjectManager {
public:
    CGameArea* GetCurrentArea();
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CObjectManager* m_pObjectManager;
};

extern CAppManager* g_pAppManager;

class CPanelWorldMap {
public:
    unsigned char m_nPad00[0x31c];
    CGUIAnimator m_TitleAnim;                       // +0x31c
    unsigned char m_nPad320[0x160];
    CGUIText m_TitleText;                           // +0x480
    unsigned char m_nPad481[0x22b];
    CGUIExtent m_PreviewStartExtent;                // +0x6ac
    unsigned char m_nPad6bc[0x40];
    CGUIAnimator m_PreviewAnim;                     // +0x6fc
    unsigned char m_nPad700[0x98];
    CGUIBorder m_PreviewBorder;                     // +0x798 (+0x7a0 rot, +0x7f0 vis)
    unsigned char m_nPad7f4[0xa4];
    CExoArrayList<CWorldMapLocation*> m_aLocations; // +0x898
    CExoArrayList<CWorldMapSubControl> m_aSubLocs;  // +0x8a4
    unsigned char m_nPad8b0[0x5e8];
    CGUIControlBase m_ButtonA;                      // +0xe98 (+0xed0 flags, +0xeec anim)
    CGUIControlBase m_ButtonB;                      // +0x115c
    CGUIControlBase m_ButtonC;                      // +0x1420
    unsigned char m_nPad16e4[0x24c];
    CGUIAnimator m_DetailAnim;                      // +0x1930
    unsigned char m_nPad1934[0x990];
    unsigned int m_bBit0 : 1;                       // +0x22c4 bit 0
    unsigned int m_bHidden : 1;                     // +0x22c4 bit 1
    unsigned char m_nPad22c8[0x1b8];
    int m_nLocationState;                           // +0x2480
    unsigned char m_nPad2484[0x10];
    C2DA* m_pWorldMap2DA;                           // +0x2494
    unsigned char m_nPad2498[0x08];
    int m_bExpanded;                                // +0x24a0
    int m_nSelectedLocation;                        // +0x24a4
    CGUIExtent m_PreviewExpandedExtent;             // +0x24a8

    void RefreshSelectedLocation();
    int IsSubLocationUnlocked(int nIndex);
    void OnSubEventA();
    void OnSubEventB();
    void OnSubEventC();
    void OnSubEventD();

    void SelectLocation(int bSelect, int bAnimate, int nLocationIndex);
    void SetHidden(int bHidden) { m_bHidden = bHidden; }
};

void CPanelWorldMap::SelectLocation(int bSelect, int bAnimate, int nLocationIndex) {
    if (nLocationIndex < 0 || nLocationIndex >= m_aLocations.m_nNum)
        return;

    float fDuration = 0.25f;
    if (!bAnimate)
        fDuration = 0.0f;

    CGUIExtent extent = m_aLocations[nLocationIndex]->m_Extent;
    int nNumSubLocs = m_aSubLocs.m_nNum;

    if (bSelect) {
        m_PreviewBorder.SetFill(m_aLocations[nLocationIndex]->m_refPreviewImage);
        if (m_aLocations[nLocationIndex]->m_bFlipPreview) {
            m_PreviewBorder.m_fRotation = 180.0f;
        }
        m_PreviewBorder.m_bVisible = 1;
        SetHidden(m_aLocations[nLocationIndex]->m_refPreviewImage.IsValid() ? 0 : 1);
        m_TitleText.SetStrRef(m_aLocations[nLocationIndex]->m_nNameStrRef);

        m_PreviewAnim.AnimateExtent(&m_PreviewStartExtent, &extent, 0.0f, 0.0f, 1);
        m_PreviewAnim.AnimateExtent(&extent, &m_PreviewExpandedExtent, fDuration, 0.0f, 1);
        m_PreviewAnim.AnimateAlpha(0.0f, 1.0f, 0.1f, fDuration, 0.0f, 1);
        m_TitleAnim.AnimateAlpha(0.0f, 1.0f, 0.1f, fDuration, 0.0f, 1);

        CExoString sAreaTag;
        CExoString sMapTag;
        sAreaTag = g_pAppManager->m_pObjectManager->GetCurrentArea()->m_sTag;
        m_pWorldMap2DA->GetCExoStringEntry(nLocationIndex + 1, "Tag", &sMapTag);
        m_nLocationState = sMapTag.CompareNoCase(sAreaTag) ? 1 : 2;

        if (m_nSelectedLocation == nLocationIndex) {
            RefreshSelectedLocation();
        }

        m_bExpanded = 1;
        m_DetailAnim.AnimateAlpha(0.0f, 1.0f, 1.0f, 0.0f, fDuration, 0);

        int bShowAll = !m_aLocations[m_nSelectedLocation]->IsCompleted();
        if (!m_bHidden) {
            for (int i = 0; i < nNumSubLocs; i++) {
                if (bShowAll || IsSubLocationUnlocked(i)) {
                    m_aSubLocs[i].GetAnimator()->AnimateAlpha(0.0f, 1.0f, 1.0f, 0.0f, fDuration, 0);
                }
            }
        }

        m_ButtonA.m_Anim.AnimateAlpha(0.3f, 1.0f, 0.05f, fDuration, 0.0f, 0);
        m_ButtonA.SetFlagGroupA();
        m_ButtonA.SetFlagGroupB();

        m_ButtonB.SetNavNeighbor(1, &m_ButtonC);
        m_ButtonB.SetNavNeighbor(3, &m_ButtonA);
        m_ButtonC.SetNavNeighbor(1, &m_ButtonA);
        m_ButtonC.SetNavNeighbor(3, &m_ButtonB);
        m_ButtonA.SetNavNeighbor(1, &m_ButtonB);
        m_ButtonA.SetNavNeighbor(3, &m_ButtonC);

        for (int i = 0; i < m_aSubLocs.m_nNum; i++) {
            m_aSubLocs[i].AddEventHandler(0x19, this, &CPanelWorldMap::OnSubEventA);
            m_aSubLocs[i].AddEventHandler(0x0d, this, &CPanelWorldMap::OnSubEventA);
            m_aSubLocs[i].AddEventHandler(0x12, this, &CPanelWorldMap::OnSubEventB);
            m_aSubLocs[i].AddEventHandler(0x16, this, &CPanelWorldMap::OnSubEventC);
            m_aSubLocs[i].AddEventHandler(0x1d, this, &CPanelWorldMap::OnSubEventD);
        }
    } else {
        m_bHidden = 0;
        m_PreviewAnim.AnimateExtent(&g_DefaultExtent, &m_aLocations[nLocationIndex]->m_CollapsedExtent, fDuration, 0.0f, 1);
        m_PreviewAnim.AnimateAlpha(1.0f, 0.0f, 0.1f, fDuration, 0.0f, 1);
        m_TitleAnim.AnimateAlpha(1.0f, 0.0f, 0.05f, fDuration, 0.0f, 1);
        m_DetailAnim.AnimateAlpha(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0);
        for (int i = 0; i < nNumSubLocs; i++) {
            m_aSubLocs[i].GetAnimator()->AnimateAlpha(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0);
        }
    }
}
