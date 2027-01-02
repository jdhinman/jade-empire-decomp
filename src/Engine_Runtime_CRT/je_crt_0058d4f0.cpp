// Function: je_crt_0058d4f0
// Address:  0x0058d4f0 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:32:35.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058d4f0
/*
 * Notes:
 * Converts a rect in map space into the preview widget's space, __thiscall with a hidden result pointer and a rect pointer (ret 8). The current page index at +0x2484 selects an entry from the page list at +0x898, with the usual inlined bounds check that only reports and then reads anyway. The page's rect at +0x2d4 supplies origin and size. Each axis is normalised as (value - origin) / size; if the dword at +0x247c is nonzero both are replaced by 1 - value. X becomes trunc(fx * preview width) + preview x. Y is flipped: preview height - trunc(fy * preview height) + preview y. The preview rect is at +0x24a8 (x, y, w, h). Width and height are copied unchanged from the input, and the result is centred by subtracting half of each, using an arithmetic shift. There is no guard against a page rect with zero width or height. Class and member names are inferred.
 */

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
};

class CGuiMapPage {
public:
    unsigned char m_pad000[0x2d4];
    CRect m_rcMap;
};

class CGuiMapPanel {
public:
    unsigned char m_pad0000[0x898];
    CExoArrayList<CGuiMapPage*> m_aPages;
    unsigned char m_pad08a4[0x1bd8];
    int m_bFlipped;
    int m_nField2480;
    int m_nCurrentPage;
    unsigned char m_pad2488[0x20];
    CRect m_rcPreview;

    CRect MapExtentToPreview(const CRect& rcExtent);
};

CRect CGuiMapPanel::MapExtentToPreview(const CRect& rcExtent) {
    CRect rcMap = m_aPages[m_nCurrentPage]->m_rcMap;
    CRect rcResult;
    const CRect& rcPreview = m_rcPreview;
    float fX = (rcExtent.x - rcMap.x) / (float)rcMap.w;
    if (m_bFlipped) {
        fX = 1.0f - fX;
    }
    rcResult.x = (int)(fX * (float)m_rcPreview.w) + m_rcPreview.x;
    float fY = (rcExtent.y - rcMap.y) / (float)rcMap.h;
    if (m_bFlipped) {
        fY = 1.0f - fY;
    }
    rcResult.y = m_rcPreview.h - (int)(fY * (float)rcPreview.h) + m_rcPreview.y;
    rcResult.w = rcExtent.w;
    rcResult.h = rcExtent.h;
    rcResult.x -= rcResult.w >> 1;
    rcResult.y -= rcResult.h >> 1;
    return rcResult;
}
