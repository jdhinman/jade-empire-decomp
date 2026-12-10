// Function: je_crt_0051b360
// Address:  0x0051b360 (376 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:51:21.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b360
/*
 * Notes:
 * CGuiOverlapContainer::ResolveVerticalOverlaps scans pairs of child GUI controls in m_aControls (offset 0xc) and shifts lower controls upward whenever an earlier visible control's top edge falls inside a later control's vertical span. Parameters: implicit this pointer in ecx (CGuiOverlapContainer*). The method caches nCount = m_aControls.m_nNum and exits immediately if nCount <= 1 or the m_bResolveOverlap flag at offset 0x8 is zero. Otherwise, for every index i in [0, nCount), it checks m_aControls[i]->IsVisible() (virtual slot 0x4); when visible, it copies its 16-byte SGuiExtent via virtual slot 0x10 (GetExtent) and iterates j from i + 1 to nCount - 1. For each subsequent control j, it copies cOtherExtent = *m_aControls[j]->GetExtent() and tests whether cCurExtent.m_nTop lies in [cOtherExtent.m_nTop, cOtherExtent.m_nTop + cOtherExtent.m_nHeight). When overlapping, it repositions cOtherExtent.m_nTop to cCurExtent.m_nTop - cOtherExtent.m_nHeight - 1 and commits the updated rectangle via virtual slot 0x14 (SetExtent). All array accesses use the bounds-checked CExoArrayList::operator[] from exobase.h line 0x72b.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    SGuiExtent() { m_nHeight = 0; m_nWidth = 0; m_nTop = 0; m_nLeft = 0; }
};

struct CGuiControl {
    virtual void VFunc00() = 0;
    virtual int IsVisible() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual SGuiExtent* GetExtent() = 0;
    virtual void SetExtent(SGuiExtent* pExtent) = 0;
};

struct CExoArrayListGuiControl {
    int m_nNum;
    int m_nArraySize;
    CGuiControl** m_pElement;

    __forceinline CGuiControl* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CGuiOverlapContainer {
    unsigned int m_pad00[2];
    int m_bResolveOverlap;
    CExoArrayListGuiControl m_aControls;

    void ResolveVerticalOverlaps();
};

void CGuiOverlapContainer::ResolveVerticalOverlaps() {
    SGuiExtent cOtherExtent;
    int nCount = m_aControls.m_nNum;
    if (nCount <= 1 || m_bResolveOverlap == 0) {
        return;
    }
    for (int i = 0; i < nCount; ++i) {
        if (m_aControls[i]->IsVisible() != 0) {
            SGuiExtent cCurExtent = *m_aControls[i]->GetExtent();
            for (int j = i + 1; j < nCount; ++j) {
                cOtherExtent = *m_aControls[j]->GetExtent();
                if (cCurExtent.m_nTop >= cOtherExtent.m_nTop &&
                    cCurExtent.m_nTop < cOtherExtent.m_nTop + cOtherExtent.m_nHeight) {
                    cOtherExtent.m_nTop = cCurExtent.m_nTop - cOtherExtent.m_nHeight - 1;
                    m_aControls[j]->SetExtent(&cOtherExtent);
                }
            }
        }
    }
}
