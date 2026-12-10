// Function: je_game_004ae210
// Address:  0x004ae210 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:57:40.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae210
/*
 * Notes:
 * CNWSArea::SaveFogOfWar serializes an area's 2D fog-of-war exploration bitmask (`uint32_t** m_ppFogOfWarBits` at `+0x190`, dimensions `m_nFogOfWarWidth` at `+0x194` and `m_nFogOfWarHeight` at `+0x198`) into a GFF resource struct (`CResStruct* pStruct`, `CResGFF* pRes`, `ret 0x8`).
 * 
 * If `m_nFogOfWarWidth != 0`, it writes the `"FogOfWarW"` integer field via `CResGFF::WriteFieldINT` (0x00652650); likewise if `m_nFogOfWarHeight != 0`, it writes `"FogOfWarH"`. Next, it computes the number of 32-bit bitmask words per row as `nRowDwords = (int32_t)ceil((double)((float)m_nFogOfWarWidth * 0.03125f))` (multiplying by `1/32 = 0.03125f` and invoking CRT `ceil` at 0x006b43f0), and allocates a contiguous flat staging buffer `new uint32_t[m_nFogOfWarHeight * nRowDwords]` (0x006b27aa).
 * 
 * It then copies every row `y` in `[0, m_nFogOfWarHeight)` and word `x` in `[0, nRowDwords)` from `m_ppFogOfWarBits[y][x]` into `pBuffer[y * nRowDwords + x]`, writes the flattened byte array (`m_nFogOfWarHeight * nRowDwords * 4` bytes) under label `"FogOfWar"` via `CResGFF::WriteFieldVOID` (0x00652b20), and frees `pBuffer` via `delete[]` (0x006b2306).
 * 
 * Under MSVC 7.1 `/O2`, casting the `ceil` result to `int32_t` generates the inline x87 `fnstcw`/`fldcw`/`fistp` truncation sequence, and strength-reducing `pBuffer + y * nRowDwords` into `ebx` matches all 89 instructions byte-for-byte.
 */

#include "je_common.h"
#include <math.h>

struct CResStruct;

class CResGFF {
public:
    void WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szLabel);
    void WriteFieldVOID(CResStruct* pStruct, const void* pData, int32_t nSize, const char* szLabel);
};

class CNWSArea {
public:
    uint8_t m_pad00[0x190];
    uint32_t** m_ppFogOfWarBits;
    int32_t m_nFogOfWarWidth;
    int32_t m_nFogOfWarHeight;

    void SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes);
};

void CNWSArea::SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes) {
    if (m_nFogOfWarWidth) {
        pRes->WriteFieldINT(pStruct, m_nFogOfWarWidth, "FogOfWarW");
    }
    if (m_nFogOfWarHeight) {
        pRes->WriteFieldINT(pStruct, m_nFogOfWarHeight, "FogOfWarH");
    }

    int32_t nRowDwords = (int32_t)ceil((double)((float)m_nFogOfWarWidth * 0.03125f));
    uint32_t* pBuffer = new uint32_t[m_nFogOfWarHeight * nRowDwords];

    for (int32_t y = 0; y < m_nFogOfWarHeight; ++y) {
        for (int32_t x = 0; x < nRowDwords; ++x) {
            pBuffer[y * nRowDwords + x] = m_ppFogOfWarBits[y][x];
        }
    }

    pRes->WriteFieldVOID(pStruct, pBuffer, m_nFogOfWarHeight * nRowDwords * 4, "FogOfWar");
    delete[] pBuffer;
}
