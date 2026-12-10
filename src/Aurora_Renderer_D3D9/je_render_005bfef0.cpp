// Function: je_render_005bfef0
// Address:  0x005bfef0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:12:13.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bfef0
/*
 * Notes:
 * CAabbMeshNode::ParseAsciiLine (0x005bfef0, 116 B) in Aurora_Renderer_D3D9.cpp parses walkmesh AABB-tree and puddle-face directives from ASCII MDL node text before delegating to the base mesh node parser, direct twin of CSkinMeshNode::ParseAsciiLine (0x005bfe70).
 * 
 * Parameters & Key Struct Offsets (CAabbMeshNode):
 * - this (ECX -> EDI): CAabbMeshNode* walkmesh/AABB node being loaded.
 * - szLine (const char*, [esp+4] -> ESI): current ASCII MDL input line.
 * - g_bDisableMeshExtensions (unsigned char, 0x0079bb4c): global toggle gating the "aabb" directive (note "puddlefaces" is parsed unconditionally).
 * - +0x120 (m_aabbData): AABB tree structure populated via ParseAabbTree (0x005b6b00) when keyword is "aabb" (szLine + 4).
 * - +0x13c (m_puddleFaces): puddle/water face list populated via ParsePuddleFaces (0x005b8e90) when keyword is "puddlefaces" (szLine + 11).
 * 
 * Algorithm & Side Effects:
 * - If g_bDisableMeshExtensions == 0 and ExtractLineKeyword(szLine) matches "aabb" case-insensitively (_stricmp 0x006b56cc), calls ParseAabbTree(szLine + 4, m_aabbData).
 * - Unconditionally checks ExtractLineKeyword(szLine) against "puddlefaces"; on match calls ParsePuddleFaces(szLine + 11, m_puddleFaces).
 * - Always forwards szLine to ParseBaseLine (0x005bf330) to parse standard mesh fields.
 * 
 * Compiler Codegen & Modding Notes:
 * - Placing the "puddlefaces" check outside the g_bDisableMeshExtensions guard reproduces the exact branch target at 0x005bff2c and all 40 instructions byte-for-byte on first attempt.
 * - Modders building custom level walkmeshes (.wok/.mdl) can inspect AABB and puddle-surface face parsing here.
 */

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" const char* __cdecl ExtractLineKeyword(const char* szLine);
extern "C" void __cdecl ParseAabbTree(const char* szArgs, void* pOutAabb);
extern "C" void __cdecl ParsePuddleFaces(const char* szArgs, void* pOutPuddles);

extern unsigned char g_bDisableMeshExtensions;

class CAabbMeshNode {
public:
    unsigned char m_pad00[0x120];
    unsigned char m_aabbData[0x1c];
    unsigned char m_puddleFaces[0x10];

    void ParseBaseLine(const char* szLine);
    void ParseAsciiLine(const char* szLine);
};

void CAabbMeshNode::ParseAsciiLine(const char* szLine) {
    if (g_bDisableMeshExtensions == 0) {
        if (_stricmp("aabb", ExtractLineKeyword(szLine)) == 0) {
            ParseAabbTree(szLine + 4, m_aabbData);
        }
    }
    if (_stricmp("puddlefaces", ExtractLineKeyword(szLine)) == 0) {
        ParsePuddleFaces(szLine + 11, m_puddleFaces);
    }
    ParseBaseLine(szLine);
}
