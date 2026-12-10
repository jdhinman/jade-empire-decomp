// Function: je_render_0059b9f0
// Address:  0x0059b9f0 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:28:07.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b9f0
/*
 * Notes:
 * CFontDescriptor::ParseDescriptorLine (0x0059b9f0, 330 bytes) parses a single line from an Aurora bitmap font TXI descriptor file and populates the matching metric or coordinate-array field on the font descriptor object.
 * 
 * Parameters:
 * - this (CFontDescriptor*, ecx): Font descriptor holding m_nNumChars (+0x00), m_fFontHeight (+0x04), m_fBaselineHeight (+0x08), m_fTextureWidth (+0x0C), m_fSpacingR (+0x10), m_fSpacingB (+0x14), m_vUpperLeftCoords (+0x18), and m_vLowerRightCoords (+0x24).
 * - szLine (const char*): Null-terminated text line from the font TXI file.
 * 
 * Algorithm & Side Effects:
 * Evaluates eight independent case-insensitive keyword checks using _stricmp(keyword, ExtractFirstToken(szLine)) [0x006b56cc / 0x005b6600]. When a keyword matches, advances szLine by the exact keyword length and dispatches to the typed parser:
 * 1. "numchars" (+8) -> ParseIntValue [0x005b66b0] into &m_nNumChars (+0x00).
 * 2. "fontheight" (+10) -> ParseFloatValue [0x005b6690] into &m_fFontHeight (+0x04).
 * 3. "baselineheight" (+14) -> ParseFloatValue into &m_fBaselineHeight (+0x08).
 * 4. "texturewidth" (+12) -> ParseFloatValue into &m_fTextureWidth (+0x0C).
 * 5. "spacingR" (+8) -> ParseFloatValue into &m_fSpacingR (+0x10).
 * 6. "spacingB" (+8) -> ParseFloatValue into &m_fSpacingB (+0x14).
 * 7. "upperleftcoords" (+15) -> ParseCoordArray [0x0059b5d0] into &m_vUpperLeftCoords (+0x18).
 * 8. "lowerrightcoords" (+16) -> ParseCoordArray into &m_vLowerRightCoords (+0x24).
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 coalesces the cdecl stack cleanup of ExtractFirstToken (4 bytes) and _stricmp (8 bytes) into a single `add esp, 0xC` per block, cycles scratch registers eax/ecx/edx across the middle lea pairs, and mutates edi/esi directly with `add edi, 0x24` / `add esi, 0x10` on the final block since both registers are dead afterward.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;
};

extern "C" int32_t __cdecl _stricmp(const char* s1, const char* s2);
const char* __cdecl ExtractFirstToken(const char* szLine);
void __cdecl ParseIntValue(const char* szText, int32_t* pOutValue);
void __cdecl ParseFloatValue(const char* szText, float* pOutValue);
void __cdecl ParseCoordArray(const char* szText, SVector3* pOutCoords);

class CFontDescriptor {
public:
    int32_t m_nNumChars;
    float m_fFontHeight;
    float m_fBaselineHeight;
    float m_fTextureWidth;
    float m_fSpacingR;
    float m_fSpacingB;
    SVector3 m_vUpperLeftCoords;
    SVector3 m_vLowerRightCoords;

    void ParseDescriptorLine(const char* szLine);
};

void CFontDescriptor::ParseDescriptorLine(const char* szLine) {
    if (_stricmp("numchars", ExtractFirstToken(szLine)) == 0) {
        ParseIntValue(szLine + 8, &m_nNumChars);
    }
    if (_stricmp("fontheight", ExtractFirstToken(szLine)) == 0) {
        ParseFloatValue(szLine + 10, &m_fFontHeight);
    }
    if (_stricmp("baselineheight", ExtractFirstToken(szLine)) == 0) {
        ParseFloatValue(szLine + 14, &m_fBaselineHeight);
    }
    if (_stricmp("texturewidth", ExtractFirstToken(szLine)) == 0) {
        ParseFloatValue(szLine + 12, &m_fTextureWidth);
    }
    if (_stricmp("spacingR", ExtractFirstToken(szLine)) == 0) {
        ParseFloatValue(szLine + 8, &m_fSpacingR);
    }
    if (_stricmp("spacingB", ExtractFirstToken(szLine)) == 0) {
        ParseFloatValue(szLine + 8, &m_fSpacingB);
    }
    if (_stricmp("upperleftcoords", ExtractFirstToken(szLine)) == 0) {
        ParseCoordArray(szLine + 15, &m_vUpperLeftCoords);
    }
    if (_stricmp("lowerrightcoords", ExtractFirstToken(szLine)) == 0) {
        ParseCoordArray(szLine + 16, &m_vLowerRightCoords);
    }
}
