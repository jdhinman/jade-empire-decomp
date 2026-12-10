// Function: je_crt_0058d620
// Address:  0x0058d620 (318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:42:15.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058d620
/*
 * Notes:
 * CGuiPreviewPanel::ComputeCenteredPreviewRect (0x0058d620, 318 bytes) calculates an aspect-ratio-preserving scaled rectangle for an indexed preview texture, centered inside the global preview viewport box.
 * 
 * Parameters and globals:
 * - this (ecx): CGuiPreviewPanel* containing CExoArrayList<CPreviewTexture*> m_aTextures at +0x898 (length +0x898, elements +0x8A0; each CPreviewTexture has int32_t m_nTexWidth at +0x2DC and int32_t m_nTexHeight at +0x2E0).
 * - nIndex (int32_t): zero-based texture slot index (bounds-checked via exobase.h line 0x72B).
 * - Globals: g_nPreviewOriginX (0x0075b918 = 0x3F), g_nPreviewOriginY (0x0075b91C = 0x81), g_nPreviewBoxWidth (0x0075b920 = 0x200), g_nPreviewBoxHeight (0x0075b924 = 0x100).
 * - Return value: SGuiRect (m_nLeft, m_nTop, m_nWidth, m_nHeight) returned via hidden output pointer (__$ReturnUdt).
 * 
 * Algorithm and side effects:
 * 1. Reads nTexW and nTexH from m_aTextures[nIndex] (two bounds-checked accesses).
 * 2. Computes fScaleX = (float)g_nPreviewBoxWidth / (float)nTexW and fScaleY = (float)g_nPreviewBoxHeight / (float)nTexH, selecting the smaller uniform scale fScale = min(fScaleX, fScaleY).
 * 3. Scales dimensions with truncation: m_nWidth = (int32_t)((float)nTexW * fScale) and m_nHeight = (int32_t)((float)nTexH * fScale).
 * 4. Centers the scaled rect within the box via arithmetic right shift by 1: m_nLeft = (boxW >> 1) - (width >> 1) + originX and m_nTop = (boxH >> 1) - (height >> 1) + originY.
 * 
 * Codegen notes: Inline (float)nTexW casts let MSVC 7.1 keep (float)nTexW on st(1) for fxch st(1) / fmul st, st(1) and emit inline fnstcw / or ah, 0xc / fldcw / fistp / fldcw directly into rc.m_nWidth ([esp+0x1c]) and rc.m_nHeight ([esp+0x20]).
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CPreviewTexture {
    uint8_t m_pad00[0x2DC];
    int32_t m_nTexWidth;
    int32_t m_nTexHeight;
};

extern int32_t g_nPreviewOriginX;
extern int32_t g_nPreviewOriginY;
extern int32_t g_nPreviewBoxWidth;
extern int32_t g_nPreviewBoxHeight;

class CGuiPreviewPanel {
public:
    uint8_t m_pad00[0x898];
    CExoArrayList<CPreviewTexture*> m_aTextures;

    SGuiRect ComputeCenteredPreviewRect(int32_t nIndex);
};

SGuiRect CGuiPreviewPanel::ComputeCenteredPreviewRect(int32_t nIndex) {
    int32_t nTexW = m_aTextures[nIndex]->m_nTexWidth;
    int32_t nTexH = m_aTextures[nIndex]->m_nTexHeight;

    float fScaleX = (float)g_nPreviewBoxWidth / (float)nTexW;
    float fScaleY = (float)g_nPreviewBoxHeight / (float)nTexH;
    float fScale = (fScaleX < fScaleY) ? fScaleX : fScaleY;

    SGuiRect rc;
    rc.m_nWidth = (int32_t)((float)nTexW * fScale);
    rc.m_nLeft = (g_nPreviewBoxWidth >> 1) - (rc.m_nWidth >> 1) + g_nPreviewOriginX;
    rc.m_nHeight = (int32_t)((float)nTexH * fScale);
    rc.m_nTop = (g_nPreviewBoxHeight >> 1) - (rc.m_nHeight >> 1) + g_nPreviewOriginY;
    return rc;
}
