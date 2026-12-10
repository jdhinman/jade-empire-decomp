// Function: je_render_005b8960
// Address:  0x005b8960 (376 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:48:44.444Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8960
/*
 * Notes:
 * CAurRefModelNode::ParseLine parses ASCII MDL reference-model node properties from a single text line before delegating common node fields to CAurBaseNode::ParseLine. Parameters: implicit this pointer in ecx (CAurRefModelNode*) and const char* pLine. Unless global g_bSkipAsciiNodeParsing is set, the method extracts the leading token via GetAsciiKeyword(pLine) and compares it case-insensitively with _stricmp against seven reference-model keywords: "refModel" (offset 0x3c, string via sscanf "%s"), "reattachable" (offset 0x5c, boolean via ParseAsciiBool), "m_sStartAnimation" (offset 0x60, string via sscanf "%s"), "m_fRandomSpeed" (offset 0x80, float via sscanf "%f"), "m_fRandomStartTime" (offset 0x84, float), "m_fScale" (offset 0x88, float), and "m_sLightmapPrefix" (offset 0x8c, string). For each string property, if sscanf returns 0 items matched, the first byte of the destination buffer is explicitly cleared to NUL. After checking all seven properties (or immediately when parsing is skipped), it calls CAurBaseNode::ParseLine(pLine). MSVC 7.1 /O2 merges stack cleanups for GetAsciiKeyword and _stricmp into single add esp, 0xc instructions and caches destination buffer pointers in ebx for the three string fields.
 */

extern "C" int _stricmp(const char* pA, const char* pB);
extern "C" int sscanf(const char* pBuffer, const char* pFormat, ...);

extern bool g_bSkipAsciiNodeParsing;

const char* GetAsciiKeyword(const char* pLine);
void ParseAsciiBool(const char* pText, int* pOutVal);

struct CAurBaseNode {
    unsigned int m_pad00[15];
    void ParseLine(const char* pLine);
};

struct CAurRefModelNode : CAurBaseNode {
    char m_szRefModel[32];
    int m_bReattachable;
    char m_szStartAnimation[32];
    float m_fRandomSpeed;
    float m_fRandomStartTime;
    float m_fScale;
    char m_szLightmapPrefix[32];

    void ParseLine(const char* pLine);
};

void CAurRefModelNode::ParseLine(const char* pLine) {
    if (!g_bSkipAsciiNodeParsing) {
        if (_stricmp("refModel", GetAsciiKeyword(pLine)) == 0) {
            if (sscanf(pLine + 8, "%s", m_szRefModel) == 0) {
                m_szRefModel[0] = 0;
            }
        }
        if (_stricmp("reattachable", GetAsciiKeyword(pLine)) == 0) {
            ParseAsciiBool(pLine + 12, &m_bReattachable);
        }
        if (_stricmp("m_sStartAnimation", GetAsciiKeyword(pLine)) == 0) {
            if (sscanf(pLine + 17, "%s", m_szStartAnimation) == 0) {
                m_szStartAnimation[0] = 0;
            }
        }
        if (_stricmp("m_fRandomSpeed", GetAsciiKeyword(pLine)) == 0) {
            sscanf(pLine + 14, "%f", &m_fRandomSpeed);
        }
        if (_stricmp("m_fRandomStartTime", GetAsciiKeyword(pLine)) == 0) {
            sscanf(pLine + 18, "%f", &m_fRandomStartTime);
        }
        if (_stricmp("m_fScale", GetAsciiKeyword(pLine)) == 0) {
            sscanf(pLine + 8, "%f", &m_fScale);
        }
        if (_stricmp("m_sLightmapPrefix", GetAsciiKeyword(pLine)) == 0) {
            if (sscanf(pLine + 17, "%s", m_szLightmapPrefix) == 0) {
                m_szLightmapPrefix[0] = 0;
            }
        }
    }
    CAurBaseNode::ParseLine(pLine);
}
