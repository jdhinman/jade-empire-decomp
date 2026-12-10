// Function: je_render_00595910
// Address:  0x00595910 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:47:57.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595910
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer / Texture Swizzle & Morton Code Lookup Table Initialization (Aurora_Renderer_D3D9.cpp).
 * Role: BuildMortonSwizzleTable() precomputes a 1024-entry lookup table at 0x76da28 mapping each 10-bit integer index into a packed 32-bit Morton-deinterleaved coordinate pair (even bits compacted into bits 0..15, odd bits compacted into bits 16..31), originally used by Xbox/PC swizzled texture address decoders.
 * 
 * Parameters & Key Struct Offsets:
 * - No parameters (__cdecl void).
 * - g_aMortonSwizzleTable[1024] (0x76da28): global array of 1024 32-bit unsigned integers (4096 bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 to 1023 (0x400).
 * 2. Splits even and odd bits of i via a classic 4-stage butterfly bit-compaction network:
 *    - Stage 1 (mask 0x55555555, shift 1): separates odd bits into nOdd and even bits into nEven.
 *    - Stage 2 (mask 0x33333333, shift 2): compacts 2-bit pairs.
 *    - Stage 3 (mask 0x0f0f0f0f, shift 4): compacts 4-bit nibbles.
 *    - Stage 4 (mask 0x00ff00ff, shift 8): compacts 8-bit bytes.
 * 3. Packs (nEven & 0xffff) in the low 16 bits and (nOdd << 16) in the high 16 bits, storing the 32-bit result into g_aMortonSwizzleTable[i].
 * 
 * Edge Cases & Modding Notes:
 * - Pure deterministic initialization routine called once at renderer startup; idempotent if called again.
 * - Useful for texture tooling that inspects or converts Xbox-swizzled texture buffers in Jade Empire assets.
 * - Compiler codegen: writing the four XOR-swap compaction stages with masks 0x55555555, 0x33333333, 0x0f0f0f0f, and 0x00ff00ff matches all 41 instructions verbatim with ESI as the loop counter and EDI holding the final packed word.
 */

extern unsigned int g_aMortonSwizzleTable[1024];

void __cdecl BuildMortonSwizzleTable() {
    for (unsigned int i = 0; i < 1024; ++i) {
        unsigned int nOdd = (i >> 1) & 0x55555555u;
        unsigned int nEven = i ^ (nOdd * 2);

        unsigned int t = ((nEven >> 2) ^ nOdd) & 0x33333333u;
        nOdd ^= t;
        nEven ^= (t << 2);

        t = ((nEven >> 4) ^ nOdd) & 0x0f0f0f0fu;
        nOdd ^= t;
        nEven ^= (t << 4);

        t = ((nEven >> 8) ^ nOdd) & 0x00ff00ffu;
        nOdd ^= t;
        nEven ^= (t << 8);

        g_aMortonSwizzleTable[i] = (nEven & 0xffffu) | (nOdd << 16);
    }
}
