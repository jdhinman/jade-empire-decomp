// Function: je_render_0067e7b0
// Address:  0x0067e7b0 (2209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:57:57.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067e7b0
/*
 * Notes:
 * Draws a decoded Bink movie frame quad and updates movie subtitles in the Direct3D 9 playback pipeline (exomovieplayer.cpp, Aurora_Renderer_D3D9 subsystem).
 * 
 * ABI & Parameters:
 * Internal static helper DrawMovieFrame(int nX, SBink* pBink, int nY, int nWidth, int nHeight) called from the Bink frame pump with MSVC internal-linkage register promotion (nX in ECX, pBink in EDX, nY/nWidth/nHeight on stack, caller cleanup).
 * 
 * Key Structs & Offsets:
 * - SBink: +0x00 Width (uint32), +0x04 Height (uint32), +0x08 Frames, +0x0c FrameNum.
 * - SMovieVertex (28B, FVF 0x144 XYZRHW|DIFFUSE|TEX1): +0x00 SVector4 pos, +0x10 color (0xFFFFFFFF), +0x14 SVector2 uv.
 * - CLtiRenderer +0x5e8 IDirect3DDevice9*; Dx9_State.h inline wrappers update cached render/stage/sampler state arrays and log errors via CheckD3DError.
 * - CClientExoApp (+0xb4 CGuiManager*) -> GetPanel(0x41) -> CGuiPanel (+0x10dc CMovieSubtitles*): +0x08 SMovieSubtitleEntry* (20B stride: CExoString m_sText, m_nStartFrame, m_nDuration), +0x10 m_nCurrentIndex, +0x44 m_bEnabled, +0x48 m_bLoaded.
 * 
 * Algorithm & Modding Hooks:
 * Clips [nX, nY, nX+nWidth, nY+nHeight] against [0, 0, g_nScreenWidth, g_nScreenHeight] via IntersectRect, saves five render states, configures unlit clamped texturing, locks g_pMovieVB (D3DLOCK_DISCARD) to write a 4-vertex strip with +/-0.5px alignment and symmetric 1.0f/Width, 1.0f/Height UV insets, draws 2 triangles, updates panel 0x41 subtitles for pBink->FrameNum, restores states, and clears shaders. Ideal hook for widescreen movie scaling or custom subtitle rendering.
 */

struct SRect {
    long left;
    long top;
    long right;
    long bottom;
};

extern "C" __declspec(dllimport) int __stdcall IntersectRect(SRect* lprcDst, const SRect* lprcSrc1, const SRect* lprcSrc2);

struct SVector4 {
    float x;
    float y;
    float z;
    float w;
    SVector4() {}
    SVector4(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
};

struct SVector2 {
    float u;
    float v;
    SVector2() {}
    SVector2(float fu, float fv) : u(fu), v(fv) {}
};

struct SMovieVertex {
    SVector4 pos;
    unsigned long color;
    SVector2 uv;
};

struct SBink {
    unsigned int Width;     // 0x00
    unsigned int Height;    // 0x04
    unsigned int Frames;    // 0x08
    unsigned int FrameNum;  // 0x0c
};

struct IDirect3DBaseTexture9 {
    virtual void __stdcall Placeholder0() = 0;
};

struct IDirect3DVertexShader9 {
    virtual void __stdcall Placeholder0() = 0;
};

struct IDirect3DPixelShader9 {
    virtual void __stdcall Placeholder0() = 0;
};

struct IDirect3DVertexBuffer9 {
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) = 0; // +0x2c
    virtual long __stdcall Unlock() = 0; // +0x30
};

