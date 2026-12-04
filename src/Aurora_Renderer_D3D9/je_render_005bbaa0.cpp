// Function: je_render_005bbaa0
// Address:  0x005bbaa0 (7924 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-02T23:13:27.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bbaa0
/*
 * Notes:
 * Aurora ASCII MDL Emitter Node controller parser `ParseEmitterNodeControllers` (0x005bbaa0, 7,924 bytes) in Aurora_Renderer_D3D9.cpp. Invoked via `__cdecl` by the ASCII model controller dispatcher (0x005bdbb0) when parsing particle emitter nodes, passing the current text line (`pLine`) plus the node controller descriptor, key, and float data arrays (`this+0x40`, `this+0x4c`, `this+0x54`). Evaluates 48 sequential 3-way `if`/`else if` controller families (144 keyword branches total), extracting the leading keyword token (0x005b6600), performing case-insensitive comparisons (0x006b56cc), advancing `pLine` past the matched keyword, and dispatching static values (0x005b7fd0), linear keyframes (`*key`, 0x005b97e0), and cubic Bezier keyframes (`*bezierkey`, 0x005b9aa0) with count sentinel -1. Covers the complete Jade Empire particle emitter controller ID table from 0x48 through 0x11c: alphaStart/Mid/End (0x48-0x50), sizeStart/Mid/End (0x54-0x5c), sizeStart/Mid/End_y (0x60-0x68), percentStart/Mid/End (0x6c-0x74), colorStart/Mid/End (0x78, 0x90, 0x84), frameStart/End (0x9c-0xa0), birthrate (0xa4), bounce_co (0xa8), combinetime (0xac), drag (0xb0), fps (0xb4), grav (0xbc), lifeExp (0xc0), mass (0xb8), p2p_bezier2/3 (0xc4-0xc8), particleRot (0xcc), randvel (0xd0), spread (0xd4), threshold (0xd8), velocity (0xdc), xsize/ysize (0xe0-0xe4), blurlength (0xe8), lightningDelay/Radius/Scale/SubDiv/Zigzag (0xec-0xfc), Jade-specific m_fRandomBirthRate (0x100), targetsize (0x104), numcontrolpts (0x108), controlptradius/delay (0x10c-0x110), tangentspread/length (0x114-0x118), and detonate (0x11c), before delegating to `ParseBaseNodeControllers` (0x005b9d10) for position/orientation/scale. Essential reference for Jade Empire VFX and MDL emitter modders authoring custom particle animations.
 */

#include "je_common.h"

extern const char* __cdecl GetControllerToken(const char* pLine);
extern int32_t __cdecl CompareTokenNoCase(const char* pExpected, const char* pActual);
extern void __cdecl ParseSingleController(const char* pToken, const char* pRest, int32_t nA, int32_t nB, int32_t nC, int32_t nPropId, int32_t nFlags);
extern void __cdecl ParseKeyController(const char* pToken, const char* pRest, int32_t nA, int32_t nB, int32_t nC, int32_t nPropId, int32_t nFlags);
extern void __cdecl ParseBezierController(const char* pToken, const char* pRest, int32_t nA, int32_t nB, int32_t nC, int32_t nPropId, int32_t nFlags);
extern void __cdecl ParseBaseController(const char* pLine, int32_t nA, int32_t nB, int32_t nC);

