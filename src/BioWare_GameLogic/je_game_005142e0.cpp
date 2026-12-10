// Function: je_game_005142e0
// Address:  0x005142e0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:06:23.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005142e0
/*
 * Notes:
 * CAreaMap::IsPointExplored (0x005142E0, 112 bytes, BioWare_GameLogic.cpp) checks whether a given 2D area-map coordinate has been revealed in the fog-of-war exploration bitset.
 * 
 * Parameters & Layout:
 * - this (CAreaMap*): area minimap state object storing the exploration bitfield array m_nExploredBits (uint32_t[]) at offset +0x1234.
 * - nX (int), nY (int): map-space pixel or tile coordinates passed by value.
 * - Global g_pExoBase (0x0076C588): provides m_pExoDebug (+0x08) for assertion reporting via CExoDebug::Assert (0x006531F0) citing .\careamap.cpp line 0x2BE (702).
 * 
 * Algorithm & Side Effects:
 * If either nX < 0 or nY < 0, the function logs a debug assertion against .\careamap.cpp line 702 before continuing. Both coordinates are then quantized in-place by dividing by 24 (nX /= 24; nY /= 24), which MSVC 7.1 lowers via magic signed multiplication by 0x2AAAAAAB followed by sar 2 and sign correction. The word index is formed as nY + (nX >> 5) within m_nExploredBits (+0x1234), and the tested bit mask is (1 << (nX & 0x1F)). The masked bit value (non-zero if explored, zero if unexplored) is returned directly.
 * 
 * Modding & Codegen Notes:
 * Paired with CAreaMap::MarkPointExplored (0x00514350), this method controls minimap fog-of-war visibility; returning non-zero unconditionally reveals entire area maps. Performing in-place parameter division (nX /= 24; nY /= 24) rather than introducing separate locals preserves register liveness so MSVC 7.1 keeps the sign-fixup add ahead of the >> 5 shift in edx instead of reassociating through edi.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CAreaMap {
public:
    unsigned char m_pad00[0x1234];
    uint32_t m_nExploredBits[1024];

    uint32_t IsPointExplored(int nX, int nY);
};

uint32_t CAreaMap::IsPointExplored(int nX, int nY) {
    if (nX < 0 || nY < 0) {
        g_pExoBase->m_pExoDebug->Assert(0x2BE, ".\\careamap.cpp", 0);
    }
    nX /= 24;
    nY /= 24;
    return m_nExploredBits[nY + (nX >> 5)] & (1 << (nX & 0x1F));
}
