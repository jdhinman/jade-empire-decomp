// Function: je_render_005ccd20
// Address:  0x005ccd20 (2538 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T23:22:19.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ccd20
/*
 * Notes:
 * RenderColorCorrectionPass (`0x005ccd20`, 2,538 bytes, `__cdecl`, called exclusively by `RenderPostProcessEffects` at `0x005ce480`) updates Jade Empire's 1D RGB color-grading lookup textures (and hardware gamma ramp fallback) and renders the fullscreen color-correction post-processing quad over `IDirect3DTexture9* pSceneTex`.
 * 
 * Key mechanics and global state recovered:
 * - LUT transition timer: decrements `g_fLutFadeRemaining` (`0x76f748`) by `g_fFrameDeltaTime` (`0x75ecd0`), computing clamped `fBlend = clamp(g_fLutFadeRemaining / g_fLutFadeDuration, 0.0f, 1.0f)` (`0x75d0f4`).
 * - 1D LUT texture uploads (`g_pLutTexR/G/B` at `0x76f724/0x76f728/0x76f72c`): locks each 256-entry texture via `IDirect3DTexture9::LockRect` (vtable `+0x4c`), writes R (`<< 16`, strided by `Pitch >> 2`), G (`<< 8`, linear), and B (`<< 0`, strided by `Pitch >> 2`), blending `g_aCurrentLutR/G/B` (`0x76f3d0/0x76f500/0x76f618`) against `g_pSourceLutR/G/B` (`0x76f730/0x76f734/0x76f738`), or snapping to `g_pTargetLutR/G/B` (`0x76f73c/0x76f740/0x76f744`) and programming a 16-bit `D3DGAMMARAMP` via `pow(lut[i] * (1.0f / 255.0f), g_fGamma) * 255.0f` and `IDirect3DDevice9::SetGammaRamp` (`0x76f4f8`, vtable `+0x54`) with entry 0 clamped to entry 1 when `g_fGamma < 1.0f`.
 * - Fullscreen shader pass (when `g_bUseHardwareGammaRamp` at `0x76f768` is 0): binds `pSceneTex` and the 3 LUT textures to stages 0–3, configures `D3DSAMP_ADDRESSU/V = CLAMP (3)` and `D3DSAMP_MIPFILTER = NONE (0)` via `Dx9_State.h:139` (`0x8b`, sampler cache at `0x76d0b8`), applies `g_pColorCorrectionPS` (`0x76f810`), draws a 4-vertex `D3DPT_TRIANGLEFAN` (6) quad with half-texel offsets `0.5f / g_nViewportWidth` (`0x75b3b0`) and `0.5f / g_nViewportHeight` (`0x75b3b4`), and unbinds stages 0–3.
 * 
 * Modding relevance: Hook `RenderColorCorrectionPass` or replace `g_pColorCorrectionPS` / LUT textures to inject custom area color grading, disable forced hardware gamma-ramp overrides (`g_bUseHardwareGammaRamp`), or fix widescreen/high-res half-texel alignment.
 */

#include <math.h>
#include <string.h>
#include <stdlib.h>

struct D3DLOCKED_RECT {
    int Pitch;
    void* pBits;
};

struct D3DGAMMARAMP {
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};

struct IDirect3DTexture9 {
    virtual long __stdcall V00();
    virtual long __stdcall V01();
    virtual long __stdcall V02();
    virtual long __stdcall V03();
    virtual long __stdcall V04();
    virtual long __stdcall V05();
    virtual long __stdcall V06();
    virtual long __stdcall V07();
    virtual long __stdcall V08();
    virtual long __stdcall V09();
    virtual long __stdcall V10();
    virtual long __stdcall V11();
    virtual long __stdcall V12();
    virtual long __stdcall V13();
    virtual long __stdcall V14();
    virtual long __stdcall V15();
    virtual long __stdcall V16();
    virtual long __stdcall V17();
    virtual long __stdcall V18();
    virtual long __stdcall LockRect(unsigned int Level, D3DLOCKED_RECT* pLockedRect, const void* pRect, unsigned int Flags); // +0x4c
    virtual long __stdcall UnlockRect(unsigned int Level); // +0x50
};

