// Function: je_game_004d77b0
// Address:  0x004d77b0 (362 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:22:27.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d77b0
/*
 * Notes:
 * CAurAmbientFlock::UpdateFlock advances every boid/ambient flock member around the player and party target, randomly reassigning perch waypoints for landed members and refreshing flock geometry.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurAmbientFlock*`, in `ecx`/`esi`): holds `m_nFlockFlag` at `+0x1c`, `CVector m_vCenter` at `+0x88`, `m_fRadius` at `+0x94`, `CVector m_vPlayerPos` at `+0x9c`, 30 `SPerchNode` entries (stride 28 bytes, `CVector m_vPos` at `+0x04`) at `+0xac`, 60 `CFlockMember` entries (stride `0x74` = 116 bytes) at `+0x3f4`, `m_nMemberCount` at `+0x1f24`, and `unsigned char m_nPerchCount` at `+0x1f2c`.
 * - `CFlockMember`: stores `CVector m_vTargetPos` at `+0x0c`, `unsigned char m_nState` at `+0x49`, and `SPerchNode* m_pPerch` at `+0x5c`.
 * - `fDeltaTime` (`float`): frame delta time forwarded to each member update.
 * 
 * Algorithm & Side Effects:
 * Copies the player position (`g_pAppManager->m_pClientApp->GetPlayerObject()->m_vPosition`) into `m_vPlayerPos`, resolves the secondary target object via `GetSubObject(pPlayer->m_nSubIndex)`, then loops over all `m_nMemberCount` members calling `CFlockMember::UpdateMember` with `pTarget ? pTarget->m_vPosition : m_vPlayerPos`. Whenever a member enters state `1`, transitions it to state `2`, chooses a random perch via `CExoBase::GetRand()` LCG (`seed * 0x15a4e35 + 1`), and calls `AssignPerch(pPerch)` to store both `m_pPerch` and `m_vTargetPos`. Finishes by calling `RefreshGeometry()`.
 * 
 * Codegen Notes:
 * Using inline `SetPlayerPos(CVector)` by value and inline `CFlockMember::AssignPerch(SPerchNode*)` reproduces both exact 3-dword vector copy patterns and all 115 instructions at 100%.
 */

struct CVector {
    float x;
    float y;
    float z;
};

class CExoBase {
public:
    int m_nPad0[9];
    unsigned long m_nRandSeed;

    int GetRand() {
        unsigned long n = m_nRandSeed * 0x15a4e35 + 1;
        m_nRandSeed = n;
        return (int)((n >> 16) & 0x7fff);
    }
};

extern CExoBase* g_pExoBase;

class CGameObject {
public:
    int m_nPad0[17];
    CVector m_vPosition;
    int m_nPad50[1085];
    unsigned char m_nSubIndex;

    CGameObject* GetSubObject(int nIdx);
};

class CClientExoApp {
public:
    CGameObject* GetPlayerObject();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientApp;
};

extern CAppManager* g_pAppManager;

struct SPerchNode {
    int m_nPad0;
    CVector m_vPos;
    int m_nPad10[3];
};

class CAurAmbientFlock;

class CFlockMember {
public:
    int m_nPad0[3];
    CVector m_vTargetPos;
    int m_nPad18[12];
    unsigned char m_nPad48;
    unsigned char m_nState;
    unsigned char m_nPad4A[2];
    int m_nPad4C[4];
    SPerchNode* m_pPerch;
    int m_nPad60[5];

    void AssignPerch(SPerchNode* pPerch) { m_pPerch = pPerch; m_vTargetPos = pPerch->m_vPos; }
    CVector UpdateMember(
        CVector vCenter,
        float fRadius,
        CVector vPlayerPos,
        CFlockMember* pMembers,
        int nMemberCount,
        float fDeltaTime,
        int nFlag,
        CAurAmbientFlock* pFlock,
        CVector vTargetPos);
};

class CAurAmbientFlock {
public:
    int m_nPad0[7];
    int m_nFlockFlag;
    int m_nPad20[26];
    CVector m_vCenter;
    float m_fRadius;
    int m_nPad98;
    CVector m_vPlayerPos;
    int m_nPadA8;
    SPerchNode m_aPerches[30];
    CFlockMember m_aMembers[60];
    int m_nMemberCount;
    int m_nPad1F28;
    unsigned char m_nPerchCount;

    void SetPlayerPos(CVector v) { m_vPlayerPos = v; }
    void RefreshGeometry();
    void UpdateFlock(float fDeltaTime);
};

void CAurAmbientFlock::UpdateFlock(float fDeltaTime) {
    SetPlayerPos(g_pAppManager->m_pClientApp->GetPlayerObject()->m_vPosition);

    CGameObject* pPlayer = g_pAppManager->m_pClientApp->GetPlayerObject();
    CGameObject* pTarget = pPlayer->GetSubObject(pPlayer->m_nSubIndex);

    for (int i = 0; i < m_nMemberCount; ++i) {
        m_aMembers[i].UpdateMember(
            m_vCenter,
            m_fRadius,
            m_vPlayerPos,
            m_aMembers,
            m_nMemberCount,
            fDeltaTime,
            m_nFlockFlag,
            this,
            pTarget ? pTarget->m_vPosition : m_vPlayerPos);

        if (m_aMembers[i].m_nState == 1) {
            m_aMembers[i].m_nState = 2;
            SPerchNode* pPerch = &m_aPerches[g_pExoBase->GetRand() % m_nPerchCount];
            m_aMembers[i].AssignPerch(pPerch);
        }
    }

    RefreshGeometry();
}
