// Function: je_render_00619c80
// Address:  0x00619c80 (561 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:33:29.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619c80
/*
 * Notes:
 * BlurImage (VA 0x00619c80, Aurora_Renderer_D3D9.cpp) applies a wrapping 5-tap 3x3 bit-shift blur filter in-place to an 8-bit single-channel texture buffer (pImg, nWidth, nHeight).
 * 
 * Scratch buffer management: maintains three function-local static variables—s_pTemp (allocated via new uint8_t[nWidth * nHeight] under SEH guard), s_nHeight, and s_nWidth. If subsequent calls pass different dimensions, frees and reallocates s_pTemp to fit, then zeroes it via memset.
 * 
 * Convolution kernel: iterates over every pixel (y, x) and loops ky from -1 to 1 (computing wrapped sy = (y + nHeight + ky) % nHeight once per row) and kx from -1 to 1, skipping the four corner taps (kx != 0 && (ky == -1 || ky == 1)). For each active tap, wraps sx = (x + nWidth + kx) % nWidth and accumulates pImg[sy * nWidth + sx] >> g_aBlurShift[ky + 1][kx + 1] into s_pTemp[y * nWidth + x].
 * 
 * Output: copies the blurred result from s_pTemp back into pImg via memcpy. Modders working on procedural textures, lightmaps, or water/shadow masks can tune blur falloff by editing the 3x3 shift table g_aBlurShift.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void* __cdecl memset(void* pDst, int nVal, uint32_t nSize);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, uint32_t nSize);

extern uint8_t g_aBlurShift[3][3];

void __cdecl BlurImage(uint8_t* pImg, int32_t nWidth, int32_t nHeight) {
    static uint8_t* s_pTemp = new uint8_t[nWidth * nHeight];
    static int32_t s_nHeight = nHeight;
    static int32_t s_nWidth = nWidth;

    if (s_nHeight != nHeight || s_nWidth != nWidth) {
        delete[] s_pTemp;
        s_pTemp = new uint8_t[nWidth * nHeight];
        s_nHeight = nHeight;
        s_nWidth = nWidth;
    }

    memset(s_pTemp, 0, nWidth * nHeight);

    for (int32_t y = 0; y < nHeight; ++y) {
        for (int32_t x = 0; x < nWidth; ++x) {
            for (int32_t ky = -1; ky < 2; ++ky) {
                int32_t sy = (y + nHeight + ky) % nHeight;
                for (int32_t kx = -1; kx < 2; ++kx) {
                    if (kx != 0 && (ky == -1 || ky == 1)) {
                        continue;
                    }
                    int32_t sx = (x + nWidth + kx) % nWidth;
                    s_pTemp[y * nWidth + x] += pImg[sy * nWidth + sx] >> g_aBlurShift[ky + 1][kx + 1];
                }
            }
        }
    }

    memcpy(pImg, s_pTemp, nWidth * nHeight);
}
