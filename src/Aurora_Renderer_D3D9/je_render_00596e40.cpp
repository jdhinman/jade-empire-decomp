// Function: je_render_00596e40
// Address:  0x00596e40 (567 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:01:06.804Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596e40
/*
 * Notes:
 * Purpose: Diagnostic string-conversion helper (equivalent to DirectX SDK D3DUtil_D3DFormatToString) in Aurora_Renderer_D3D9.cpp that maps a Direct3D D3DFORMAT enumerator to a statically allocated C string name for renderer logging and device/surface enumeration (called by je_render_00595e10 and je_render_00595fe0).
 * 
 * Format Coverage & Historical Layout: Covers the 34 standard Direct3D 8.1/9 numeric surface, depth/stencil, luminance, bump-map, vertex, and index formats spanning enum values 20 (D3DFMT_R8G8B8) through 102 (D3DFMT_INDEX32) — omitting DX8-only D3DFMT_W11V11U10 (65), which was removed in d3d9types.h, and omitting later DX9 float/extended formats — plus the 7 FOURCC compressed/YUV formats: DXT1 (0x31545844), DXT2 (0x32545844), YUY2 (0x32595559), DXT3 (0x33545844), DXT4 (0x34545844), DXT5 (0x35545844), and UYVY (0x59565955).
 * 
 * ABI & Codegen Rationale: Free __cdecl function taking one 32-bit signed enum argument at [esp+0x4] and returning const char* in EAX with 0 stack cleanup. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy), the 41-case switch lowers into a signed binary search pivoted at D3DFMT_DXT1 (0x31545844): values below DXT1 subtract 20 (add eax, 0xffffffec), range-check against 0x52 (82 = 102 - 20) via unsigned ja to the default case, and dispatch through an 83-byte indirect index table plus 34-entry jump table where each case emits mov eax, <addr>; ret. Values above DXT1 pivot again at D3DFMT_DXT4 (0x34545844) into linear comparisons for {DXT2, YUY2, DXT3} and {DXT5, UYVY}.
 * 
 * Edge Cases: D3DFMT_UNKNOWN (0), negative values, gaps within 20..102 (such as 32-33, 35-39, 65, 81-99), and unrecognized FOURCC or DX9-only formats (e.g. R16F/R32F >= 110) safely fall through to the default branch, returning a non-null fallback string without dereferencing any caller memory.
 */

#include "je_common.h"

enum D3DFORMAT_JE {
    D3DFMT_UNKNOWN       = 0,

    D3DFMT_R8G8B8        = 20,
    D3DFMT_A8R8G8B8      = 21,
    D3DFMT_X8R8G8B8      = 22,
    D3DFMT_R5G6B5        = 23,
    D3DFMT_X1R5G5B5      = 24,
    D3DFMT_A1R5G5B5      = 25,
    D3DFMT_A4R4G4B4      = 26,
    D3DFMT_R3G3B2        = 27,
    D3DFMT_A8            = 28,
    D3DFMT_A8R3G3B2      = 29,
    D3DFMT_X4R4G4B4      = 30,
    D3DFMT_A2B10G10R10   = 31,
    D3DFMT_G16R16        = 34,

    D3DFMT_A8P8          = 40,
    D3DFMT_P8            = 41,

    D3DFMT_L8            = 50,
    D3DFMT_A8L8          = 51,
    D3DFMT_A4L4          = 52,

    D3DFMT_V8U8          = 60,
    D3DFMT_L6V5U5        = 61,
    D3DFMT_X8L8V8U8      = 62,
    D3DFMT_Q8W8V8U8      = 63,
    D3DFMT_V16U16        = 64,
    D3DFMT_A2W10V10U10   = 67,

    D3DFMT_UYVY          = 0x59565955,
    D3DFMT_YUY2          = 0x32595559,
    D3DFMT_DXT1          = 0x31545844,
    D3DFMT_DXT2          = 0x32545844,
    D3DFMT_DXT3          = 0x33545844,
    D3DFMT_DXT4          = 0x34545844,
    D3DFMT_DXT5          = 0x35545844,

