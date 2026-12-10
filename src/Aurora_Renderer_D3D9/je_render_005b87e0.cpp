// Function: je_render_005b87e0
// Address:  0x005b87e0 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:44:48.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b87e0
/*
 * Notes:
 * CAurCollisionNode::ParseAsciiLine parses ASCII MDL node property lines for collision geometry nodes before delegating to CAurBaseNode::ParseAsciiLine. When the global skip flag g_bSkipAsciiNodeParse is zero, it extracts the leading keyword token via ExtractLineToken(pLine) and performs seven independent case-insensitive _stricmp checks: m_vPointA (+0x3c), m_vPointB (+0x54), and m_vPointC (+0x60) are parsed as 3-float vectors with sscanf("%f %f %f") at offset +9; m_fRadius (+0x48) and m_fClothRadius (+0x4c) are parsed as single floats at offsets +9 and +14; and collidewithroomsonly (+0x50) and blocklensflares (+0x51) are parsed via ParseAsciiBool at offsets +20 and +15. Regardless of g_bSkipAsciiNodeParse, the line is always forwarded to the base node parser at the end.
 */

extern "C" {
    int __cdecl _stricmp(const char* pA, const char* pB);
    int __cdecl sscanf(const char* pStr, const char* pFormat, ...);
}

extern unsigned char g_bSkipAsciiNodeParse;

const char* ExtractLineToken(const char* pLine);
void ParseAsciiBool(const char* pText, unsigned char* pOutFlag);

struct SVector3 {
    float x;
    float y;
    float z;

    void Parse(const char* pText) {
        sscanf(pText, "%f %f %f", &x, &y, &z);
    }
};

struct CAurBaseNode {
    void ParseAsciiLine(const char* pLine);
};

struct CAurCollisionNode : public CAurBaseNode {
    unsigned int m_pad00[15];
    SVector3 m_vPointA;
    float m_fRadius;
    float m_fClothRadius;
    unsigned char m_bCollideWithRoomsOnly;
    unsigned char m_bBlockLensFlares;
    unsigned char m_pad52[2];
    SVector3 m_vPointB;
    SVector3 m_vPointC;

    void ParseAsciiLine(const char* pLine);
};

void CAurCollisionNode::ParseAsciiLine(const char* pLine) {
    if (g_bSkipAsciiNodeParse == 0) {
        unsigned char* pCollide = &m_bCollideWithRoomsOnly;
        unsigned char* pFlares = &m_bBlockLensFlares;
        if (_stricmp("m_vPointA", ExtractLineToken(pLine)) == 0) {
            m_vPointA.Parse(pLine + 9);
        }
        if (_stricmp("m_vPointB", ExtractLineToken(pLine)) == 0) {
            m_vPointB.Parse(pLine + 9);
        }
        if (_stricmp("m_vPointC", ExtractLineToken(pLine)) == 0) {
            m_vPointC.Parse(pLine + 9);
        }
        if (_stricmp("m_fRadius", ExtractLineToken(pLine)) == 0) {
            sscanf(pLine + 9, "%f", &m_fRadius);
        }
        if (_stricmp("m_fClothRadius", ExtractLineToken(pLine)) == 0) {
            sscanf(pLine + 14, "%f", &m_fClothRadius);
        }
        if (_stricmp("collidewithroomsonly", ExtractLineToken(pLine)) == 0) {
            ParseAsciiBool(pLine + 20, pCollide);
        }
        if (_stricmp("blocklensflares", ExtractLineToken(pLine)) == 0) {
            ParseAsciiBool(pLine + 15, pFlares);
        }
    }
    CAurBaseNode::ParseAsciiLine(pLine);
}
