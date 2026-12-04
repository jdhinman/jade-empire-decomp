// Function: je_render_005ba130
// Address:  0x005ba130 (1041 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:41:24.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ba130
/*
 * Notes:
 * Aurora ASCII MDL Light Node parser method `CAuroraMdlLightNodeParser::ParseLightNodeLine` (0x005ba130, 1,041 bytes) in Aurora_Renderer_D3D9.cpp. Uses `__thiscall` (`ecx` = light node parser object, `pLine` = current ASCII MDL text line). First checks a global parser-state flag (`g_bInAnimationSection`); when parsing geometry (flag == 0), evaluates 22 sequential independent `if` blocks comparing the leading keyword token (0x005b6600) case-insensitively (0x006b56cc) and advancing `pLine` by the exact keyword length before extracting each field into the light node struct: `ambientonly` (+0x80), `shadow` (+0x88), `nAffectType` (+0x84), `lightpriority` (+0x7c), `flarehitcheck` (+0x8c), `fadingLight` (+0x90), and `nSceneAmbientOnly` (+0x94) via `ParseIntField` (0x005b66b0); `texturenames` (+0x70, 0x005b7e30), `flaresizes` (+0x4c, 0x005b8e90), `flarepositions` (+0x58, 0x005b8e90), and `flarecolorshifts` (+0x64, 0x0059b5d0); RGB triples `color` (+0x98), `shadowcolor` (+0xa4), and `rimlightColor` (+0xb0) via an inline `Vec3` `sscanf("%f %f %f")` helper; and scalar floats `flareradius` (+0x3c), `radius` (+0xbc), `shadowradius` (+0xc0), `verticaldisplacement` (+0xc4), `multiplier` (+0xc8), `shadowfadestart` (+0xcc), `shadowfadeend` (+0xd0), and `shadowalpha` (+0xd4) via `sscanf("%f")`. Finally delegates unconditionally to `ParseBaseNodeLine` (0x005b82d0). This documents the complete Jade Empire ASCII light node schema (including Jade-specific rim lighting, fading light, scene ambient, and shadow fade/alpha fields) for MDL exporters and area-lighting mods.
 */

extern "C" {
char* GetLineToken(const char* pLine);
int CompareToken(const char* szExpected, const char* szToken);
void ParseIntField(const char* pRest, int* pOut);
void ParseStringArrayField(const char* pRest, void* pOut);
void ParseFloatArrayField(const char* pRest, void* pOut);
void ParseVec3ArrayField(const char* pRest, void* pOut);
int sscanf(const char* pBuf, const char* pFmt, ...);
}

extern unsigned char g_bInAnimationSection;

struct Vec3 {
    float x, y, z;
};

inline void ParseVec3Field(const char* pRest, Vec3* pOut) {
    sscanf(pRest, "%f %f %f", &pOut->x, &pOut->y, &pOut->z);
}

struct CAuroraMdlLightNodeParser {
    unsigned char m_pad0[0x3c];
    float m_fFlareRadius;            // 0x3c
    unsigned char m_pad40[0x0c];     // 0x40..0x4b
    unsigned char m_aFlareSizes[12]; // 0x4c
    unsigned char m_aFlarePos[12];   // 0x58
    unsigned char m_aFlareColors[12];// 0x64
    unsigned char m_aTextureNames[12];// 0x70
    int m_nLightPriority;            // 0x7c
    int m_nAmbientOnly;              // 0x80
    int m_nAffectType;               // 0x84
    int m_nShadow;                   // 0x88
    int m_nFlareHitCheck;            // 0x8c
    int m_nFadingLight;              // 0x90
    int m_nSceneAmbientOnly;         // 0x94
    Vec3 m_vColor;                   // 0x98
    Vec3 m_vShadowColor;             // 0xa4
    Vec3 m_vRimlightColor;           // 0xb0
    float m_fRadius;                 // 0xbc
    float m_fShadowRadius;           // 0xc0
    float m_fVerticalDisplacement;   // 0xc4
    float m_fMultiplier;             // 0xc8
    float m_fShadowFadeStart;        // 0xcc
    float m_fShadowFadeEnd;          // 0xd0
    float m_fShadowAlpha;            // 0xd4

    void ParseBaseNodeLine(const char* pLine);
    void ParseLightNodeLine(const char* pLine);
};

void CAuroraMdlLightNodeParser::ParseLightNodeLine(const char* pLine) {
    if (!g_bInAnimationSection) {
        if (CompareToken("ambientonly", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0xb, &m_nAmbientOnly);
        }
        if (CompareToken("shadow", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0x6, &m_nShadow);
        }
        if (CompareToken("nAffectType", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0xb, &m_nAffectType);
        }
        if (CompareToken("lightpriority", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0xd, &m_nLightPriority);
        }
        if (CompareToken("flarehitcheck", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0xd, &m_nFlareHitCheck);
        }
        if (CompareToken("texturenames", GetLineToken(pLine)) == 0) {
            ParseStringArrayField(pLine + 0xc, m_aTextureNames);
        }
        if (CompareToken("flaresizes", GetLineToken(pLine)) == 0) {
            ParseFloatArrayField(pLine + 0xa, m_aFlareSizes);
        }
        if (CompareToken("flarepositions", GetLineToken(pLine)) == 0) {
            ParseFloatArrayField(pLine + 0xe, m_aFlarePos);
        }
        if (CompareToken("flarecolorshifts", GetLineToken(pLine)) == 0) {
            ParseVec3ArrayField(pLine + 0x10, m_aFlareColors);
        }
        if (CompareToken("flareradius", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xb, "%f", &m_fFlareRadius);
        }
        if (CompareToken("fadingLight", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0xb, &m_nFadingLight);
        }
        if (CompareToken("nSceneAmbientOnly", GetLineToken(pLine)) == 0) {
            ParseIntField(pLine + 0x11, &m_nSceneAmbientOnly);
        }
        if (CompareToken("color", GetLineToken(pLine)) == 0) {
            ParseVec3Field(pLine + 0x5, &m_vColor);
        }
        if (CompareToken("shadowcolor", GetLineToken(pLine)) == 0) {
            ParseVec3Field(pLine + 0xb, &m_vShadowColor);
        }
        if (CompareToken("rimlightColor", GetLineToken(pLine)) == 0) {
            ParseVec3Field(pLine + 0xd, &m_vRimlightColor);
        }
        if (CompareToken("radius", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0x6, "%f", &m_fRadius);
        }
        if (CompareToken("shadowradius", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xc, "%f", &m_fShadowRadius);
        }
        if (CompareToken("verticaldisplacement", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0x14, "%f", &m_fVerticalDisplacement);
        }
        if (CompareToken("multiplier", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xa, "%f", &m_fMultiplier);
        }
        if (CompareToken("shadowfadestart", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xf, "%f", &m_fShadowFadeStart);
        }
        if (CompareToken("shadowfadeend", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xd, "%f", &m_fShadowFadeEnd);
        }
        if (CompareToken("shadowalpha", GetLineToken(pLine)) == 0) {
            sscanf(pLine + 0xb, "%f", &m_fShadowAlpha);
        }
    }
    ParseBaseNodeLine(pLine);
}
