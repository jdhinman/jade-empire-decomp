// Function: je_render_0061bd70
// Address:  0x0061bd70 (1101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:50.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061bd70
/*
 * Notes:
 * Per-frame 2D procedural water/ripple heightfield simulation and texture upload method in Aurora_Renderer_D3D9.cpp (CWaterProcTex::sub_0061bd70, __thiscall, 0 stack args, 0x50-byte local frame).
 * 
 * Struct layout of `this`:
 * - +0x00: vtable pointer (vfunc +0x14 converts/processes the 8-bit heightfield buffer when m_nMode != 0).
 * - +0x04: ITexture* m_pTexture (vfunc +0x68 GetWidth, +0x6c GetHeight, +0xd4 Upload(1, pData)).
 * - +0x08: int m_nLastFrame (checked against global frame counter to skip duplicate updates in the same frame).
 * - +0x0c: int m_nMode (non-zero dispatches through vtable +0x14 without freeing result; zero calls helper sub_0061b290(pPixels, 0) and frees the returned buffer).
 * - +0x38: float* m_pCurBuf (current heightfield).
 * - +0x3c: float* m_pPrevBuf (previous heightfield, written in-place and then ping-pong swapped with m_pCurBuf).
 * 
 * Algorithm & codegen rationale:
 * 1. Clamps the timestep `dt = min(g_fDeltaTime, 0.04f)` and computes `c = dt * g_fWaveSpeed`, `c2 = c * c` using `double` intermediates so MSVC .NET 2003 (/O2 /G7) schedules `fmulp st(1), st` immediately after `fld st(0)` before the zero-corner kernel stores.
 * 2. Builds the 3x3 2D wave-equation Laplacian stencil `kernel[3][3]` with corners 0.0f, cardinal neighbors `c2` (`[1][0], [0][1], [2][1], [1][2]`), and center `2.0f - 4.0f * c2` assigned last.
 * 3. Convolves `m_pCurBuf` with `kernel` and subtracts `prev = m_pPrevBuf[y * width + x]` (cached before the 3x3 loop), swaps buffers, optionally injects a random ripple drop `rand() % 32` into `m_pPrevBuf`, clamps `m_pCurBuf` to [40.0f, 215.0f] (4x auto-unrolled by MSVC), quantizes to uint8_t via `__ftol2`, and uploads to D3D9.
 * 
 * Edge cases & original quirk: In the toroidal wraparound indexing, the original code adds `width` to `y` before `% height` and `height` to `x` before `% width` (`(y + width + ky - 1) % height`, `(x + height + kx - 1) % width`). This works cleanly on square procedural textures (e.g. 64x64 or 128x128), but non-square water textures can wrap unexpectedly if modded to rectangular dimensions. Zero or negative width/height safely bypasses all pixel loops.
 */

#include "je_common.h"

extern int g_nFrameCount;
extern float g_fDeltaTime;
extern float g_fMaxStep;
extern float g_fWaveSpeed;
extern int g_bAddDrop;

extern "C" int __cdecl rand();

struct ITexture {
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0;
    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V30() = 0; virtual void V31() = 0;
    virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0;
    virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V50() = 0; virtual void V51() = 0;
    virtual void V52() = 0;
    virtual void Upload(int level, void* data) = 0;
};

class CWaterProcTex {
public:
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual void V02() = 0;
    virtual void V03() = 0;
    virtual void V04() = 0;
    virtual void* ProcessPixels(uint8_t* pPixels) = 0;

    void* ConvertPixels(uint8_t* pPixels, int flags);
    void sub_0061bd70();

    ITexture* m_pTexture;
    int m_nLastFrame;
    int m_nMode;
    uint8_t m_pad[0x28];
    float* m_pCurBuf;
    float* m_pPrevBuf;
};

void CWaterProcTex::sub_0061bd70() {
    int frame = g_nFrameCount;
    if (m_nLastFrame == frame) {
        return;
    }
    m_nLastFrame = frame;

    int width = m_pTexture->GetWidth();
    int height = m_pTexture->GetHeight();

    double dt = (g_fDeltaTime < g_fMaxStep) ? g_fDeltaTime : g_fMaxStep;
    double c = dt * g_fWaveSpeed;
    double c2 = c * c;
    float kernel[3][3];
    kernel[0][0] = 0.0f;
    kernel[0][2] = 0.0f;
    kernel[2][0] = 0.0f;
    kernel[2][2] = 0.0f;
    kernel[1][0] = (float)c2;
    kernel[0][1] = (float)c2;
    kernel[2][1] = (float)c2;
    kernel[1][2] = (float)c2;
    kernel[1][1] = 2.0f - 4.0f * (float)c2;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float sum = 0.0f;
            float prev = m_pPrevBuf[y * width + x];
            for (int ky = 0; ky < 3; ++ky) {
                for (int kx = 0; kx < 3; ++kx) {
                    int ny = (y + width + ky - 1) % height;
                    int nx = (x + height + kx - 1) % width;
                    sum += m_pCurBuf[ny * width + nx] * kernel[ky][kx];
                }
            }
            m_pPrevBuf[y * width + x] = sum - prev;
        }
    }

    float* tmp = m_pCurBuf;
    m_pCurBuf = m_pPrevBuf;
    m_pPrevBuf = tmp;

    if (g_bAddDrop) {
        int ry = rand() % height;
        int rx = rand() % width;
        int val = rand() % 32;
        m_pPrevBuf[ry * width + rx] += (float)val;
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float v = m_pCurBuf[y * width + x];
            if (v < 40.0f) v = 40.0f;
            else if (v > 215.0f) v = 215.0f;
            m_pCurBuf[y * width + x] = v;
        }
    }

    uint8_t* pPixels = new uint8_t[height * width];
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            pPixels[y * width + x] = (uint8_t)m_pCurBuf[y * width + x];
        }
    }

    bool bFree = false;
    void* pData;
    if (m_nMode != 0) {
        pData = ProcessPixels(pPixels);
    } else {
        bFree = true;
        pData = ConvertPixels(pPixels, 0);
    }
    m_pTexture->Upload(1, pData);
    if (bFree) {
        delete[] (uint8_t*)pData;
    }
}
