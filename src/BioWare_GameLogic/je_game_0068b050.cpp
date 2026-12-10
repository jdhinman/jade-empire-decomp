// Function: je_game_0068b050
// Address:  0x0068b050 (426 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:42:09.386Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b050
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Jade Empire shooter minigame enemy AI (`CMinigameTurret::UpdateTurretTracking` in `BioWare_GameLogic.cpp`). Advances base entity simulation and, for active tracking turrets (`m_nState` in `{1, 2, 4}` with `m_pTemplate->m_bTracksPlayer != 0`), smoothly rotates `m_fCurrentAngle` toward the player along the shortest circular arc at `180.0` degrees/second and updates the scene node quaternion orientation.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CMinigameTurret*` in `ecx` (preserved in `esi`); `fDeltaTime` (`float`) on stack (`ret 0x4`).
 * - `+0x04` (`m_nState`, `int`): active turret states `1`, `2`, and `4` perform tracking.
 * - `+0x10` (`m_pSceneNode`, `CAurSceneNode*`): vtable `+0xac` `GetNodePosition()` (returns `Vector3` via sret), `+0xa0` `SetNodeOrientation(Quaternion)` (by-value 16-byte `Quaternion` + sret).
 * - `+0xe4` (`m_pTemplate`): template pointer with `m_bTracksPlayer` (`int`) at `+0x14`.
 * - `+0x150` (`m_fCurrentAngle`, `float`): turret heading in degrees `[0, 360)`.
 * - `g_pMinigameWorld` (`0x8885d4`) -> `+0x444` (`m_pPlayer`): `GetPlayerPosition()` (`0x685c00`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `UpdateBaseEntity(fDeltaTime)` (`0x68a2e0`); exits if `m_nState` is not `1`, `2`, or `4`, or `m_pTemplate->m_bTracksPlayer == 0`.
 * 2. Computes normalized 2D direction `vDir = Normalize(vPlayerPos.xy - vMyPos.xy, 0)` (`0x5c0a70`) and converts to heading `fTargetAngle = VectorToAngleDegrees(&vDir) - 90.0f` (`0x68a740`).
 * 3. Computes clockwise (`fCwDist`) and counter-clockwise (`fCcwDist`) angular distances in `[0, 360)` and steps `m_fCurrentAngle` toward `fTargetAngle` by at most `fDeltaTime * 180.0f`, snapping if closer than `fMaxTurn` and wrapping `[0, 360)`.
 * 4. Converts `(m_fCurrentAngle, 0.0f, 0.0f)` via `QuaternionFromEuler` (`0x5c4cc0`) and applies `m_pSceneNode->SetNodeOrientation(...)`.
 * 
 * Modding & Codegen Notes:
 * Modders adjusting turret tracking agility can modify the `180.0f` (`0x6e3284`) turn-rate multiplier. MSVC 7.1 folds the uncleaned 16-byte `cdecl` arguments of `QuaternionFromEuler` directly into the 16-byte by-value `Quaternion` parameter for `SetNodeOrientation`.
 */

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vector3 operator-(const Vector3& o) const {
        return Vector3(x - o.x, y - o.y, z - o.z);
    }
    void Normalize();
};

struct Quaternion {
    float x, y, z, w;
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

Quaternion QuaternionFromEuler(float fX, float fY, float fZ);

class CAurSceneNode {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual Quaternion SetNodeOrientation(Quaternion qOrient);
    virtual void SlotA4();
    virtual void SlotA8();
    virtual Vector3 GetNodePosition();
};

class CMinigamePlayer {
public:
    Vector3 GetPlayerPosition();
};

class CMinigameWorld {
public:
    unsigned char m_pad00[0x444];
    CMinigamePlayer* m_pPlayer;
};

extern CMinigameWorld* g_pMinigameWorld;

struct CTurretTemplate {
    unsigned char m_pad00[0x14];
    int m_bTracksPlayer;
};

class CMinigameTurret {
public:
    unsigned char m_pad00[4];
    int m_nState;
    unsigned char m_pad08[8];
    CAurSceneNode* m_pSceneNode;
    unsigned char m_pad14[0xD0];
    CTurretTemplate* m_pTemplate;
    unsigned char m_padE8[0x68];
    float m_fCurrentAngle;

    void UpdateBaseEntity(float fDeltaTime);
    float VectorToAngleDegrees(const Vector3* pvDir);
    void UpdateTurretTracking(float fDeltaTime);
};

void CMinigameTurret::UpdateTurretTracking(float fDeltaTime) {
    UpdateBaseEntity(fDeltaTime);
    if (m_nState != 1 && m_nState != 2 && m_nState != 4) {
        return;
    }
    if (m_pTemplate->m_bTracksPlayer == 0) {
        return;
    }
    CMinigamePlayer* pPlayer = g_pMinigameWorld->m_pPlayer;
    Vector3 vDir = pPlayer->GetPlayerPosition() - m_pSceneNode->GetNodePosition();
    vDir.z = 0.0f;
    vDir.Normalize();
    float fTargetAngle = VectorToAngleDegrees(&vDir) - 90.0f;
    float fMaxTurn = fDeltaTime * 180.0f;
    float fCcwDist;
    float fCwDist;
    if (fTargetAngle > m_fCurrentAngle) {
        fCwDist = (m_fCurrentAngle + 360.0f) - fTargetAngle;
        fCcwDist = fTargetAngle - m_fCurrentAngle;
    } else {
        fCwDist = m_fCurrentAngle - fTargetAngle;
        fCcwDist = (360.0f - m_fCurrentAngle) + fTargetAngle;
    }
    if (fCwDist < fCcwDist) {
        if (fCwDist < fMaxTurn) {
            m_fCurrentAngle = fTargetAngle;
        } else {
            m_fCurrentAngle -= fMaxTurn;
            if (m_fCurrentAngle < 0.0f) {
                m_fCurrentAngle += 360.0f;
            }
        }
    } else {
        if (fCcwDist < fMaxTurn) {
            m_fCurrentAngle = fTargetAngle;
        } else {
            m_fCurrentAngle += fMaxTurn;
            if (m_fCurrentAngle > 360.0f) {
                m_fCurrentAngle -= 360.0f;
            }
        }
    }
    m_pSceneNode->SetNodeOrientation(QuaternionFromEuler(m_fCurrentAngle, 0.0f, 0.0f));
}
