// Function: je_crt_005219f0
// Address:  0x005219f0 (471 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:19:53.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005219f0
/*
 * Notes:
 * Renders a scrolling GUI list, __thiscall with the frame delta as the one stack argument (ret 4). It calls virtual slot +0x30, then counts the timer at +0x534 down to zero. If flag 0x10 in the dword at +0x514 is set, the embedded control at +0x238 is rendered through slot +0x2c, and with flag 0x400 also set a global float is first copied to +0x4c8. The object at +0xb0 is rendered through slot +0xc. The clip rect at +0x4e0 is passed to 0x005da590, and items are drawn only if it returns nonzero. If the byte at +0x518 plus the value at +0x50c exceeds the clip height, the list at +0x4f0 is not empty and flag 0x80 is clear, only item 0 is drawn. Otherwise each item is drawn when h + y > 0 and y is less than the clip height; with flag 0x200 set, items whose y is negative are skipped. The item count is read once near the start. Three of the list reads have an inlined bounds check that reports line 0x72b, and the last one is an out-of-line call (0x0040a8e0). Names are inferred.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CRect {
    int x;
    int y;
    int w;
    int h;
};

class CExoDebug {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    T& GetAt(int nIndex);
};

class CGuiListItem {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void Render(float fDeltaTime);

    CRect m_Rect;

    CRect* GetRect() { return &m_Rect; }
};

class CGuiBorder {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Render(float fDeltaTime);
};

extern "C" int BeginClipRect(int x, int y, int w, int h, Vector* pMin, int nFlags, float fAlpha);
extern "C" void EndClipRect();

extern float g_fScrollAlpha;

class CGuiListBox {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void UpdateBase(float fDeltaTime);

    unsigned char m_pad004[0xac];
    CGuiBorder m_Border;
    unsigned char m_pad0b4[0x184];
    CGuiListItem m_ScrollBar;
    unsigned char m_pad24c[0x27c];
    float m_fScrollAlpha;
    unsigned char m_pad4cc[0x14];
    CRect m_rcClip;
    CExoArrayList<CGuiListItem*> m_aItems;
    unsigned char m_pad4fc[0x10];
    int m_nContentHeight;
    unsigned char m_pad510[4];
    unsigned int m_dwListFlags;
    unsigned char m_nPadding;
    unsigned char m_pad519[0xf];
    Vector m_vClip;
    float m_fScrollTimer;

    void Render(float fDeltaTime);
};

void CGuiListBox::Render(float fDeltaTime) {
    UpdateBase(fDeltaTime);
    int nCount = m_aItems.m_nNum;
    if (m_fScrollTimer > 0.0f) {
        m_fScrollTimer -= fDeltaTime;
        if (m_fScrollTimer < 0.0f) {
            m_fScrollTimer = 0.0f;
        }
    }
    if (m_dwListFlags & 0x10) {
        if (m_dwListFlags & 0x400) {
            m_fScrollAlpha = g_fScrollAlpha;
        }
        m_ScrollBar.Render(fDeltaTime);
    }
    m_Border.Render(fDeltaTime);
    if (BeginClipRect(m_rcClip.x, m_rcClip.y, m_rcClip.w, m_rcClip.h, &m_vClip, 0, 1.0f)) {
        if (m_nPadding + m_nContentHeight > m_rcClip.h && m_aItems.m_nNum > 0 && !(m_dwListFlags & 0x80)) {
            m_aItems[0]->Render(fDeltaTime);
        } else {
            for (int i = 0; i < nCount; i++) {
                int nTop = m_aItems[i]->m_Rect.y;
                CRect* pRect = m_aItems[i]->GetRect();
                if (pRect->h + pRect->y > 0 && nTop < m_rcClip.h) {
                    if (!(m_dwListFlags & 0x200)) {
                        m_aItems.GetAt(i)->Render(fDeltaTime);
                    } else if (nTop >= 0) {
                        m_aItems.GetAt(i)->Render(fDeltaTime);
                    }
                }
            }
        }
        EndClipRect();
    }
}
