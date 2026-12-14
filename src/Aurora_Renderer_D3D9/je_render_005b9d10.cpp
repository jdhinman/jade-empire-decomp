// Function: je_render_005b9d10
// Address:  0x005b9d10 (508 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:05:55.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9d10
/*
 * Notes:
 * Dispatches ASCII `.mdl` node transform controller keywords (position, orientation, scale and their linear/bezier keyframed variants) to the appropriate controller parser (ParseTransformControllers, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - Free __cdecl function taking 4 arguments: `const char* szLine`, `void* pNode`, `void* pAnim`, `int nFlags` (`ret`).
 * 
 * Algorithm & Controller IDs:
 * 1. Position group (controller ID 0x08 / 8): matches `"position"` (static, aux -1 via 0x005b7fd0), `"positionkey"` (linear, aux 0x10 via 0x005b97e0), or `"positionbezierkey"` (bezier, aux 0x10 via 0x005b9aa0) using case-insensitive `_stricmp` (0x006b56cc) against GetFirstToken(szLine) (0x005b6600).
 * 2. Orientation group (controller ID 0x14 / 20): matches `"orientation"` (aux -1), `"orientationkey"` (aux 0x1c), or `"orientationbezierkey"` (aux 0x1c).
 * 3. Scale group (controller ID 0x24 / 36): matches `"scale"`, `"scalekey"`, or `"scalebezierkey"` (all aux -1).
 * - Passes `szLine + strlen(keyword)` as the remainder string to each parser.
 */

#include "je_common.h"
#include <string.h>

extern const char* __cdecl GetFirstToken(const char* szLine);
extern void __cdecl ParseStaticController(const char* szToken, const char* szRest, void* pNode, void* pAnim, int nFlags, int nControllerId, int nAuxId);
extern void __cdecl ParseLinearKeyController(const char* szToken, const char* szRest, void* pNode, void* pAnim, int nFlags, int nControllerId, int nAuxId);
extern void __cdecl ParseBezierKeyController(const char* szToken, const char* szRest, void* pNode, void* pAnim, int nFlags, int nControllerId, int nAuxId);

void ParseTransformControllers(const char* szLine, void* pNode, void* pAnim, int nFlags) {
    if (_stricmp("position", GetFirstToken(szLine)) == 0) {
        ParseStaticController(GetFirstToken(szLine), szLine + 8, pNode, pAnim, nFlags, 8, -1);
    } else if (_stricmp("positionkey", GetFirstToken(szLine)) == 0) {
        ParseLinearKeyController(GetFirstToken(szLine), szLine + 11, pNode, pAnim, nFlags, 8, 16);
    } else if (_stricmp("positionbezierkey", GetFirstToken(szLine)) == 0) {
        ParseBezierKeyController(GetFirstToken(szLine), szLine + 17, pNode, pAnim, nFlags, 8, 16);
    }

    if (_stricmp("orientation", GetFirstToken(szLine)) == 0) {
        ParseStaticController(GetFirstToken(szLine), szLine + 11, pNode, pAnim, nFlags, 20, -1);
    } else if (_stricmp("orientationkey", GetFirstToken(szLine)) == 0) {
        ParseLinearKeyController(GetFirstToken(szLine), szLine + 14, pNode, pAnim, nFlags, 20, 28);
    } else if (_stricmp("orientationbezierkey", GetFirstToken(szLine)) == 0) {
        ParseBezierKeyController(GetFirstToken(szLine), szLine + 20, pNode, pAnim, nFlags, 20, 28);
    }

    if (_stricmp("scale", GetFirstToken(szLine)) == 0) {
        ParseStaticController(GetFirstToken(szLine), szLine + 5, pNode, pAnim, nFlags, 36, -1);
    } else if (_stricmp("scalekey", GetFirstToken(szLine)) == 0) {
        ParseLinearKeyController(GetFirstToken(szLine), szLine + 8, pNode, pAnim, nFlags, 36, -1);
    } else if (_stricmp("scalebezierkey", GetFirstToken(szLine)) == 0) {
        ParseBezierKeyController(GetFirstToken(szLine), szLine + 14, pNode, pAnim, nFlags, 36, -1);
    }
}
