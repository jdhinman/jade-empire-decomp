// Function: je_render_005dd300
// Address:  0x005dd300 (916 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:52:30.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd300
/*
 * Notes:
 * CAuroraTextMesh::ComputeMinWidthForLines(int nMaxLines) computes the minimum pixel width needed to word-wrap the text mesh's wide string into at most nMaxLines lines, preserving the mesh's existing wrap state.
 * 
 * Subsystem and struct layout:
 * - Belongs to the Aurora D3D9 font/text renderer (CAuroraTextMesh).
 * - Key fields: m_fTextScale (+0x14), m_pWideText (+0x18, null-terminated UTF-16 buffer), m_nFontId (+0x1c), CIntArray m_aLineWidths (+0x30), CIntArray m_aLineBreaks (+0x3c, line count at +0x40), and virtual WrapText(int nMaxWidth) at vtable +0x50.
 * - Queries g_pFontManager for CFontInfo (primary scale +0x04, secondary scale +0x08, GetGlyphPage, UsesSecondaryScale) and CGlyphCache (FindGlyph returning SGlyphMetrics with signed ABC widths at +0x0a/+0x0b/+0x0c).
 * 
 * Algorithm and edge cases:
 * 1. Calls PrepareText(); returns 0 immediately if text preparation fails.
 * 2. Accumulates total unwrapped advance width across all non-newline ('\n' = 0x0a) characters with valid glyph metrics: (m_cBearingC + m_cWidthB + m_cBearingA) * m_fTextScale * fFontScale.
 * 3. Computes initial candidate width nWidth = max(30, ceil((ceil(fTotalWidth) + 1.0f) / nMaxLines)).
 * 4. Snapshots m_aLineWidths and m_aLineBreaks into local CIntArray copies and invokes WrapText(nWidth).
 * 5. If wrapped line count exceeds nMaxLines, advances a pointer past the first (m_aLineBreaks.m_nNum - 1) lines using signed break deltas (positive entries store cumulative indices; negative entries store negated line lengths), sums the trailing overflow width, and rounds up via ceil(). If nOverflow < 5, adds nOverflow directly; otherwise binary-searches [nLow = nWidth, nHigh = nWidth + nOverflow + 5] with nMid = (nLow + nHigh + 1) / 2 until lines <= nMaxLines and (nMid - nLow - 1) <= 5.
 * 6. Restores m_aLineWidths and m_aLineBreaks from the saved copies and returns nWidth.
 * 
 * Codegen notes:
 * - Defining CIntArray's copy constructor and Reserve() as __declspec(noinline) in the same TU enables MSVC 7.1 intra-TU escape analysis, allowing aSavedWidths.m_pData and aSavedBreaks.m_pData to stay live in edi/ecx across both copy loops and into free().
 * - Evaluating fAvg before ceil() and using m_aLineBreaks.m_nNum - 1 directly in the for-loop header aligns exact stack-slot packing, add esp scheduling, and ecx allocation.
 */

#include <math.h>
#include <stdlib.h>

struct SGlyphKey {
    unsigned short m_wChar;
    unsigned char m_nPage;
    unsigned char m_nPad;
};

struct SGlyphMetrics {
    unsigned char m_nHeaderPad[10];
    signed char m_cBearingA; // +0x0a
    signed char m_cWidthB;   // +0x0b
    signed char m_cBearingC; // +0x0c
};

class CFontInfo {
public:
    int m_nHeaderPad;
    float m_fScalePrimary;   // +0x04
    float m_fScaleSecondary; // +0x08

    unsigned char GetGlyphPage(unsigned short wChar);
    int UsesSecondaryScale(SGlyphKey key);
};

class CGlyphCache {
public:
    SGlyphMetrics* FindGlyph(const SGlyphKey& key);
};

class CFontManager {
public:
    CFontInfo* GetFontInfo(int nFontId);
    CGlyphCache* GetGlyphCache(int nFontId);
};

extern CFontManager* g_pFontManager;

class CIntArray {
public:
    int* m_pData;      // +0x00
    int m_nNum;        // +0x04
    int m_nAllocated;  // +0x08

        __declspec(noinline) CIntArray(const CIntArray& other) {
        int nCount = other.m_nNum;
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
        Reserve(nCount);
        m_nNum = nCount;
        for (int i = 0; i < nCount; ++i) {
            m_pData[i] = other.m_pData[i];
        }
    }
    ~CIntArray() {
        if (m_pData) {
            free(m_pData);
        }
    }
        __declspec(noinline) void Reserve(int nSize) {
        int nOldNum = m_nNum;
        int* pOld = m_pData;
        if (nSize < nOldNum) {
            nOldNum = nSize;
        }
        if (nSize != 0) {
            m_pData = new int[nSize];
            if (m_pData) {
                m_nAllocated = nSize;
            } else {
                m_pData = pOld;
                return;
            }
        } else {
            m_nAllocated = 0;
            m_pData = 0;
        }
        for (int i = 0; i < nOldNum; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }
    CIntArray& operator=(const CIntArray& other) {
        int nCount = other.m_nNum;
        m_nNum = 0;
        Reserve(nCount);
        m_nNum = nCount;
        for (int i = 0; i < nCount; ++i) {
            m_pData[i] = other.m_pData[i];
        }
        return *this;
    }
};

class CAuroraTextMesh {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void WrapText(int nMaxWidth); // +0x50

