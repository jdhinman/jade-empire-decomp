// Function: je_render_0061a770
// Address:  0x0061a770 (282 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:09:39.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a770
/*
 * Notes:
 * CProceduralTextureEffect::InitializeNoiseBuffer allocates a double-buffer copy of an Aurora procedural texture and populates both the live texture buffer and the backing buffer with randomized binary spark pixels (`rand() % 100 > 60`).
 * 
 * Parameters and struct layout:
 * - `this` (`CProceduralTextureEffect*`, ECX): procedural texture effect holding `CAuroraTexture* m_pTexture` at `+0x04` and `unsigned char* m_pBackBuffer` at `+0x38`.
 * - `CAuroraTexture`: virtual getters at vtable `+0x54` (`GetPixelBuffer`), `+0x68` (`GetWidth`), `+0x6C` (`GetHeight`), and `+0x70` (`GetBytesPerPixel`).
 * 
 * Algorithm and side effects:
 * 1. Initializes a 4-byte RGBA/BGRA local pixel template `{ 0, 0, 0, 0xFF }`.
 * 2. Queries texture dimensions (`nWidth`, `nHeight`, `nBytesPerPixel`) and live pixel buffer pointer `pTexData` through `m_pTexture`'s vtable.
 * 3. Allocates `m_pBackBuffer = new unsigned char[nBytesPerPixel * nHeight * nWidth]`.
 * 4. Iterates `y = 0 .. nHeight - 1`, `x = 0 .. nWidth - 1`: resets `pixel = { 0, 0, 0, 0xFF }`, sets `pixel[0] = 0xFF` whenever `(rand() % 100) > 60` (~39% density), and copies `nBytesPerPixel` bytes into both `pTexData + nOffset` and `m_pBackBuffer + nOffset`.
 * 
 * Compiler codegen notes:
 * - Writing the 4-byte array assignments inside the inner loop lets MSVC 7.1 hoist `pixel[1..3]` cleanly to the outer `y` loop header while keeping `pixel[0] = 0` inside the inner `x` loop, matching the exact `sub esp, 0x20` frame and register schedule.
 * - Under `/O2 /Oi`, both `memcpy` calls inline to `rep movsd` / `rep movsb`, and the 2D byte offset is strength-reduced to row-stride (`nBytesPerPixel * nWidth`) and column-stride (`nBytesPerPixel`) induction variables.
 */

typedef signed int int32_t;
typedef unsigned int size_t;

extern "C" {
    int32_t __cdecl rand();
    void* __cdecl memcpy(void* dst, const void* src, size_t count);
}

class CAuroraTexture {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual unsigned char* GetPixelBuffer();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual int32_t GetWidth();
    virtual int32_t GetHeight();
    virtual int32_t GetBytesPerPixel();
};

class CProceduralTextureEffect {
public:
    unsigned char m_pad00[0x04];
    CAuroraTexture* m_pTexture;
    unsigned char m_pad08[0x30];
    unsigned char* m_pBackBuffer;

    void InitializeNoiseBuffer();
};

void CProceduralTextureEffect::InitializeNoiseBuffer() {
    unsigned char pixel[4];
    pixel[0] = 0;
    pixel[1] = 0;
    pixel[2] = 0;
    pixel[3] = 0xFF;

    int32_t nWidth = m_pTexture->GetWidth();
    int32_t nHeight = m_pTexture->GetHeight();
    int32_t nBytesPerPixel = m_pTexture->GetBytesPerPixel();
    unsigned char* pTexData = m_pTexture->GetPixelBuffer();

    m_pBackBuffer = new unsigned char[nBytesPerPixel * nHeight * nWidth];

    for (int32_t y = 0; y < nHeight; ++y) {
        for (int32_t x = 0; x < nWidth; ++x) {
            pixel[0] = 0;
            pixel[1] = 0;
            pixel[2] = 0;
            pixel[3] = 0xFF;
            if ((rand() % 100) > 60) {
                pixel[0] = 0xFF;
            }
            int32_t nOffset = (y * nWidth + x) * nBytesPerPixel;
            memcpy(pTexData + nOffset, pixel, nBytesPerPixel);
            memcpy(m_pBackBuffer + nOffset, pixel, nBytesPerPixel);
        }
    }
}