struct IDirect3DDevice9 {
    virtual long __stdcall Slot00() = 0;
    virtual long __stdcall Slot01() = 0;
    virtual long __stdcall Slot02() = 0;
    virtual long __stdcall Slot03() = 0;
    virtual long __stdcall Slot04() = 0;
    virtual long __stdcall Slot05() = 0;
    virtual long __stdcall Slot06() = 0;
    virtual long __stdcall Slot07() = 0;
    virtual long __stdcall Slot08() = 0;
    virtual long __stdcall Slot09() = 0;
    virtual long __stdcall Slot10() = 0;
    virtual long __stdcall Slot11() = 0;
    virtual long __stdcall Slot12() = 0;
    virtual long __stdcall Slot13() = 0;
    virtual long __stdcall Slot14() = 0;
    virtual long __stdcall Slot15() = 0;
    virtual long __stdcall Slot16() = 0;
    virtual long __stdcall Slot17() = 0;
    virtual long __stdcall Slot18() = 0;
    virtual long __stdcall Slot19() = 0;
    virtual long __stdcall Slot20() = 0;
    virtual long __stdcall Slot21() = 0;
    virtual long __stdcall Slot22() = 0;
    virtual long __stdcall Slot23() = 0;
    virtual long __stdcall Slot24() = 0;
    virtual long __stdcall Slot25() = 0;
    virtual long __stdcall Slot26() = 0;
    virtual long __stdcall Slot27() = 0;
    virtual long __stdcall Slot28() = 0;
    virtual long __stdcall Slot29() = 0;
    virtual long __stdcall Slot30() = 0;
    virtual long __stdcall Slot31() = 0;
    virtual long __stdcall Slot32() = 0;
    virtual long __stdcall Slot33() = 0;
    virtual long __stdcall Slot34() = 0;
    virtual long __stdcall Slot35() = 0;
    virtual long __stdcall Slot36() = 0;
    virtual long __stdcall Slot37() = 0;
    virtual long __stdcall Slot38() = 0;
    virtual long __stdcall Slot39() = 0;
    virtual long __stdcall Slot40() = 0;
    virtual long __stdcall Slot41() = 0;
    virtual long __stdcall Slot42() = 0;
    virtual long __stdcall Slot43() = 0;
    virtual long __stdcall Slot44() = 0;
    virtual long __stdcall Slot45() = 0;
    virtual long __stdcall Slot46() = 0;
    virtual long __stdcall Slot47() = 0;
    virtual long __stdcall Slot48() = 0;
    virtual long __stdcall Slot49() = 0;
    virtual long __stdcall Slot50() = 0;
    virtual long __stdcall Slot51() = 0;
    virtual long __stdcall Slot52() = 0;
    virtual long __stdcall Slot53() = 0;
    virtual long __stdcall Slot54() = 0;
    virtual long __stdcall Slot55() = 0;
    virtual long __stdcall Slot56() = 0;
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0; // 57 = 0xe4
    virtual long __stdcall Slot58() = 0;
    virtual long __stdcall Slot59() = 0;
    virtual long __stdcall Slot60() = 0;
    virtual long __stdcall Slot61() = 0;
    virtual long __stdcall Slot62() = 0;
    virtual long __stdcall Slot63() = 0;
    virtual long __stdcall Slot64() = 0;
    virtual long __stdcall SetTexture(unsigned long Stage, IDirect3DBaseTexture9* pTexture) = 0; // 65 = 0x104
    virtual long __stdcall Slot66() = 0;
    virtual long __stdcall SetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long Value) = 0; // 67 = 0x10c
    virtual long __stdcall Slot68() = 0;
    virtual long __stdcall SetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long Value) = 0; // 69 = 0x114
    virtual long __stdcall Slot70() = 0;
    virtual long __stdcall Slot71() = 0;
    virtual long __stdcall Slot72() = 0;
    virtual long __stdcall Slot73() = 0;
    virtual long __stdcall Slot74() = 0;
    virtual long __stdcall Slot75() = 0;
    virtual long __stdcall Slot76() = 0;
    virtual long __stdcall Slot77() = 0;
    virtual long __stdcall Slot78() = 0;
    virtual long __stdcall Slot79() = 0;
    virtual long __stdcall Slot80() = 0;
    virtual long __stdcall DrawPrimitive(unsigned long PrimitiveType, unsigned int StartVertex, unsigned int PrimitiveCount) = 0; // 81 = 0x144
    virtual long __stdcall Slot82() = 0;
    virtual long __stdcall Slot83() = 0;
    virtual long __stdcall Slot84() = 0;
    virtual long __stdcall Slot85() = 0;
    virtual long __stdcall Slot86() = 0;
    virtual long __stdcall Slot87() = 0;
    virtual long __stdcall Slot88() = 0;
    virtual long __stdcall SetFVF(unsigned long FVF) = 0; // 89 = 0x164
    virtual long __stdcall Slot90() = 0;
    virtual long __stdcall Slot91() = 0;
    virtual long __stdcall SetVertexShader(IDirect3DVertexShader9* pShader) = 0; // 92 = 0x170
    virtual long __stdcall Slot93() = 0;
    virtual long __stdcall Slot94() = 0;
    virtual long __stdcall Slot95() = 0;
    virtual long __stdcall Slot96() = 0;
    virtual long __stdcall Slot97() = 0;
    virtual long __stdcall Slot98() = 0;
    virtual long __stdcall Slot99() = 0;
    virtual long __stdcall SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) = 0; // 100 = 0x190
    virtual long __stdcall Slot101() = 0;
    virtual long __stdcall Slot102() = 0;
    virtual long __stdcall Slot103() = 0;
    virtual long __stdcall Slot104() = 0;
    virtual long __stdcall Slot105() = 0;
    virtual long __stdcall Slot106() = 0;
    virtual long __stdcall SetPixelShader(IDirect3DPixelShader9* pShader) = 0; // 107 = 0x1ac
};

