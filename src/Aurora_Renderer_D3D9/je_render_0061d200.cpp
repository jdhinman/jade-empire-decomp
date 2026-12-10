// Function: je_render_0061d200
// Address:  0x0061d200 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:54:39.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d200
/*
 * Notes:
 * CAurAnimClip::ParseLine parses ASCII animation clip directives ("fps" and "loop") from a model definition line before delegating remaining keywords to CAurAnimBase::ParseLine. Parameters: implicit this pointer in ecx (CAurAnimClip*) and const char* pLine. First, it extracts the leading keyword via GetAsciiKeyword(pLine) and compares it case-insensitively against "fps" using _stricmp; on a match, it invokes ParseAsciiFloat(pLine + 3, &m_fFps) to populate the frame-rate float at offset 0x38. Next, it checks the keyword against "loop"; on a match, it invokes ParseAsciiInt(pLine + 4, &m_bLoop) to populate the loop flag at offset 0x44. Finally, it unconditionally forwards pLine to CAurAnimBase::ParseLine(pLine). MSVC 7.1 /O2 merges stack cleanup across GetAsciiKeyword and _stricmp into add esp, 0xc.
 */

extern "C" int _stricmp(const char* pA, const char* pB);

const char* GetAsciiKeyword(const char* pLine);
void ParseAsciiFloat(const char* pText, float* pOutVal);
void ParseAsciiBool(const char* pText, bool* pOutVal);

struct CAurAnimBase {
    unsigned int m_pad00[14];
    float m_fFps;
    unsigned int m_pad3C[2];
    bool m_bLoop;

    void ParseLine(const char* pLine);
};

struct CAurAnimClip : CAurAnimBase {
    void ParseLine(const char* pLine);
};

void CAurAnimClip::ParseLine(const char* pLine) {
    bool& bLoop = m_bLoop;
    if (_stricmp("fps", GetAsciiKeyword(pLine)) == 0) {
        ParseAsciiFloat(pLine + 3, &m_fFps);
    }
    if (_stricmp("loop", GetAsciiKeyword(pLine)) == 0) {
        ParseAsciiBool(pLine + 4, &bLoop);
    }
    CAurAnimBase::ParseLine(pLine);
}
