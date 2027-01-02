// Function: je_crt_00521c30
// Address:  0x00521c30 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:53:29.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521c30
/*
 * Notes:
 * Per-frame render of an auto-scrolling GUI control, __thiscall with the frame delta as the one stack argument (ret 4). It first calls the control's virtual slot +0x30 with the delta. While the float at +0x208 is positive it only counts that delay down. Otherwise it tests whether scrolling should continue: if the rect height (+0x10) exceeds the clip height (+0x1fc), a direction <= 0 continues while height + y >= clip height and a positive direction continues while y < 0; if it fits, it continues while y >= 0. Continuing adds speed (+0x20c, unsigned) * scale (+0x200) * delta to the accumulator at +0x204. Once that passes 1.0 the whole part, times the direction at +0x210, is added to y and the rect is passed to virtual slot +4. When scrolling stops, the direction is cleared and the callback at +0x218 on the object at +0x21c is called with (this, 1) if both are set. Finally the rectangle at +0x1f0..+0x1fc is passed to 0x005da590 and, if that returns nonzero, the two child controls at +0x98 and +0x15c are rendered through slot +0xc. Names are inferred.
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

class CGuiSubControl {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void Render(float fDeltaTime);
    unsigned char m_pad04[0x90];
};

class CGuiScrollText;

class CScrollListener {
public:
    void OnScrollComplete(CGuiScrollText* pControl, int nFlags);
};

typedef void (CScrollListener::*ScrollCallbackFn)(CGuiScrollText*, int);

extern "C" int BeginClipRect(int x, int y, int w, int h, Vector* pMin, int nFlags, float fAlpha);
extern "C" void EndClipRect();

class CGuiScrollText {
public:
    virtual void VFunc00();
    virtual void SetRect(CRect* pRect);
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void UpdateBase(float fDeltaTime);

    CRect m_Rect;
    unsigned char m_pad14[0x84];
    CGuiSubControl m_SubA;
    unsigned char m_pad12c[0x30];
    CGuiSubControl m_SubB;
    int m_nClipX;
    int m_nClipY;
    int m_nClipW;
    int m_nClipH;
    float m_fSpeedScale;
    float m_fAccum;
    float m_fDelayTimer;
    unsigned int m_nScrollSpeed;
    int m_nScrollDir;
    unsigned char m_pad214[0x04];
    ScrollCallbackFn m_pfnOnScrollDone;
    CScrollListener* m_pCallbackObj;

    int CanScroll() {
        int& nY = m_Rect.y;
        int& nHeight = m_Rect.h;
        if (m_Rect.h > m_nClipH) {
            if (m_nScrollDir <= 0) {
                return nHeight + nY >= m_nClipH;
            }
            return nY < 0;
        }
        return nY >= 0;
    }

    void Render(float fDeltaTime);
};

void CGuiScrollText::Render(float fDeltaTime) {
    UpdateBase(fDeltaTime);
    if (m_fDelayTimer <= 0.0f) {
        if (CanScroll()) {
            m_fAccum += (float)m_nScrollSpeed * m_fSpeedScale * fDeltaTime;
            if (m_fAccum > 1.0f) {
                m_Rect.y += (int)m_fAccum * m_nScrollDir;
                SetRect(&m_Rect);
                m_fAccum -= (float)(int)m_fAccum;
            }
        } else if (m_nScrollDir != 0) {
            m_nScrollDir = 0;
            if (m_pCallbackObj && m_pfnOnScrollDone) {
                (m_pCallbackObj->*m_pfnOnScrollDone)(this, 1);
            }
        }
    } else {
        m_fDelayTimer -= fDeltaTime;
    }

    Vector vClipMin;
    vClipMin.x = -1.0f;
    vClipMin.y = -1.0f;
    vClipMin.z = -1.0f;
    if (BeginClipRect(m_nClipX, m_nClipY, m_nClipW, m_nClipH, &vClipMin, 0, 1.0f)) {
        m_SubA.Render(fDeltaTime);
        m_SubB.Render(fDeltaTime);
        EndClipRect();
    }
}
