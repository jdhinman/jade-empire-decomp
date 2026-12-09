// Function: je_crt_00640db0
// Address:  0x00640db0 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:51:33.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640db0
/*
 * Notes:
 * CTextureTgaResource::ValidateAndTagBuffer validates a loaded TGA resource's bit depth and pixel buffer capacity, appends a 6-byte resource trailer directly past the pixel payload, and marks the texture resource initialized.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CTextureTgaResource`, holding `CResTgaData* m_pTgaData` at `+0x8` and `int m_bInitialized` at `+0x1c`.
 * - `CResTgaData` exposes virtual `IsLoaded()` at vtable `+0x4` (slot 1) and virtual `FreeData()` at vtable `+0x18` (slot 6), plus non-virtual `GetDimensions`, `GetPixelBuffer`, and `GetBufferSize`.
 * - Packed 6-byte `SImageTrailer` (`#pragma pack(push, 1)`): `unsigned short m_nMarker` (`+0x0`) and `void* m_pOwner` (`+0x2`).
 * 
 * Algorithm & Side Effects:
 * - Returns `0` immediately if `!m_pTgaData->IsLoaded()`.
 * - Queries width, height, and bits-per-pixel into stack locals (`sub esp, 0xc`); if `nBitsPerPixel` is not 8, 24, or 32, calls `m_pTgaData->FreeData()` and returns `0`.
 * - Obtains `pPixels = m_pTgaData->GetPixelBuffer()` and computes `nRequiredBytes = (nBitsPerPixel >> 3) * nWidth * nHeight`. If `pPixels == 0` or `m_pTgaData->GetBufferSize() < nRequiredBytes`, frees data and returns `0`.
 * - Writes `m_pOwner = this` and `m_nMarker = 3` at `pPixels + nRequiredBytes + 4`, sets `m_bInitialized = 1`, and returns `1`.
 * 
 * Compiler Codegen:
 * - Recomputing `nBytesPerPixel * nWidth * nHeight` for the trailer pointer matches the exact two `imul` pairs and 70-instruction layout.
 */

#include "je_common.h"

#pragma pack(push, 1)
struct SImageTrailer {
    unsigned short m_nMarker;
    void* m_pOwner;
};
#pragma pack(pop)

class CResTgaData {
public:
    virtual ~CResTgaData();
    virtual int IsLoaded();
    virtual void OnAcquire();
    virtual void OnRelease();
    virtual void OnReset();
    virtual void OnFlush();
    virtual void FreeData();

    void GetDimensions(int* pWidth, int* pHeight, unsigned char* pBitsPerPixel);
    unsigned char* GetPixelBuffer();
    unsigned int GetBufferSize();
};

class CTextureTgaResource {
public:
    int ValidateAndTagBuffer();

    unsigned char m_padA[0x8];
    CResTgaData* m_pTgaData;
    unsigned char m_padB[0x10];
    int m_bInitialized;
};

int CTextureTgaResource::ValidateAndTagBuffer() {
    if (!m_pTgaData->IsLoaded()) {
        return 0;
    }

    unsigned char nBitsPerPixel;
    int nWidth;
    int nHeight;
    m_pTgaData->GetDimensions(&nWidth, &nHeight, &nBitsPerPixel);

    if (nBitsPerPixel != 8 && nBitsPerPixel != 24 && nBitsPerPixel != 32) {
        m_pTgaData->FreeData();
        return 0;
    }

    unsigned char* pPixels = m_pTgaData->GetPixelBuffer();
    unsigned int nBytesPerPixel = nBitsPerPixel >> 3;
    unsigned int nRequiredBytes = nBytesPerPixel * nWidth * nHeight;
    if (pPixels == 0 || m_pTgaData->GetBufferSize() < nRequiredBytes) {
        m_pTgaData->FreeData();
        return 0;
    }

    SImageTrailer* pTrailer = (SImageTrailer*)(pPixels + (nBytesPerPixel * nWidth * nHeight) + 4);
    pTrailer->m_pOwner = this;
    pTrailer->m_nMarker = 3;
    m_bInitialized = 1;
    return 1;
}
