// Function: je_render_0061a890
// Address:  0x0061a890 (617 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:55.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a890
/*
 * Notes:
 * Purpose: Updates a procedural cellular-automaton (Conway's Game of Life with fading trails) D3D9 texture in Aurora_Renderer_D3D9.cpp. The method is throttled to run at most once every 5 frames (early return when m_nLastUpdate > g_nFrameCount - 5). When active, it queries texture dimensions and bytes-per-pixel via CAuroraTexture virtual methods at vtable offsets +0x68 (GetWidth), +0x6c (GetHeight), and +0x70 (GetBytesPerPixel), copies the live pixel buffer into a temporary heap buffer, computes wrapped 3x3 toroidal neighbor counts on channel 0, applies standard B3/S23 Game of Life rules with +4 brightness ramp (clamped to 255) on channels 1-2 for live cells and a 0x80 initial glow decaying by -4 per step (clamped to 0) on channel 2 for dead cells, uploads the updated buffer via vtable +0xd4 (Update(1, m_pPixelData)), and frees the scratch copy.
 * 
 * Struct Offsets (CProceduralTexture, __thiscall in ECX, 0x3c local frame): +0x00 vtable pointer; +0x04 CAuroraTexture* m_pTexture; +0x08 int m_nLastUpdate (last frame counter updated); +0x38 uint8_t* m_pPixelData (CPU-side pixel buffer).
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale: Computing `int offset = (ny * width + nx) * bpp` before the `dx == 0 && dy == 0` branch avoids hoisting the byte load ahead of `test ecx, ecx` while preserving CSE of `ny * width` across the unrolled `dx` loop (-1, 0, +1). Using a default-false `bool bAlive` with nested `if` blocks produces the exact `cmp eax, 3; jmp L121; cmp [esp+0x14], 3; jne L136` branch structure and places the alive path before the dead path so MSVC tail-merges `pixel[2] = al` (`jmp L155`). Declaring `int dy` outside the `dy` loop and indexing `m_pPixelData[idx + dy]` in the alive branch matches L128 (`movzx eax, BYTE PTR [eax+ecx*1]` where `ecx == 2` upon exiting `for (dy = -1; dy <= 1; ++dy)`), explaining why channel 2 is read via register `ecx` rather than an immediate `+0x2` displacement. Loading `int blue = m_pPixelData[idx + 2]` before `if (blue - 4 < 0)` emits `movzx eax, [eax+2]; lea ecx, [eax-4]; test ecx, ecx; jge; ...; sub al, 4` instead of a branchless `sets/and` clamp.
 * 
 * Edge Cases: If width <= 0 or height <= 0, the nested loops are skipped cleanly while still allocating/copying 0 bytes, calling Update(1, m_pPixelData), and freeing the copy. For bpp <= 2, channel 2 reads are guarded by `bpp > 2`, and `memcpy(&m_pPixelData[idx], pixel, bpp)` writes only `bpp` bytes; note that channel 3 (alpha) is initialized once to 0xff before the loops.
 */

#include "je_common.h"
#include <stdlib.h>
#include <string.h>

extern int g_nFrameCount;

struct CAuroraTexture {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual int GetWidth();
    virtual int GetHeight();
    virtual int GetBytesPerPixel();
    virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0();
    virtual void Update(int bFlag, uint8_t* pData);
};

struct CProceduralTexture {
    void* m_vtable;
    CAuroraTexture* m_pTexture;
    int m_nLastUpdate;
    uint8_t m_pad[0x2c];
    uint8_t* m_pPixelData;

    void sub_0061a890();
};

void CProceduralTexture::sub_0061a890() {
    if (m_nLastUpdate > g_nFrameCount - 5) {
        return;
    }
    m_nLastUpdate = g_nFrameCount;

    uint8_t pixel[4];
    pixel[0] = 0;
    pixel[1] = 0;
    pixel[2] = 0;
    pixel[3] = 0xff;

    int width = m_pTexture->GetWidth();
    int height = m_pTexture->GetHeight();
    int bpp = m_pTexture->GetBytesPerPixel();

    int size = width * height * bpp;
    uint8_t* pCopy = (uint8_t*)malloc(size);
    memcpy(pCopy, m_pPixelData, size);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int neighbors = 0;
            int center = 0;
            int dy;
            for (dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = (x + dx + width) % width;
                    int ny = (y + dy + height) % height;
                    int offset = (ny * width + nx) * bpp;
                    if (dx == 0 && dy == 0) {
                        center = pCopy[offset];
                    } else if (pCopy[offset] > 0) {
                        ++neighbors;
                    }
                }
            }

            int idx = (y * width + x) * bpp;
            bool bAlive = false;
            if (center != 0) {
                if (neighbors == 2 || neighbors == 3) bAlive = true;
            } else {
                if (neighbors == 3) bAlive = true;
            }
            if (bAlive) {
                int c = 0;
                if (bpp > 2) {
                    c = m_pPixelData[idx + dy] + 4;
                    if (c > 255) {
                        c = 255;
                    }
                }
                pixel[0] = 0xff;
                pixel[1] = (uint8_t)c;
                pixel[2] = (uint8_t)c;
            } else {
                pixel[0] = 0;
                pixel[1] = 0;
                if (m_pPixelData[idx] != 0) {
                    pixel[2] = 0x80;
                } else if (bpp > 2) {
                    int blue = m_pPixelData[idx + 2];
                    if (blue - 4 < 0) {
                        pixel[2] = 0;
                    } else {
                        pixel[2] = (uint8_t)(blue - 4);
                    }
                }
            }
            memcpy(&m_pPixelData[idx], pixel, bpp);
        }
    }

    m_pTexture->Update(1, m_pPixelData);
    free(pCopy);
}
