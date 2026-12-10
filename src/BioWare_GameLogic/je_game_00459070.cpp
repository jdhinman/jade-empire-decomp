// Function: je_game_00459070
// Address:  0x00459070 (797 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:42:17.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00459070
/*
 * Notes:
 * CPickupOrb::Update (BioWare_GameLogic.cpp) performs per-frame lifecycle, expiration, collection, and player-homing physics updates for dropped pickup orbs (health/chi/focus orbs) in Jade Empire.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (ECX, `CPickupOrb*`): `m_vPosition` (+0x10..+0x1b), `m_pVisual` (+0x48), `m_nSpawnDay`/`m_nSpawnTime` (+0x50/+0x54), `m_nExpireDay`/`m_nExpireTime` (+0x58/+0x5c), `m_nMoveDay`/`m_nMoveTime` (+0x68/+0x6c), `m_bActive` (+0x70), `m_nState` (+0x74), `m_bDisappearOutOfCombat` (+0x7c), `m_fAttractRadius` (+0x80).
 * - `CAppManager` (`g_pAppManager`): `m_fDeltaTime` (+0x20), `m_pDataManager` (+0xa0), `m_pOptions` (+0xb8), `m_pWorldTimer` (+0xd0).
 * - `CNWSObject` (player): `m_vPosition` (+0x44..+0x4f), `m_bInCombat` (+0x588), virtual `GetPickupRadius()` (vtable +0xdc).
 * - `CPickupMoveContext` (0x94 bytes): `m_pArea` (+0x08), `m_nFlags` (+0x10), `m_fDeltaTime` (+0x24), `m_vTargetPos` (+0x48..+0x53), `m_vVelocity` (+0x60..+0x6b).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nState == 1` (pending deletion), removes the orb from `CActiveArea::m_lstOrbs` (+0x22c) and deletes `this`.
 * 2. Queries current world time `(nDay, nTime)` and computes elapsed time since spawn via `SubtractWorldTimes`.
 * 3. If `m_bActive` and either the expiration timestamp (`!= 0xffffffff`) has elapsed or `m_bDisappearOutOfCombat` is set while the player is out of combat (`m_bInCombat == 0`), clears `m_bActive` and plays `"disappear"` on channel `0xff` of the orb's visual animation controller, then returns.
 * 4. Measures fast Euclidean distance to the player (`VectorLengthSqOrDist`); if active and within `GetPickupRadius()`, invokes `OnPickup(pPlayer)`.
 * 5. On difficulties `< 2`, scales `m_fAttractRadius` by `1 / (m_nDifficulty + 1)`. If within scaled range, active, and past `m_nMoveDay`/`m_nMoveTime`, computes direction `vDir = playerPos - orbPos`, populates a `CPickupMoveContext` with `m_vVelocity = VectorNormalize(vDir) * (10.0f - VectorMagnitude(vDir))`, `m_fDeltaTime`, `m_pArea`, and flags `|= 0x1f`, then runs a temporary `CMoveSolver().Solve(&ctx)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /EHsc` emits an SEH frame (`0xd4` bytes) solely for the temporary `CMoveSolver()` with an empty inline virtual destructor; using an unnamed `CMoveSolver()` temporary enables `c2.dll` to pack `vDiff` and the `VectorNormalize` return temporary into `[esp+0x24]`, matching `sub esp, 0xd4` and all 226 instructions exactly.
 */

struct Vector3 {
    float x, y, z;

    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

float __cdecl VectorLengthSqOrDist(const Vector3& vec);
float __cdecl VectorMagnitude(const Vector3& vec);
Vector3 __cdecl operator-(const Vector3& a, const Vector3& b);
Vector3 __cdecl VectorNormalize(const Vector3& v);
Vector3 __cdecl operator*(const Vector3& v, float fScale);

static __forceinline float ComputeDistance(const Vector3& a, const Vector3& b) {
    Vector3 vDiff(a.x - b.x, a.y - b.y, a.z - b.z);
    return VectorLengthSqOrDist(vDiff);
}
class CAnimController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void PlayAnimation(const char* pName, float fSpeed, int bLoop, int nArg4, float fBlend, int nArg6); // +0x18
};

class CVisualObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CAnimController* GetAnimController(int nChannel); // +0x0c
};

class CWorldTimer {
public:
    void GetWorldTime(unsigned int* pDay, unsigned int* pTime);
    void SubtractWorldTimes(unsigned int nDay1, unsigned int nTime1, unsigned int nDay2, unsigned int nTime2, unsigned int* pOutDay, unsigned int* pOutTime);
    int CompareWorldTimes(unsigned int nDay1, unsigned int nTime1, unsigned int nDay2, unsigned int nTime2);
};

class CNWSArea;

class CNWSObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCc();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual float GetPickupRadius(); // +0xdc

    int m_nPad04[16];
    Vector3 m_vPosition; // +0x44..+0x4f
    int m_nPad50[334];
    int m_bInCombat;     // +0x588

    CNWSArea* GetArea();
};

class CPickupOrb;

class COrbList {
public:
    void Remove(CPickupOrb*& pOrb);
};

class CActiveArea {
public:
    int m_nPad00[139];
    COrbList m_lstOrbs; // +0x22c
};

class CDataManager {
public:
    CActiveArea* GetActiveArea();
    CNWSObject* GetPlayerObject();
};

class CGameOptions {
public:
    int m_nPad00[44];
    unsigned int m_nDifficulty; // +0xb0
};

