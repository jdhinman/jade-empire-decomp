// Function: je_render_005b8460
// Address:  0x005b8460 (302 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:11:44.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8460
/*
 * Notes:
 * CPhysicsGobConfig::ParseConfigLine parses a single line of text from a physics/particle GOB configuration definition, matching six property keys and populating boolean, 3D vector, and float multiplier fields before delegating to the base config parser.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CPhysicsGobConfig*`, `ecx`):
 *   - `+0x3c`: `uint8_t m_bMoveGob` (key `"m_bMoveGob"`, value starts at `szLine + 10`).
 *   - `+0x3d`: `uint8_t m_bBillBoardGob` (key `"m_bBillBoardGob"`, value starts at `szLine + 15`).
 *   - `+0x40..+0x48`: `CVector m_vBillBoardAxis` (key `"m_vBillBoardAxis"`, value starts at `szLine + 16`, parsed with `"%f %f %f"`).
 *   - `+0x4c`: `float m_fFrictionMultiplier` (key `"m_fFrictionMultiplier"`, value starts at `szLine + 21`, `"%f"`).
 *   - `+0x50`: `float m_fAccuracyMultiplier` (key `"m_fAccuracyMultiplier"`, value starts at `szLine + 21`, `"%f"`).
 *   - `+0x54`: `float m_fGravityMultiplier` (key `"m_fGravityMultiplier"`, value starts at `szLine + 20`, `"%f"`).
 * - `szLine` (`const char*`, `[esp+0x4]`): raw configuration line string.
 * - Global `g_bSkipGobParse` (`0x79bb4c`): when nonzero, bypasses the six property checks and jumps directly to `ParseBaseConfigLine(szLine)`.
 * 
 * Algorithm and codegen notes:
 * - Each key check calls `ExtractConfigToken(szLine)` and compares against the literal key name with `CompareConfigToken` (`_stricmp`). On match (`== 0`), parses the suffix starting right past the key name via `ParseConfigBool` or `sscanf`.
 * - Forwarding the `"m_vBillBoardAxis"` parse through `inline void ParseConfigVector(const char*, CVector*)` causes MSVC 7.1 to load `lea eax, [edi+0x40]` and offset `&pVec->y`/`&pVec->z` relative to `eax`, matching both the address calculation and the scratch-register cycle through all three trailing `sscanf` calls.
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

class CPhysicsGobConfig {
public:
    uint8_t m_pad00[0x3c];
    uint8_t m_bMoveGob;
    uint8_t m_bBillBoardGob;
    uint8_t m_pad3E[0x02];
    CVector m_vBillBoardAxis;
    float m_fFrictionMultiplier;
    float m_fAccuracyMultiplier;
    float m_fGravityMultiplier;

    void ParseBaseConfigLine(const char* szLine);
    void ParseConfigLine(const char* szLine);
};

inline void ParseConfigVector(const char* szValue, CVector* pVec) {
    ScanConfigValues(szValue, "%f %f %f", &pVec->x, &pVec->y, &pVec->z);
}

void CPhysicsGobConfig::ParseConfigLine(const char* szLine) {
    if (!g_bSkipGobParse) {
        if (!CompareConfigToken("m_bMoveGob", ExtractConfigToken(szLine))) {
            ParseConfigBool(szLine + 10, &m_bMoveGob);
        }
        if (!CompareConfigToken("m_bBillBoardGob", ExtractConfigToken(szLine))) {
            ParseConfigBool(szLine + 15, &m_bBillBoardGob);
        }
        if (!CompareConfigToken("m_vBillBoardAxis", ExtractConfigToken(szLine))) {
            ParseConfigVector(szLine + 16, &m_vBillBoardAxis);
        }
        if (!CompareConfigToken("m_fFrictionMultiplier", ExtractConfigToken(szLine))) {
            ScanConfigValues(szLine + 21, "%f", &m_fFrictionMultiplier);
        }
        if (!CompareConfigToken("m_fAccuracyMultiplier", ExtractConfigToken(szLine))) {
            ScanConfigValues(szLine + 21, "%f", &m_fAccuracyMultiplier);
        }
        if (!CompareConfigToken("m_fGravityMultiplier", ExtractConfigToken(szLine))) {
            ScanConfigValues(szLine + 20, "%f", &m_fGravityMultiplier);
        }
    }
    ParseBaseConfigLine(szLine);
}
