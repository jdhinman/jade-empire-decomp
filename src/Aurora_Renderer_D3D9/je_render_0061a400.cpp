// Function: je_render_0061a400
// Address:  0x0061a400 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:21:35.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a400
/*
 * Notes:
 * CNoiseTextureGenerator::Generate2DNoise(uint8_t* pDestBuffer, int32_t nSize) (0x0061a400, 240 bytes) synthesizes an nSize x nSize 8-bit procedural multi-octave 2D Perlin/value noise texture into pDestBuffer in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Helpers:
 * - this (ecx): unused CNoiseTextureGenerator instance (callee-cleaned ret 0x8).
 * - pDestBuffer (stack +0x4): output nSize * nSize grayscale byte buffer.
 * - nSize (stack +0x8 -> edi): width and height of the square texture in texels.
 * - GenerateNoiseOctave (0x006199b0, cdecl): allocates and populates a single noise octave grid for (nFrequency, fAmplitude).
 * - SampleNoiseOctaves (0x00619a10, cdecl): evaluates and sums all octaves at texel (y, x) with base frequency 4, octave count nOctaves, and texture dimension nSize, returning a uint8_t intensity.
 * 
 * Algorithm & Side Effects:
 * 1. Starts with base frequency 4, amplitude 1.0f, and nOctaves = 1; increments nOctaves while (4 << nOctaves) <= nSize.
 * 2. Allocates float** ppOctaves = new float*[nOctaves] via operator new (0x006b27aa) and fills each octave via GenerateNoiseOctave(nFrequency, fAmplitude), halving fAmplitude (* 0.5f) and doubling nFrequency each octave.
 * 3. Loops y = 0..nSize-1 and x = 0..nSize-1, writing SampleNoiseOctaves(ppOctaves, y, x, 4, nOctaves, nSize) into pDestBuffer[y * nSize + x].
 * 4. Deletes every octave buffer and ppOctaves via operator delete (0x006b2306).
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7, which emits add reg,1 loop increments, 16-byte loop alignment padding (lea ecx,[ecx+0] and lea ebx,[ebx+0]), strength-reduced row pointer increments (add [esp+0x18], edi), and exact register reuse of arg1's stack slot for ppOctaves.
 */

extern "C" float* GenerateNoiseOctave(int32_t nFrequency, float fAmplitude);
extern "C" uint8_t SampleNoiseOctaves(
    float** ppOctaves,
    int32_t nRow,
    int32_t nCol,
    int32_t nBaseFrequency,
    int32_t nOctaveCount,
    int32_t nTextureSize
);

class CNoiseTextureGenerator {
public:
    void Generate2DNoise(uint8_t* pDestBuffer, int32_t nSize);
};

void CNoiseTextureGenerator::Generate2DNoise(uint8_t* pDestBuffer, int32_t nSize) {
    int32_t nFrequency = 4;
    float fAmplitude = 1.0f;
    int32_t nOctaves = 1;

    while ((4 << nOctaves) <= nSize) {
        ++nOctaves;
    }

    float** ppOctaves = new float*[nOctaves];
    for (int32_t i = 0; i < nOctaves; ++i) {
        ppOctaves[i] = GenerateNoiseOctave(nFrequency, fAmplitude);
        fAmplitude *= 0.5f;
        nFrequency *= 2;
    }

    for (int32_t y = 0; y < nSize; ++y) {
        for (int32_t x = 0; x < nSize; ++x) {
            pDestBuffer[y * nSize + x] = SampleNoiseOctaves(
                ppOctaves, y, x, 4, nOctaves, nSize
            );
        }
    }

    for (int32_t i = 0; i < nOctaves; ++i) {
        delete[] ppOctaves[i];
    }
    delete[] ppOctaves;
}