class CAppManager {
public:
    int m_nPad00[8];
    float m_fDeltaTime;         // +0x20
    int m_nPad24[31];
    CDataManager* m_pDataManager; // +0xa0
    int m_nPadA4[5];
    CGameOptions* m_pOptions;     // +0xb8
    int m_nPadBc[5];
    CWorldTimer* m_pWorldTimer;   // +0xd0
};

extern CAppManager* g_pAppManager;

struct CPickupMoveContext {
    void* m_pVtbl;            // +0x00
    int m_nPad04;
    CNWSArea* m_pArea;        // +0x08
    int m_nPad0c;
    unsigned int m_nFlags;    // +0x10
    int m_nPad14[4];
    float m_fDeltaTime;       // +0x24
    int m_nPad28[8];
    Vector3 m_vTargetPos;     // +0x48..+0x53
    int m_nPad54[3];
    Vector3 m_vVelocity;      // +0x60..+0x6b
    int m_nPad6c[10];         // total 0x94 bytes

    CPickupMoveContext(CPickupOrb* pOrb);
};

class CMoveSolver {
public:
    int m_nField04;

    CMoveSolver() : m_nField04(0) {}
    virtual ~CMoveSolver() {}

    void Solve(CPickupMoveContext* pCtx);
};

class CPickupOrb {
public:
    int m_nPad00[4];
    Vector3 m_vPosition;           // +0x10..+0x1b
    int m_nPad1c[11];
    CVisualObject* m_pVisual;      // +0x48
    int m_nPad4c;
    unsigned int m_nSpawnDay;      // +0x50
    unsigned int m_nSpawnTime;     // +0x54
    unsigned int m_nExpireDay;     // +0x58
    unsigned int m_nExpireTime;    // +0x5c
    int m_nPad60[2];
    unsigned int m_nMoveDay;       // +0x68
    unsigned int m_nMoveTime;      // +0x6c
    int m_bActive;                 // +0x70
    int m_nState;                  // +0x74
    int m_nPad78;
    int m_bDisappearOutOfCombat;   // +0x7c
    float m_fAttractRadius;        // +0x80

    ~CPickupOrb();
    void OnPickup(CNWSObject* pPlayer);
    void Update();
};

void CPickupOrb::Update() {
    if (m_nState == 1) {
        CDataManager* pData = g_pAppManager->m_pDataManager;
        CPickupOrb* pSelf = this;
        CActiveArea* pArea = pData->GetActiveArea();
        pArea->m_lstOrbs.Remove(pSelf);
        delete this;
        return;
    }

    unsigned int nDay;
    unsigned int nTime;
    CWorldTimer* pTimer1 = g_pAppManager->m_pWorldTimer;
    pTimer1->GetWorldTime(&nDay, &nTime);

    unsigned int nDeltaDay;
    unsigned int nDeltaTime;
    CWorldTimer* pTimer2 = g_pAppManager->m_pWorldTimer;
    pTimer2->SubtractWorldTimes(nDay, nTime, m_nSpawnDay, m_nSpawnTime, &nDeltaDay, &nDeltaTime);

    if (m_bActive && m_nExpireDay != 0xffffffff && m_nExpireTime != 0xffffffff) {
        CWorldTimer* pTimer3 = g_pAppManager->m_pWorldTimer;
        if (pTimer3->CompareWorldTimes(nDay, nTime, m_nExpireDay, m_nExpireTime) >= 0) {
            m_bActive = 0;
            m_pVisual->GetAnimController(0xff)->PlayAnimation("disappear", 1.0f, 1, 0, -1.0f, 0);
            return;
        }
    }

    if (m_bActive && m_bDisappearOutOfCombat &&
        g_pAppManager->m_pDataManager->GetPlayerObject()->m_bInCombat == 0) {
        m_bActive = 0;
        m_pVisual->GetAnimController(0xff)->PlayAnimation("disappear", 1.0f, 1, 0, -1.0f, 0);
        return;
    }

    CNWSObject* pPlayer = g_pAppManager->m_pDataManager->GetPlayerObject();
    float fDist = ComputeDistance(pPlayer->m_vPosition, m_vPosition);

    if (m_bActive && pPlayer->GetPickupRadius() > fDist) {
        OnPickup(pPlayer);
    }

    CGameOptions* pOpts = g_pAppManager->m_pOptions;
    if (pOpts->m_nDifficulty < 2) {
        unsigned int nDiv = g_pAppManager->m_pOptions->m_nDifficulty + 1;
        float fRange = m_fAttractRadius / (float)nDiv;
        if (fDist < fRange && m_bActive) {
            CWorldTimer* pTimer4 = g_pAppManager->m_pWorldTimer;
            if (pTimer4->CompareWorldTimes(nDay, nTime, m_nMoveDay, m_nMoveTime) > 0) {
            Vector3 vDir = pPlayer->m_vPosition - m_vPosition;
            CPickupMoveContext ctx(this);
            ctx.m_vTargetPos = pPlayer->m_vPosition;
            ctx.m_vVelocity = VectorNormalize(vDir) * (10.0f - VectorMagnitude(vDir));
            ctx.m_fDeltaTime = g_pAppManager->m_fDeltaTime;
            ctx.m_pArea = pPlayer->GetArea();
            ctx.m_nFlags |= 0x1f;
            CMoveSolver().Solve(&ctx);
            }
        }
    }
}