struct IDirect3DDevice9 {
    virtual long __stdcall V000();
    virtual long __stdcall V001();
    virtual long __stdcall V002();
    virtual long __stdcall V003();
    virtual long __stdcall V004();
    virtual long __stdcall V005();
    virtual long __stdcall V006();
    virtual long __stdcall V007();
    virtual long __stdcall V008();
    virtual long __stdcall V009();
    virtual long __stdcall V010();
    virtual long __stdcall V011();
    virtual long __stdcall V012();
    virtual long __stdcall V013();
    virtual long __stdcall V014();
    virtual long __stdcall V015();
    virtual long __stdcall V016();
    virtual long __stdcall V017();
    virtual long __stdcall V018();
    virtual long __stdcall V019();
    virtual long __stdcall V020();
    virtual void __stdcall SetGammaRamp(unsigned int iSwapChain, unsigned int Flags, const D3DGAMMARAMP* pRamp); // +0x54 (21*4)
    virtual long __stdcall V022();
    virtual long __stdcall V023();
    virtual long __stdcall V024();
    virtual long __stdcall V025();
    virtual long __stdcall V026();
    virtual long __stdcall V027();
    virtual long __stdcall V028();
    virtual long __stdcall V029();
    virtual long __stdcall V030();
    virtual long __stdcall V031();
    virtual long __stdcall V032();
    virtual long __stdcall V033();
    virtual long __stdcall V034();
    virtual long __stdcall V035();
    virtual long __stdcall V036();
    virtual long __stdcall V037();
    virtual long __stdcall V038();
    virtual long __stdcall V039();
    virtual long __stdcall V040();
    virtual long __stdcall V041();
    virtual long __stdcall V042();
    virtual long __stdcall V043();
    virtual long __stdcall V044();
    virtual long __stdcall V045();
    virtual long __stdcall V046();
    virtual long __stdcall V047();
    virtual long __stdcall V048();
    virtual long __stdcall V049();
    virtual long __stdcall V050();
    virtual long __stdcall V051();
    virtual long __stdcall V052();
    virtual long __stdcall V053();
    virtual long __stdcall V054();
    virtual long __stdcall V055();
    virtual long __stdcall V056();
    virtual long __stdcall V057();
    virtual long __stdcall V058();
    virtual long __stdcall V059();
    virtual long __stdcall V060();
    virtual long __stdcall V061();
    virtual long __stdcall V062();
    virtual long __stdcall V063();
    virtual long __stdcall V064();
    virtual long __stdcall SetTexture(unsigned int Stage, IDirect3DTexture9* pTexture); // +0x104 (65*4)
    virtual long __stdcall V066();
    virtual long __stdcall V067();
    virtual long __stdcall V068();
    virtual long __stdcall SetSamplerState(unsigned int Sampler, unsigned int Type, unsigned int Value); // +0x114 (69*4)
    virtual long __stdcall V070();
    virtual long __stdcall V071();
    virtual long __stdcall V072();
    virtual long __stdcall V073();
    virtual long __stdcall V074();
    virtual long __stdcall V075();
    virtual long __stdcall V076();
    virtual long __stdcall V077();
    virtual long __stdcall V078();
    virtual long __stdcall V079();
    virtual long __stdcall V080();
    virtual long __stdcall V081();
    virtual long __stdcall V082();
    virtual long __stdcall V083();
    virtual long __stdcall V084();
    virtual long __stdcall V085();
    virtual long __stdcall V086();
    virtual long __stdcall V087();
    virtual long __stdcall V088();
    virtual long __stdcall V089();
    virtual long __stdcall V090();
    virtual long __stdcall V091();
    virtual long __stdcall V092();
    virtual long __stdcall V093();
    virtual long __stdcall V094();
    virtual long __stdcall V095();
    virtual long __stdcall V096();
    virtual long __stdcall V097();
    virtual long __stdcall V098();
    virtual long __stdcall V099();
    virtual long __stdcall V100();
    virtual long __stdcall V101();
    virtual long __stdcall V102();
    virtual long __stdcall V103();
    virtual long __stdcall V104();
    virtual long __stdcall V105();
    virtual long __stdcall V106();
    virtual long __stdcall SetPixelShader(void* pShader); // +0x1ac (107*4)
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CPostFxVertexShader {
    void Apply();
};

struct CPostFxQuadColor {
    void SetColor(float r, float g, float b, float a);
};

struct CImmDrawBuffer {
    virtual void TexCoord2f(int nStage, float u, float v); // +0x00
    virtual void Vertex4f(int nIndex, float x, float y, float z, float w); // +0x04
    void Begin(int nPrimType);
    void End(int nCount);
};

extern CDx9Context* g_pDx9Context;
extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned int g_aSamplerStateCache[8][16];
extern void* g_apBoundTextures[8];

extern IDirect3DTexture9* g_pLutTexR;
extern IDirect3DTexture9* g_pLutTexG;
extern IDirect3DTexture9* g_pLutTexB;

extern unsigned char g_aCurrentLutR[256];
extern unsigned char g_aCurrentLutG[256];
extern unsigned char g_aCurrentLutB[256];

extern unsigned char* g_pSourceLutR;
extern unsigned char* g_pSourceLutG;
extern unsigned char* g_pSourceLutB;

extern unsigned char* g_pTargetLutR;
extern unsigned char* g_pTargetLutG;
extern unsigned char* g_pTargetLutB;

extern float g_fLutFadeRemaining;
extern float g_fLutFadeDuration;
extern float g_fFrameDeltaTime;
extern float g_fGamma;
extern unsigned char g_bUseHardwareGammaRamp;

extern int g_nViewportWidth;
extern int g_nViewportHeight;
extern CPostFxVertexShader* g_pPostFxVS;
extern CPostFxQuadColor g_PostFxQuadColor;
extern void* g_pColorCorrectionPS;
extern CImmDrawBuffer g_ImmDrawBuffer;
extern CImmDrawBuffer* g_pImmDraw;

void __cdecl SetActiveTexStage(int nStage, int nCount);
void __cdecl CheckDxResult(long hr, const char* pszFile, int nLine);
void __cdecl FlushRenderStates();

static __forceinline void SetD3DSamplerState(unsigned int nStage, unsigned int nType, unsigned int nValue) {
    long hr = g_pDx9Context->m_pDevice->SetSamplerState(nStage, nType, nValue);
    CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x8b);
    g_aSamplerStateCache[nStage][nType] = nValue;
}

