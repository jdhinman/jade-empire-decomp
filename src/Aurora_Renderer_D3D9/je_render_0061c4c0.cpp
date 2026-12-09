// Function: je_render_0061c4c0
// Address:  0x0061c4c0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:17:57.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061c4c0
/*
 * Notes:
 * Generates a per-frame procedural random byte noise grid and uploads the processed or converted texture data to its associated render texture.
 * 
 * Subsystem & Role:
 * Part of the procedural/dynamic texture rendering subsystem (`CNoiseTextureGenerator::UpdateProceduralNoise`). Refreshes a noise texture at most once per render frame by filling an intermediate 8-bit buffer with `rand() % 256` values and dispatching the result to the GPU texture interface.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CNoiseTextureGenerator*` containing:
 *   - `+0x00`: vtable (`+0x14` virtual `ProcessNoiseBuffer(unsigned char*)`)
 *   - `+0x04`: `IProceduralTexture* m_pTexture` (vtable `+0x68` `GetWidth`, `+0x6c` `GetHeight`, `+0xd4` `UploadSurface`)
 *   - `+0x08`: `int m_nLastFrameUpdated` (compared against global `g_nRenderFrameCounter` at `0x76ec5c`)
 *   - `+0x0c`: `int m_bUseVirtualProcessor`
 *   - `+0x38`: `unsigned char* m_pNoiseBuffer`
 *   - `+0x3c`: `void* m_pOutputSurface`
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `m_nLastFrameUpdated == g_nRenderFrameCounter`.
 * 2. Stores `g_nRenderFrameCounter` into `m_nLastFrameUpdated`, then returns early if `m_pOutputSurface` is NULL.
 * 3. Queries `nWidth` and `nHeight` from `m_pTexture` and fills `m_pNoiseBuffer[nY * nWidth + nX] = (unsigned char)(rand() % 256)`.
 * 4. If `m_bUseVirtualProcessor` is non-zero, calls virtual `ProcessNoiseBuffer(m_pNoiseBuffer)` and passes its return value to `m_pTexture->UploadSurface(1, pProcessed)`. Otherwise calls `ConvertNoiseBuffer(m_pNoiseBuffer, m_pOutputSurface)` (`0x61b290`), updates `m_pOutputSurface`, and uploads it.
 * 
 * Edge Cases & Invariants:
 * - Skips the inner/outer fill loops if `nHeight <= 0` or `nWidth <= 0`, still performing the upload call.
 * 
 * Compiler Codegen:
 * MSVC 7.1 converts the signed `rand() % 256` into `and eax, 0x800000ff; jns; dec eax; or eax, -256; inc eax`, strength-reduces `nY * nWidth` via an `ebp += nWidth` induction variable, and decrements the row counter in a 4-byte stack slot (`push ecx`).
 */

extern "C" int rand();

struct IProceduralTexture {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0;
    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual void VC0() = 0; virtual void VC4() = 0; virtual void VC8() = 0; virtual void VCC() = 0;
    virtual void VD0() = 0;
    virtual void UploadSurface(int bForce, void* pData) = 0;
};

extern int g_nRenderFrameCounter;

class CNoiseTextureGenerator {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void* ProcessNoiseBuffer(unsigned char* pNoiseData);

    IProceduralTexture* m_pTexture;
    int m_nLastFrameUpdated;
    int m_bUseVirtualProcessor;
    unsigned char m_pad10[0x28];
    unsigned char* m_pNoiseBuffer;
    void* m_pOutputSurface;

    void* ConvertNoiseBuffer(unsigned char* pNoiseData, void* pPrevSurface);
    void UpdateProceduralNoise();
};

void CNoiseTextureGenerator::UpdateProceduralNoise() {
    if (m_nLastFrameUpdated == g_nRenderFrameCounter) {
        return;
    }
    m_nLastFrameUpdated = g_nRenderFrameCounter;
    if (!m_pOutputSurface) {
        return;
    }

    int nWidth = m_pTexture->GetWidth();
    int nHeight = m_pTexture->GetHeight();
    for (int nY = 0; nY < nHeight; ++nY) {
        for (int nX = 0; nX < nWidth; ++nX) {
            m_pNoiseBuffer[nY * nWidth + nX] = (unsigned char)(rand() % 256);
        }
    }

    if (m_bUseVirtualProcessor) {
        void* pProcessed = ProcessNoiseBuffer(m_pNoiseBuffer);
        m_pTexture->UploadSurface(1, pProcessed);
    } else {
        m_pOutputSurface = ConvertNoiseBuffer(m_pNoiseBuffer, m_pOutputSurface);
        m_pTexture->UploadSurface(1, m_pOutputSurface);
    }
}
