// Function: je_render_0061a650
// Address:  0x0061a650 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:59:29.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a650
/*
 * Notes:
 * `CProceduralTextureEffect::InitializeSimulationBuffers` (at `0x0061a650`, 279 bytes) initializes the double-buffered floating-point simulation grids used by a procedural texture effect (such as dynamic water/fire/ripple heightfields) in the Aurora D3D9 renderer.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CProceduralTextureEffect*`):
 *   - `+0x00`: vtable pointer, with `FreeWorkingBuffers()` at slot 6 (`+0x18`).
 *   - `+0x04`: `CRenderTexture* m_pTexture` — target texture whose dimensions (`GetWidth` vfunc `+0x68`, `GetHeight` vfunc `+0x6c`), pixel stride (`GetBytesPerPixel` vfunc `+0x70`), and CPU pixel buffer (`GetPixelData` vfunc `+0x54`) drive buffer sizing and initial seeding.
 *   - `+0x0c`: `void* m_pAllocatedData` — non-null guard indicating previously allocated working buffers that must be released via virtual `FreeWorkingBuffers()` before reallocating.
 *   - `+0x38`: `float* m_pFrontBuffer` — primary `nWidth * nHeight` float grid.
 *   - `+0x3c`: `float* m_pBackBuffer` — secondary `nWidth * nHeight` float grid.
 * 
 * ### Algorithm & Side Effects
 * 1. Queries `nWidth` and `nHeight` from `m_pTexture` and computes `nCount = nHeight * nWidth`.
 * 2. If `m_pAllocatedData` is non-null, invokes virtual `FreeWorkingBuffers()`.
 * 3. Allocates two `float[nCount]` arrays for `m_pFrontBuffer` and `m_pBackBuffer` via `operator new[]` (`0x6b27aa`).
 * 4. Fetches `pPixels = m_pTexture->GetPixelData()` and iterates over `(y, x)` for `0 <= y < nHeight`, `0 <= x < nWidth`:
 *    - Sets `m_pBackBuffer[nIdx] = 127.0f` (`0x42fe0000`).
 *    - Seeds `m_pFrontBuffer[nIdx]` from `(float)pPixels[m_pTexture->GetBytesPerPixel() * nIdx]` if `pPixels != NULL`, otherwise `127.0f`.
 *    - Immediately overwrites `m_pFrontBuffer[nIdx]` with `(float)(rand() % 256)` (`0x6b2cc3`), an original engine quirk that replaces the pixel seed with uniform `[0, 255]` noise.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` converts `nHeight * nWidth * 4` via `shl eax, 2`, strength-reduces the inner `x` loop using a byte-offset index (`edi`, `+4` per iteration) and countdown counter (`ebp`), and compiles signed `rand() % 256` into the standard `and eax, 0x800000ff; jns; dec; or 0xffffff00; inc` sequence.
 */

#include "je_common.h"

extern "C" int32_t __cdecl rand();

class CRenderTexture {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {}
    virtual uint8_t* GetPixelData() { return 0; }
    virtual void V16() {} virtual void V17() {} virtual void V18() {} virtual void V19() {}
    virtual int32_t GetWidth() { return 0; }
    virtual int32_t GetHeight() { return 0; }
    virtual int32_t GetBytesPerPixel() { return 0; }
};

class CProceduralTextureEffect {
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void V02() {}
    virtual void V03() {}
    virtual void V04() {}
    virtual void V05() {}
    virtual void FreeWorkingBuffers() {}

    CRenderTexture* m_pTexture;
    uint32_t m_nField08;
    void* m_pAllocatedData;
    uint8_t m_pad10[0x28];
    float* m_pFrontBuffer;
    float* m_pBackBuffer;

    void InitializeSimulationBuffers();
};

void CProceduralTextureEffect::InitializeSimulationBuffers() {
    int32_t nWidth = m_pTexture->GetWidth();
    int32_t nHeight = m_pTexture->GetHeight();
    int32_t nCount = nHeight * nWidth;

    if (m_pAllocatedData) {
        FreeWorkingBuffers();
    }

    m_pFrontBuffer = new float[nCount];
    m_pBackBuffer = new float[nCount];

    uint8_t* pPixels = m_pTexture->GetPixelData();
    for (int32_t y = 0; y < nHeight; ++y) {
        for (int32_t x = 0; x < nWidth; ++x) {
            int32_t nIdx = y * nWidth + x;
            m_pBackBuffer[nIdx] = 127.0f;
            if (pPixels) {
                m_pFrontBuffer[nIdx] = (float)pPixels[m_pTexture->GetBytesPerPixel() * nIdx];
            } else {
                m_pFrontBuffer[nIdx] = 127.0f;
            }
            m_pFrontBuffer[nIdx] = (float)(rand() % 256);
        }
    }
}
