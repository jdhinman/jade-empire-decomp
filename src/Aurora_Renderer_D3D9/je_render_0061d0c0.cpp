// Function: je_render_0061d0c0
// Address:  0x0061d0c0 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:09:12.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d0c0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora Engine ASCII MDL model parser method CAuroraWaterMeshNode::ParseAsciiLine in Aurora_Renderer_D3D9.cpp. Delegates common mesh node directives to the base CAuroraMeshNode parser, then matches four water-surface-specific ASCII MDL keywords ("forcecyclespeed", "anglecyclespeed", "waterwidth", and "waterheight") and parses their trailing float or integer parameter values into the node's member fields.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAuroraWaterMeshNode* with:
 *   - +0x38: int m_nWaterWidth (grid width parsed via ParseIntValue at szLine + 10).
 *   - +0x3C: int m_nWaterHeight (grid height parsed via ParseIntValue at szLine + 11).
 *   - +0x54: float m_fForceCycleSpeed (wave force cycle speed parsed via ParseFloatValue at szLine + 15).
 *   - +0x58: float m_fAngleCycleSpeed (wave angle cycle speed parsed via ParseFloatValue at szLine + 15).
 * - szLine ([esp+0x08]): const char* single ASCII MDL line buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Calls CAuroraMeshNode::ParseAsciiLine(szLine) to handle base mesh properties.
 * 2. Sequentially extracts the leading keyword via ExtractAsciiKeyword(szLine) and compares it case-insensitively (_stricmp) against each of the four water keywords.
 * 3. On a match, advances szLine past the keyword length (15, 15, 10, or 11 bytes) and invokes ParseFloatValue (0x005B6690) or ParseIntValue (0x005B66B0) to populate the corresponding member field.
 * 
 * Compiler Codegen Notes:
 * The four independent if statements (rather than else-if) match the exact fallthrough control flow, merged cdecl stack cleanups (add esp, 0x0C), and final add edi, 0x3C / add esi, 0x0B strength reduction across all 65 instructions.
 */

extern "C" {
    int __cdecl _stricmp(const char* szA, const char* szB);
    const char* __cdecl ExtractAsciiKeyword(const char* szLine);
    void __cdecl ParseFloatValue(const char* szText, float* pOutValue);
    void __cdecl ParseIntValue(const char* szText, int* pOutValue);
}

class CAuroraMeshNode {
public:
    void ParseAsciiLine(const char* szLine);
};

class CAuroraWaterMeshNode : public CAuroraMeshNode {
public:
    unsigned char m_pad00[0x38];
    int m_nWaterWidth;
    int m_nWaterHeight;
    unsigned char m_pad40[0x14];
    float m_fForceCycleSpeed;
    float m_fAngleCycleSpeed;

    void ParseAsciiLine(const char* szLine);
};

void CAuroraWaterMeshNode::ParseAsciiLine(const char* szLine) {
    CAuroraMeshNode::ParseAsciiLine(szLine);
    if (_stricmp("forcecyclespeed", ExtractAsciiKeyword(szLine)) == 0) {
        ParseFloatValue(szLine + 15, &m_fForceCycleSpeed);
    }
    if (_stricmp("anglecyclespeed", ExtractAsciiKeyword(szLine)) == 0) {
        ParseFloatValue(szLine + 15, &m_fAngleCycleSpeed);
    }
    if (_stricmp("waterwidth", ExtractAsciiKeyword(szLine)) == 0) {
        ParseIntValue(szLine + 10, &m_nWaterWidth);
    }
    if (_stricmp("waterheight", ExtractAsciiKeyword(szLine)) == 0) {
        ParseIntValue(szLine + 11, &m_nWaterHeight);
    }
}
