// Function: je_render_005b72d0
// Address:  0x005b72d0 (375 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:49:03.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b72d0
/*
 * Notes:
 * CAurMaterialShader::ParseTextureLine parses ASCII material shader definition lines in the Aurora D3D9 renderer, delegating base shader properties to ParseBaseLine(szLine) and then checking six texture-slot directives.
 * 
 * Parameters: const char* szLine (current text line from a material/shader script).
 * 
 * Key CAurMaterialShader fields: six contiguous 32-byte null-terminated texture name buffers starting at offset +0x60: m_szTexture0 (+0x60), m_szTexture1 (+0x80), m_szTexture2 (+0xA0), m_szTexture3 (+0xC0), m_szBumpMap (+0xE0), and m_szEnvMap (+0x100).
 * 
 * Algorithm: calls ParseBaseLine(szLine), then tests ExtractKeyword(szLine) case-insensitively via _stricmp against "Texture0", "Texture1", "Texture2", "Texture3", "bumpmap", and "envmap". For each matching keyword, it extracts the following whitespace-delimited token using sscanf(szLine + keywordLen, "%s", pDest) (offsets +8 for Texture0..3, +7 for bumpmap, +6 for envmap); if sscanf parses zero items, it clears pDest[0] to NUL.
 * 
 * Under MSVC 7.1 /O2, binding all six 32-byte member array addresses into local char* pointers right after ParseBaseLine reproduces the upfront hoisting of all six lea instructions (placing pTex0 in ebx, pTex1 in ebp, pEnv in esi via add esi, 0x100, and spilling pTex2/pTex3/pBump to stack slots), matching all 129 instructions with zero stack delta.
 */

#include <stdio.h>
#include <string.h>

extern "C" const char* ExtractKeyword(const char* szLine);

class CAurMaterialShader {
public:
    int m_nPad0[24];
    char m_szTexture0[32];
    char m_szTexture1[32];
    char m_szTexture2[32];
    char m_szTexture3[32];
    char m_szBumpMap[32];
    char m_szEnvMap[32];

    void ParseBaseLine(const char* szLine);
    void ParseTextureLine(const char* szLine);
};

void CAurMaterialShader::ParseTextureLine(const char* szLine) {
    ParseBaseLine(szLine);
    char* pTex0 = m_szTexture0;
    char* pTex1 = m_szTexture1;
    char* pTex2 = m_szTexture2;
    char* pTex3 = m_szTexture3;
    char* pBump = m_szBumpMap;
    char* pEnv = m_szEnvMap;
    if (_stricmp("Texture0", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 8, "%s", pTex0) == 0) pTex0[0] = 0;
    }
    if (_stricmp("Texture1", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 8, "%s", pTex1) == 0) pTex1[0] = 0;
    }
    if (_stricmp("Texture2", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 8, "%s", pTex2) == 0) pTex2[0] = 0;
    }
    if (_stricmp("Texture3", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 8, "%s", pTex3) == 0) pTex3[0] = 0;
    }
    if (_stricmp("bumpmap", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 7, "%s", pBump) == 0) pBump[0] = 0;
    }
    if (_stricmp("envmap", ExtractKeyword(szLine)) == 0) {
        if (sscanf(szLine + 6, "%s", pEnv) == 0) pEnv[0] = 0;
    }
}
