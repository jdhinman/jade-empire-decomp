// Function: je_game_00691b80
// Address:  0x00691b80 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:26:07.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00691b80
/*
 * Notes:
 * CMiniGamePowerupParser::ParsePowerupType (0x00691b80, 145 bytes) converts a case-insensitive Flyer minigame powerup name string into its corresponding integer powerup type enum value.
 * 
 * Parameters & Key Fields:
 * - this (CMiniGamePowerupParser*): Minigame parser instance (unused; __thiscall with ret 4).
 * - szName (const char*): Null-terminated powerup identifier string parsed from minigame data.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes default return value nType = 0 (NOPOWERUP).
 * 2. Performs sequential case-insensitive string comparisons via _stricmp (0x006b56cc):
 *    - "NOPOWERUP" -> returns 0
 *    - "HEALTH" -> returns 1
 *    - "WEAPON" -> returns 2
 *    - "LIFE" -> returns 4
 *    - "BOMB" -> returns 3
 * 3. Any unrecognized string falls through and returns 0.
 * 
 * Compiler & Codegen Notes:
 * - Keeps szName in esi and the default value 0 in edi (xor edi, edi) across the _stricmp chain.
 * - Each of the first four branches emits an inline epilogue, while the final "BOMB" check selects between 3 and edi (0) using mov eax, 3; je done; mov eax, edi.
 */

#include "je_common.h"
#include <string.h>

class CMiniGamePowerupParser {
public:
    int ParsePowerupType(const char* szName);
};

int CMiniGamePowerupParser::ParsePowerupType(const char* szName) {
    int nType = 0;
    if (_stricmp(szName, "NOPOWERUP") == 0) {
        nType = 0;
    } else if (_stricmp(szName, "HEALTH") == 0) {
        nType = 1;
    } else if (_stricmp(szName, "WEAPON") == 0) {
        nType = 2;
    } else if (_stricmp(szName, "LIFE") == 0) {
        nType = 4;
    } else if (_stricmp(szName, "BOMB") == 0) {
        nType = 3;
    }
    return nType;
}
