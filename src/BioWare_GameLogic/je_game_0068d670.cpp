// Function: je_game_0068d670
// Address:  0x0068d670 (462 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:37:44.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068d670
/*
 * Notes:
 * CFlightSquadron::SpawnSquadron iterates through every configured spawn point in a flying mini-game squadron, spawns a flight unit, computes its initial heading and orientation from the spawn transform, and initializes the unit.
 * 
 * Parameters and key fields:
 * - this+0x54 (m_ppSpawnPoints): array of CSpawnPoint* pointers (vtable +0x0c GetTransform(CVector3*, CQuaternion*)).
 * - this+0x58 (m_nNumSpawnPoints): number of spawn points in the squadron.
 * - this+0xe4 (m_pConfig): CSquadronConfig* containing m_nUnitType at +0x18.
 * - CFlightUnit: vtable +0x28 Initialize(CFlightSquadron*, CSpawnPoint*), +0x08 m_fSpeed, +0x0c m_fRange, +0x10 m_pActor, +0x40 m_vDirection, +0x50 m_nTimer.
 * - g_pMiniGame->m_fScrollSpeed (+0x434): global vertical scrolling speed.
 * 
 * Algorithm and side effects:
 * 1. Loops i from 0 to m_nNumSpawnPoints - 1 and calls SpawnUnit(m_pConfig->m_nUnitType, 0, i).
 * 2. If a non-null unit is returned, queries the spawn point's position and orientation quaternion via GetTransform(&vPos, &qOri).
 * 3. Extracts the forward vector from qOri via GetForward() (rotating +Y: (2*(xy-zw), 1-2*(xx+zz), 2*(yz+xw))), zeroes vDir.z, and if pUnit->m_fSpeed != 0.0f adds g_pMiniGame->m_fScrollSpeed / pUnit->m_fSpeed to vDir.y.
 * 4. Stores vDir in pUnit->m_vDirection, computes yaw = atan2(vDir.x, vDir.y) * -57.29578f and pitch = asin(vDir.z) * 57.29578f, and applies QuatFromEuler(yaw, pitch, 0.0f) to pUnit->m_pActor->SetOrientation (vtable +0xa0).
 * 5. Calls pUnit->Initialize(this, m_ppSpawnPoints[i]), resets m_nTimer = 0, and sets m_fRange = 113.0f.
 * 
 * Compiler codegen notes:
 * Declaring CQuaternion qOri before CVector3 vPos (with CQuaternion's default constructor initializing z, y, x, w in reverse order) and assigning vDir = qOri.GetForward() reproduces the exact 0x58-byte stack frame and temporary CVector3 copy.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    CVector3 GetForward() const {
        return CVector3(
            (x * y - z * w) * 2.0f,
            1.0f - (x * x + z * z) * 2.0f,
            (y * z + x * w) * 2.0f
        );
    }
};

struct CFlightActor {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7C();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8C();
    virtual void Pad90(); virtual void Pad94(); virtual void Pad98(); virtual void Pad9C();
    virtual CQuaternion SetOrientation(CQuaternion qOri); // +0xa0
};

struct CSpawnPoint {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08();
    virtual void GetTransform(CVector3* pPos, CQuaternion* pOri); // +0x0c
};

struct CSquadronConfig {
    unsigned char m_pad00[0x18];
    int m_nUnitType;
};

struct CFlightSquadron;

struct CFlightUnit {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24();
    virtual void Initialize(CFlightSquadron* pSquadron, CSpawnPoint* pSpawn); // +0x28

    unsigned char m_pad04[0x4];
    float m_fSpeed;             // +0x08
    float m_fRange;             // +0x0c
    CFlightActor* m_pActor;     // +0x10
    unsigned char m_pad14[0x2c];
    CVector3 m_vDirection;      // +0x40
    unsigned char m_pad4c[0x4];
    int m_nTimer;               // +0x50
};

struct CMiniGameState {
    unsigned char m_pad00[0x434];
    float m_fScrollSpeed;
};

extern CMiniGameState* g_pMiniGame;

extern "C" {
    CQuaternion __cdecl QuatFromEuler(float fYaw, float fPitch, float fRoll);
}

struct CFlightSquadron {
    unsigned char m_pad00[0x54];
    CSpawnPoint** m_ppSpawnPoints;  // +0x54
    int m_nNumSpawnPoints;          // +0x58
    unsigned char m_pad5c[0x88];
    CSquadronConfig* m_pConfig;     // +0xe4

    CFlightUnit* SpawnUnit(int nType, int nFlags, int nIndex);
    void SpawnSquadron();
};

void CFlightSquadron::SpawnSquadron() {
    for (int i = 0; i < m_nNumSpawnPoints; ++i) {
        CFlightUnit* pUnit = SpawnUnit(m_pConfig->m_nUnitType, 0, i);
        if (pUnit != 0) {
            CQuaternion qOri;
            CVector3 vPos(0.0f, 0.0f, 0.0f);
            m_ppSpawnPoints[i]->GetTransform(&vPos, &qOri);

            CVector3 vDir;
            vDir = qOri.GetForward();
            vDir.z = 0.0f;

            if (pUnit->m_fSpeed != 0.0f) {
                vDir.y += g_pMiniGame->m_fScrollSpeed / pUnit->m_fSpeed;
            }

            pUnit->m_vDirection = vDir;

            CFlightActor* pActor = pUnit->m_pActor;
            pActor->SetOrientation(QuatFromEuler(
                (float)atan2(vDir.x, vDir.y) * -57.29578f,
                (float)asin(vDir.z) * 57.29578f,
                0.0f
            ));

            pUnit->Initialize(this, m_ppSpawnPoints[i]);
            pUnit->m_nTimer = 0;
            pUnit->m_fRange = 113.0f;
        }
    }
}
