// Function: je_render_005b86a0
// Address:  0x005b86a0 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:27:27.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b86a0
/*
 * Notes:
 * CPhysicsCapsuleConfig::ParseConfigLine parses a single text configuration line for a capsule/pill physics collision primitive, matching six property keys and populating endpoints, radii, and collision/lens-flare boolean flags before delegating to the base config line parser.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CPhysicsCapsuleConfig*`, `ecx`):
 *   - `+0x3c..+0x47`: `CVector m_vPointA` (key `"m_vPointA"`, offset `+9`, parsed with `"%f %f %f"`).
 *   - `+0x48`: `float m_fRadius` (key `"m_fRadius"`, offset `+9`, `"%f"`).
 *   - `+0x4c`: `float m_fClothRadius` (key `"m_fClothRadius"`, offset `+14`, `"%f"`).
 *   - `+0x50`: `uint8_t m_bCollideWithRoomsOnly` (key `"collidewithroomsonly"`, offset `+20`).
 *   - `+0x51`: `uint8_t m_bBlockLensFlares` (key `"blocklensflares"`, offset `+15`).
 *   - `+0x54..+0x5f`: `CVector m_vPointB` (key `"m_vPointB"`, offset `+9`, `"%f %f %f"`).
 * - `szLine` (`const char*`, `[esp+0x4]`): raw configuration line string.
 * - Global `g_bSkipGobParse` (`0x79bb4c`): skips all six checks when nonzero.
 * 
 * Algorithm and codegen notes:
 * - Each key check compares `ExtractConfigToken(szLine)` against the literal key via `CompareConfigToken` (`_stricmp`) and parses the remainder of `szLine` via `ParseConfigVector`, `sscanf`, or `ParseConfigBool`.
 * - Forwarding the two vector parses through `inline void ParseConfigVector(const char*, CVector*)` produces `lea eax, [edi+off]; lea ecx, [eax+8]; lea edx, [eax+4]`, and hoisting `uint8_t* pCollide = &m_bCollideWithRoomsOnly` and `uint8_t* pBlock = &m_bBlockLensFlares` into `ebx`/`ebp` inside `if (!g_bSkipGobParse)` reproduces the exact 112/112 instruction stream.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;
};

extern uint8_t g_bSkipGobParse;
extern "C" const char* ExtractConfigToken(const char* szLine);
extern "C" int32_t CompareConfigToken(const char* szExpected, const char* szToken);
extern "C" void ParseConfigBool(const char* szValue, uint8_t* pOutBool);
extern "C" int32_t ScanConfigValues(const char* szInput, const char* szFormat, ...);

inline void ParseConfigVector(const char* szValue, CVector* pVec) {
    ScanConfigValues(szValue, "%f %f %f", &pVec->x, &pVec->y, &pVec->z);
}

class CPhysicsCapsuleConfig {
public:
    uint8_t m_pad00[0x3c];
    CVector m_vPointA;
    float m_fRadius;
    float m_fClothRadius;
    uint8_t m_bCollideWithRoomsOnly;
    uint8_t m_bBlockLensFlares;
    uint8_t m_pad52[0x02];
    CVector m_vPointB;

    void ParseBaseConfigLine(const char* szLine);
    void ParseConfigLine(const char* szLine);
};

void CPhysicsCapsuleConfig::ParseConfigLine(const char* szLine) {
    if (!g_bSkipGobParse) {
        uint8_t* pCollide = &m_bCollideWithRoomsOnly;
        uint8_t* pBlock = &m_bBlockLensFlares;
        if (!CompareConfigToken("m_vPointA", ExtractConfigToken(szLine))) {
            ParseConfigVector(szLine + 9, &m_vPointA);
        }
        if (!CompareConfigToken("m_vPointB", ExtractConfigToken(szLine))) {
            ParseConfigVector(szLine + 9, &m_vPointB);
        }
        if (!CompareConfigToken("m_fRadius", ExtractConfigToken(szLine))) {
            ScanConfigValues(szLine + 9, "%f", &m_fRadius);
        }
        if (!CompareConfigToken("m_fClothRadius", ExtractConfigToken(szLine))) {
            ScanConfigValues(szLine + 14, "%f", &m_fClothRadius);
        }
        if (!CompareConfigToken("collidewithroomsonly", ExtractConfigToken(szLine))) {
            ParseConfigBool(szLine + 20, pCollide);
        }
        if (!CompareConfigToken("blocklensflares", ExtractConfigToken(szLine))) {
            ParseConfigBool(szLine + 15, pBlock);
        }
    }
    ParseBaseConfigLine(szLine);
}
