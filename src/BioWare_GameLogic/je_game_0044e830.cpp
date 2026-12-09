// Function: je_game_0044e830
// Address:  0x0044e830 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:36:19.028Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e830
/*
 * Notes:
 * CNavigationGrid::FindMatchingSegmentNode iterates through the grid's path segments to locate the first segment whose associated path node and geometry both match `pQuery`, resetting the active trigger state if the matched node does not preserve it.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 1 stack arg `ret 0x4`, saved in `esi`): `CNavigationGrid*` containing `CPathNode* m_pNodes` at `+0x8` (stride `0x84` = 33 dwords: `int m_nNodeId` at `+0x0`, `int m_bKeepActive` at `+0x20`), `unsigned int m_nSegmentCount` at `+0x14`, `CPathSegment* m_pSegments` at `+0x18` (stride `0x18`: `int m_nParamA` at `+0xC`, `int m_nParamB` at `+0x10`, `int m_nNodeIndex` at `+0x14`), `int m_nActiveTriggerId` at `+0x2C`, and `unsigned char m_bTriggerFlag` at `+0x30`.
 * - `pQuery` (`[esp+0x4]`, saved in `ebp`): opaque query context passed to `CheckNodeMatch` (`0x44e310`) and `CheckSegmentHit` (`0x44e610`).
 * - `g_pGameApp->m_pObjMgr` (`+0xA0`): exposes `NotifyStateReset(1, 0, 1)` (`0x42ae90`).
 * 
 * Algorithm and Side Effects:
 * 1. Loops `i` from `0` to `m_nSegmentCount - 1`.
 * 2. For each segment, checks `CheckNodeMatch(pQuery, m_pNodes[seg.m_nNodeIndex].m_nNodeId, 0)` and `CheckSegmentHit(pQuery, &seg, seg.m_nParamA, seg.m_nParamB)`.
 * 3. On the first match, if `!m_pNodes[seg.m_nNodeIndex].m_bKeepActive` and `m_nActiveTriggerId != -1`, calls `g_pGameApp->m_pObjMgr->NotifyStateReset(1, 0, 1)`, sets `m_nActiveTriggerId = -1`, and clears `m_bTriggerFlag = 0`, then returns `seg.m_nNodeIndex`.
 * 4. Returns `-1` if no segment matches.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 `/G7` strength-reduces the 0x18-byte segment stride in the loop (`add edi, 0x18`), recomputes `i * 24` on the match exit via `lea ebx, [ebx+ebx*2]; add ebx, ebx` x3, and uses `(idx << 5) + idx` for the 0x84-byte node stride.
 */

struct CGameObjectManager {
    void NotifyStateReset(int a, int b, int c);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjMgr;
};

extern CGameApp* g_pGameApp;

struct CPathNode {
    int m_nNodeId;
    unsigned char m_pad04[0x1c];
    int m_bKeepActive;
    unsigned char m_pad24[0x60];
};

struct CPathSegment {
    unsigned char m_data[0xc];
    int m_nParamA;
    int m_nParamB;
    int m_nNodeIndex;
};

class CNavigationGrid {
public:
    unsigned char m_pad00[0x8];
    CPathNode* m_pNodes;
    unsigned char m_pad0c[0x8];
    unsigned int m_nSegmentCount;
    CPathSegment* m_pSegments;
    unsigned char m_pad1c[0x10];
    int m_nActiveTriggerId;
    unsigned char m_bTriggerFlag;

    int CheckNodeMatch(void* pQuery, int nNodeId, int nMode);
    int CheckSegmentHit(void* pQuery, CPathSegment* pSeg, int nParamA, int nParamB);
    int FindMatchingSegmentNode(void* pQuery);
};

int CNavigationGrid::FindMatchingSegmentNode(void* pQuery) {
    unsigned int i;
    for (i = 0; i < m_nSegmentCount; i++) {
        if (CheckNodeMatch(pQuery, m_pNodes[m_pSegments[i].m_nNodeIndex].m_nNodeId, 0) &&
            CheckSegmentHit(pQuery, &m_pSegments[i], m_pSegments[i].m_nParamA, m_pSegments[i].m_nParamB)) {
            if (!m_pNodes[m_pSegments[i].m_nNodeIndex].m_bKeepActive && m_nActiveTriggerId != -1) {
                g_pGameApp->m_pObjMgr->NotifyStateReset(1, 0, 1);
                m_nActiveTriggerId = -1;
                m_bTriggerFlag = 0;
            }
            return m_pSegments[i].m_nNodeIndex;
        }
    }
    return -1;
}
