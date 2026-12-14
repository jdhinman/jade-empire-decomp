// Function: je_crt_00459cf0
// Address:  0x00459cf0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:01:26.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459cf0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora pathing/navigation lookup method (`CPathManager::FindWaypointById`). Linearly searches the bounds-checked pointer array of `CPathWaypoint*` entries at offset `+0x54` for a waypoint whose signed 16-bit identifier at `+0x14` matches `nWaypointId`, returning the matching pointer or `NULL` if not found.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `edi`): `CPathManager` instance.
 *   - `+0x54`: `CWaypointPtrArray m_aWaypoints` (`m_nNum` at `+0x54`, `m_nArraySize` at `+0x58`, `CPathWaypoint** m_pElement` at `+0x5C`).
 * - `nWaypointId` (`[esp+0x10]` after 3 pushes, cached in `ebx`): 32-bit integer target ID (`ret 0x4`).
 * - `CPathWaypoint`: `short m_nWaypointId` at `+0x14` (sign-extended with `movsx` before comparison).
 * - `g_pExoBase` (`0x76C588`): `m_pAssertHandler` at `+0x08` (`ReportAssertionFailure` at `0x6531F0`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_aWaypoints.m_nNum - 1`.
 * 2. Indexes `m_aWaypoints[i]` through the bounds-checked `operator[]` (firing line `0x72B` in `exobase.h` if out of range) and compares `(int)m_aWaypoints[i]->m_nWaypointId == nWaypointId`.
 * 3. On match, re-indexes `m_aWaypoints[i]` (emitting a second inlined bounds check) and returns the pointer in `eax`.
 * 4. Returns `NULL` if no waypoint matches.
 * 
 * Compiler Codegen Details:
 * - MSVC keeps `this` in `edi`, index `i` in `esi`, and `nWaypointId` in `ebx`, emitting two separate inlined `operator[]` assertion checks (one inside the loop body and one on the return path).
 */

class CAssertHandler {
public:
    void ReportAssertionFailure(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBaseSystem {
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pAssertHandler;
};

extern CExoBaseSystem* g_pExoBase;

struct CPathWaypoint {
    unsigned char m_pad00[0x14];
    short m_nWaypointId;
};

class CWaypointPtrArray {
public:
    int m_nNum;
    int m_nArraySize;
    CPathWaypoint** m_pElement;

    CPathWaypoint*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->ReportAssertionFailure(
                0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CPathManager {
public:
    unsigned char m_pad00[0x54];
    CWaypointPtrArray m_aWaypoints;

    CPathWaypoint* FindWaypointById(int nWaypointId);
};

CPathWaypoint* CPathManager::FindWaypointById(int nWaypointId) {
    for (int i = 0; i < m_aWaypoints.m_nNum; i++) {
        if (m_aWaypoints[i]->m_nWaypointId == nWaypointId) {
            return m_aWaypoints[i];
        }
    }
    return 0;
}
