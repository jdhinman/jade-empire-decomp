// Function: je_render_005f3150
// Address:  0x005f3150 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:44:45.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3150
/*
 * Notes:
 * CProceduralNoise::GenerateNoiseGrid16 synthesizes a 16x16 multi-octave procedural value-noise float grid by summing five octaves of block-constant random samples. Parameters: implicit this pointer in ecx (unused) and float* pGrid pointing to a 256-float (1024-byte) output buffer. It first clears pGrid to zero via memset(pGrid, 0, 0x400) (emitted as rep stosd with ecx = 0x100). An outer octave loop halves nBlockSize from 16 down to 1 (16, 8, 4, 2, 1), scaling the integer amplitude bound nMaxAmp = 500 / (16 / nBlockSize). For each nBlockSize x nBlockSize tile covering the 16x16 grid, it draws a random float sample (float)(rand() % nMaxAmp) * 0.001f and adds it to every cell pGrid[y * 16 + x] within the tile. MSVC 7.1 /O2 automatically unrolls the innermost x loop by 4x with a scalar cleanup tail.
 */

extern "C" int rand();
extern "C" void* memset(void* pDst, int nVal, unsigned int nSize);

struct CProceduralNoise {
    void GenerateNoiseGrid16(float* pGrid);
};

void CProceduralNoise::GenerateNoiseGrid16(float* pGrid) {
    memset(pGrid, 0, 0x400);
    for (int nBlockSize = 16; nBlockSize >= 1; nBlockSize /= 2) {
        for (int nRow = 0, nRowEnd = nBlockSize; nRowEnd <= 16; nRow = nRowEnd, nRowEnd += nBlockSize) {
            for (int nCol = 0, nColEnd = nBlockSize; nColEnd <= 16; nCol = nColEnd, nColEnd += nBlockSize) {
                float fSample = (float)(rand() % (500 / (16 / nBlockSize))) * 0.001f;
                for (int y = nRow; y < nRowEnd; ++y) {
                    for (int x = nCol; x < nColEnd; ++x) {
                        pGrid[y * 16 + x] += fSample;
                    }
                }
            }
        }
    }
}
