// Function: je_game_00682100
// Address:  0x00682100 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:24:54.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682100
/*
 * Notes:
 * Validates a navigation zone index and tests whether a navigation agent resides inside that active zone before triggering a zone transition (`CNavigationMesh::CheckZoneTransition`, `0x00682100`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CNavigationMesh*`): Navigation mesh holding zone count `m_nZoneCount` (`+0x440`) and contiguous zone array pointer `m_pZones` (`+0x444`).
 * - `CNavZone` (size `0x298` = 664 bytes): Holds `m_bActive` (`+0x10`) and `m_nZoneId` (`+0x2C`), plus membership test `ContainsAgent(CNavAgent*)`.
 * - `pAgent` (`CNavAgent*`): Moving entity with `CAgentZoneController* m_pController` at `+0x2C`.
 * - `nZoneIndex` (`int`): Zero-based index into `m_pZones`.
 * 
 * Algorithm & Edge Cases:
 * Returns `0` if `nZoneIndex <= -1 || nZoneIndex >= m_nZoneCount`, if `m_pZones[nZoneIndex].m_bActive == 0`, or if `!m_pZones[nZoneIndex].ContainsAgent(pAgent)`. Otherwise invokes and returns `pAgent->m_pController->ApplyZoneTransition(m_pZones[nZoneIndex].m_nZoneId, 0)`. Splitting the three early-out conditions preserves inline epilogues and exact stride-`0x298` address arithmetic.
 */

#include "je_common.h"

class CAgentZoneController {
public:
    int ApplyZoneTransition(int nZoneId, int nParam);
};

struct CNavAgent {
    unsigned char m_pad00[0x2c];
    CAgentZoneController* m_pController;
};

struct CNavZone {
    unsigned char m_pad00[0x10];
    int m_bActive;
    unsigned char m_pad14[0x18];
    int m_nZoneId;
    unsigned char m_pad30[0x268];

    bool ContainsAgent(CNavAgent* pAgent);
};

class CNavigationMesh {
public:
    unsigned char m_pad00[0x440];
    int m_nZoneCount;
    CNavZone* m_pZones;

    int CheckZoneTransition(CNavAgent* pAgent, int nZoneIndex);
};

int CNavigationMesh::CheckZoneTransition(CNavAgent* pAgent, int nZoneIndex) {
    if (nZoneIndex <= -1 || nZoneIndex >= m_nZoneCount || m_pZones[nZoneIndex].m_bActive == 0) {
        return 0;
    }
    if (m_pZones[nZoneIndex].ContainsAgent(pAgent)) {
        int nZoneId = m_pZones[nZoneIndex].m_nZoneId;
        return pAgent->m_pController->ApplyZoneTransition(nZoneId, 0);
    }
    return 0;
}