void __cdecl sub_005bbaa0(const char* pLine, int32_t nA, int32_t nB, int32_t nC) {
    if (!CompareTokenNoCase("prop_00", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x48, -1);
    } else if (!CompareTokenNoCase("prop_00key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x48, -1);
    } else if (!CompareTokenNoCase("prop_00bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x48, -1);
    }
    if (!CompareTokenNoCase("prop_01", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0x4c, -1);
    } else if (!CompareTokenNoCase("prop_01key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x4c, -1);
    } else if (!CompareTokenNoCase("prop_01bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x4c, -1);
    }
    if (!CompareTokenNoCase("prop_02", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0x50, -1);
    } else if (!CompareTokenNoCase("prop_02key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x50, -1);
    } else if (!CompareTokenNoCase("prop_02bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x50, -1);
    }
    if (!CompareTokenNoCase("prop_03", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0x54, -1);
    } else if (!CompareTokenNoCase("prop_03key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0x54, -1);
    } else if (!CompareTokenNoCase("prop_03bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0x54, -1);
    }
    if (!CompareTokenNoCase("prop_04", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0x58, -1);
    } else if (!CompareTokenNoCase("prop_04key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x58, -1);
    } else if (!CompareTokenNoCase("prop_04bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0x58, -1);
    }
    if (!CompareTokenNoCase("prop_05", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0x5c, -1);
    } else if (!CompareTokenNoCase("prop_05key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x5c, -1);
    } else if (!CompareTokenNoCase("prop_05bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0x5c, -1);
    }
    if (!CompareTokenNoCase("prop_06", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x60, -1);
    } else if (!CompareTokenNoCase("prop_06key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0x60, -1);
    } else if (!CompareTokenNoCase("prop_06bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x14, nA, nB, nC, 0x60, -1);
    }
    if (!CompareTokenNoCase("prop_07", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0x64, -1);
    } else if (!CompareTokenNoCase("prop_07key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0x64, -1);
    } else if (!CompareTokenNoCase("prop_07bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0x64, -1);
    }
    if (!CompareTokenNoCase("prop_08", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0x68, -1);
    } else if (!CompareTokenNoCase("prop_08key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0x68, -1);
    } else if (!CompareTokenNoCase("prop_08bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0x68, -1);
    }
    if (!CompareTokenNoCase("prop_09", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0x6c, -1);
    } else if (!CompareTokenNoCase("prop_09key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0x6c, -1);
    } else if (!CompareTokenNoCase("prop_09bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x15, nA, nB, nC, 0x6c, -1);
    }
    if (!CompareTokenNoCase("prop_10", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x70, -1);
    } else if (!CompareTokenNoCase("prop_10key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x70, -1);
    } else if (!CompareTokenNoCase("prop_10bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x70, -1);
    }
    if (!CompareTokenNoCase("prop_11", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x74, -1);
    } else if (!CompareTokenNoCase("prop_11key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x74, -1);
    } else if (!CompareTokenNoCase("prop_11bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x74, -1);
    }
    if (!CompareTokenNoCase("prop_12", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x78, -1);
    } else if (!CompareTokenNoCase("prop_12key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x78, -1);
    } else if (!CompareTokenNoCase("prop_12bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x78, -1);
    }
    if (!CompareTokenNoCase("prop_13", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0x90, -1);
    } else if (!CompareTokenNoCase("prop_13key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x90, -1);
    } else if (!CompareTokenNoCase("prop_13bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x90, -1);
    }
    if (!CompareTokenNoCase("prop_14", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0x84, -1);
    } else if (!CompareTokenNoCase("prop_14key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x84, -1);
    } else if (!CompareTokenNoCase("prop_14bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x84, -1);
    }
    if (!CompareTokenNoCase("prop_15", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x9c, -1);
    } else if (!CompareTokenNoCase("prop_15key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x9c, -1);
    } else if (!CompareTokenNoCase("prop_15bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x9c, -1);
    }
    if (!CompareTokenNoCase("prop_16", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0xa0, -1);
    } else if (!CompareTokenNoCase("prop_16key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xa0, -1);
    } else if (!CompareTokenNoCase("prop_16bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0xa0, -1);
    }
    if (!CompareTokenNoCase("prop_17", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0xa4, -1);
    } else if (!CompareTokenNoCase("prop_17key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0xa4, -1);
    } else if (!CompareTokenNoCase("prop_17bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xa4, -1);
    }
    if (!CompareTokenNoCase("prop_18", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0xa8, -1);
    } else if (!CompareTokenNoCase("prop_18key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0xa8, -1);
    } else if (!CompareTokenNoCase("prop_18bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xa8, -1);
    }
    if (!CompareTokenNoCase("prop_19", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xac, -1);
    } else if (!CompareTokenNoCase("prop_19key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xac, -1);
    } else if (!CompareTokenNoCase("prop_19bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x14, nA, nB, nC, 0xac, -1);
    }
    if (!CompareTokenNoCase("prop_20", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x4, nA, nB, nC, 0xb0, -1);
    } else if (!CompareTokenNoCase("prop_20key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0xb0, -1);
    } else if (!CompareTokenNoCase("prop_20bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0xb0, -1);
    }
    if (!CompareTokenNoCase("prop_21", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x3, nA, nB, nC, 0xb4, -1);
    } else if (!CompareTokenNoCase("prop_21key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x6, nA, nB, nC, 0xb4, -1);
    } else if (!CompareTokenNoCase("prop_21bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0xb4, -1);
    }
    if (!CompareTokenNoCase("prop_22", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x4, nA, nB, nC, 0xbc, -1);
    } else if (!CompareTokenNoCase("prop_22key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0xbc, -1);
    } else if (!CompareTokenNoCase("prop_22bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0xbc, -1);
    }
    if (!CompareTokenNoCase("prop_23", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0xc0, -1);
    } else if (!CompareTokenNoCase("prop_23key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0xc0, -1);
    } else if (!CompareTokenNoCase("prop_23bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0xc0, -1);
    }
    if (!CompareTokenNoCase("prop_24", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x4, nA, nB, nC, 0xb8, -1);
    } else if (!CompareTokenNoCase("prop_24key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0xb8, -1);
    } else if (!CompareTokenNoCase("prop_24bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0xb8, -1);
    }
    if (!CompareTokenNoCase("prop_25", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xc4, -1);
    } else if (!CompareTokenNoCase("prop_25key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xc4, -1);
    } else if (!CompareTokenNoCase("prop_25bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x14, nA, nB, nC, 0xc4, -1);
    }
    if (!CompareTokenNoCase("prop_26", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xc8, -1);
    } else if (!CompareTokenNoCase("prop_26key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xc8, -1);
    } else if (!CompareTokenNoCase("prop_26bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x14, nA, nB, nC, 0xc8, -1);
    }
    if (!CompareTokenNoCase("prop_27", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xcc, -1);
    } else if (!CompareTokenNoCase("prop_27key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xcc, -1);
    } else if (!CompareTokenNoCase("prop_27bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x14, nA, nB, nC, 0xcc, -1);
    }
    if (!CompareTokenNoCase("prop_28", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x7, nA, nB, nC, 0xd0, -1);
    } else if (!CompareTokenNoCase("prop_28key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0xd0, -1);
    } else if (!CompareTokenNoCase("prop_28bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0xd0, -1);
    }
    if (!CompareTokenNoCase("prop_29", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x6, nA, nB, nC, 0xd4, -1);
    } else if (!CompareTokenNoCase("prop_29key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0xd4, -1);
    } else if (!CompareTokenNoCase("prop_29bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0xd4, -1);
    }
    if (!CompareTokenNoCase("prop_30", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x9, nA, nB, nC, 0xd8, -1);
    } else if (!CompareTokenNoCase("prop_30key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xc, nA, nB, nC, 0xd8, -1);
    } else if (!CompareTokenNoCase("prop_30bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xd8, -1);
    }
    if (!CompareTokenNoCase("prop_31", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0xdc, -1);
    } else if (!CompareTokenNoCase("prop_31key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0xdc, -1);
    } else if (!CompareTokenNoCase("prop_31bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0xdc, -1);
    }
    if (!CompareTokenNoCase("prop_32", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x5, nA, nB, nC, 0xe0, -1);
    } else if (!CompareTokenNoCase("prop_32key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0xe0, -1);
    } else if (!CompareTokenNoCase("prop_32bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xe0, -1);
    }
    if (!CompareTokenNoCase("prop_33", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x5, nA, nB, nC, 0xe4, -1);
    } else if (!CompareTokenNoCase("prop_33key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0xe4, -1);
    } else if (!CompareTokenNoCase("prop_33bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xe4, -1);
    }
    if (!CompareTokenNoCase("prop_34", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0xe8, -1);
    } else if (!CompareTokenNoCase("prop_34key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0xe8, -1);
    } else if (!CompareTokenNoCase("prop_34bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0xe8, -1);
    }
    if (!CompareTokenNoCase("prop_35", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xec, -1);
    } else if (!CompareTokenNoCase("prop_35key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0xec, -1);
    } else if (!CompareTokenNoCase("prop_35bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x17, nA, nB, nC, 0xec, -1);
    }
    if (!CompareTokenNoCase("prop_36", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0xf0, -1);
    } else if (!CompareTokenNoCase("prop_36key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xf0, -1);
    } else if (!CompareTokenNoCase("prop_36bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x18, nA, nB, nC, 0xf0, -1);
    }
    if (!CompareTokenNoCase("prop_37", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0xf4, -1);
    } else if (!CompareTokenNoCase("prop_37key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0xf4, -1);
    } else if (!CompareTokenNoCase("prop_37bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x17, nA, nB, nC, 0xf4, -1);
    }
    if (!CompareTokenNoCase("prop_38", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0xf8, -1);
    } else if (!CompareTokenNoCase("prop_38key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xf8, -1);
    } else if (!CompareTokenNoCase("prop_38bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x18, nA, nB, nC, 0xf8, -1);
    }
    if (!CompareTokenNoCase("prop_39", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0xfc, -1);
    } else if (!CompareTokenNoCase("prop_39key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0xfc, -1);
    } else if (!CompareTokenNoCase("prop_39bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x18, nA, nB, nC, 0xfc, -1);
    }
    if (!CompareTokenNoCase("prop_40", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0x100, -1);
    } else if (!CompareTokenNoCase("prop_40key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x15, nA, nB, nC, 0x100, -1);
    } else if (!CompareTokenNoCase("prop_40bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x1b, nA, nB, nC, 0x100, -1);
    }
    if (!CompareTokenNoCase("prop_41", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xa, nA, nB, nC, 0x104, -1);
    } else if (!CompareTokenNoCase("prop_41key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x104, -1);
    } else if (!CompareTokenNoCase("prop_41bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x13, nA, nB, nC, 0x104, -1);
    }
    if (!CompareTokenNoCase("prop_42", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x108, -1);
    } else if (!CompareTokenNoCase("prop_42key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0x108, -1);
    } else if (!CompareTokenNoCase("prop_42bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x16, nA, nB, nC, 0x108, -1);
    }
    if (!CompareTokenNoCase("prop_43", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xf, nA, nB, nC, 0x10c, -1);
    } else if (!CompareTokenNoCase("prop_43key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x12, nA, nB, nC, 0x10c, -1);
    } else if (!CompareTokenNoCase("prop_43bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x18, nA, nB, nC, 0x10c, -1);
    }
    if (!CompareTokenNoCase("prop_44", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xe, nA, nB, nC, 0x110, -1);
    } else if (!CompareTokenNoCase("prop_44key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x110, -1);
    } else if (!CompareTokenNoCase("prop_44bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x17, nA, nB, nC, 0x110, -1);
    }
    if (!CompareTokenNoCase("prop_45", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x114, -1);
    } else if (!CompareTokenNoCase("prop_45key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0x114, -1);
    } else if (!CompareTokenNoCase("prop_45bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x16, nA, nB, nC, 0x114, -1);
    }
    if (!CompareTokenNoCase("prop_46", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0xd, nA, nB, nC, 0x118, -1);
    } else if (!CompareTokenNoCase("prop_46key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0x10, nA, nB, nC, 0x118, -1);
    } else if (!CompareTokenNoCase("prop_46bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x16, nA, nB, nC, 0x118, -1);
    }
    if (!CompareTokenNoCase("prop_47", GetControllerToken(pLine))) {
        ParseSingleController(GetControllerToken(pLine), pLine + 0x8, nA, nB, nC, 0x11c, -1);
    } else if (!CompareTokenNoCase("prop_47key", GetControllerToken(pLine))) {
        ParseKeyController(GetControllerToken(pLine), pLine + 0xb, nA, nB, nC, 0x11c, -1);
    } else if (!CompareTokenNoCase("prop_47bezierkey", GetControllerToken(pLine))) {
        ParseBezierController(GetControllerToken(pLine), pLine + 0x11, nA, nB, nC, 0x11c, -1);
    }
    ParseBaseController(pLine, nA, nB, nC);
}
