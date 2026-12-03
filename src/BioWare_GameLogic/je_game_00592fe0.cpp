// Function: je_game_00592fe0
// Address:  0x00592fe0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:21:01.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592fe0
/*
 * Notes:
 * Purpose: Pure utility helper (`GetD3DFormatColorBits`) that maps a Direct3D 8/9 `D3DFORMAT` pixel format enumerator to its RGB color bit depth as an 8-bit unsigned integer (`uint8_t`). Format mappings: 24-bit RGB (`D3DFMT_R8G8B8`=20, `D3DFMT_A8R8G8B8`=21, `D3DFMT_X8R8G8B8`=22) returns 24; 16-bit (`D3DFMT_R5G6B5`=23) returns 16; 15-bit (`D3DFMT_X1R5G5B5`=24, `D3DFMT_A1R5G5B5`=25) returns 15; 12-bit (`D3DFMT_A4R4G4B4`=26, `D3DFMT_X4R4G4B4`=30) returns 12; 30-bit (`D3DFMT_A2B10G10R10`=31) returns 30; 8-bit RGB (`D3DFMT_R3G3B2`=27, `D3DFMT_A8R3G3B2`=29) and block-compressed FourCC formats (`D3DFMT_DXT1`..`D3DFMT_DXT5`, `0x31545844`..`0x35545844`) return 8. Alpha-only (`D3DFMT_A8`=28), depth/stencil, luminance, floating-point, and unknown formats fall through to `default` and return 0. ABI & Codegen: `__cdecl` leaf function with no stack frame (`esp+0x4` holds the 32-bit signed `D3DFORMAT` argument, return value in `al`). Using direct `return` statements per case group (rather than assigning a local variable with `break`) is required so MSVC .NET 2003 emits `mov eax, [esp+4]` instead of reserving `al` and avoids extra jumps, producing the exact 35-instruction hybrid BST + 10-entry jump table layout. Edge cases: No pointer dereferences or global state; safe for any 32-bit signed/unsigned value, returning 0 for unrecognized formats. Modders adding custom texture formats (e.g., `D3DFMT_A2R10G10B10` or HDR formats) should extend this switch so format selection and bit-depth scoring logic recognizes them.
 */

#include "je_common.h"

enum D3DFORMAT {
    D3DFMT_R8G8B8       = 20,
    D3DFMT_A8R8G8B8     = 21,
    D3DFMT_X8R8G8B8     = 22,
    D3DFMT_R5G6B5       = 23,
    D3DFMT_X1R5G5B5     = 24,
    D3DFMT_A1R5G5B5     = 25,
    D3DFMT_A4R4G4B4     = 26,
    D3DFMT_R3G3B2       = 27,
    D3DFMT_A8           = 28,
    D3DFMT_A8R3G3B2     = 29,
    D3DFMT_X4R4G4B4     = 30,
    D3DFMT_A2B10G10R10  = 31,
    D3DFMT_DXT1         = 0x31545844,
    D3DFMT_DXT2         = 0x32545844,
    D3DFMT_DXT3         = 0x33545844,
    D3DFMT_DXT4         = 0x34545844,
    D3DFMT_DXT5         = 0x35545844
};

uint8_t __cdecl sub_00592fe0(D3DFORMAT format) {
    switch (format) {
    case D3DFMT_R8G8B8:
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
        return 24;
    case D3DFMT_R5G6B5:
        return 16;
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
        return 15;
    case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4:
        return 12;
    case D3DFMT_A2B10G10R10:
        return 30;
    case D3DFMT_R3G3B2:
    case D3DFMT_A8R3G3B2:
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        return 8;
    default:
        return 0;
    }
}
