// Function: je_ai_004dd080
// Address:  0x004dd080 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:38:44.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dd080
/*
 * Notes:
 * Walkmesh pathing validation method in AI_Pathing_WalkMesh.cpp that checks whether a walkmesh agent's current mesh state covers a given node ID, triggering a path refresh if needed.
 * 
 * Parameters & Struct Layout:
 * - this (ECX, __thiscall): CWalkMeshAgent* with m_pOwner (CWalkMeshOwner*) at +0x00 and m_pMeshState (CWalkMeshState*) at +0x74.
 * - nNodeId (int, [esp+0x4], callee-cleaned via ret 0x4): candidate walkmesh/room node ID.
 * - CWalkMeshOwner: stores m_nTargetId at +0x08.
 * - CWalkMeshState: stores m_nRoomId at +0x2c (-1 when unassigned) and m_nFallbackId at +0x40.
 * 
 * Algorithm & Return Value:
 * - Returns 0 immediately if m_pMeshState is null or m_pOwner->m_nTargetId already equals nNodeId.
 * - Otherwise evaluates `(!HasRoom() && GetFallbackId() == nNodeId) || (HasRoom() && !Contains(nNodeId))`, calling RefreshPath() and returning its result when true, or returning 1 when valid.
 * 
 * Compiler Codegen:
 * - Inlining `GetFallbackId()` (`HasRoom() ? m_nFallbackId : -1`) inside the `!HasRoom()` branch causes MSVC 7.1 to copy-propagate the known `-1` value into EDX, emitting the distinctive `cmp edx, edx; je <or -1>; mov eax, [ecx+0x40]; jmp <cmp>; or eax, -1` sequence with zero diffs across all 39 instructions.
 */

struct CWalkMeshOwner
{
    int m_nPad00;
    int m_nPad04;
    int m_nTargetId;
};

struct CWalkMeshState
{
    unsigned char m_pad00[0x2c];
    int m_nRoomId;
    unsigned char m_pad30[0x10];
    int m_nFallbackId;

    int Contains(int nId);
    inline bool HasRoom() const { return m_nRoomId != -1; }
    inline int GetFallbackId() const { return HasRoom() ? m_nFallbackId : -1; }
};

struct CWalkMeshAgent
{
    CWalkMeshOwner* m_pOwner;
    unsigned char m_pad04[0x70];
    CWalkMeshState* m_pMeshState;

    int RefreshPath();
    int ValidateTargetNode(int nNodeId);
};

int CWalkMeshAgent::ValidateTargetNode(int nNodeId)
{
    if (!m_pMeshState || m_pOwner->m_nTargetId == nNodeId)
        return 0;
    if ((!m_pMeshState->HasRoom() && m_pMeshState->GetFallbackId() == nNodeId) ||
        (m_pMeshState->HasRoom() && !m_pMeshState->Contains(nNodeId)))
        return RefreshPath();
    return 1;
}
