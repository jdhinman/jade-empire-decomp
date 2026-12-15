// Function: je_render_00640770
// Address:  0x00640770 (1491 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:40:05.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00640770
/*
 * Notes:
 * RenderFontString (Aurora_Renderer_D3D9.cpp / FCString.cpp, VA 0x00640770) renders a localized UTF-16 string in D3D9 using a lazily created dynamic vertex buffer (0x7000 bytes = 1024 vertices of 28-byte FVF 0x144: XYZRHW | DIFFUSE | TEX1).
 * 
 * Parameters & Layout:
 * - __cdecl (IDirect3DDevice9* pDevice, CAurFontCache* pFontCache, CFontStyle* pStyle, const unsigned short* pText, unsigned int dwColor, float fX, float fY, float fScaleX, float fScaleY).
 * - CAurFontCache: +0x00 `m_nTexWidth`, +0x04 `m_nTexHeight`, +0x10 `m_pTexture`, +0x18 `m_nGlyphHeight`.
 * - CFontStyle: +0x03 `m_nCjkYOffset`, +0x04 `m_fLatinScale`, +0x08 `m_fCjkScale`.
 * - SGlyphEntry: +0x00 `m_nPage` (0=ready, 0xff=pending), +0x06 `m_wTexY`, +0x08 `m_wTexX`, +0x0a `m_cOffsetX`, +0x0b `m_cWidth`, +0x0c `m_cAdvanceExtra`.
 * 
 * Algorithm & Side Effects:
 * - Pass 1 scans `pText` (`while (pScan != 0 && *pScan != 0)`), querying `FindGlyph` (0x643e00) and queuing missing glyphs via `AddGlyph` (0x646e60). Aborts if any glyph is missing/unbaked, no visible non-newline chars exist, `pDevice == NULL`, or `g_bRenderEnabled == 0`.
 * - Ensures index buffer for 256 quads (0x5c8180), creates `g_pFontVB` (0x7ee64c) if needed, locks with D3DLOCK_DISCARD (0x2000), offsets origin by (-0.5f, -0.5f) for D3D9 texel alignment, and emits up to 256 screen-space quads (1024 verts) using `SVector4` temporaries and global scales `g_fGlobalScaleX`/`Y` (0x75b3b8/bc).
 * - Unlocks VB, binds stream 0 (stride 28), calls `DrawIndexedPrimitive` (TRIANGLELIST, `nNumVerts >> 1` prims), invokes `DebugBreak` on D3D error (line 0x77c), and restores render states (0x640670).
 */

struct SVector4 {
    float x, y, z, w;
    SVector4(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
};

struct SFontVertex {
    SVector4 pos;
    unsigned int color;
    float u;
    float v;
};

struct SGlyphKey {
    unsigned short m_wChar;
    unsigned char m_nFontIndex;
};

struct SGlyphEntry {
    unsigned char m_nPage;
    unsigned char m_pad01[5];
    unsigned short m_wTexY;
    unsigned short m_wTexX;
    signed char m_cOffsetX;
    signed char m_cWidth;
    signed char m_cAdvanceExtra;
};

class IDirect3DTexture9;

class IDirect3DVertexBuffer9 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned int Flags);
    virtual long __stdcall Unlock();
};

class IDirect3DDevice9 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual long __stdcall CreateVertexBuffer(unsigned int Length, unsigned int Usage, unsigned int FVF, int Pool, IDirect3DVertexBuffer9** ppVB, void* pSharedHandle);
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42();
    virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64();
    virtual long __stdcall SetTexture(unsigned int Stage, IDirect3DTexture9* pTexture);
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73();
    virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81();
    virtual long __stdcall DrawIndexedPrimitive(int Type, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int StartIndex, unsigned int PrimCount);
};

class CAurFontCache {
public:
    unsigned int m_nTexWidth;
    unsigned int m_nTexHeight;
    unsigned char m_pad08[8];
    IDirect3DTexture9* m_pTexture;
    unsigned char m_pad14[4];
    unsigned int m_nGlyphHeight;

    SGlyphEntry* FindGlyph(const SGlyphKey* pKey);
    void AddGlyph(const SGlyphKey* pKey);
};

class CFontStyle {
public:
    unsigned char m_pad00[3];
    unsigned char m_nCjkYOffset;
    float m_fLatinScale;
    float m_fCjkScale;

    unsigned char GetFontIndex(unsigned short wChar);
    int IsCjkChar(unsigned short wChar);
    float GetLineHeight();
};

extern unsigned char g_bRenderEnabled;
extern IDirect3DVertexBuffer9* g_pFontVB;
extern float g_fGlobalScaleX;
extern float g_fGlobalScaleY;
extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);

extern void EnsureFontIndexBuffer(int nMaxQuads);
extern bool CheckD3DError(long hr, const char* szFile, int nLine);
extern void SetActiveShaderState(int nArg0, int nArg1);
extern void SetupFontRenderStates(IDirect3DDevice9* pDevice, int bFlag);
extern void SetStreamSourceHelper(int nStream, IDirect3DVertexBuffer9* pVB, int nOffset, int nStride);
extern void RestoreFontRenderStates(IDirect3DDevice9* pDevice);