struct CLtiRenderer {
    int m_pad0[378]; // 0x000..0x5e7
    IDirect3DDevice9* m_pD3DDevice; // 0x5e8
};

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
};

struct SMovieSubtitleEntry {
    CExoString m_sText;     // 0x00..0x0b
    int m_nStartFrame;      // 0x0c
    int m_nDuration;        // 0x10 (total 0x14 = 20 bytes)
};

struct CMovieSubtitles {
    int m_pad0[2];                  // 0x00..0x07
    SMovieSubtitleEntry* m_pEntries;// 0x08
    int m_nEntryCount;              // 0x0c
    int m_nCurrentIndex;            // 0x10
    int m_pad1[12];                 // 0x14..0x43
    int m_bEnabled;                 // 0x44
    int m_bLoaded;                  // 0x48

    int UpdateForFrame(unsigned int nFrame);
    int IsPlaying() const {
        if (!m_bEnabled) {
            return 0;
        }
        return m_bLoaded != 0;
    }
    const CExoString& GetCurrentText() const { return m_pEntries[m_nCurrentIndex].m_sText; }
};

struct CGuiPanel {
    int m_pad0[1079];               // 0x000..0x10db
    CMovieSubtitles* m_pSubtitles;  // 0x10dc

    void SetSubtitleText(const CExoString& sText);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
};

