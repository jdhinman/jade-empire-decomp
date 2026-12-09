// Function: je_game_004ae150
// Address:  0x004ae150 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:47:02.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae150
/*
 * Notes:
 * CAreaFogOfWar::RevealEntireMap (0x004ae150, 181 B, BioWare_GameLogic.cpp) marks every tile in an area's fog-of-war bitmask as explored and expands the dirty-update bounding box to cover the entire map (called by area/script reveal commands at 0x004806d0 and 0x00490ff0).
 * 
 * Parameters and layout:
 * - this (ecx): CAreaFogOfWar* with m_ppMaskRows (uint32_t** row bitmask array at +0x190), m_nWidth (+0x194), m_nHeight (+0x198), and dirty rectangle m_nDirtyMinX..m_nDirtyMaxY (+0x19C..+0x1A8).
 * - Callee: CRT ceil(double) (0x006b43f0).
 * 
 * Algorithm and edge cases:
 * - If m_ppMaskRows != NULL, computes nWords = (int)(float)ceil(m_nWidth / 32.0f) (dividing by 32 bits per uint32 word, lowered to fmul 0.03125f) and fills each row m_ppMaskRows[y] for y = 0 .. m_nHeight - 1 with 0xFF via intrinsic memset(..., 0xFF, nWords * 4).
 * - Regardless of whether m_ppMaskRows is allocated, resets the dirty rectangle to (0, 0) .. (m_nWidth, m_nHeight).
 * 
 * Compiler codegen:
 * - Casting ceil(m_nWidth / 32.0f) through float before (int) matches MSVC 7.1 (/G7) inline x87 truncation (fnstcw / or ah, 0xc / fldcw / fistp / fldcw), schedules xor edx, edx right after or ah, 0xc, multiplies nWords by 4 via two add ebx, ebx, and emits intrinsic rep stosd / rep stosb across all 54 instructions.
 */

#include "je_common.h"
#include <string.h>
#include <math.h>

struct CAreaFogOfWar {
    uint8_t m_pad00[0x190];
    uint32_t** m_ppMaskRows; // +0x190
    int m_nWidth;            // +0x194
    int m_nHeight;           // +0x198
    int m_nDirtyMinX;        // +0x19C
    int m_nDirtyMinY;        // +0x1A0
    int m_nDirtyMaxX;        // +0x1A4
    int m_nDirtyMaxY;        // +0x1A8

    void RevealEntireMap();
};

void CAreaFogOfWar::RevealEntireMap() {
    if (m_ppMaskRows != 0) {
        float fWords = (float)ceil(m_nWidth / 32.0f);
        int nWords = (int)fWords;
        for (int y = 0; y < m_nHeight; ++y) {
            memset(m_ppMaskRows[y], 0xFF, nWords * 4);
        }
    }
    m_nDirtyMinX = 0;
    m_nDirtyMinY = 0;
    m_nDirtyMaxX = m_nWidth;
    m_nDirtyMaxY = m_nHeight;
}
