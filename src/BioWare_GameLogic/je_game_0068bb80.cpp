// Function: je_game_0068bb80
// Address:  0x0068bb80 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:03:36.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068bb80
/*
 * Notes:
 * Creates a directed path/navigation edge from `this` node toward `pTarget` (`CPathNode::AddDirectedEdge`), computing and storing the normalized unit direction vector on the resulting edge.
 * 
 * Parameters & Key Fields:
 * - `this` (`CPathNode*`, `__thiscall` in `ECX`): Origin node providing `CreateEdge(int, int, int)` (`0x686610`) and `GetPosition()` (`0x685c00`).
 * - `nEdgeId` (`int`): Edge identifier/type passed to `CreateEdge(nEdgeId, 0, 0)`.
 * - `pTarget` (`CPathNode*`): Destination node whose position defines the direction vector.
 * - `CPathEdge::m_vDirection` (`Vector` at `+0x40`): Unit direction vector stored when `pEdge != NULL`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `pEdge = CreateEdge(nEdgeId, 0, 0)`.
 * 2. Computes `vDir = pTarget->GetPosition() - this->GetPosition()` (MSVC evaluates `GetPosition()` right-to-left: `this` first into `[esp+0x14]`, `pTarget` second into `[esp+0x20]`).
 * 3. Normalizes `vDir` in place via `vDir.Normalize()` (`0x5c0a70`).
 * 4. If `pEdge != NULL`, copies `vDir` into `pEdge->m_vDirection` (`+0x40..+0x48`), then returns `pEdge`.
 */

struct Vector {
    float x, y, z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CPathEdge {
    unsigned char m_pad00[0x40];
    Vector m_vDirection;
};

struct CPathNode {
    CPathEdge* CreateEdge(int nEdgeId, int nArg2, int nArg3);
    Vector GetPosition();

    CPathEdge* AddDirectedEdge(int nEdgeId, CPathNode* pTarget);
};

CPathEdge* CPathNode::AddDirectedEdge(int nEdgeId, CPathNode* pTarget) {
    CPathEdge* pEdge = CreateEdge(nEdgeId, 0, 0);
    Vector vDir = pTarget->GetPosition() - GetPosition();
    vDir.Normalize();
    if (pEdge) {
        pEdge->m_vDirection = vDir;
    }
    return pEdge;
}
