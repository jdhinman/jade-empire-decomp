// Function: je_render_005db640
// Address:  0x005db640 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:13:38.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db640
/*
 * Notes:
 * Locks a Direct3D 9 texture surface and builds a 1-bit-per-pixel transparency bitmask array from its 16-bit texels.
 * 
 * Subsystem & Role:
 * Part of the rendering/UI texture mask subsystem (`CRenderMaskTexture::BuildTransparencyBitmask`). Extracts a compact packed bitmask representing transparent (zero-valued) texels from a 16-bit hardware texture for fast hit-testing or masking without keeping the GPU surface locked.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderMaskTexture*` with `IDirect3DTexture9* m_pTexture` at `+0x04`, `int m_nWidth` at `+0x08`, and `int m_nHeight` at `+0x0c`.
 * - `ppRowBitmasks`: `unsigned int**` array of `m_nHeight` row pointers, each pointing to packed 32-bit bitmask words (`ceil(m_nWidth / 32)` DWORDs per row).
 * 
 * Algorithm & Side Effects:
 * 1. Caches `m_pTexture` in a local pointer and returns early if NULL.
 * 2. Calls `IDirect3DTexture9::LockRect` (vtable `+0x4c`) on mip level 0 with `pRect = NULL` and `Flags = 0` to obtain `D3DLOCKED_RECT` (`Pitch` and `pBits`).
 * 3. Divides `lockedRect.Pitch` by 2 via signed right shift (`>>= 1`) to convert byte stride into 16-bit pixel stride.
 * 4. Iterates `nY` in `[0, m_nHeight)` and `nX` in `[0, m_nWidth)`: if `pPixels[nY * pitchWords + nX] == 0`, sets bit `(nX & 31)` in `ppRowBitmasks[nY][nX >> 5]`; otherwise clears that bit.
 * 5. Calls `IDirect3DTexture9::UnlockRect` (vtable `+0x50`) on mip level 0.
 * 
 * Edge Cases & Invariants:
 * - Non-positive `m_nHeight` or `m_nWidth` skips the corresponding loop while still balancing `LockRect` and `UnlockRect`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 caches `m_pTexture` in `ebp` and spills it to the `0x10`-byte stack frame because the inner bit-shift loop reuses `ebp` for the `1 << (nX & 31)` bitmask.
 */

struct SD3DLockedRect {
    int m_nPitch;
    void* m_pBits;
};

struct ID3DTexture9Stub {
    virtual long __stdcall V00() = 0;
    virtual long __stdcall V04() = 0;
    virtual long __stdcall V08() = 0;
    virtual long __stdcall V0C() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1C() = 0;
    virtual long __stdcall V20() = 0;
    virtual long __stdcall V24() = 0;
    virtual long __stdcall V28() = 0;
    virtual long __stdcall V2C() = 0;
    virtual long __stdcall V30() = 0;
    virtual long __stdcall V34() = 0;
    virtual long __stdcall V38() = 0;
    virtual long __stdcall V3C() = 0;
    virtual long __stdcall V40() = 0;
    virtual long __stdcall V44() = 0;
    virtual long __stdcall V48() = 0;
    virtual long __stdcall LockRect(unsigned int nLevel, SD3DLockedRect* pLockedRect, const void* pRect, unsigned int nFlags) = 0;
    virtual long __stdcall UnlockRect(unsigned int nLevel) = 0;
};

class CRenderMaskTexture {
public:
    unsigned char m_pad00[4];
    ID3DTexture9Stub* m_pTexture;
    int m_nWidth;
    int m_nHeight;

    void BuildTransparencyBitmask(unsigned int** ppRowBitmasks);
};

void CRenderMaskTexture::BuildTransparencyBitmask(unsigned int** ppRowBitmasks) {
    ID3DTexture9Stub* pTexture = m_pTexture;
    if (pTexture) {
        SD3DLockedRect lockedRect;
        pTexture->LockRect(0, &lockedRect, 0, 0);
        unsigned short* pPixels = (unsigned short*)lockedRect.m_pBits;
        lockedRect.m_nPitch >>= 1;
        for (int nY = 0; nY < m_nHeight; ++nY) {
            for (int nX = 0; nX < m_nWidth; ++nX) {
                if (pPixels[nY * lockedRect.m_nPitch + nX] == 0) {
                    ppRowBitmasks[nY][nX >> 5] |= (1 << (nX & 31));
                } else {
                    ppRowBitmasks[nY][nX >> 5] &= ~(1 << (nX & 31));
                }
            }
        }
        pTexture->UnlockRect(0);
    }
}
