// Function: je_game_006890a0
// Address:  0x006890a0 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:33:03.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006890a0
/*
 * Notes:
 * CShooterEnemy::UpdateBankAndPosition (0x006890A0, 295 bytes, BioWare_GameLogic.cpp) updates an aerial shooter minigame enemy's banking lateral displacement, turn target, audio cutoff, and quadratic altitude arc before pushing the updated position to its scene node.
 * 
 * Parameters & Key Offsets:
 * - this (CShooterEnemy*, ecx -> esi): shooter minigame enemy entity.
 *   - +0x010 m_pSceneNode (CSceneNode*, SetPosition at vtable +0x9C taking CVector3* out and CVector3 by value).
 *   - +0x0D4 m_fLateralSpeed (float), +0x13C m_fBankAngle (float), +0x140 m_fTargetBankAngle (float), +0x144 m_fPrevBankAngle (float), +0x164 m_fElapsedTime (float).
 *   - +0x1C0 m_soundA, +0x21C m_soundB (CSoundEmitter with Stop(1) at 0x00676460).
 * - fDeltaTime (float, [esp+4]): frame timestep in seconds.
 * - g_pShooterWorld (0x008885D4): +0x20E4C m_fBaseAltitude (float). GetPosition at 0x00685C00.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches current position via GetPosition() and increments m_fElapsedTime by fDeltaTime.
 * 2. When m_fBankAngle < 90.0f, increases vPos.y by (1.0f - m_fBankAngle / 90.0f) * m_fLateralSpeed * fDeltaTime * 0.8f and sets m_fTargetBankAngle = 180.0f once m_fBankAngle >= 80.0f.
 * 3. Otherwise decreases vPos.y by ((m_fBankAngle - 90.0f) / 90.0f) * m_fLateralSpeed * fDeltaTime * 0.8f and stops both sound emitters when |m_fBankAngle - m_fPrevBankAngle| < 0.1f.
 * 4. Sets vPos.z = 9.0f * m_fElapsedTime^2 + g_pShooterWorld->m_fBaseAltitude and commits the position via m_pSceneNode->SetPosition(&vOut, vPos).
 * 
 * Codegen Details:
 * - MSVC 7.1 folds division by 90.0f into multiplication by 1.0f/90.0f (0x70BA3C), inlines fabs via x87 `fabs`, and passes the 12-byte CVector3 by value via `sub esp, 0xC` before pushing `&vOut`.
 */

typedef signed int int32_t;

extern "C" double fabs(double x);

struct CVector3 {
    float x;
    float y;
    float z;
};

class CSoundEmitter {
public:
    void Stop(int32_t bImmediate);
};

class CSceneNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void SetPosition(CVector3* pOutPos, CVector3 vPos);
};

class CShooterWorld {
public:
    unsigned char m_pad00[0x20E4C];
    float m_fBaseAltitude;
};

extern CShooterWorld* g_pShooterWorld;

class CShooterEnemy {
public:
    unsigned char m_pad00[0x10];
    CSceneNode* m_pSceneNode;
    unsigned char m_pad14[0xC0];
    float m_fLateralSpeed;
    unsigned char m_padD8[0x64];
    float m_fBankAngle;
    float m_fTargetBankAngle;
    float m_fPrevBankAngle;
    unsigned char m_pad148[0x1C];
    float m_fElapsedTime;
    unsigned char m_pad168[0x58];
    CSoundEmitter m_soundA;
    unsigned char m_pad1C1[0x5B];
    CSoundEmitter m_soundB;

    CVector3 GetPosition();
    void UpdateBankAndPosition(float fDeltaTime);
};

void CShooterEnemy::UpdateBankAndPosition(float fDeltaTime) {
    CVector3 vPos = GetPosition();
    m_fElapsedTime += fDeltaTime;

    if (m_fBankAngle < 90.0f) {
        vPos.y += (1.0f - m_fBankAngle * (1.0f / 90.0f)) * m_fLateralSpeed * fDeltaTime * 0.8f;
        if (m_fBankAngle >= 80.0f) {
            m_fTargetBankAngle = 180.0f;
        }
    } else {
        vPos.y -= ((m_fBankAngle - 90.0f) / 90.0f) * m_fLateralSpeed * fDeltaTime * 0.8f;
        if (fabs(m_fBankAngle - m_fPrevBankAngle) < 0.1f) {
            m_soundB.Stop(1);
            m_soundA.Stop(1);
        }
    }

    vPos.z = m_fElapsedTime * m_fElapsedTime * 9.0f + g_pShooterWorld->m_fBaseAltitude;

    CVector3 vOut;
    m_pSceneNode->SetPosition(&vOut, vPos);
}
