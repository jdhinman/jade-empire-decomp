// Function: je_game_0068da80
// Address:  0x0068da80 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:12:24.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068da80
/*
 * Notes:
 * Initializes a flyer/shooter minigame enemy squad formation (`CMiniGameSquad::InitFormation`, 0x0068da80), resetting the squad, configuring its movement speed and formation type, populating its member entity slots, querying the lead entity's starting position, and launching movement along a path. Called from squad spawning logic (0x0068f850).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CMiniGameSquad`.
 *   - `+0x08`: `float m_fSpeed` (movement speed parameter).
 *   - `+0x168`: `int m_nFormationType`.
 * - `nPathId`: path identifier forwarded to `StartMovement` (0x0068a4b0).
 * - `nCount`, `ppMembers`: count and array of `CMiniGameEntity*` squad members.
 * - `nFormationType`, `fSpeed`, `nUnused`, `nFlags`: formation parameters (`nUnused` is ignored on stack).
 * 
 * Algorithm and side effects:
 * - Calls `ResetSquad()` (0x0068b2a0), stores `m_fSpeed` and `m_nFormationType`, and allocates `nCount` slots via `AllocMembers(nCount)` (0x0068b310).
 * - Loops `i = 0..nCount - 1`, registering each member via `SetMember(i, ppMembers[i])` (0x0068b390).
 * - Calls `FinalizeMembers()` (0x0068ca40), queries `Vec3 vStart = GetEntityStartPosition(ppMembers[0], 0)` (0x00691d30), and calls `StartMovement(nPathId, &vStart, fSpeed, 1.0f, nFlags)`.
 * 
 * Compiler codegen notes:
 * - Typing `fSpeed` as `float` and storing `m_fSpeed = fSpeed` before `m_nFormationType = nFormationType` triggers MSVC 7.1's exact `edi` (`this`) / `esi` (`i`) register assignment and store scheduling, with `sub esp, 0x18` holding both the return-value temporary and local `Vec3 vStart`.
 */

struct Vec3 {
    float x;
    float y;
    float z;
};

struct CMiniGameEntity;

extern Vec3 GetEntityStartPosition(CMiniGameEntity* pEntity, int nIndex);

class CMiniGameSquad {
public:
    unsigned char m_pad00[0x8];
    float m_fSpeed;
    unsigned char m_pad0c[0x15c];
    int m_nFormationType;

    void ResetSquad();
    void AllocMembers(int nCount);
    void SetMember(int nIndex, CMiniGameEntity* pEntity);
    void FinalizeMembers();
    void StartMovement(int nPathId, Vec3* pStartPos, float fSpeed, float fScale, int nFlags);

    void InitFormation(int nPathId, int nCount, CMiniGameEntity** ppMembers, int nFormationType, float fSpeed, int nUnused, int nFlags);
};

void CMiniGameSquad::InitFormation(
    int nPathId,
    int nCount,
    CMiniGameEntity** ppMembers,
    int nFormationType,
    float fSpeed,
    int nUnused,
    int nFlags
) {
    ResetSquad();
    m_fSpeed = fSpeed;
    m_nFormationType = nFormationType;
    AllocMembers(nCount);
    for (int i = 0; i < nCount; ++i) {
        SetMember(i, ppMembers[i]);
    }
    FinalizeMembers();
    Vec3 vStart = GetEntityStartPosition(ppMembers[0], 0);
    StartMovement(nPathId, &vStart, fSpeed, 1.0f, nFlags);
}