    int m_nMeshPad[4];
    float m_fTextScale;          // +0x14
    unsigned short* m_pWideText; // +0x18
    int m_nFontId;               // +0x1c
    int m_nLayoutPad[4];
    CIntArray m_aLineWidths;     // +0x30..+0x3b
    CIntArray m_aLineBreaks;     // +0x3c..+0x47 (m_nNum at +0x40!)

    bool PrepareText();
    int ComputeMinWidthForLines(int nMaxLines);
};

int CAuroraTextMesh::ComputeMinWidthForLines(int nMaxLines) {
    CFontInfo* pFontInfo = g_pFontManager->GetFontInfo(m_nFontId);
    CGlyphCache* pGlyphCache = g_pFontManager->GetGlyphCache(m_nFontId);

    if (!PrepareText()) {
        return 0;
    }

    SGlyphKey key;
    float fTotalWidth = 0.0f;
    unsigned short* pCh = m_pWideText;
    while (*pCh != 0) {
        key.m_nPage = pFontInfo->GetGlyphPage(*pCh);
        key.m_wChar = *pCh;
        float fFontScale;
        if (pFontInfo->UsesSecondaryScale(key) == 0) {
            fFontScale = pFontInfo->m_fScalePrimary;
        } else {
            fFontScale = pFontInfo->m_fScaleSecondary;
        }
        SGlyphMetrics* pGlyph = pGlyphCache->FindGlyph(key);
        if (*pCh != 0xa && pGlyph) {
            int nAdvance = (int)pGlyph->m_cBearingC + (int)pGlyph->m_cWidthB + (int)pGlyph->m_cBearingA;
            fTotalWidth += (float)nAdvance * m_fTextScale * fFontScale;
        }
        ++pCh;
    }

    int nTotalCeil = (int)ceil((double)fTotalWidth);
    float fAvg = ((float)nTotalCeil + 1.0f) / (float)nMaxLines;
    int nWidth = (int)ceil((double)fAvg);
    if (nWidth < 30) {
        nWidth = 30;
    }

    CIntArray aSavedWidths(m_aLineWidths);
    CIntArray aSavedBreaks(m_aLineBreaks);

    WrapText(nWidth);
    if (m_aLineBreaks.m_nNum > nMaxLines) {
        unsigned short* pTail = m_pWideText;
        for (int i = 0; i < m_aLineBreaks.m_nNum - 1; ++i) {
            if (m_aLineBreaks.m_pData[i] > 0) {
                if (i == 0) {
                    pTail += m_aLineBreaks.m_pData[0];
                } else {
                    pTail += m_aLineBreaks.m_pData[i] - m_aLineBreaks.m_pData[i - 1];
                }
            } else {
                pTail += -m_aLineBreaks.m_pData[i];
            }
        }

        float fOverflow = 0.0f;
        while (*pTail != 0) {
                key.m_nPage = pFontInfo->GetGlyphPage(*pTail);
            key.m_wChar = *pTail;
            float fFontScale;
        if (pFontInfo->UsesSecondaryScale(key) == 0) {
            fFontScale = pFontInfo->m_fScalePrimary;
        } else {
            fFontScale = pFontInfo->m_fScaleSecondary;
        }
            SGlyphMetrics* pGlyph = pGlyphCache->FindGlyph(key);
            int nAdvance = (int)pGlyph->m_cBearingC + (int)pGlyph->m_cWidthB + (int)pGlyph->m_cBearingA;
            fOverflow += (float)nAdvance * m_fTextScale * fFontScale;
            ++pTail;
        }

        int nOverflow = (int)ceil((double)fOverflow);
        if (nOverflow < 5) {
            nWidth += nOverflow;
        } else {
            int nLow = nWidth;
            int nHigh = nWidth + nOverflow + 5;
            for (;;) {
                int nMid = (nLow + nHigh + 1) / 2;
                WrapText(nMid);
                if (m_aLineBreaks.m_nNum > nMaxLines) {
                    nLow = nMid;
                } else if (nMid - nLow - 1 > 5) {
                    nHigh = nMid;
                } else {
                    nWidth = nMid;
                    break;
                }
            }
        }
    }

    m_aLineWidths = aSavedWidths;
    m_aLineBreaks = aSavedBreaks;
    return nWidth;
}