struct CClientExoApp {
    int m_pad0[45];                 // 0x00..0xb3
    CGuiManager* m_pGuiManager;     // 0xb4

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern CLtiRenderer* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DBaseTexture9* g_pMovieTexture;
extern IDirect3DVertexBuffer9* g_pMovieVB;
extern unsigned long g_dwMovieFVF;
extern unsigned long g_dwDefaultFVF;
extern unsigned long g_adwRenderStates[256];
extern unsigned long g_adwTextureStageStates[8][32];
extern unsigned long g_adwSamplerStates[8][16];
extern CClientExoApp* g_pClientExoApp;

extern bool CheckD3DError(long hr, const char* szFile, int nLine);

static inline void LtiSetRenderState(unsigned long dwState, unsigned long dwValue) {
    long hr = g_pRenderer->m_pD3DDevice->SetRenderState(dwState, dwValue);
    CheckD3DError(hr, "../commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_adwRenderStates[dwState] = dwValue;
}

static inline unsigned long LtiGetRenderState(unsigned long dwState) {
    return g_adwRenderStates[dwState];
}

static inline void LtiSetTextureStageState(unsigned long dwStage, unsigned long dwType, unsigned long dwValue) {
    long hr = g_pRenderer->m_pD3DDevice->SetTextureStageState(dwStage, dwType, dwValue);
    CheckD3DError(hr, "../commoninclude\\Lti\\Dx9_State.h", 0x7d);
    g_adwTextureStageStates[dwStage][dwType] = dwValue;
}

static inline void LtiSetSamplerState(unsigned long dwStage, unsigned long dwType, unsigned long dwValue) {
    long hr = g_pRenderer->m_pD3DDevice->SetSamplerState(dwStage, dwType, dwValue);
    CheckD3DError(hr, "../commoninclude\\Lti\\Dx9_State.h", 0x8b);
    g_adwSamplerStates[dwStage][dwType] = dwValue;
}

static inline void LtiSetStreamSource(unsigned int dwStream, IDirect3DVertexBuffer9* pVB, unsigned int dwOffset, unsigned int dwStride) {
    long hr = g_pRenderer->m_pD3DDevice->SetStreamSource(dwStream, pVB, dwOffset, dwStride);
    CheckD3DError(hr, "../commoninclude\\Lti\\Dx9_State.h", 0x99);
}

static __declspec(noinline) void DrawMovieFrame(int nX, SBink* pBink, int nY, int nWidth, int nHeight) {
    SRect rcScreen;
    rcScreen.left = 0;
    rcScreen.top = 0;
    rcScreen.right = g_nScreenWidth;
    rcScreen.bottom = g_nScreenHeight;

    SRect rcDest;
    rcDest.left = nX;
    rcDest.top = nY;
    rcDest.right = nX + nWidth;
    rcDest.bottom = nY + nHeight;

    IntersectRect(&rcDest, &rcDest, &rcScreen);

    unsigned long dwOldAlphaTest = LtiGetRenderState(0xf);
    unsigned long dwOldAlphaBlend = LtiGetRenderState(0x1b);
    unsigned long dwOldSrcBlend = LtiGetRenderState(0x13);
    unsigned long dwOldDestBlend = LtiGetRenderState(0x14);
    unsigned long dwOldZEnable = LtiGetRenderState(0x7);

    LtiSetRenderState(0x16, 1);
    LtiSetRenderState(0x7, 0);
    g_pD3DDevice->SetTexture(0, g_pMovieTexture);
    LtiSetTextureStageState(0, 1, 2);
    LtiSetTextureStageState(0, 2, 2);
    LtiSetSamplerState(0, 1, 3);
    LtiSetSamplerState(0, 2, 3);

    SMovieVertex* pVerts;
    long hr = g_pMovieVB->Lock(0, 0, (void**)&pVerts, 0x2000);
    if (!CheckD3DError(hr, ".\\exomovieplayer.cpp", 0x281)) {
        pVerts->pos = SVector4((float)rcDest.left - 0.5f, (float)rcDest.top - 0.5f, 0.0f, 1.0f);
        pVerts->color = 0xFFFFFFFF;
        pVerts->uv = SVector2(0.0f + (1.0f / (float)pBink->Width), 0.0f + (1.0f / (float)pBink->Height));
        pVerts++;

        pVerts->pos = SVector4((float)rcDest.right + 0.5f, (float)rcDest.top - 0.5f, 0.0f, 1.0f);
        pVerts->color = 0xFFFFFFFF;
        pVerts->uv = SVector2(1.0f - (1.0f / (float)pBink->Width), 0.0f + (1.0f / (float)pBink->Height));
        pVerts++;

        pVerts->pos = SVector4((float)rcDest.left - 0.5f, (float)rcDest.bottom + 0.5f, 0.0f, 1.0f);
        pVerts->color = 0xFFFFFFFF;
        pVerts->uv = SVector2(0.0f + (1.0f / (float)pBink->Width), 1.0f - (1.0f / (float)pBink->Height));
        pVerts++;

        pVerts->pos = SVector4((float)rcDest.right + 0.5f, (float)rcDest.bottom + 0.5f, 0.0f, 1.0f);
        pVerts->color = 0xFFFFFFFF;
        pVerts->uv = SVector2(1.0f - (1.0f / (float)pBink->Width), 1.0f - (1.0f / (float)pBink->Height));

        g_pMovieVB->Unlock();
        g_pD3DDevice->SetFVF(g_dwMovieFVF);
        LtiSetStreamSource(0, g_pMovieVB, 0, sizeof(SMovieVertex));
        hr = g_pD3DDevice->DrawPrimitive(5, 0, 2);
        CheckD3DError(hr, ".\\exomovieplayer.cpp", 0x29c);
    }

    g_pD3DDevice->SetFVF(g_dwDefaultFVF);
    LtiSetRenderState(0x7, 0);
    LtiSetRenderState(0x1b, 1);
    LtiSetRenderState(0x14, 6);
    LtiSetRenderState(0x13, 5);
    LtiSetRenderState(0xf, 0);

    if (g_pClientExoApp->m_pGuiManager->GetPanel(0x41) &&
        g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->m_pSubtitles &&
        g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->m_pSubtitles->IsPlaying()) {
        CMovieSubtitles* pSubCheck = g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->m_pSubtitles;
        if (pSubCheck->UpdateForFrame(pBink->FrameNum)) {
            CMovieSubtitles* pSubs = g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->m_pSubtitles;
            CGuiPanel* pPanel = g_pClientExoApp->m_pGuiManager->GetPanel(0x41);
            pPanel->SetSubtitleText(pSubs->GetCurrentText());
        } else {
            g_pClientExoApp->GetGuiManager()->GetPanel(0x41)->SetSubtitleText("");
        }
    }

    LtiSetTextureStageState(0, 1, 4);
    LtiSetRenderState(0xf, dwOldAlphaTest);
    LtiSetRenderState(0x1b, dwOldAlphaBlend);
    LtiSetRenderState(0x13, dwOldSrcBlend);
    LtiSetRenderState(0x14, dwOldDestBlend);
    LtiSetRenderState(0x7, dwOldZEnable);
    g_pD3DDevice->SetVertexShader(0);
    g_pD3DDevice->SetPixelShader(0);
}

void RenderMovieFrameEntry(int nX, SBink* pBink, int nY, int nWidth, int nHeight) {
    DrawMovieFrame(nX, pBink, nY, nWidth, nHeight);
}
