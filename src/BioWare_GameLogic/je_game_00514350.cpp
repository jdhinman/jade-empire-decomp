// Function: je_game_00514350
// Address:  0x00514350 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:06:57.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00514350
/*
 * Notes:
 * CAreaMap::MarkPointExplored (0x00514350, 112 bytes, BioWare_GameLogic.cpp) marks a 2D area-map coordinate as explored in the fog-of-war bitset array.
 * 
 * Parameters & Layout:
 * - this (CAreaMap*): area minimap controller holding m_nExploredBits (uint32_t[]) at offset +0x1234.
 * - nX (int), nY (int): map-space horizontal and vertical coordinates passed by value.
 * - Global g_pExoBase (0x0076C588): provides m_pExoDebug (+0x08) for assertion reporting via CExoDebug::Assert (0x006531F0) citing .\careamap.cpp line 0x2D7 (727).
 * 
 * Algorithm & Side Effects:
 * When either nX < 0 or nY < 0, the method logs a debug assertion against .\careamap.cpp line 727 and proceeds. It then divides both parameters in-place by 24 (nX /= 24; nY /= 24), which MSVC 7.1 lowers via magic signed multiplication by 0x2AAAAAAB with sar 2 and sign fixup. The target word address is computed at m_nExploredBits[(nX >> 5) + nY] (+0x1234), and the bit corresponding to (1 << (nX & 0x1F)) is set via bitwise OR.
 * 
 * Modding & Codegen Notes:
 * Direct companion to CAreaMap::IsPointExplored (0x005142E0); hooking or expanding the radius of calls to this setter adjusts fog-of-war discovery range. Using in-place parameter division (nX /= 24; nY /= 24) and writing (nX >> 5) + nY reproduces MSVC 7.1's exact add edx, eax and lea eax, [esi+edx*4+0x1234] codegen without reassociation through edi.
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

    void MarkPointExplored(int nX, int nY);
};

void CAreaMap::MarkPointExplored(int nX, int nY) {
    if (nX < 0 || nY < 0) {
        g_pExoBase->m_pExoDebug->Assert(0x2D7, ".\\careamap.cpp", 0);
    }
    nX /= 24;
    nY /= 24;
    m_nExploredBits[(nX >> 5) + nY] |= (1 << (nX & 0x1F));
}
