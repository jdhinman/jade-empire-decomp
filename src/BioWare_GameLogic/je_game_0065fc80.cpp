// Function: je_game_0065fc80
// Address:  0x0065fc80 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:28:03.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fc80
/*
 * Notes:
 * Purpose: reports the dimensions and format of an area-map layer's surface (BioWare_GameLogic.cpp; called by je_crt_00640db0). Returns 0 and leaves the outputs untouched when the layer has no surface descriptor; otherwise returns 1 and writes width and height (stored as 16-bit, returned as 32-bit unsigned) and a one-byte format/flags value. Callers must check the return value before reading the outputs. Layout: layer->desc at +0x48; descriptor width +0xc (u16), height +0xe (u16), flags +0x10 (u8). Limits: dimensions top out at 65535 because of the u16 storage.
 * 
 * Matching lesson, refining the one on sub_005df2d0: MSVC .NET 2003 /O2 folds a null/zero test into `cmp [mem],0` only when the source comparison is `!= 0` (or `== 0` used as a value, as in `x == false` inside an if with no early-return inversion). The early-return idiom `if (!p) return` / `if (p == 0) return` loads into a register and tests it. To get the memory compare and the early-return branch layout together, write the test as a predicate that returns `p != 0` and negate the call (`if (!HasX()) return 0;`), which is a common BioWare style anyway. Earlier /G7 flags on this function (flg_1f1cbbb2e8ab, correction flg_9bcd080cbf1a) are wrong.
 */

#include "je_common.h"

struct BioSurfaceDesc {
    uint32_t m_fields00[3];
    uint16_t m_width;
    uint16_t m_height;
    uint8_t m_formatFlags;
};

struct BioAreaMapLayer {
    uint32_t m_fields00[0x12];
    BioSurfaceDesc* m_desc;

    bool HasSurface() const { return m_desc != 0; }
    int32_t GetSurfaceInfo(uint32_t* outWidth, uint32_t* outHeight, uint8_t* outFlags);
};

int32_t BioAreaMapLayer::GetSurfaceInfo(uint32_t* outWidth, uint32_t* outHeight, uint8_t* outFlags)
{
    if (!HasSurface()) {
        return 0;
    }
    *outWidth = m_desc->m_width;
    *outHeight = m_desc->m_height;
    *outFlags = m_desc->m_formatFlags;
    return 1;
}