void RenderFontString(
    IDirect3DDevice9* pDevice,
    CAurFontCache* pFontCache,
    CFontStyle* pStyle,
    const unsigned short* pText,
    unsigned int dwColor,
    float fX,
    float fY,
    float fScaleX,
    float fScaleY
) {
    if (pFontCache == 0) {
        return;
    }
    if (pText == 0 || *pText == 0) {
        return;
    }

    SGlyphKey key;
    int bMissing = 0;
    const unsigned short* pScan = pText;
    int nVisible = 0;
    while (pScan != 0 && *pScan != 0) {
        key.m_nFontIndex = pStyle->GetFontIndex(*pScan);
        key.m_wChar = *pScan;
        SGlyphEntry* pGlyph = pFontCache->FindGlyph(&key);
        if (pGlyph == 0) {
            pFontCache->AddGlyph(&key);
            bMissing = 1;
        } else if (pGlyph->m_nPage != 0) {
            bMissing = 1;
        } else if (*pScan != L'\n') {
            nVisible += 1;
        }
        ++pScan;
    }

    if (bMissing != 0 || nVisible == 0 || pDevice == 0 || g_bRenderEnabled == 0) {
        return;
    }

    int nNumVerts = 0;
    EnsureFontIndexBuffer(256);

    if (g_pFontVB == 0) {
        long hr = pDevice->CreateVertexBuffer(0x7000, 0x208, 0x144, 0, &g_pFontVB, 0);
        if (CheckD3DError(hr, ".\\FCString.cpp", 0x6bf)) {
            return;
        }
    }

    SFontVertex* pVerts;
    long hrLock = g_pFontVB->Lock(0, 0, (void**)&pVerts, 0x2000);
    if (CheckD3DError(hrLock, ".\\FCString.cpp", 0x6c4)) {
        return;
    }

    float fCurX = fX - 0.5f;
    float fCurY = fY - 0.5f;

    SetActiveShaderState(0, 0);
    SetupFontRenderStates(pDevice, 1);
    pDevice->SetTexture(0, pFontCache->m_pTexture);
    pStyle->GetLineHeight();

    const unsigned short* pCur = pText;
    while (*pCur != 0 && nNumVerts < 1024) {
        key.m_nFontIndex = pStyle->GetFontIndex(*pCur);
        key.m_wChar = *pCur;

        float fFontScale;
        if (pStyle->IsCjkChar(key.m_wChar) == 1) {
            fFontScale = pStyle->m_fCjkScale;
        } else {
            fFontScale = pStyle->m_fLatinScale;
        }

        SGlyphEntry* pGlyph = pFontCache->FindGlyph(&key);
        if (pGlyph == 0 || pGlyph->m_nPage == 0xff) {
            g_pFontVB->Unlock();
            return;
        }

        if (*pCur != L'\n') {
            fCurX += (float)pGlyph->m_cOffsetX * g_fGlobalScaleX * fFontScale * fScaleX;
            float fRight = (float)pGlyph->m_cWidth * g_fGlobalScaleX * fFontScale * fScaleX + fCurX;

            float fU1 = (float)pGlyph->m_wTexX / (float)pFontCache->m_nTexWidth;
            float fU2 = (float)(pGlyph->m_wTexX + pGlyph->m_cWidth) / (float)pFontCache->m_nTexWidth;

            float fV1 = (float)pGlyph->m_wTexY / (float)pFontCache->m_nTexHeight;
            float fV2 = (float)(pGlyph->m_wTexY + pFontCache->m_nGlyphHeight) / (float)pFontCache->m_nTexHeight;

            float fTop = fCurY;
            if (pStyle->IsCjkChar(*pCur) == 1) {
                fTop = (float)pStyle->m_nCjkYOffset * g_fGlobalScaleY * fFontScale * fScaleY + fCurY;
            }
            float fHeight = (float)pFontCache->m_nGlyphHeight * g_fGlobalScaleY * fFontScale * fScaleY;

            pVerts->pos = SVector4(fCurX, fTop, 0.0f, 1.0f);
            pVerts->color = dwColor;
            pVerts->u = fU1;
            pVerts->v = fV1;
            pVerts++;

            pVerts->pos = SVector4(fRight, fTop, 0.0f, 1.0f);
            pVerts->color = dwColor;
            pVerts->u = fU2;
            pVerts->v = fV1;
            pVerts++;

            pVerts->pos = SVector4(fRight, fTop + fHeight, 0.0f, 1.0f);
            pVerts->color = dwColor;
            pVerts->u = fU2;
            pVerts->v = fV2;
            pVerts++;

            pVerts->pos = SVector4(fCurX, fTop + fHeight, 0.0f, 1.0f);
            pVerts->color = dwColor;
            pVerts->u = fU1;
            pVerts->v = fV2;
            pVerts++;

            nNumVerts += 4;

            SGlyphKey nextKey;
            nextKey.m_wChar = pCur[1];
            nextKey.m_nFontIndex = pStyle->GetFontIndex(nextKey.m_wChar);
            if (nextKey.m_wChar != 0) {
                SGlyphEntry* pNextGlyph = pFontCache->FindGlyph(&nextKey);
                if (pNextGlyph != 0 && pNextGlyph->m_nPage == 0) {
                    fCurX += (float)(pGlyph->m_cAdvanceExtra + pGlyph->m_cWidth) * g_fGlobalScaleX * fFontScale * fScaleX;
                }
            }
        }
        ++pCur;
    }

    g_pFontVB->Unlock();
    SetStreamSourceHelper(0, g_pFontVB, 0, 28);
    long hrDraw = pDevice->DrawIndexedPrimitive(4, 0, 0, nNumVerts, 0, nNumVerts >> 1);
    if (CheckD3DError(hrDraw, ".\\FCString.cpp", 0x77c)) {
        DebugBreak();
    }
    RestoreFontRenderStates(pDevice);
}
