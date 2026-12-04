// Function: je_render_005ddc10
// Address:  0x005ddc10 (693 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T22:10:15.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddc10
/*
 * Notes:
 * Aurora ASCII camera preset line parser `CAuroraCameraPresetParser::ParseCameraPresetLine` (0x005ddc10, 693 bytes) in Aurora_Renderer_D3D9.cpp. Uses `__thiscall` (`ecx` = camera preset object, `pLine` = ASCII text line) and evaluates 17 sequential independent `if` statements comparing the leading keyword token (0x005b6600) case-insensitively (0x006b56cc) and advancing `pLine` by the exact keyword length before parsing each field: `offset` (+0x24, 3-float vector via 0x005b6650) and 16 scalar float/limit fields parsed via 0x005b6690: `dist` (+0x30), `speed` (+0x34), `spring` (+0x38), `yaw` (+0x3c), `turn` (+0x40), `pitch` (+0x44), `tilt` (+0x48), `clampyaw` (+0x4c), `minyaw` (+0x50), `maxyaw` (+0x54), `clamppitch` (+0x58), `minpitch` (+0x5c), `maxpitch` (+0x60), `clampdist` (+0x64), `mindist` (+0x68), and `maxdist` (+0x6c). Because `clampdist` is the last check and both `edi`/`esi` are dead afterward, MSVC 2003 emits `add edi, 0x64` / `add esi, 0x9` in place rather than `lea`. Documents the exact ASCII camera preset schema and struct field offsets (+0x24..+0x6c) for Jade Empire camera distance, FOV/pitch, and follow-spring mods.
 */

extern "C" {
char* GetLineToken(const char* pLine);
int CompareToken(const char* szExpected, const char* szToken);
void ParseFloatField(const char* pRest, float* pOut);
void ParseVec3Field(const char* pRest, float* pOut);
}

struct CAuroraCameraPresetParser {
    unsigned char m_pad0[0x24];
    float m_vOffset[3];    // 0x24
    float m_fDist;         // 0x30
    float m_fSpeed;        // 0x34
    float m_fSpring;       // 0x38
    float m_fYaw;          // 0x3c
    float m_fTurn;         // 0x40
    float m_fPitch;        // 0x44
    float m_fTilt;         // 0x48
    float m_fClampYaw;     // 0x4c
    float m_fMinYaw;       // 0x50
    float m_fMaxYaw;       // 0x54
    float m_fClampPitch;   // 0x58
    float m_fMinPitch;     // 0x5c
    float m_fMaxPitch;     // 0x60
    float m_fClampDist;    // 0x64
    float m_fMinDist;      // 0x68
    float m_fMaxDist;      // 0x6c

    void ParseCameraPresetLine(const char* pLine);
};

void CAuroraCameraPresetParser::ParseCameraPresetLine(const char* pLine) {
    if (CompareToken("turn", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x4, &m_fTurn);
    }
    if (CompareToken("spring", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x6, &m_fSpring);
    }
    if (CompareToken("dist", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x4, &m_fDist);
    }
    if (CompareToken("offset", GetLineToken(pLine)) == 0) {
        ParseVec3Field(pLine + 0x6, m_vOffset);
    }
    if (CompareToken("yaw", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x3, &m_fYaw);
    }
    if (CompareToken("pitch", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x5, &m_fPitch);
    }
    if (CompareToken("tilt", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x4, &m_fTilt);
    }
    if (CompareToken("speed", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x5, &m_fSpeed);
    }
    if (CompareToken("minyaw", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x6, &m_fMinYaw);
    }
    if (CompareToken("maxyaw", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x6, &m_fMaxYaw);
    }
    if (CompareToken("minpitch", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x8, &m_fMinPitch);
    }
    if (CompareToken("maxpitch", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x8, &m_fMaxPitch);
    }
    if (CompareToken("mindist", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x7, &m_fMinDist);
    }
    if (CompareToken("maxdist", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x7, &m_fMaxDist);
    }
    if (CompareToken("clampyaw", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x8, &m_fClampYaw);
    }
    if (CompareToken("clamppitch", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0xa, &m_fClampPitch);
    }
    if (CompareToken("clampdist", GetLineToken(pLine)) == 0) {
        ParseFloatField(pLine + 0x9, &m_fClampDist);
    }
}
