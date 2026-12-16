// Function: je_crt_0065dac0
// Address:  0x0065dac0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:40:07.918Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065dac0
/*
 * Notes:
 * ComputeStringCRC32 (VA 0x0065dac0, 55 bytes, Engine_Runtime_CRT / resource & string hashing subsystem) computes a reflected table-driven CRC-32 checksum (without initial/final 0xFFFFFFFF inversion) over a null-terminated C string bounded by nMaxLength, using the 256-entry IEEE 802.3 lookup table g_aCrc32Table (0x007ee7f8) initialized by BuildCrc32Table (0x0065da80). Called by resource/game string lookup routines including je_game_00424710, je_crt_0042a1b0, je_res_00659d80, and je_res_0065ac30. ABI & Registers: __cdecl free function (plain ret) taking const char* szString at [esp+0x4] (loaded into EDI inside the loop guard) and uint32_t nMaxLength at [esp+0x8] (saved in ESI); accumulates the 32-bit checksum in EAX (starting at 0) and byte index in EDX, returning the final checksum in EAX. Algorithm & Edge Cases: If nMaxLength == 0, returns 0 immediately without touching szString or pushing EDI. Otherwise iterates i = 0..nMaxLength-1, breaking immediately on a NUL terminator byte ('\0') and updating nCrc = (nCrc >> 8) ^ g_aCrc32Table[(nCrc ^ c) & 0xFF]. Note that signed char sign-extension is masked away by & 0xFF (and ecx, 0xff), and the checksum is uninverted (zero-seeded). MSVC .NET 2003 Codegen: Under /O2 /G7, a plain uint32_t[] table folds the indexed load directly into xor eax, DWORD PTR [ecx*4+<addr>]. Declaring g_aCrc32Table as extern volatile uint32_t[256] (cast-free) prevents memory-operand folding into xor, causing VC7.1 to emit the exact unfused 4-instruction loop body mov ecx, DWORD PTR [ecx*4+<addr>]; shr eax, 0x8; add edx, 0x1; xor eax, ecx and matching all 22/22 instructions.
 */

#include "je_common.h"

extern volatile uint32_t g_aCrc32Table[256];

uint32_t ComputeStringCRC32(const char* szString, uint32_t nMaxLength) {
    uint32_t nCrc = 0;
    for (uint32_t i = 0; i < nMaxLength; ++i) {
        char c = szString[i];
        if (c == '\0') {
            break;
        }
        nCrc = (nCrc >> 8) ^ g_aCrc32Table[(nCrc ^ c) & 0xFF];
    }
    return nCrc;
}
