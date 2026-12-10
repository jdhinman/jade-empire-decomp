// Function: je_render_005bfb70
// Address:  0x005bfb70 (339 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:02:22.469Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bfb70
/*
 * Notes:
 * CAurRibbonNode::ParseRibbonLine parses ASCII model definition lines for Aurora ribbon/trail mesh nodes, extracting four floating-point simulation parameters and two boolean rendering flags before delegating to the base mesh node parser.
 * 
 * Signature & Parameters:
 * - this (ECX): CAurRibbonNode* deriving from CAurMeshNode, with ribbon properties at offsets +0x130 (float m_fTaper), +0x134 (float m_fSegmentInterval), +0x138 (float m_fSegmentLife), and +0x13c (float m_fMinDeltaT).
 * - pLine (esp+0x04): const char* pointing to a single ASCII key-value line from an MDL file.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local flags bAdditiveBlend and bSplines to false on the stack.
 * 2. Tests the extracted property token (via AurGetPropertyName(pLine)) case-insensitively with _stricmp against six known ribbon fields:
 *    - "m_fTaper": sscanf(pLine + 8, "%f", &m_fTaper)
 *    - "m_fSegmentInterval": sscanf(pLine + 18, "%f", &m_fSegmentInterval)
 *    - "m_fSegmentLife": sscanf(pLine + 14, "%f", &m_fSegmentLife)
 *    - "m_fMinDeltaT": sscanf(pLine + 12, "%f", &m_fMinDeltaT)
 *    - "m_bAdditiveBlend": AurParseBool(pLine + 16, &bAdditiveBlend)
 *    - "m_bSplines": AurParseBool(pLine + 10, &bSplines)
 * 3. Each test is an independent if (not else-if), so if bAdditiveBlend or bSplines is parsed as true, SetAdditiveBlend(1) / SetSplines(1) are invoked; false values leave existing flags unchanged.
 * 4. Always calls CAurMeshNode::ParsePropertyLine(pLine) to handle inherited mesh attributes.
 * 
 * Codegen Details:
 * MSVC 7.1 allocates a 4-byte stack slot via push ecx for the two local bools ([esp+0xa] and [esp+0xb]), coalesces cdecl stack cleanups across the nested AurGetPropertyName + _stricmp calls (add esp, 0xc), and cycles eax/edx/ecx across successive LEA arguments.
 */

extern "C" {
    int _stricmp(const char* a, const char* b);
    int sscanf(const char* buf, const char* fmt, ...);
    const char* AurGetPropertyName(const char* pLine);
    void AurParseBool(const char* pValue, bool* pOut);
}

class CAurMeshNode {
public:
    int m_nPad0[76];

    void ParsePropertyLine(const char* pLine);
};

class CAurRibbonNode : public CAurMeshNode {
public:
    float m_fTaper;
    float m_fSegmentInterval;
    float m_fSegmentLife;
    float m_fMinDeltaT;

    void SetAdditiveBlend(int bEnable);
    void SetSplines(int bEnable);
    void ParseRibbonLine(const char* pLine);
};

void CAurRibbonNode::ParseRibbonLine(const char* pLine) {
    bool bAdditiveBlend = false;
    bool bSplines = false;

    if (_stricmp("m_fTaper", AurGetPropertyName(pLine)) == 0) {
        sscanf(pLine + 8, "%f", &m_fTaper);
    }
    if (_stricmp("m_fSegmentInterval", AurGetPropertyName(pLine)) == 0) {
        sscanf(pLine + 18, "%f", &m_fSegmentInterval);
    }
    if (_stricmp("m_fSegmentLife", AurGetPropertyName(pLine)) == 0) {
        sscanf(pLine + 14, "%f", &m_fSegmentLife);
    }
    if (_stricmp("m_fMinDeltaT", AurGetPropertyName(pLine)) == 0) {
        sscanf(pLine + 12, "%f", &m_fMinDeltaT);
    }
    if (_stricmp("m_bAdditiveBlend", AurGetPropertyName(pLine)) == 0) {
        AurParseBool(pLine + 16, &bAdditiveBlend);
    }
    if (_stricmp("m_bSplines", AurGetPropertyName(pLine)) == 0) {
        AurParseBool(pLine + 10, &bSplines);
    }

    if (bAdditiveBlend) {
        SetAdditiveBlend(1);
    }
    if (bSplines) {
        SetSplines(1);
    }

    CAurMeshNode::ParsePropertyLine(pLine);
}
