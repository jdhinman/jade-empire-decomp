// Function: je_crt_006e0110
// Address:  0x006e0110 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:23.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0110
/*
 * Notes:
 * Subsystem & Purpose:
 * InitSimdAndTable (je_crt_006e0110, VA 0x006e0110, 59 bytes, 19 instructions) is a CRT dynamic initializer thunk registered in the .CRT$XCU startup table of Jade Empire SE. During process initialization, it initializes a 16-byte aligned global SSE 128-bit zero vector constant and copies a 2,288-byte (0x23c 32-bit words, 0x8f0 bytes) static initialization table into its runtime global data block.
 * 
 * Calling Convention & Registers:
 * - __cdecl with 0 parameters and void return (standard CRT initializer signature void (__cdecl *)(void)).
 * - Uses an EBP-anchored 16-byte stack alignment prologue (push ebp; mov ebp, esp; and esp, 0xfffffff0; sub esp, 0x8) because of the __m128 SSE intrinsic usage, saving and restoring callee-saved esi and edi around the rep movsd block transfer.
 * - Restores esp via mov esp, ebp; pop ebp; ret.
 * 
 * Struct Layouts & Globals:
 * - CSimdInitBlock: starts with a 16-byte-aligned __m128 m_vZero vector (+0x00, written with aligned movaps XMMWORD PTR ds:<addr>, xmm0) followed by unsigned int m_aWords[0x23c] (572 32-bit words = 2,288 bytes).
 * - g_aSourceTable: static 0x23c-word source template table (loaded into esi) copied verbatim into g_Block.m_aWords (loaded into edi) via rep movsd with ecx = 0x23c.
 * - No callees (leaf function; zero runtime calls, zero atexit registration needed for POD/SIMD data).
 * 
 * Edge Cases & Invariants:
 * - Requires SSE-capable x86 CPU (movss, shufps, movaps) and 16-byte alignment on the destination __m128 global (movaps faults on unaligned addresses).
 * - Assumes non-overlapping source and destination static buffers and direction flag DF=0 (standard Win32 ABI invariant for rep movsd).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Calling _mm_set_ps1(0.0f) from <xmmintrin.h> emits the exact VC7.1 aligned-stack float spill (mov DWORD PTR [esp+0xc], 0x0), scalar load (movss xmm0, [esp+0xc]), broadcast shuffle (shufps xmm0, xmm0, 0x0), and aligned store (movaps).
 * - Writing an explicit 0x23c-element word copy loop instead of memcpy/struct-copy triggers MSVC 7.1's loop-to-rep-movsd idiom recognition while scheduling mov ecx, 0x23c / mov esi / mov edi BEFORE movaps, matching all 19 instructions at 100.00%.
 */

#include <xmmintrin.h>

struct CSimdInitBlock {
    __m128 m_vZero;
    unsigned int m_aWords[0x23c];
};

extern unsigned int g_aSourceTable[0x23c];
extern CSimdInitBlock g_Block;

void InitSimdAndTable() {
    g_Block.m_vZero = _mm_set_ps1(0.0f);
    for (int i = 0; i < 0x23c; i++) {
        g_Block.m_aWords[i] = g_aSourceTable[i];
    }
}
