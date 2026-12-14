// Function: je_render_0061ab00
// Address:  0x0061ab00 (282 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:17:40.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ab00
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer procedural water-ripple heightfield initializer (`CWaterRippleEffect::InitHeightField`). Queries the target texture dimensions, releases any prior allocations if active, allocates three float simulation buffers plus an 8-bit pixel output buffer, seeds a radial sine-wave initial height distribution across the simulation grid, and runs two simulation steps to prime the ripple state.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CWaterRippleEffect` instance.
 *   - `+0x04`: `CAurTexture* m_pTexture` (virtual `GetWidth()` at `+0x68`, `GetHeight()` at `+0x6C`).
 *   - `+0x0C`: `void* m_pAllocatedFlag` (if non-null, triggers virtual `ReleaseResources()` at vtable `+0x18`).
 *   - `+0x38`: `int m_nGridWidth`, `+0x3C`: `int m_nGridHeight`.
 *   - `+0x40`: `float* m_pfWorkBuf`, `+0x44`: `float* m_pfPrevHeight`, `+0x48`: `float* m_pfCurrHeight`.
 *   - `+0x4C`: `int m_nStepIndex` (reset to `0`), `+0x50`: `unsigned char* m_pPixelBuf`.
 *   - Virtual `StepSimulation()` at vtable `+0x1C` (invoked twice, second via tail-jump).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nTexPixels = m_pTexture->GetHeight() * m_pTexture->GetWidth()` and `nGridSize = m_nGridHeight * m_nGridWidth`.
 * 2. Clears `m_nStepIndex = 0`, calls `ReleaseResources()` if `m_pAllocatedFlag != NULL`, and allocates `m_pfPrevHeight`, `m_pfCurrHeight`, `m_pfWorkBuf` (`float[nGridSize]`), and `m_pPixelBuf` (`unsigned char[nTexPixels]`).
 * 3. For each grid cell `(x, y)`, maps to normalized `[-1, 1]` coordinates `(fx, fy)`, zeros `m_pfCurrHeight[y * W + x]`, and sets `m_pfPrevHeight[y * W + x] = sin((1.0f - sqrt(fy^2 + fx^2)) * PI) * 127.0f`.
 * 4. Calls `StepSimulation()` twice to advance the initial wave state.
 * 
 * Compiler Codegen Details:
 * - Computing `nGridSize` before `nTexPixels = nTexH * nTexW` assigns `edi` to `nGridSize` and `ebx` to `nTexPixels`, while zeroing `m_pfCurrHeight` after computing `fy` matches the exact x87 hoisting of `fild y` outside the inner `x` loop.
 */

#include <math.h>

class CAurTexture {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual int GetWidth();
    virtual int GetHeight();
};

class CWaterRippleEffect {
public:
    CAurTexture* m_pTexture;
    unsigned char m_pad08[0x04];
    void* m_pAllocatedFlag;
    unsigned char m_pad10[0x28];
    int m_nGridWidth;
    int m_nGridHeight;
    float* m_pfWorkBuf;
    float* m_pfPrevHeight;
    float* m_pfCurrHeight;
    int m_nStepIndex;
    unsigned char* m_pPixelBuf;

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05();
    virtual void ReleaseResources();
    virtual void StepSimulation();

    void InitHeightField();
};

void CWaterRippleEffect::InitHeightField() {
    int nTexW = m_pTexture->GetWidth();
    int nTexH = m_pTexture->GetHeight();
    int nGridSize = m_nGridHeight * m_nGridWidth;
    int nTexPixels = nTexH * nTexW;
    m_nStepIndex = 0;
    if (m_pAllocatedFlag != 0) {
        ReleaseResources();
    }
    m_pfPrevHeight = new float[nGridSize];
    m_pfCurrHeight = new float[nGridSize];
    m_pfWorkBuf = new float[nGridSize];
    m_pPixelBuf = new unsigned char[nTexPixels];
    for (int y = 0; y < m_nGridHeight; y++) {
        for (int x = 0; x < m_nGridWidth; x++) {
            float fx = ((float)x / (float)m_nGridWidth) * 2.0f - 1.0f;
            float fy = ((float)y / (float)m_nGridHeight) * 2.0f - 1.0f;
            m_pfCurrHeight[y * m_nGridWidth + x] = 0.0f;
            float fDist = (float)sqrt(fy * fy + fx * fx);
            m_pfPrevHeight[y * m_nGridWidth + x] = (float)sin((1.0f - fDist) * 3.1415927f) * 127.0f;
        }
    }
    StepSimulation();
    StepSimulation();
}