    D3DFMT_D16_LOCKABLE  = 70,
    D3DFMT_D32           = 71,
    D3DFMT_D15S1         = 73,
    D3DFMT_D24S8         = 75,
    D3DFMT_D24X8         = 77,
    D3DFMT_D24X4S4       = 79,
    D3DFMT_D16           = 80,

    D3DFMT_VERTEXDATA    = 100,
    D3DFMT_INDEX16       = 101,
    D3DFMT_INDEX32       = 102
};

const char* __cdecl sub_00596e40(D3DFORMAT_JE format) {
    switch (format) {
        case D3DFMT_R8G8B8:       return "D3DFMT_R8G8B8";
        case D3DFMT_A8R8G8B8:     return "D3DFMT_A8R8G8B8";
        case D3DFMT_X8R8G8B8:     return "D3DFMT_X8R8G8B8";
        case D3DFMT_R5G6B5:       return "D3DFMT_R5G6B5";
        case D3DFMT_X1R5G5B5:     return "D3DFMT_X1R5G5B5";
        case D3DFMT_A1R5G5B5:     return "D3DFMT_A1R5G5B5";
        case D3DFMT_A4R4G4B4:     return "D3DFMT_A4R4G4B4";
        case D3DFMT_R3G3B2:       return "D3DFMT_R3G3B2";
        case D3DFMT_A8:           return "D3DFMT_A8";
        case D3DFMT_A8R3G3B2:     return "D3DFMT_A8R3G3B2";
        case D3DFMT_X4R4G4B4:     return "D3DFMT_X4R4G4B4";
        case D3DFMT_A2B10G10R10:  return "D3DFMT_A2B10G10R10";
        case D3DFMT_G16R16:       return "D3DFMT_G16R16";
        case D3DFMT_A8P8:         return "D3DFMT_A8P8";
        case D3DFMT_P8:           return "D3DFMT_P8";
        case D3DFMT_L8:           return "D3DFMT_L8";
        case D3DFMT_A8L8:         return "D3DFMT_A8L8";
        case D3DFMT_A4L4:         return "D3DFMT_A4L4";
        case D3DFMT_V8U8:         return "D3DFMT_V8U8";
        case D3DFMT_L6V5U5:       return "D3DFMT_L6V5U5";
        case D3DFMT_X8L8V8U8:     return "D3DFMT_X8L8V8U8";
        case D3DFMT_Q8W8V8U8:     return "D3DFMT_Q8W8V8U8";
        case D3DFMT_V16U16:       return "D3DFMT_V16U16";
        case D3DFMT_A2W10V10U10:  return "D3DFMT_A2W10V10U10";
        case D3DFMT_UYVY:         return "D3DFMT_UYVY";
        case D3DFMT_YUY2:         return "D3DFMT_YUY2";
        case D3DFMT_DXT1:         return "D3DFMT_DXT1";
        case D3DFMT_DXT2:         return "D3DFMT_DXT2";
        case D3DFMT_DXT3:         return "D3DFMT_DXT3";
        case D3DFMT_DXT4:         return "D3DFMT_DXT4";
        case D3DFMT_DXT5:         return "D3DFMT_DXT5";
        case D3DFMT_D16_LOCKABLE: return "D3DFMT_D16_LOCKABLE";
        case D3DFMT_D32:          return "D3DFMT_D32";
        case D3DFMT_D15S1:        return "D3DFMT_D15S1";
        case D3DFMT_D24S8:        return "D3DFMT_D24S8";
        case D3DFMT_D24X8:        return "D3DFMT_D24X8";
        case D3DFMT_D24X4S4:      return "D3DFMT_D24X4S4";
        case D3DFMT_D16:          return "D3DFMT_D16";
        case D3DFMT_VERTEXDATA:   return "D3DFMT_VERTEXDATA";
        case D3DFMT_INDEX16:      return "D3DFMT_INDEX16";
        case D3DFMT_INDEX32:      return "D3DFMT_INDEX32";
        default:                  return "D3DFMT_UNKNOWN";
    }
}
