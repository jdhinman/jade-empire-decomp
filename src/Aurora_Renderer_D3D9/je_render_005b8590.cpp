// Function: je_render_005b8590
// Address:  0x005b8590 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:14:29.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8590
/*
 * Notes:
 * CCollisionCapsuleNode::ParseAsciiLine parses a single line of an ASCII Aurora MDL model definition for a collision capsule node in the D3D9 renderer subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`CCollisionCapsuleNode*`, derived from `CModelNodeBase` of size 0x3c):
 *   - `+0x3c` (`Vector3 m_vPointA`): 3D endpoint/axis vector for the capsule segment.
 *   - `+0x48` (`float m_fRadius`): primary collision capsule radius.
 *   - `+0x4c` (`float m_fClothRadius`): secondary cloth-simulation collision radius.
 *   - `+0x50` (`bool m_bCollideWithRoomsOnly`): restricts collision tests to room geometry when set.
 *   - `+0x51` (`bool m_bBlockLensFlares`): marks the capsule as an occluder for lens flares when set.
 * - `szLine` (`const char*`): raw text line read from the ASCII model file.
 * 
 * Algorithm and side effects:
 * When the global parser flag `g_bSkipAsciiProperties` (`0x79bb4c`) is false (zero), the method extracts the leading whitespace-delimited keyword via `GetFirstToken(szLine)` (`0x5b6600`) and performs five sequential case-insensitive comparisons via `_stricmp` (`0x6b56cc`):
 * 1. `"m_vPointA"`: scans three floats from `szLine + 9` into `m_vPointA` via `sscanf("%f %f %f")`.
 * 2. `"m_fRadius"`: scans one float from `szLine + 9` into `m_fRadius`.
 * 3. `"m_fClothRadius"`: scans one float from `szLine + 14` into `m_fClothRadius`.
 * 4. `"collidewithroomsonly"`: parses a boolean from `szLine + 20` via `ParseBoolValue` (`0x5b6760`).
 * 5. `"blocklensflares"`: parses a boolean from `szLine + 15` via `ParseBoolValue`.
 * Note that the checks are independent `if` statements rather than `else if`, so all five token comparisons execute whenever `g_bSkipAsciiProperties` is clear. Regardless of `g_bSkipAsciiProperties`, the method concludes by forwarding `szLine` to `CModelNodeBase::ParseAsciiLine` (`0x5b82d0`) to handle common node properties such as parent linkage.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 `/O2` shrink-wraps `push ebx` / `push ebp` inside the `!g_bSkipAsciiProperties` guard and hoists `lea ebx, [edi+0x50]` and `lea ebp, [edi+0x51]` before the first token check; taking local `bool*` addresses reproduces this exact hoisting, while an inline `ParseVector3(szValue, &m_vPointA)` helper emits the base-plus-offset addressing (`lea eax, [edi+0x3c]; lea ecx, [eax+0x8]; lea edx, [eax+0x4]`) for the three `sscanf` output pointers.
 */

#include "je_common.h"

extern bool g_bSkipAsciiProperties;
extern const char* GetFirstToken(const char* szLine);
extern "C" int _stricmp(const char* szA, const char* szB);
extern "C" int sscanf(const char* szBuffer, const char* szFormat, ...);
extern void ParseBoolValue(const char* szValue, bool* pOut);

inline void ParseVector3(const char* szValue, Vector3* pOut) {
    sscanf(szValue, "%f %f %f", &pOut->x, &pOut->y, &pOut->z);
}

struct CModelNodeBase {
    uint8_t m_pad00[0x3c];

    void ParseAsciiLine(const char* szLine);
};

struct CCollisionCapsuleNode : public CModelNodeBase {
    Vector3 m_vPointA;
    float   m_fRadius;
    float   m_fClothRadius;
    bool    m_bCollideWithRoomsOnly;
    bool    m_bBlockLensFlares;

    void ParseAsciiLine(const char* szLine);
};

void CCollisionCapsuleNode::ParseAsciiLine(const char* szLine) {
    if (!g_bSkipAsciiProperties) {
        bool* pCollide = &m_bCollideWithRoomsOnly;
        bool* pLens = &m_bBlockLensFlares;
        if (_stricmp("m_vPointA", GetFirstToken(szLine)) == 0) {
            ParseVector3(szLine + 9, &m_vPointA);
        }
        if (_stricmp("m_fRadius", GetFirstToken(szLine)) == 0) {
            sscanf(szLine + 9, "%f", &m_fRadius);
        }
        if (_stricmp("m_fClothRadius", GetFirstToken(szLine)) == 0) {
            sscanf(szLine + 14, "%f", &m_fClothRadius);
        }
        if (_stricmp("collidewithroomsonly", GetFirstToken(szLine)) == 0) {
            ParseBoolValue(szLine + 20, pCollide);
        }
        if (_stricmp("blocklensflares", GetFirstToken(szLine)) == 0) {
            ParseBoolValue(szLine + 15, pLens);
        }
    }
    CModelNodeBase::ParseAsciiLine(szLine);
}