void __cdecl RenderColorCorrectionPass(IDirect3DTexture9* pSceneTex) {
    if (g_pSourceLutR) {
        g_fLutFadeRemaining -= g_fFrameDeltaTime;
        float fBlend;
        if (g_fLutFadeDuration > 0.0f) {
            fBlend = g_fLutFadeRemaining / g_fLutFadeDuration;
            if (fBlend < 0.0f) {
                fBlend = 0.0f;
            } else if (fBlend > 1.0f) {
                fBlend = 1.0f;
            }
        } else {
            fBlend = 0.0f;
        }

        if (!g_pTargetLutR) {
            D3DLOCKED_RECT lockedRect;
            g_pLutTexR->LockRect(0, &lockedRect, 0, 0);
            float fInvBlend = 1.0f - fBlend;
            unsigned int* pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                int nVal = (int)((float)g_aCurrentLutR[i] * (1.0f - fBlend) + (float)g_pSourceLutR[i] * fBlend);
                pPixels[i * (lockedRect.Pitch >> 2)] = nVal << 16;
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexR->UnlockRect(0);

            g_pLutTexG->LockRect(0, &lockedRect, 0, 0);
            pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                int nVal = (int)((float)g_aCurrentLutG[i] * (1.0f - fBlend) + (float)g_pSourceLutG[i] * fBlend);
                pPixels[i] = nVal << 8;
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexG->UnlockRect(0);

            g_pLutTexB->LockRect(0, &lockedRect, 0, 0);
            pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                int nVal = (int)((float)g_aCurrentLutB[i] * (1.0f - fBlend) + (float)g_pSourceLutB[i] * fBlend);
                pPixels[i * (lockedRect.Pitch >> 2)] = nVal;
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexB->UnlockRect(0);
        } else if (fBlend <= 0.0f) {
            {
                D3DLOCKED_RECT lockedRect;
                g_pLutTexR->LockRect(0, &lockedRect, 0, 0);
            unsigned int* pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                pPixels[i * (lockedRect.Pitch >> 2)] = ((unsigned int)g_pTargetLutR[i]) << 16;
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexR->UnlockRect(0);

            g_pLutTexG->LockRect(0, &lockedRect, 0, 0);
            pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                pPixels[i] = ((unsigned int)g_pTargetLutG[i]) << 8;
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexG->UnlockRect(0);

            g_pLutTexB->LockRect(0, &lockedRect, 0, 0);
            pPixels = (unsigned int*)lockedRect.pBits;
            for (unsigned int i = 0; i < 256; ++i) {
                pPixels[i * (lockedRect.Pitch >> 2)] = (unsigned int)g_pTargetLutB[i];
            }
            memcpy(lockedRect.pBits, pPixels, 256 * sizeof(unsigned int));
            g_pLutTexB->UnlockRect(0);
            }

            D3DGAMMARAMP gammaRamp;
            for (unsigned int i = 0; i < 256; ++i) {
                int r = (int)(pow((float)g_aCurrentLutR[i] * (1.0f / 255.0f), g_fGamma) * 255.0f) & 0xff;
                int g = (int)(pow((float)g_aCurrentLutG[i] * (1.0f / 255.0f), g_fGamma) * 255.0f) & 0xff;
                int b = (int)(pow((float)g_aCurrentLutB[i] * (1.0f / 255.0f), g_fGamma) * 255.0f) & 0xff;
                gammaRamp.red[i] = (unsigned short)((r << 8) | r);
                gammaRamp.green[i] = (unsigned short)((g << 8) | g);
                gammaRamp.blue[i] = (unsigned short)((b << 8) | b);
            }
            if (g_fGamma < 1.0f) {
                gammaRamp.red[0] = gammaRamp.red[1];
                gammaRamp.green[0] = gammaRamp.green[1];
                gammaRamp.blue[0] = gammaRamp.blue[1];
            }
            g_pD3DDevice->SetGammaRamp(0, 0, &gammaRamp);

            free(g_pTargetLutR);
            free(g_pTargetLutG);
            free(g_pTargetLutB);
            g_pTargetLutR = 0;
            g_pTargetLutG = 0;
            g_pTargetLutB = 0;
            g_bUseHardwareGammaRamp = 1;
        } else {
            goto done_update;
        }

        if (fBlend <= 0.0f) {
            free(g_pSourceLutR);
            free(g_pSourceLutG);
            free(g_pSourceLutB);
            g_pSourceLutR = 0;
            g_pSourceLutG = 0;
            g_pSourceLutB = 0;
            g_fLutFadeRemaining = 0.0f;
        }
    }

done_update:
    if (g_bUseHardwareGammaRamp) {
        return;
    }

    SetActiveTexStage(2, 3);

    g_pD3DDevice->SetTexture(0, pSceneTex);
    g_apBoundTextures[0] = 0;
    SetD3DSamplerState(0, 1, 3);
    SetD3DSamplerState(0, 2, 3);
    SetD3DSamplerState(0, 7, 0);

    g_pD3DDevice->SetTexture(1, g_pLutTexR);
    g_apBoundTextures[1] = 0;
    SetD3DSamplerState(1, 1, 3);
    SetD3DSamplerState(1, 2, 3);
    SetD3DSamplerState(1, 7, 0);

    g_pD3DDevice->SetTexture(2, g_pLutTexG);
    g_apBoundTextures[2] = 0;
    SetD3DSamplerState(2, 1, 3);
    SetD3DSamplerState(2, 2, 3);
    SetD3DSamplerState(2, 7, 0);

    g_pD3DDevice->SetTexture(3, g_pLutTexB);
    g_apBoundTextures[3] = 0;
    SetD3DSamplerState(3, 1, 3);
    SetD3DSamplerState(3, 2, 3);
    SetD3DSamplerState(3, 7, 0);

    float fHalfTexelX = 0.5f / (float)g_nViewportWidth;
    float fHalfTexelY = 0.5f / (float)g_nViewportHeight;
    g_pPostFxVS->Apply();
    g_PostFxQuadColor.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    g_pImmDraw = &g_ImmDrawBuffer;
    g_pD3DDevice->SetPixelShader(g_pColorCorrectionPS);
    FlushRenderStates();
    g_pImmDraw->Begin(6);
    for (unsigned int i = 0; i < 4; ++i) {
        float v = (i == 0 || i == 3) ? 0.0f : 1.0f;
        float u = (i == 0 || i == 1) ? 0.0f : 1.0f;
        g_pImmDraw->TexCoord2f(1, u + fHalfTexelX, v + fHalfTexelY);
        float y = (i == 0 || i == 3) ? 1.0f : -1.0f;
        float x = (i == 0 || i == 1) ? -1.0f : 1.0f;
        g_pImmDraw->Vertex4f(0, x, y, 0.0f, 1.0f);
    }
    g_pImmDraw->End(-1);
    g_pD3DDevice->SetPixelShader(0);
    for (unsigned int s = 0; s < 4; ++s) {
        g_pD3DDevice->SetTexture(s, 0);
        g_apBoundTextures[s] = 0;
    }
}
