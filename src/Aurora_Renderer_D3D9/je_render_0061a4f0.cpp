// Function: je_render_0061a4f0
// Address:  0x0061a4f0 (348 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:31:16.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a4f0
/*
 * Notes:
 * CRippleGridEffect::AllocateSimulationBuffers (Aurora_Renderer_D3D9.cpp, 0x0061a4f0, 348 bytes) allocates and initializes the floating-point heightfield simulation arrays and byte-sized texture scratch buffers for a water/surface ripple effect.
 * 
 * Key struct fields (CRippleGridEffect):
 * - m_pTexture (+0x04): CTextureSurface* providing GetWidth() (vtable +0x68) and GetHeight() (vtable +0x6C).
 * - m_pActiveBuffer (+0x0C): Non-null when an existing simulation grid is live and must be freed first via virtual ReleaseGrid() (vtable +0x18).
 * - m_nGridWidth (+0x38), m_nGridHeight (+0x3C): Simulation grid dimensions.
 * - m_pfCurrentHeights (+0x40), m_pfScratchHeights (+0x44), m_pfVelocityField (+0x48): Three float arrays of size m_nGridWidth * m_nGridHeight.
 * - m_nActiveIndex (+0x4C), m_nSwapIndex (+0x50): Ping-pong buffer indices reset to 0.
 * - m_pTexBufferA (+0x5C), m_pTexBufferB (+0x60): Two byte buffers sized to texture width * height.
 * - m_nFrameStep (+0x64): Frame step counter reset to 0 at entry.
 * 
 * Algorithm and side effects:
 * 1. Computes nCells = m_nGridWidth * m_nGridHeight and resets m_nFrameStep to 0. If m_pActiveBuffer is non-null, calls ReleaseGrid().
 * 2. Allocates m_pfVelocityField, m_pfCurrentHeights, and m_pfScratchHeights via operator new[](nCells * 4).
 * 3. Nested y/x loop zeroes every m_pfVelocityField[y * nWidth + x] to 0.0f and initializes every m_pfCurrentHeights[y * nWidth + x] to 127.0f (neutral midpoint height 0x42fe0000).
 * 4. Queries m_pTexture->GetWidth() and m_pTexture->GetHeight() sequentially, allocates m_pTexBufferA and m_pTexBufferB of size nTexWidth * nTexHeight bytes, and resets m_nActiveIndex and m_nSwapIndex to 0.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 /O2, the inner x loop automatically unrolls 4x with a scalar tail loop. Storing GetWidth() and GetHeight() into separate locals before multiplying ensures GetWidth() (+0x68) is evaluated before GetHeight() (+0x6C), reloads m_pTexture from [esi+0x4] across the virtual call, and keeps edi free for the texture byte count.
 */

class CTextureSurface {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual int GetWidth();  // +0x68 (slot 26)
    virtual int GetHeight(); // +0x6C (slot 27)
};

class CRippleGridEffect {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void ReleaseGrid(); // +0x18 (slot 6)

    CTextureSurface* m_pTexture; // +0x04
    uint32_t m_pad08;
    void* m_pActiveBuffer;       // +0x0C
    uint32_t m_pad10[(0x38 - 0x10) / 4];
    int m_nGridWidth;            // +0x38
    int m_nGridHeight;           // +0x3C
    float* m_pfCurrentHeights;   // +0x40
    float* m_pfScratchHeights;   // +0x44
    float* m_pfVelocityField;    // +0x48
    int m_nActiveIndex;          // +0x4C
    int m_nSwapIndex;            // +0x50
    uint32_t m_pad54[2];
    uint8_t* m_pTexBufferA;      // +0x5C
    uint8_t* m_pTexBufferB;      // +0x60
    int m_nFrameStep;            // +0x64

    void AllocateSimulationBuffers();
};

void CRippleGridEffect::AllocateSimulationBuffers()
{
    m_nFrameStep = 0;
    int nHeight = m_nGridHeight;
    int nWidth = m_nGridWidth;
    int nCells = nWidth * nHeight;

    if (m_pActiveBuffer != 0) {
        ReleaseGrid();
    }

    m_pfVelocityField = new float[nCells];
    m_pfCurrentHeights = new float[nCells];
    m_pfScratchHeights = new float[nCells];

    for (int y = 0; y < nHeight; ++y) {
        for (int x = 0; x < nWidth; ++x) {
            m_pfVelocityField[y * nWidth + x] = 0.0f;
            m_pfCurrentHeights[y * nWidth + x] = 127.0f;
        }
    }

    int nTexWidth = m_pTexture->GetWidth();
    int nTexHeight = m_pTexture->GetHeight();
    int nTexBytes = nTexWidth * nTexHeight;
    m_pTexBufferA = new uint8_t[nTexBytes];
    m_pTexBufferB = new uint8_t[nTexBytes];
    m_nActiveIndex = 0;
    m_nSwapIndex = 0;
}
