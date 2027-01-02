// Function: je_crt_0051c9c0
// Address:  0x0051c9c0 (259 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:10:45.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c9c0
/*
 * Notes:
 * Renders a GUI panel, __thiscall with the frame delta as the one stack argument (ret 4). Nothing is drawn unless bit 0x20 of the flags byte at +0x48 is set, the rect at +4 (x, y, w, h) overlaps the screen, and the alpha at +0x50 is greater than zero. The overlap test needs w + x >= 0, h + y >= 0, x below the short at +0x10 of the manager at +0x28, and y below the short at +0x12. It then opens a clip region with 0x005da590 and continues only if that returns nonzero. Inside the region it calls virtual slot +0x4c, renders the object at +0x60 through its slot +0xc, and walks the control list at +0x30. Null controls are skipped; controls with bit 1 set in the dword at +0x38 use slot +0x2c and the others slot +0x30. Slot +0x50 and 0x005da890 finish the pass. The control count is read once, before the clip call. List access is an out-of-line call (0x0040a8e0) each time. Names are inferred.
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

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex);
};

class CGuiControl {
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
    virtual void RenderInactive(float fDeltaTime);

    unsigned char m_pad04[0x34];
    unsigned int m_bFlag0 : 1;
    unsigned int m_bActive : 1;
};

class CGuiBackground {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Render(float fDeltaTime);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x10];
    short m_nScreenWidth;
    short m_nScreenHeight;
};

extern "C" int BeginClipRect(int x, int y, int w, int h, Vector* pMin, int nFlags, float fAlpha);
extern "C" void EndClipRect();

class CGuiPanel {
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
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void OnPreRender(float fDeltaTime);
    virtual void OnPostRender(float fDeltaTime);

    CRect m_Rect;
    unsigned char m_pad14[0x14];
    CGuiManager* m_pManager;
    unsigned char m_pad2c[4];
    CExoArrayList<CGuiControl*> m_aControls;
    unsigned char m_pad3c[0xc];
    unsigned char m_nFlags;
    unsigned char m_pad49[7];
    float m_fAlpha;
    Vector m_vClip;
    CGuiBackground* m_pBackground;

    int IsOnScreen() {
        CRect& rect = m_Rect;
        return m_Rect.w + m_Rect.x >= 0 && m_Rect.h + m_Rect.y >= 0 &&
               rect.x < m_pManager->m_nScreenWidth && rect.y < m_pManager->m_nScreenHeight;
    }

    void Render(float fDeltaTime);
};

void CGuiPanel::Render(float fDeltaTime) {
    if ((m_nFlags & 0x20) && IsOnScreen() && m_fAlpha > 0.0f) {
        int nCount = m_aControls.m_nNum;
        CRect rc = m_Rect;
        if (BeginClipRect(rc.x, rc.y, rc.w, rc.h, &m_vClip, 0, m_fAlpha)) {
            OnPreRender(fDeltaTime);
            m_pBackground->Render(fDeltaTime);
            for (int i = 0; i < nCount; i++) {
                if (m_aControls[i]) {
                    CGuiControl* pControl = m_aControls[i];
                    if (pControl->m_bActive) {
                        m_aControls[i]->Render(fDeltaTime);
                    } else {
                        m_aControls[i]->RenderInactive(fDeltaTime);
                    }
                }
            }
            OnPostRender(fDeltaTime);
            EndClipRect();
        }
    }
}
