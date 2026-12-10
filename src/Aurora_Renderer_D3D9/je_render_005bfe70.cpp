// Function: je_render_005bfe70
// Address:  0x005bfe70 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:11:36.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bfe70
/*
 * Notes:
 * CSkinMeshNode::ParseAsciiLine (0x005bfe70, 116 B) in Aurora_Renderer_D3D9.cpp parses skinned-mesh vertex weight and bone constant index directives from ASCII MDL node text before delegating to the base mesh node parser.
 * 
 * Parameters & Key Struct Offsets (CSkinMeshNode):
 * - this (ECX -> EDI): CSkinMeshNode* model node being loaded.
 * - szLine (const char*, [esp+4] -> ESI): current ASCII MDL input line.
 * - g_bDisableMeshExtensions (unsigned char, 0x0079bb4c): global flag that skips extended node parsing when non-zero.
 * - +0x120 (m_skinWeights): skin weight list populated via ParseSkinWeights (0x005bf120) when keyword is "weights" (slicing szLine + 7).
 * - +0x154 (m_boneConstantIndices): shader bone constant index list populated via ParseBoneConstantIndices (0x005b91e0) when keyword is "boneconstantindices" (slicing szLine + 19).
 * 
 * Algorithm & Side Effects:
 * - Checks g_bDisableMeshExtensions == 0. When enabled, extracts the leading keyword via ExtractLineKeyword (0x005b6600) and compares case-insensitively via _stricmp (0x006b56cc) against "weights" and "boneconstantindices", invoking the corresponding list parsers with the remainder of szLine.
 * - Unconditionally forwards szLine to ParseBaseLine (0x005bf330) to handle standard trimesh directives.
 * 
 * Compiler Codegen & Modding Notes:
 * - Matching the exact ExtractLineKeyword/_stricmp call sequence and +0x120/+0x154 field offsets reproduces all 40 instructions byte-for-byte on first attempt, directly mirroring sibling CClothMeshNode::ParseAsciiLine (0x005bfcd0).
 * - Modders authoring custom skinned ASCII MDL characters can inspect the exact keyword spellings and bone-weight parsing hooks here.
 */

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" const char* __cdecl ExtractLineKeyword(const char* szLine);
extern "C" void __cdecl ParseSkinWeights(const char* szArgs, void* pOutWeights);
extern "C" void __cdecl ParseBoneConstantIndices(const char* szArgs, void* pOutIndices);

extern unsigned char g_bDisableMeshExtensions;

class CSkinMeshNode {
public:
    unsigned char m_pad00[0x120];
    unsigned char m_skinWeights[0x34];
    unsigned char m_boneConstantIndices[0x10];

    void ParseBaseLine(const char* szLine);
    void ParseAsciiLine(const char* szLine);
};

void CSkinMeshNode::ParseAsciiLine(const char* szLine) {
    if (g_bDisableMeshExtensions == 0) {
        if (_stricmp("weights", ExtractLineKeyword(szLine)) == 0) {
            ParseSkinWeights(szLine + 7, m_skinWeights);
        }
        if (_stricmp("boneconstantindices", ExtractLineKeyword(szLine)) == 0) {
            ParseBoneConstantIndices(szLine + 19, m_boneConstantIndices);
        }
    }
    ParseBaseLine(szLine);
}
